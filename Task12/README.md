# Task 12 – Design Challenge: Remote Monitoring and Cloud Records

**Student:** Galla Abhinav Sai | **Register:** 1921260069

**Decision: MODIFY the original design.** Retain separation of real-time monitors, handheld clients, desktops, clustered records and distributed links, but add secure home devices and cloud-connected records.

## A. Impact analysis
Home devices need a compact embedded OS, secure boot, signed updates, device identity, encrypted storage and authenticated communication. Internet latency and availability are outside hospital control. Cloud records require identity federation, API gateways, tenant isolation, audit, encryption/key management, backup/disaster recovery and data governance.

## B. Evaluate original design
Local hard-real-time alarm logic remains appropriate: urgent decisions must not depend on a cloud round trip. The clustered database concept remains useful, but cloud availability does not replace backups, restore drills, regional failure planning and consistency rules.

## C. Adapted plan
1. Home device: embedded RTOS or validated embedded Linux according to clinical risk; local thresholds, watchdog, signed firmware and unique device identity.
2. Connectivity: mutual TLS, replay protection, retry/backoff, local buffering during outages and trustworthy timestamps.
3. Cloud ingestion: API gateway, device registry, message queue, validation, rate limits and anomaly monitoring.
4. Records: managed database/distributed platform with tenant isolation, encryption, audit, versioning and defined consistency/availability objectives.
5. Hospital: local cache and contingency workflows; bedside alarms remain local.
6. Operations: key rotation, vulnerability management, incident response, backup/restore drills and service monitoring.

## D. Evidence-based defence
This preserves deterministic local safety and uses cloud scale for cross-site access. Trade-offs include WAN dependency, attack surface, data residency and vendor lock-in. Local buffering/fallback protects against outages; strong device identity, encryption and least-privilege APIs reduce exposure. Validate latency, offline recovery, fail-over, security and alarm behaviour before deployment.

**Final judgement: MODIFY.** Keep real-time local alarms and add secure embedded home devices plus resilient cloud records. A cloud round trip must never be a prerequisite for a time-critical alarm.
