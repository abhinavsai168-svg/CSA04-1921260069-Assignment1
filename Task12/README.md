# Task 12 – Design Challenge: Remote Monitoring and Cloud Records

**Student:** Galla Abhinav Sai | **Register:** 1921260069

<badge>Decision: MODIFY</badge>

Retain separation of real-time monitors, handheld clients, desktops, clustered records and distributed links, but extend the design for home devices and cloud-connected records. The key safety rule remains: a cloud or WAN round trip must never be required for a time-critical local alarm.

## A. Impact analysis

**Operating-system types and services affected**
- Home monitoring devices need a compact embedded OS with deterministic local acquisition, local thresholds, watchdog supervision, secure boot, signed firmware updates, device identity and protected local storage.
- The hospital's existing bedside RTOS remains appropriate; the home device's connectivity is less predictable because it uses consumer internet and may lose power or network access.
- Cloud records require distributed services, API gateways, tenant isolation, identity federation, encryption/key management, audit, backup, disaster recovery and data-governance controls.
- Tablets and workstations need secure remote-access workflows and clear indicators of stale/offline data.

**Protection mechanisms affected**
Unique device certificates/keys, mutual TLS, least-privilege API scopes, replay protection, secure time handling, encryption at rest, key rotation, audit and remote revocation become essential. Firmware and cloud services need a vulnerability/patch process and incident response.

## B. Evaluation of the original design

The original design supports local hospital alarms, internal clinical users, a clustered database and partner-hospital links. It does not by itself fully address unmanaged home networks, device provisioning at scale, intermittent connectivity, cloud tenancy, internet-facing APIs or cross-region recovery.

A home device can continue local threshold detection during a WAN outage, but remote clinicians may not receive readings until reconnection. Cloud-hosted records can improve cross-site access, but introduce WAN dependency, provider outages, data residency and vendor lock-in. Cloud availability alone is not a substitute for independent backups and tested restoration.

## C. Adapted design

1. **Home device:** use a suitable embedded RTOS or validated embedded Linux, selected according to clinical risk and hardware. Run local monitoring/alarm logic, watchdog and bounded local event storage.
2. **Identity and provisioning:** issue a unique device identity during trusted enrollment; store keys in protected hardware where available; revoke lost/compromised devices.
3. **Secure connectivity:** use mutual TLS, authenticated messages, replay protection and rate limits. Apply retry/backoff and buffer readings locally during network outages.
4. **Cloud ingestion:** route readings through an API gateway and device registry into a validated message queue. Check schema, identity, timestamp, duplicate/replay status and rate before accepting data.
5. **Cloud records:** use a managed/distributed database with tenant isolation, encryption, role-based access, audit, versioning, defined consistency/availability objectives and independent backup.
6. **Hospital operations:** keep local caches and downtime workflows. Mark delayed readings with their measurement time and arrival time; do not present stale data as current.
7. **Operations and recovery:** rotate keys, patch devices/services, monitor anomalies, test restore/fail-over and define incident-response ownership.

## D. Evidence-based defence and trade-offs

The Task 01 design prioritized a bounded local alarm response; Task 08 explains why interrupt handling and protected kernel scheduling are necessary; Task 09 places immediate monitor readings locally and keeps alarms independent of network storage. Task 10's CI measurements show that benchmark choices such as buffering affect throughput, but those measurements are not a substitute for clinical worst-case latency tests.

**Retain:** local RTOS alarm logic, role-based access and secure hospital workflows.  
**Modify:** add secure home-device enrollment, offline buffering, cloud ingestion, tenant isolation, federated identity and disaster recovery.  
**Reject:** any design where a cloud response is needed before a bedside or home device can issue its local safety alarm.

The trade-off is greater engineering and security complexity in exchange for remote access and multi-hospital scalability. Before clinical deployment, test local alarm behaviour, offline buffering, reconnection and duplicate handling, WAN failure, cloud-region failure, access revocation, key rotation, data consistency and recovery against documented service objectives.

**Final judgement: MODIFY.** Preserve local safety-critical behaviour and add a securely managed distributed/cloud layer for remote monitoring and shared records.
