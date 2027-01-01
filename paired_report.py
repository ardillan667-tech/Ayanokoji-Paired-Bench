"""Paired score report for evaluate_offline.py outputs."""
import argparse
import collections
import json
import math
import random
from pathlib import Path


def elo(score):
    if score <= 0 or score >= 1:
        return None
    return 400 * math.log10(score / (1 - score))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("dirs", nargs="+", type=Path)
    parser.add_argument("--resamples", type=int, default=10000)
    args = parser.parse_args()
    if args.resamples < 100:
        parser.error("--resamples must be at least 100")
    manifest = None
    records = {}
    for folder in args.dirs:
        current = json.loads((folder / "manifest.json").read_text())
        if current.get("smoke"):
            raise SystemExit("Smoke tests cannot be used for strength estimates")
        if manifest is None:
            manifest = current
        elif current != manifest:
            raise SystemExit("Incompatible manifests")
        for path in sorted(folder.glob("*.json")):
            if path.name == "manifest.json":
                continue
            row = json.loads(path.read_text())
            if not all(k in row for k in ("pair", "leg", "result", "candidate_white", "opening")):
                raise SystemExit(f"Invalid record: {path}")
            key = (row["pair"], row["leg"])
            if key in records:
                raise SystemExit(f"Duplicate game: {key}")
            if not 1 <= key[0] <= 50 or key[1] not in (1, 2):
                raise SystemExit(f"Invalid pair/leg: {key}")
            if row["result"] not in ("W", "D", "L", "cap") or type(row["candidate_white"]) is not bool:
                raise SystemExit(f"Invalid result: {key}")
            if row["opening"] != manifest["openings"][key[0]-1]:
                raise SystemExit(f"Opening differs from manifest: {key}")
            records[key] = row
    counts = collections.Counter(r["result"] for r in records.values())
    termination = collections.Counter(r.get("termination", "unknown") for r in records.values())
    pent = [0]*5
    pairs = []
    incomplete = []
    for pair in range(1, 51):
        a, b = records.get((pair,1)), records.get((pair,2))
        if not a or not b or a["result"] == "cap" or b["result"] == "cap":
            incomplete.append(pair)
            continue
        if a["candidate_white"] == b["candidate_white"]:
            raise SystemExit(f"Colors not swapped for pair {pair}")
        points = {"W": 1., "D": .5, "L": 0.}
        score = points[a["result"]] + points[b["result"]]
        pent[round(score*2)] += 1
        pairs.append(score/2)
    result = dict(recorded_games=len(records), W=counts["W"], D=counts["D"],
                  L=counts["L"], cap=counts["cap"], terminations=termination,
                  complete_pairs=len(pairs), incomplete_pairs=incomplete,
                  pentanomial=pent, score=None, elo=None, score_ci95=None, elo_ci95=None)
    if pairs:
        score = sum(pairs)/len(pairs)
        rng = random.Random(1265)
        estimates = sorted(sum(rng.choices(pairs, k=len(pairs)))/len(pairs)
                           for _ in range(args.resamples))
        lo, hi = estimates[int(.025*len(estimates))], estimates[min(len(estimates)-1, int(.975*len(estimates)))]
        result.update(score=score, elo=elo(score), score_ci95=[lo,hi],
                      elo_ci95=[elo(lo),elo(hi)])
    print(json.dumps(result, indent=2))
    if len(pairs) < 20:
        print("Warning: small sample; intervals may be unreliable.")


if __name__ == "__main__":
    main()
