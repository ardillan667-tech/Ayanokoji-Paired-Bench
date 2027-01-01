"""Evaluate a locally supplied rank vector against V1265+; no Actions are started."""
import argparse
import hashlib
import json
import math
import os
import random
from pathlib import Path

import chess
import chess.engine
import chess.pgn
import duel

ROOT = Path(__file__).resolve().parent


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def write_atomic(path, text):
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(text, encoding="utf-8")
    os.replace(tmp, path)


def rank(path):
    values = [float(x) for x in path.read_text().split()]
    if len(values) != 26 or not all(math.isfinite(x) and abs(x) <= 3 for x in values):
        raise ValueError("Expected 26 finite weights in [-3, 3]")
    return " ".join(format(x, ".12g") for x in values)


def new_openings(seed):
    excluded = set()
    for seq in duel.positions():
        b = chess.Board()
        for move in seq:
            b.push(move)
        excluded.add(b.epd())
    lines = json.loads((ROOT / "openings.json").read_text())
    rng = random.Random(seed)
    result = []
    for _ in range(10000):
        b = chess.Board()
        for san in rng.choice(lines).split():
            b.push_san(san)
        for _ in range(rng.choice([2, 4, 6, 8, 10])):
            legal = list(b.legal_moves)
            if not legal:
                break
            b.push(rng.choice(legal))
        if b.is_game_over() or b.epd() in excluded:
            continue
        excluded.add(b.epd())
        result.append([m.uci() for m in b.move_stack])
        if len(result) == 50:
            return result
    raise RuntimeError("Could not generate 50 distinct openings")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--rank", type=Path, required=True, help="Local candidate weights")
    p.add_argument("--out", type=Path, required=True, help="Dedicated results directory")
    p.add_argument("--seed", type=int, default=20270102)
    p.add_argument("--shard", type=int, default=0, choices=range(4))
    p.add_argument("--smoke", action="store_true", help="One short game; use a separate output directory")
    p.add_argument("--plan-only", action="store_true")
    args = p.parse_args()
    base = rank(duel.MOTOR / "rank_weights.txt")
    candidate = rank(args.rank)
    openings = new_openings(args.seed)
    manifest = dict(seed=args.seed, smoke=args.smoke, control="20ms" if args.smoke else "180+2",
                    candidate_sha256=hashlib.sha256(candidate.encode()).hexdigest(),
                    base_sha256=hashlib.sha256(base.encode()).hexdigest(),
                    engine_sha256=digest(duel.MOTOR / "aya_rapido"),
                    net_sha256=digest(duel.MOTOR / "online_net.txt"),
                    duel_sha256=digest(ROOT / "duel.py"), openings=openings)
    if args.plan_only:
        print(json.dumps({k:v for k,v in manifest.items() if k != "openings"}, indent=2))
        return
    args.out.mkdir(parents=True, exist_ok=True)
    # Separate directories are required for concurrent shards.
    manifest_path = args.out / "manifest.json"
    if manifest_path.exists():
        if json.loads(manifest_path.read_text()) != manifest:
            raise SystemExit("Manifest differs; choose a fresh output directory")
    else:
        write_atomic(manifest_path, json.dumps(manifest, indent=2) + "\n")
    with chess.engine.SimpleEngine.popen_uci([str(duel.MOTOR / "aya_rapido"), "--uci"], timeout=90) as new, \
         chess.engine.SimpleEngine.popen_uci([str(duel.MOTOR / "aya_rapido"), "--uci"], timeout=90) as old:
        for engine, weights in ((new, candidate), (old, base)):
            engine.configure({"Threads": 1, "Version": "V1265"})
            engine.configure({"OnlineNet": str(duel.MOTOR / "online_net.txt"), "RankWeights": weights})
        for pair in range(args.shard, 50, 4):
            moves = [chess.Move.from_uci(m) for m in openings[pair]]
            for leg in range(2):
                name = f"{pair+1:02}-{leg+1}"
                record_path = args.out / (name + ".json")
                pgn_path = args.out / (name + ".pgn")
                if record_path.exists() and pgn_path.exists():
                    continue
                new_white = (pair % 2 == 0) ^ bool(leg)
                record, pgn = duel.play(new, old, moves, new_white, args.smoke)
                record.update(pair=pair+1, leg=leg+1, opening=openings[pair])
                game = chess.pgn.read_game(__import__("io").StringIO(pgn))
                game.headers.update(Event="Offline candidate vs V1265+", White="Candidate" if new_white else "V1265+",
                                    Black="V1265+" if new_white else "Candidate")
                write_atomic(pgn_path, str(game) + "\n")
                # JSON is the completion marker, written after the PGN.
                write_atomic(record_path, json.dumps(record) + "\n")
                print("CHECKPOINT", name, record["result"], record["termination"], flush=True)
                if args.smoke:
                    return


if __name__ == "__main__":
    main()
