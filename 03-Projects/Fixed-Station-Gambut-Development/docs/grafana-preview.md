# Grafana Dashboard — Preview Perkembangan

> **Data dummy / simulasi.** Gambar adalah dokumentasi statis dari lingkungan Development, bukan dashboard live dan bukan hasil pengukuran lapangan. Dashboard Phase 10.9 adalah checkpoint Development, bukan sistem produksi.

[Kembali ke README proyek](../README.md)

## Development Phase 10.9 — Dashboard terbaru

Dashboard *Fixed Station Gambut - Development* dengan 24 panel, termasuk 4 Business Charts, serta tujuh Grafana alert rules. Gambar berikut berasal dari screenshot yang didokumentasikan selama pengembangan.

[![Overview dashboard Development](../assets/grafana/phase-10-9/01-overview.webp)](../assets/grafana/phase-10-9/01-overview.webp)

[![Monitoring angin dan daya](../assets/grafana/phase-10-9/02-wind-and-power.webp)](../assets/grafana/phase-10-9/02-wind-and-power.webp)

[![Monitoring kesehatan sistem](../assets/grafana/phase-10-9/03-system-health.webp)](../assets/grafana/phase-10-9/03-system-health.webp)

[![Grafana alert rules dan catatan data](../assets/grafana/phase-10-9/04-alert-rules.webp)](../assets/grafana/phase-10-9/04-alert-rules.webp)

**Export JSON:** [Development Dashboard](../grafana/fixed_station_gambut_dev.json) · [Portable Dashboard](../grafana/fixed_station_gambut_portable.json) · [Grafana Alert Rules](../grafana/fixed_station_gambut_alert_rules_dev.json)

File JSON dapat diperiksa atau diimpor ke instalasi Grafana yang kompatibel setelah menyesuaikan datasource dan plugin. Ini **bukan** tautan ke dashboard interaktif yang di-host.

## Dashboard Legacy/V1 — Versi awal

Dashboard *Fixed Station Monitoring Dashboard - BRIN* pada tahap simulasi sebelumnya. Tampilan ini didokumentasikan sebagai referensi evolusi monitoring, bukan versi terkini.

[![Grafana legacy V1 overview](../assets/grafana/legacy-v1/01-overview.webp)](../assets/grafana/legacy-v1/01-overview.webp)

[![Grafana legacy V1 sensor trends and telemetry table](../assets/grafana/legacy-v1/02-telemetry-history.webp)](../assets/grafana/legacy-v1/02-telemetry-history.webp)

Dashboard V1 merupakan snapshot historis; nilai `STALE` dan angka dalam gambar tidak menggambarkan kondisi sistem saat ini.
