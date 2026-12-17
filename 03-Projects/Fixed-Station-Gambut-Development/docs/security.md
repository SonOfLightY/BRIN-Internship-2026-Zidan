# Security and publication checklist

This project is intended for local development. The repository to which it may be copied is **public**; do not publish files without review and appropriate BRIN/IP permission.

## Source-selection rules

**Exclude:** `.env`, `.venv/`, runtime state (`publisher_state.json`), logs, cache directories, temporary files, credentials, local database dumps, internal addresses or datasets without authorization, Grafana's local user/config database, and unreviewed screenshots.

**Review before including:** Python source, test scripts, `.env.example`, dashboard JSON, `custom.ini`, provisioning YAML, and future SQL exports.

## What was checked in the uploaded 14-file archive

- The available `.env.example` uses `DB_PASSWORD=YOUR_DATABASE_PASSWORD`.
- The Grafana data-source example uses `$FIXED_STATION_GRAFANA_PASSWORD` rather than a literal password.
- `custom.ini` uses localhost binding.
- Source Python and Grafana JSON parsed successfully; SHA256 checksum matched.
- Earlier regex-based checks did not detect obvious high-risk credential patterns. This **does not guarantee absence of secrets** or establish publication permission.

## Before staging or pushing

1. Confirm the scope and IP/publication permission for internship-related code and documentation.
2. Inspect every changed file, including YAML, scripts, dashboard metadata, and generated reports; do not share secret values when requesting review.
3. Verify `.gitignore` behavior and staged files; `.gitignore` is not a security boundary for already tracked files.
4. Ensure no passwords, tokens, external sensitive endpoints, or research data are in the files **or commit history**.
5. Check the remote and branch; avoid force push, mass deletion, or rewriting existing documentation.
6. If a secret has been committed, stop publishing and arrange credential rotation and a controlled remediation process.

## Runtime security limitations

The provided MQTT clients use a loopback broker without explicit MQTT credentials or TLS. PostgreSQL's connection is local by default and Grafana is bound to 127.0.0.1 in the included custom configuration. This is not a network or production security design.

No license is asserted for the code. The repository is a **personal internship record**, not an official publication or endorsement by BRIN.
