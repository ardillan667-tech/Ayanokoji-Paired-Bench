# Internal search experiments

V1265+ remains the baseline. This branch exposes the UCI string option
`SearchTuning` with four integers `lmr_delta rfp_delta null_delta history_percent`.
Set Version first, then OnlineNet and SearchTuning. Defaults are 0 0 0 100.
LMR and RFP deltas adjust the selected version's numeric configuration.
Null changes the reduction by plies; history scales the quiet-move bonus.
These are experimental controls, not proven improvements.

Compile with the existing motor/compilar.sh, or:

```bash
g++ -std=c++17 -O3 -DNDEBUG -pthread -mavx2 -mbmi2 -mpopcnt motor/engine.cpp -o motor/aya_rapido
python3 search_experiment.py --preset identity --out results/identity --smoke
python3 search_experiment.py --preset lmr --out results/lmr --plan-only
```

A full run uses 50 mirrored opening pairs at 3+2. Presets lmr, null,
rfp and history change one control each. Run each shard once in its own
directory; rerunning the same shard and manifest skips saved games.

```bash
python3 search_experiment.py --preset lmr --shard 0 --out results/lmr-0
python3 search_experiment.py --preset lmr --shard 1 --out results/lmr-1
python3 search_experiment.py --preset lmr --shard 2 --out results/lmr-2
python3 search_experiment.py --preset lmr --shard 3 --out results/lmr-3
python3 paired_report.py results/lmr-{0,1,2,3}
```

Install python-chess if it is not already available. Use a separate output
directory per preset. PGNs and JSON records are written per game. The
identity preset checks the harness with the same configuration on both sides.
Smoke mode is for functionality only. Compare paired confidence intervals
and audit timeouts and caps before promoting any change. One hundred games
may be inconclusive for small gains. No workflow is launched by this script.
