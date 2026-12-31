# Ayanokoji Paired Bench

V1267 vs V1265+ at 3+2. 100 games, 50 color-swapped pairs, four shards.
Opening positions use a separate deterministic seed and exclude the private
benchmark's starting positions. This benchmark uses the V1265 engine with
the V1267 rank weights for the candidate, matching the private comparison.

Build with g++ on x86-64 with AVX2/BMI2/POPCNT, install chess==1.11.2,
then run `python3 duel.py --shard 0` (shards 0–3). GitHub Actions can run
all four shards via workflow_dispatch. Results include PGNs, per-move
telemetry and termination reasons. Capped games are marked separately.
