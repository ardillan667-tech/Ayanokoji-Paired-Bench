"""Manual 3+2 paired experiment for a single internal search parameter."""
import argparse
import hashlib
import json
from pathlib import Path
import chess
import chess.engine
import chess.pgn
import io
import duel
from evaluate_offline import new_openings, write_atomic, digest

PRESETS = {
    "lmr": "6 0 0 100",
    "null": "0 0 1 100",
    "rfp": "0 10 0 100",
    "history": "0 0 0 115",
    "identity": "0 0 0 100",
}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--preset", choices=PRESETS, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--shard", type=int, choices=range(4), default=0)
    parser.add_argument("--seed", type=int, default=20270103)
    parser.add_argument("--smoke", action="store_true")
    parser.add_argument("--plan-only", action="store_true")
    args = parser.parse_args()
    openings = new_openings(args.seed)
    manifest = dict(seed=args.seed, smoke=args.smoke, control="20ms" if args.smoke else "180+2",
                    preset=args.preset, tuning=PRESETS[args.preset], openings=openings,
                    engine_sha256=digest(duel.MOTOR/"aya_rapido"),
                    net_sha256=digest(duel.MOTOR/"online_net.txt"),
                    base_sha256=digest(duel.MOTOR/"rank_weights.txt"),
                    duel_sha256=digest(Path(duel.__file__)),
                    experiment_sha256=digest(Path(__file__)))
    if args.plan_only:
        print(json.dumps({k:v for k,v in manifest.items() if k != "openings"}, indent=2))
        return
    args.out.mkdir(parents=True, exist_ok=True)
    mp = args.out/"manifest.json"
    if mp.exists() and json.loads(mp.read_text()) != manifest:
        raise SystemExit("Manifest differs; choose another output directory")
    if not mp.exists():
        write_atomic(mp, json.dumps(manifest, indent=2)+"\n")
    with chess.engine.SimpleEngine.popen_uci([str(duel.MOTOR/"aya_rapido"), "--uci"]) as new, \
         chess.engine.SimpleEngine.popen_uci([str(duel.MOTOR/"aya_rapido"), "--uci"]) as old:
        for engine, tuning in ((new, PRESETS[args.preset]), (old, PRESETS["identity"])):
            engine.configure({"Threads":1, "Version":"V1265"})
            engine.configure({"OnlineNet":str(duel.MOTOR/"online_net.txt"), "SearchTuning":tuning})
        for pair in range(args.shard, 50, 4):
            moves = [chess.Move.from_uci(m) for m in openings[pair]]
            for leg in range(2):
                name = f"{pair+1:02}-{leg+1}"
                rp, pp = args.out/(name+".json"), args.out/(name+".pgn")
                if rp.exists() and pp.exists():
                    continue
                white = (pair % 2 == 0) ^ bool(leg)
                row, pgn = duel.play(new, old, moves, white, args.smoke)
                row.update(pair=pair+1, leg=leg+1, opening=openings[pair])
                game = chess.pgn.read_game(io.StringIO(pgn))
                game.headers.update(Event="Internal search experiment", White="Candidate" if white else "V1265+",
                                    Black="V1265+" if white else "Candidate")
                write_atomic(pp, str(game)+"\n")
                write_atomic(rp, json.dumps(row)+"\n")
                print("CHECKPOINT", name, row["result"], row["termination"], flush=True)
                if args.smoke:
                    return


if __name__ == "__main__":
    main()
