# TN34 Engineering Evidence — Experiments 12–14

Historical evidence: 29 Dec 2026; retest photographs and screenshot transcriptions: 30 Dec 2026. No actual SIM800L telemetry; the application is simulated. Source baseline is pinned in [source inventory](source_inventory.tsv). Native files remain in the experiment directories and can be exported byte-for-byte from Git with [export script](verification/export_native_source.py).

- [Historical extracts](historical/) and [capture inventory](historical/capture_inventory.tsv)
- [Retest transcriptions and limitations](retest/README.md)
- [Reproducible analysis](verification/analyze.py) and [results](verification/results.json)
- [Image provenance](../../TN34_IMAGE_PROVENANCE.tsv)
- [Publication checksums](SHA256SUMS.txt) (manifest excludes itself)

Run `python verification/analyze.py` from this folder. Results are printed as JSON. Gallery images are publication derivatives; original uploads remain outside the public package. The two upload screenshots containing a device MAC value have that value redacted. No source modification or firmware build is performed by the import package.
