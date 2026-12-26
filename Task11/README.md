# Task 11 – Recommend and Defend the Operating-System Plan

**Student:** Galla Abhinav Sai | **Register:** 1921260069

## 1. Recommended plan

| Environment | Type/structure | Services and protection | I/O |
|---|---|---|---|
| Bedside monitors | Embedded hard RTOS; minimal isolated services | Validated alarm task, watchdog, secure boot/update, least privilege | Interrupt sensor acquisition, bounded buffers; local alarm |
| Nurses' tablets | Managed handheld OS | MDM, encryption, MFA, screen lock, app isolation | Secure Wi-Fi sync and encrypted local cache |
| Doctors' workstations | Desktop OS | MFA, endpoint protection, RBAC and audit | Standard approved device I/O |
| Patient database | Clustered server OS | HA, replication, RBAC, audit, encryption, independent backups | NVMe/network storage and DMA-capable NIC |
| MRI server | SMP/multiprocessor server OS | Parallel processing, memory isolation and controlled drivers | DMA for scanner and storage transfers |
| Partner hospitals | Distributed secure services | Mutual authentication, API authorization, encryption and audit | Secure APIs and controlled replication |

## 2. Why this plan fits the hospital

The monitor alarm path has a strict 10 ms deadline, so local validated real-time scheduling and bounded I/O are required; it must not wait for database, cloud or partner-hospital availability. Tablets need mobile power management and secure roaming. Workstations need interactive multitasking and strong user access controls. The database needs durable storage, replication, fail-over and tested recovery. MRI reconstruction benefits from multiprocessor scheduling, memory bandwidth and DMA. Partner-hospital sharing is a distributed-systems problem requiring authenticated APIs and consistent data governance.

## 3. Risks and controls

- RTOS certification, driver support and updates require specialist maintenance; validate every software/hardware configuration and keep a safe recovery path.
- Clusters introduce replication lag, split-brain and operational complexity; use quorum/fencing, monitored fail-over and tested backups.
- Tablets can be lost or disconnected; use device management, encryption, remote revocation and safe offline behaviour.
- Network outages affect cross-site access; retain local workflows and queue non-urgent synchronization.
- MRI throughput depends on scanner drivers, storage bandwidth and buffer management; benchmark the complete pipeline.
- Centralized identity and API services are high-value targets; use least privilege, key rotation, audit and incident-response procedures.

For three hospitals, use site-resilient services, secure APIs, federated identity, agreed data standards, encrypted transport, monitoring and defined recovery objectives. Keep time-critical alarms and immediate clinical workflows local.

## 4. Alternative: virtual machines on two large servers

Consolidating workloads into VMs can improve server utilization and simplify some maintenance, but it is not a safe universal replacement for dedicated devices.

- **Monitor response:** a VM adds hypervisor scheduling, virtual interrupt delivery and possible vCPU contention. The 10 ms deadline would need a certified real-time hypervisor, CPU/interrupt affinity, reserved resources and measured worst-case end-to-end latency. A normal shared VM must not be assumed to meet it.
- **Memory:** each VM needs guest OS memory in addition to application memory. Total host demand is approximately the sum of guest allocations plus hypervisor overhead, device buffers and safety headroom. Overcommitment risks swapping/ballooning and unpredictable latency.
- **CPU:** hypervisor scheduling, virtual I/O and device emulation consume host CPU; hardware-assisted virtualization reduces but does not eliminate overhead.
- **Reliability:** two hosts create a correlated failure domain. A host outage can affect many environments at once; shared storage, network, power or management-plane failure can also affect both hosts. HA, anti-affinity, independent power/network paths and tested recovery are required.

**Decision:** virtualize suitable server workloads (development, reporting, selected application services) with resource reservations and HA. Keep bedside monitor alarm control on validated dedicated embedded RTOS devices. Do not consolidate every workload onto two general-purpose hosts.

## 5. Evidence from measurements

Task 10's five-trial CI Linux measurements found:
- 1,000 sequential `fork()+waitpid()` lifecycles: median **0.094615 s**.
- 1,000 sequential pthread create+join lifecycles: median **0.025443 s**.
- 64 MiB copy with 64 KiB and 1 MiB buffers: both median **0.21 s**; 64 KiB uses one-sixteenth the buffer memory.

These results support the lower creation overhead of threads and the 64 KiB starting buffer choice in that test. They do not prove clinical hardware performance or real-time deadlines. The CI runner is not the student's laptop or a production hospital server. See [Task10 measured results](../Task10/results.md).

**Final recommendation:** use specialized operating systems and structures where workload and safety require them, connected through secure distributed services. This avoids sacrificing the monitor's bounded local response for administrative uniformity.
