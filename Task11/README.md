# Task 11 – Recommended Operating-System Plan

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Environment | Type/structure | Services and protection | I/O |
|---|---|---|---|
| Monitors | Embedded hard RTOS, isolated/minimal services | Alarm task, watchdog, secure boot/update, least privilege | Interrupt sensor acquisition, bounded buffers |
| Tablets | Managed handheld OS | MDM, encryption, MFA, kiosk/work profile | Secure Wi-Fi sync, local cache |
| Workstations | Desktop OS | MFA, endpoint controls, RBAC | Standard device I/O |
| Database | Clustered Linux server | HA, replication, RBAC, audit, encryption, backups | NVMe/network storage, DMA NIC |
| MRI | SMP server OS | Parallel processing, memory isolation, controlled drivers | DMA scanner/storage |
| Partner hospitals | Distributed secure services | Mutual authentication, API authorization, encryption, audit | Secure APIs/replication |

Risks: RTOS certification and driver support cost; clusters introduce replication lag, split-brain and operational complexity; mobile devices can be lost; network outages affect partner access; MRI throughput depends on driver/storage bandwidth. Use quorum/fencing, tested backups, restore drills, patch windows and clinical validation.

For three hospitals, use site-resilient services, secure APIs, federated identity, agreed data standards, encrypted transport and central monitoring. Keep alarms and immediate workflows local.

Alternative VMs on two large servers can consolidate suitable workloads but create correlated host failure and add CPU/memory/scheduling overhead. A monitor's 10 ms path should not depend on a general-purpose shared VM unless a certified real-time hypervisor and worst-case latency are proven. Virtualise appropriate server workloads only with reservations, HA and independent storage/network redundancy.


## Measurement support (CI Linux runner)
The five-trial Task10 measurements on Ubuntu 26.04.1 showed a median of 0.094615 s for 1,000 sequential fork+wait lifecycles and 0.025443 s for 1,000 sequential pthread create+join lifecycles. This supports the lower creation overhead of threads, but the database shell should still use separate processes for stronger fault isolation. The 64 MiB copy test had a median of 0.21 s for both 64 KiB and 1 MiB buffers; 64 KiB is preferred because it uses less buffer memory for the same measured median. These are CI-runner results, not a performance guarantee for clinical hardware. See Task10/results.md for the full raw comparison and environment.
