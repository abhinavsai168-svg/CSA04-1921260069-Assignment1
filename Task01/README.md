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
