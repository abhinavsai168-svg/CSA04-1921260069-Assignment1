# Task 01 – Requirements of Each Computing Environment

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Environment | Ranked requirements | Justification |
|---|---|---|
| Bedside monitors | 1. Deterministic alarm response ≤10 ms; 2. availability; 3. security | Delayed alarms can threaten patient safety. Alarm decisions must remain local during network failure. |
| Nurses' tablets | 1. Battery life; 2. secure wireless access; 3. responsive UI | Mobile shared devices must last a shift and protect patient data. |
| Doctors' workstations | 1. Confidentiality/integrity; 2. interactive performance; 3. availability | Clinicians need responsive access to accurate records. |
| Patient database | 1. Availability/durability; 2. access control/audit; 3. throughput/recovery | Records must remain accessible and protected. |
| MRI server | 1. Parallel throughput; 2. memory/I/O bandwidth; 3. availability | Reconstruction is compute- and data-intensive, but not a 10 ms control loop. |
| Partner link | 1. Security/integrity; 2. availability; 3. interoperability/latency | Cross-site records require authenticated, reliable exchange. |

Batch OS ideas suit offline archiving/backups, not alarms. Time-sharing supports many workstation users. Personal OSs provide rich desktop interfaces; mobile OSs manage touch, wireless and power. General-purpose scheduling prioritises fairness/throughput and usually cannot prove a hard upper bound on alarm scheduling delay. A tailored RTOS can bound and validate worst-case latency with a smaller footprint. One OS everywhere simplifies some administration but adds unnecessary services, memory use and attack surface on monitors. Requirement conflicts include throughput versus latency, power saving versus immediate sync, and security controls versus overhead.

**Decision:** RTOS for monitors, handheld OS for tablets, desktop OS for workstations, clustered server OS for records, multiprocessor OS for MRI, and secure distributed services for partner hospitals. Validate the complete sensor-to-alarm path under worst-case load. Complexity is workload-dependent; the key distinction is bounded worst-case response, not average speed. A minimal embedded image reduces resident kernel, driver and service memory compared with a full desktop OS.


### Alternative Design: One General-Purpose OS for All Environments

Using one general-purpose operating system across all hospital environments may simplify software maintenance, updates and administrator training. However, it is not the best choice for every environment.

- **Bedside monitors:** General-purpose scheduling cannot always guarantee a strict 10 ms worst-case alarm response.
- **Nurses' tablets:** A desktop OS may consume more power and resources than a mobile OS.
- **Doctors' workstations:** A desktop OS is suitable because it supports interactive applications and multitasking.
- **Patient database:** A server OS is more appropriate because it supports clustering, access control, auditing and recovery.
- **MRI server:** A multiprocessor-capable OS is needed to support parallel processing and high I/O throughput.
- **Partner hospitals:** Distributed services are better suited to secure communication and data exchange between locations.

**Conclusion:** A single general-purpose OS offers administrative simplicity, but a specialised OS for each environment provides better performance, security and reliability according to its workload and safety requirements.


### Memory and Administration Analysis of the Alternative

| Environment | Memory impact if a general-purpose OS is used |
|---|---|
| Bedside monitors | A full OS, background services and extra drivers use more RAM and storage than a minimal embedded RTOS. This leaves fewer resources for the monitoring application and may increase scheduling variability. |
| Nurses' tablets | Desktop-style services and features require more memory and storage than a reduced mobile OS, and can also increase battery use. |
| Doctors' workstations | A general-purpose desktop OS has a larger memory footprint, but the available resources normally support its user interface and clinical applications. |
| Patient database | A general-purpose server OS needs memory for its kernel, services, database workload, caching and monitoring tools. Sufficient RAM must be planned for the workload and fail-over design. |
| MRI server | A general-purpose OS needs memory for the kernel and services in addition to the large buffers and working data used for image processing. |
| Partner-hospital link | General-purpose networking and security services consume memory on each participating system; centralised, secure services can reduce duplicated administration, but still need capacity for encryption and communication workloads. |

A single OS family can reduce training, software packaging and update-management effort. However, it does not remove the need to configure different security policies, drivers, capacity limits and availability settings for each environment. A specialised design requires administrators to understand and maintain more than one OS type, but it avoids carrying unnecessary services on small devices and allows each system to be configured for its workload. Therefore, the single-OS approach may simplify administration, while the specialised approach better meets the hospital's safety, resource and performance requirements.

**Worst-case response-time evaluation:** A general-purpose scheduler may delay a monitor task for an unpredictable period under contention, so it cannot by itself prove the 10 ms deadline. A properly configured and validated hard real-time system is designed to provide a bounded worst-case response. The complete sensor-to-alarm path must still be tested under worst-case load; choosing an RTOS alone does not automatically prove the deadline.
