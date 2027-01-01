# Frozen offline candidate evaluation

Evaluate a locally supplied 26-weight rank vector against the repository's V1265+ baseline. The candidate is never uploaded by these scripts. Build the engine using the existing workflow's compiler command and install `chess==1.11.2`.

```bash
python3 evaluate_offline.py --rank /path/to/best.rank --out results-offline-0 --shard 0 --plan-only
python3 evaluate_offline.py --rank /path/to/best.rank --out smoke-offline --smoke
```

For a real 3+2 match, run shards 0 through 3 with distinct output directories. Each shard covers a disjoint set of pairs; use the same seed and binary. Do not run multiple processes into the same directory.

```bash
python3 evaluate_offline.py --rank /path/to/best.rank --out results-offline-0 --shard 0
# Repeat with --shard 1, 2, 3 and matching output directories.
python3 paired_report.py results-offline-{0,1,2,3}
```

Interrupted shards can be resumed with the same arguments. The manifest checks the binary, network, base and candidate weights, seed, and opening plan. The JSON is written after its PGN. Completed pairs are scored with a paired bootstrap; capped and incomplete pairs are excluded from the score. Intervals are approximate and may be unreliable for small samples. Null Elo bounds indicate an infinite endpoint.

The opening generator excludes the prior public and reconstructed private benchmark start positions. It does not guarantee independent opening families. Use new seeds for later tests. No workflow is dispatched by these scripts. Keep unpublished rank files and output on a private machine or private repository.
