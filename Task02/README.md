# Task 02 – Operating-System Types

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Hospital environment | Selected OS type | Reason / rejected alternative |
|---|---|---|
| Bedside monitors | Hard real-time embedded | Bounded deadline; general-purpose desktop OS cannot guarantee strict response. |
| Nurses' tablets | Handheld/mobile | Power management, wireless and touch support; mainframe unsuitable. |
| Doctors' workstations | Desktop/time-sharing | Interactive multi-user applications. |
| Patient database | Clustered/distributed | Fail-over and availability; one large server is a single failure domain. |
| MRI imaging | Multiprocessor | Parallel reconstruction and memory bandwidth. |
| Partner hospitals | Distributed | Secure communication across sites. |

Mainframes handle central transaction workloads; desktop systems optimise interactive use; multiprocessor systems use several CPUs/cores in one machine; distributed systems coordinate networked machines; clusters cooperate and can fail over; real-time systems prioritise deadlines (hard misses may be unacceptable, soft misses degrade service); handheld systems optimise mobility and power.

For MRI, SMP shares memory and lets the OS schedule across processors, usually simplifying load balancing. AMP assigns processor roles and may provide explicit partitioning but requires more coordination. Prefer SMP unless the scanner vendor requires dedicated roles.

A single large database server can have strong shared-memory throughput but remains a single point of failure. A cluster costs more and adds replication, quorum and administration complexity, but can fail over to another node. Ideal parallel compute time may approach T1/p, but serial work, contention and I/O limit scaling. Cluster memory is not automatically one shared address space; replication consumes resources. Use a tested clustered database, fencing/quorum, independent backups and recovery drills.
