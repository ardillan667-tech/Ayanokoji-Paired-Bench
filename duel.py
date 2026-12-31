import argparse, collections, json, random, time
from pathlib import Path
import chess, chess.engine, chess.pgn

ROOT = Path(__file__).resolve().parent
MOTOR = ROOT / "motor"
RANK_NEW = "-0.0867888555 -0.287083685 -1.79903281 0.173979461 0.994874418 -1.95565951 0.197956279 -0.734212339 -0.05114251 -0.3648175 0.463677466 -0.482856005 -0.243567362 0.0458671972 -0.0708238333 -0.326728642 0.0588938072 -0.0138715114 0.534811437 -0.898779511 1.13778436 0.670354009 0.587452173 0.30449003 0.190405488 0.407410502"

def positions():
    lines = json.loads((ROOT / "openings.json").read_text())
    # Reconstruct the private benchmark positions to avoid reusing them.
    rng = random.Random(741267)
    excluded = set()
    for i in range(50):
        b = chess.Board()
        for san in lines[i % len(lines)].split(): b.push_san(san)
        if i >= len(lines):
            for _ in range(2 + 2 * (i // len(lines) - 1)):
                moves = list(b.legal_moves)
                if not moves: break
                captures = [m for m in moves if b.is_capture(m)]
                b.push(rng.choice(captures if captures and rng.random() < .35 else moves))
        excluded.add(b.epd())
    rng = random.Random(20270101)
    result = []
    attempts = 0
    while len(result) < 50 and attempts < 10000:
        attempts += 1
        b = chess.Board()
        for san in rng.choice(lines).split(): b.push_san(san)
        for _ in range(rng.choice([2, 4, 6, 8, 10])):
            legal = list(b.legal_moves)
            if not legal: break
            b.push(rng.choice(legal))
        if b.is_game_over() or b.epd() in excluded: continue
        excluded.add(b.epd())
        result.append(list(b.move_stack))
    if len(result) != 50: raise RuntimeError("Not enough distinct openings")
    return result

def play(new, old, moves, new_white, smoke):
    b = chess.Board()
    for m in moves: b.push(m)
    clocks = {True: 180., False: 180.}
    trace = []
    token = object()
    winner = None
    reason = "PLY_CAP"
    while b.ply() < 800:
        end = b.outcome(claim_draw=True)
        if end:
            winner, reason = end.winner, end.termination.name
            break
        side = b.turn
        engine = new if side == new_white else old
        limit = (chess.engine.Limit(time=.02) if smoke else chess.engine.Limit(
            white_clock=max(.001, clocks[True]), black_clock=max(.001, clocks[False]),
            white_inc=2, black_inc=2))
        t = time.monotonic()
        r = engine.play(b, limit, game=token, info=chess.engine.INFO_ALL)
        elapsed = time.monotonic() - t
        clocks[side] -= elapsed
        if not smoke and clocks[side] <= 0:
            winner = None if b.has_insufficient_material(not side) else not side
            reason = "TIMEOUT"
            break
        if r.move not in b.legal_moves: raise RuntimeError("Illegal engine move")
        clocks[side] += 2
        trace.append(dict(move=r.move.uci(), elapsed_s=elapsed, depth=r.info.get("depth"),
                          nodes=r.info.get("nodes"), nps=r.info.get("nps")))
        b.push(r.move)
    result = "cap" if reason == "PLY_CAP" else "D" if winner is None else "W" if winner == new_white else "L"
    score = "*" if result == "cap" else "1/2-1/2" if winner is None else "1-0" if winner else "0-1"
    pg = chess.pgn.Game()
    pg.headers.update(Event="V1267 vs V1265+ 3+2 public", White="V1267" if new_white else "V1265+",
                      Black="V1265+" if new_white else "V1267", Result=score, TimeControl="180+2")
    node = pg
    for m in b.move_stack: node = node.add_variation(m)
    return dict(result=result, termination=reason, candidate_white=new_white, trace=trace), str(pg)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--shard", type=int, default=0, choices=range(4))
    parser.add_argument("--smoke", action="store_true")
    args = parser.parse_args()
    out = ROOT / "results"
    out.mkdir(exist_ok=True)
    opens = positions()
    with chess.engine.SimpleEngine.popen_uci([str(MOTOR / "aya_rapido"), "--uci"], timeout=90) as new, \
         chess.engine.SimpleEngine.popen_uci([str(MOTOR / "aya_rapido"), "--uci"], timeout=90) as old:
        for engine, rank in [(new, RANK_NEW), (old, (MOTOR / "rank_weights.txt").read_text().strip())]:
            engine.configure({"Threads": 1, "Version": "V1265"})
            engine.configure({"OnlineNet": str(MOTOR / "online_net.txt"), "RankWeights": rank})
        counts = collections.Counter()
        for pair in range(args.shard, 50, 4):
            for leg in range(2):
                new_white = (pair % 2 == 0) ^ bool(leg)
                record, pgn = play(new, old, opens[pair], new_white, args.smoke)
                record.update(pair=pair+1, leg=leg+1)
                name = f"{pair+1:02}-{leg+1}"
                (out / (name + ".json")).write_text(json.dumps(record))
                (out / (name + ".pgn")).write_text(pgn + "\n")
                counts[record["result"]] += 1
                print("CHECKPOINT", name, record["result"], record["termination"], dict(counts), flush=True)
                if args.smoke: return

if __name__ == "__main__": main()
