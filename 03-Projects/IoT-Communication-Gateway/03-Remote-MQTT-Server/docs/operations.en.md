# Remote MQTT Server Operations SOP (Prototype)

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](operations.md) · [🇬🇧 English](operations.en.md)

This SOP summarizes the conceptual operational sequence used during development. **No services need to be restarted for GitHub publication preparation.** Actual config and credentials are not provided.

## Preparation

1. Check Mosquitto service/version and keep a private backup of effective configuration.
2. Verify loopback listeners `127.0.0.1:1883` (backend) and `127.0.0.1:1884` (tunnel). Never expose listener 1884 directly to the LAN/Internet.
3. Confirm remote listener authentication and ACL through controlled negative tests.
4. Have PostgreSQL and Grafana ready if end-to-end testing is needed; keep dummy data distinct from physical sensor measurements.
5. Validate the SSH host-key fingerprint before opening the tunnel; do not disable strict host-key checking.

## Startup during a test (not needed now)

1. Run/verify Mosquitto and Python ingestion backend using the backend project's instructions.
2. Verify local listener security before making a temporary public endpoint.
3. Open a reverse SSH TCP tunnel only for an authorized session; store the new endpoint **privately**.
4. Publish one authorized dummy message, then verify backend handling and PostgreSQL records.
5. Confirm Grafana visualization, including the dashboard's `data_type='dummy'` filter when applicable.

## Monitoring

- Track tunnel and SSH state without publishing the active public endpoint in screenshots.
- Distinguish MQTT broker acceptance from successful SQL transaction storage.
- Watch invalid JSON, duplicates, DB errors, and MQTT reconnects.
- Publish summarized test counts, not raw logs that may expose credentials or private metadata.

## Recovery

**Broker restart:** The Python backend reportedly reconnected automatically in an earlier test. Check subscriptions and DB consistency afterward; the observed 1.004 seconds is not guaranteed.

**Tunnel dropped:** Stop the obsolete SSH session if needed, re-check host key, open a new authorized session, receive a new hostname/port, and update private clients. **Automatic tunnel restart is not implemented.**

**Credential compromise:** Stop remote access, rotate secrets privately, verify old credentials are rejected, confirm new credentials and ACL, and create new private backups. Never put actual passwords in Git or command-line arguments.

## Shutdown

1. Stop the test publisher.
2. Close reverse SSH tunnel and ensure the public endpoint is no longer active.
3. Stop the Python ingestion backend cleanly if it is no longer needed.
4. Do not stop Mosquitto/PostgreSQL/Grafana services used by other applications without an authorized reason.

## Backup and restore

Earlier work reported private Mosquitto configuration, password/ACL, PostgreSQL and log backups with SHA256 verification. A same-laptop restore into a separate test DB reportedly yielded 50 messages, 100 readings and five stations. Do not commit database dumps, password hashes, or raw logs. A local restore does not establish multi-host portability.

## Security limitation

Reverse SSH encrypts the laptop-to-Pinggy hop but **not** the publisher-to-public-endpoint plain MQTT TCP hop. End-to-end TLS would be needed before operational deployment and was not demonstrated in this prototype.
