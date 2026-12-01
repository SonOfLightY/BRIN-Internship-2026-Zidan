# Remote MQTT Setup and Architecture

**🌐 Pilih Bahasa / Choose Language**  
[🇮🇩 Bahasa Indonesia](setup.md) · [🇬🇧 English](setup.en.md)

## Purpose and environment

The setup uses the Mosquitto Windows service as a local broker. The Python ingestion backend uses a loopback listener; Pinggy reverse TCP forwarding directs external connections to a second loopback listener. `FS-SIM800L-01` is a test station ID and does **not** prove that any physical SIM800L connected. The publisher used for this test was PowerShell and generated dummy data.

## Reported prerequisites

- Windows, PowerShell, Mosquitto Windows Service, OpenSSH client.
- Python backend, PostgreSQL and Grafana from the [backend project](../../../Fixed-Station-Gateway-Backend/README.en.md).
- Loopback listeners on ports 1883 (internal) and 1884 (tunnel destination).
- Private MQTT credential and ACL files, not committed to GitHub.

In the 1 December 2026 read-only audit, the Mosquitto service was `Running` with `Automatic` startup, `mosquitto.conf` existed, and both listener definitions were detected. Password/ACL directives were **not detected by the limited pattern check** in the main configuration. This does **not** prove their absence or presence. Other options such as `plugin_load` or `plugin_use`, a different effective configuration, or another security mechanism may explain the result. Installed broker version and effective plugin configuration remain unverified.

## Security setup and checks

1. Identify the installed Mosquitto version and actual Windows service configuration without revealing credential files or hashes.
2. Confirm both listeners bind to `127.0.0.1`, not all interfaces.
3. Ensure listener 1884 rejects anonymous connections and requires credentials plus topic-specific publish authorization.
4. Local anonymous access to listener 1883 is acceptable **only when confined to loopback** and within this prototype's scope.
5. Do not mix legacy `per_listener_settings/password_file/acl_file` syntax with Mosquitto 2.1+ plugin configuration without checking version-specific docs.
6. Perform controlled negative tests for anonymous, incorrect-password, and unauthorized-topic access; do not print credentials in logs.

`../config/mosquitto.conf.example` is an **inactive conceptual example**, not a replacement configuration for the running service. `../config/acl.example` uses a non-real test username.

## Reverse tunnel concept

Previously reported command (**reference only; do not run during GitHub preparation**):

```powershell
ssh -p 443 -o StrictHostKeyChecking=yes -o ServerAliveInterval=30 -R 0:127.0.0.1:1884 tcp@free.pinggy.io
```

- Verify the SSH host-key fingerprint before first connection.
- The public hostname and port are temporary and may change each session.
- Validate DNS, IPv4, authentication, and access control only in an authorized environment.
- SSH encrypts the laptop-to-Pinggy hop. The publisher-to-public-endpoint MQTT hop used plain TCP in this experiment; this is **not end-to-end MQTT TLS**.
- The tunnel was shut down at the end of testing. Automatic tunnel recovery was not implemented.

No services need to be started for this GitHub documentation task. Use `../scripts/audit-mosquitto.ps1` only for a safe version/plugin-presence audit. Do not publish raw logs, active endpoints, passwords, hashes, or database dumps.

## General references

- https://mosquitto.org/man/mosquitto-conf-5.html
- https://www.mosquitto.org/documentation/listeners/per-listener-settings/
- https://mosquitto.org/documentation/plugins/password-file/
- https://mosquitto.org/documentation/plugins/acl-file/
