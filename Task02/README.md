# Task 02 – Operating-System Types

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Task:** Judge the type of operating system for each smart-hospital environment

## 1. Comparison of operating-system types

| OS type | Main purpose | Strengths | Limitations | Hospital relevance |
|---|---|---|---|---|
| Mainframe | Centralised, high-volume transaction processing for many users | Large I/O capacity, central management and workload handling | Expensive and not suitable for small embedded devices or strict sensor deadlines | Could host very large central transaction workloads, but is not the default choice for every hospital component |
| Desktop | Interactive personal-computer workloads | Broad application support and user interface | General-purpose scheduling does not guarantee a hard real-time deadline | Suitable for doctors' workstations |
| Multiprocessor | One computer with multiple processors/cores | Parallel execution and shared-memory communication | Shared resources can contend; a single machine can still fail | Suitable for MRI image processing and could host a database |
| Distributed | Multiple networked computers cooperate | Resource sharing, geographical scale and service distribution | Network delay, partial failures and coordination complexity | Suitable for sharing records between hospitals |
| Clustered | Connected servers operate together as a service, often with fail-over | High availability and service continuity after node failure | Replication, quorum, fencing and testing add complexity and cost | Suitable for the central patient database |
| Real-time | Tasks are scheduled to meet timing constraints | Predictable response and deadline-aware scheduling | Requires careful design and validation; not every real-time OS guarantees hard deadlines | Hard real-time for safety-critical monitor alarms; soft real-time for less critical time-sensitive work |
| Handheld/mobile | Portable, battery-powered devices | Power management, wireless connectivity and touch interface | Limited battery, screen and compute resources | Suitable for nurses' tablets |

## 2. Recommended OS type for each hospital environment

| Environment | Recommended type | Reason for selection | Rejected alternatives and why |
|---|---|---|---|
| Bedside patient monitors | Embedded hard real-time OS | The alarm path has a 10 ms deadline. A suitable hard real-time design can provide bounded scheduling and interrupt response, subject to end-to-end validation. | Desktop OS: general-purpose scheduling cannot guarantee the deadline. Handheld OS: optimised for mobile interaction and battery life, not this safety-critical timing requirement. Mainframe: unnecessary and network-dependent. |
| Nurses' tablets | Handheld/mobile OS | Supports touch, wireless communication, mobility and power management for a working shift. | Desktop OS: typically heavier and less power-efficient for a tablet. Mainframe: not a portable device OS. Hard RTOS: unnecessary for ordinary clinical app interaction. |
| Doctors' workstations | Desktop OS | Supports interactive clinical applications, large displays, authentication and multitasking. | Handheld OS: less suited to a full workstation interface and peripherals. Hard RTOS: strict deterministic scheduling is not needed for ordinary workstation tasks. |
| Central patient-record database | Clustered server OS with a clustered database | Multiple server nodes and automatic fail-over reduce the risk that one machine failure stops access to records. | One desktop/server machine: a single point of failure. One large multiprocessor server: strong performance is possible, but the whole machine remains a failure domain. Mainframe: possible for central transactions, but does not by itself provide the required multi-node fail-over. |
| MRI imaging server | Multiprocessor server OS, preferably SMP | MRI reconstruction can be divided across multiple processors/cores. SMP allows the OS to schedule work across processors that share memory. | Single-processor desktop: less parallel capacity. AMP: useful only when the scanner vendor requires dedicated processor roles; otherwise it adds coordination and programming complexity. Cluster: may add network/data-transfer overhead where a single shared-memory multiprocessor is sufficient. |
| Partner-hospital record link | Distributed-system architecture using secure network services | Each hospital keeps local services while exchanging authorised records over the network. It supports growth from one hospital to three. | One central mainframe alone: creates dependence on one site and a network path. A local desktop OS alone: does not provide distributed coordination, secure service discovery or replication. A cluster within one hospital does not by itself make the three hospitals a distributed system. |

**Important distinction:** “Distributed” describes cooperation across networked computers; “clustered” describes a coordinated group of servers, commonly within one site, providing a service with fail-over. A cluster can be part of a larger distributed hospital system, but the terms are not interchangeable.

## 3. Hard real-time versus soft real-time

- **Hard real-time:** missing a deadline is considered a system failure. The bedside monitor's alarm function should use a validated hard real-time design because the required response is within 10 ms.
- **Soft real-time:** missing an occasional deadline reduces quality but does not automatically make the whole system fail. Examples may include non-urgent dashboard refreshes or image-viewing updates.
- A real-time OS alone does not prove the complete alarm path meets 10 ms. Sensor sampling, interrupt handling, scheduling, application processing, alarm output and hardware must all be measured and validated under worst-case load.

