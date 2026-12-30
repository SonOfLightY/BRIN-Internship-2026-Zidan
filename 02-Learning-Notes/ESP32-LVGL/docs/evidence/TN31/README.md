# TN 31 — Graphics rendering and HMI evidence

Historical experimental evidence for Experiment 04–07, source baseline `5260dfabaa5bd03a4bd8a280719ac113c75c727d`. Telemetry is simulated. These are selected extracts, not complete private serial logs. Experiment 04 full raw log is unavailable; video evidence for Experiment 07 shows stability start only. No new hardware run is implied.

- Historical extracts: [Exp 05](historical/EXP05_historical_extract.txt), [Exp 06](historical/EXP06_historical_extract.txt), [Exp 07](historical/EXP07_historical_extract.txt).
- Recalculation: [analysis script](verification/analyze.py), [results](verification/results.json), [run context](verification/run_context.txt).
- Data: [300 benchmark samples](verification/benchmark_samples.csv), [14 stability reports](verification/stability_reports.csv).
- Source: [inventory](source_inventory.tsv), [read-only export utility](verification/export_native_source.py). The inventory describes the original TN supporting package; native firmware remains in the experiment directories and is not duplicated here.
- Visual evidence: [gallery provenance](../../TN31_IMAGE_PROVENANCE.tsv), [Experiment 04](../../../experiments/04-RGB565-Color-Fundamentals/README.md), [Experiment 05](../../../experiments/05-Graphics-Primitives-and-HMI/README.md), [Experiment 06](../../../experiments/06-Text-Rendering-and-Typography/README.md), [Experiment 07](../../../experiments/07-Rendering-Optimization-and-Benchmark/README.md). Gallery images are processed publication copies; original photos remain in the TN supporting ZIP.
- [SHA-256 manifest](SHA256SUMS.txt) covers this published evidence directory only, not the original supporting ZIP or galleries. Gallery hashes are listed separately in the provenance TSV.

![Historical mean rendering times](images/figures/figure_06_benchmark_mean.png)

Offline numerical verification: copy this directory to a temporary location and run `python verification/analyze.py`. It regenerates CSV/JSON files, not firmware measurements. Use the original manifest before rerunning. No private raw logs, credentials, backup firmware or official documents are included.