## 4. Symmetric versus asymmetric multiprocessing for MRI

| Feature | Symmetric multiprocessing (SMP) | Asymmetric multiprocessing (AMP) |
|---|---|---|
| Processor roles | Processors are generally peers and can run OS/application work | Processors may have assigned or specialised roles |
| Memory | Commonly shares a single address space | May use shared or separate memory, depending on hardware |
| Scheduling | OS scheduler distributes runnable work | Work assignment is more explicitly partitioned |
| Advantages | Easier load balancing and general-purpose parallel processing | Predictable dedicated roles and isolation can be useful in specialised hardware |
| Limitations | Shared memory and I/O can become contention points | More coordination and software complexity; load may be uneven |

**Decision:** use SMP for the MRI server when the scanner and reconstruction software support it. It offers simpler general-purpose parallelism and load balancing. Use AMP only if the scanner's hardware or vendor software requires dedicated processor roles.

## 5. Alternative concept: one large multiprocessor database server instead of a fail-over cluster

### Availability and failure behaviour

| Design | If one component fails | Availability consequence |
|---|---|---|
| Single large multiprocessor server | A processor fault may be tolerated if the hardware supports it, but a motherboard, power, OS, storage-controller or whole-machine failure can stop the service | The server is still a single failure domain; recovery may require repair or restart |
| Cluster of smaller servers with fail-over | If a node fails, a healthy node can take over when health checks, quorum, storage/replication and fail-over are configured correctly | Service may recover within seconds in a tested design, but this is a target to verify, not a universal guarantee |

A cluster does not eliminate every failure. Shared storage, network switches, bad software updates, corrupted data and incorrect quorum configuration can still affect the service. Use redundant network and power paths, quorum, fencing to prevent two nodes writing as active primary, backups, replication monitoring and regular fail-over drills.

### Cost comparison

- **Single multiprocessor server:** may have a lower initial software and administration cost and can offer high performance per machine. High-end hardware, redundant components and maintenance can still be expensive. It also carries a larger outage risk if the complete machine fails.
- **Cluster:** requires multiple servers, replication or shared-storage arrangements, redundant networking and more administration. It costs more to build and test, but reduces dependence on one server and supports maintenance with less interruption.
- For patient records that must remain available, the additional cluster cost is justified by improved service continuity, provided fail-over is engineered and tested.

### Time complexity / throughput

Let (P) be the number of processors and (T_1) the time for a workload on one processor.

- Ideal parallel workload time is approximately (T_P = T_1/P), so ideal throughput grows in proportion to (P).
- Real workloads contain serial work and coordination. Amdahl's law gives the speed-up (S(P)=1/((1-f)+f/P)), where (f) is the parallelisable fraction. Lock contention, memory bandwidth, storage I/O and database logging reduce the real gain.
- A single large SMP server can share memory directly, avoiding some network communication, but it cannot scale indefinitely by adding processors.
- A cluster can spread independent requests across nodes, but replication, network communication and consistency coordination add overhead. Throughput depends on the database design and workload; it is not automatically linear in the number of nodes.

### Space complexity / memory

- A single SMP server has one physical memory pool shared by its processors. If each processor needs working memory (M_p) and the shared OS/database overhead is (M_s), required memory is approximately (M_s + sum_{p=1}^{P} M_p), subject to shared data and caching.
- A cluster has separate memory on each node, not automatically one shared address space. Each node needs memory for its OS, database processes, cache and workload. Replicated caches/data and fail-over headroom consume additional total RAM.
- More processors increase potential concurrent work, but also increase memory-bandwidth demand and cache-coherence traffic.

## 6. Final decision

Use a hard real-time embedded OS for bedside monitor alarm functions, a handheld OS for nurses' tablets, a desktop OS for doctors' workstations, a clustered server OS/database for patient records, an SMP multiprocessor OS for MRI reconstruction, and a distributed architecture for inter-hospital record sharing. This matches each environment's timing, mobility, processing, availability and geographic requirements better than deploying one OS type everywhere.

**Validation note:** The 10 ms monitor deadline and any seconds-level database fail-over target must be demonstrated by testing the complete deployed system under worst-case load and failure conditions. They are design requirements, not performance claims established by this comparison.
