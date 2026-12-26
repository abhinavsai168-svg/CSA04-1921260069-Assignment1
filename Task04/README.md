# Task 04 – Evaluate the Services an Operating System Must Provide

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Scenario:** 500-bed smart hospital, scaling from one ward to three partner hospitals.

## 1. Service requirements by environment

The table identifies the services each environment must retain. “Restricted” means the service exists but is deliberately limited; “not required” means it should not be installed locally unless a specific operational need is established.

| OS service | Bedside monitor | Nurses’ tablet | Doctors’ workstation | Patient database | MRI imaging server | Partner-hospital link |
|---|---|---|---|---|---|---|
| User interface | Minimal status and alarm display | Touch interface | Full graphical interface | Restricted administrator console | Operator console | API/service status, not general desktop |
| Program execution | Fixed, validated monitoring and alarm tasks | Managed clinical applications | Clinical and productivity applications | Database, backup and replication services | Image reconstruction and analysis jobs | Gateway, authentication and replication services |
| I/O operations | Sensor, alarm, display and network I/O | Touchscreen, Wi-Fi and camera/scanner if needed | Keyboard, display, network and approved peripherals | Storage controllers and network I/O | Scanner interface, high-speed storage and network | Network interfaces and secure gateway I/O |
| File system | Small protected configuration and event log | Managed local cache; encrypted app data | Managed file system and user profiles | Journaled/redundant data storage, logs and backups | High-throughput scratch and image volumes | Protected configuration and audit logs |
| Communication | Authenticated communication with clinical gateway | Secure hospital sync | LAN and approved VPN/services | Database API and controlled replication | Scanner, archive and workstation links | Authenticated encrypted inter-hospital links |
| Error detection | Watchdog, sensor plausibility and alarm-path checks | OS health monitoring and app crash reporting | System logs, endpoint health and recovery | Storage checksums, service monitoring and recovery | ECC, driver/service monitoring and job validation | Link-health checks, retries and replication monitoring |
| Resource allocation | Fixed priorities; alarm path gets bounded resources | Power-aware scheduling and memory limits | Fair interactive scheduling | CPU, memory and I/O controls; workload isolation | Parallel CPU/memory/I/O scheduling | Bandwidth limits, queues and rate controls |
| Accounting | Alarm, configuration-change and access audit | Device and user activity audit | User and administrative audit | Transaction, administrator and access logs | Job, operator and data-access logs | Cross-site access and transfer audit |
| Protection and security | Secure boot, least privilege, signed updates, authenticated links | Device management, encryption, screen lock and app isolation | MFA, endpoint controls and role-based access | RBAC, encryption, audit, backup and separation of duties | Network segmentation, least privilege and controlled data access | Mutual authentication, encrypted transport and API authorization |

## 2. Services to remove or restrict on bedside monitors

A bedside monitor is a dedicated safety device, not a general-purpose workstation. Remove or disable the desktop shell, consumer applications, app store, general-purpose printing, unnecessary discovery services, unused network listeners, and nonessential background services.

Retain the sensor and device drivers, deterministic monitoring and alarm tasks, watchdog, minimal status/alarm interface, secure boot, authenticated communication, protected event logging, and a controlled update/recovery mechanism. Updates must not interrupt active monitoring.

This reduces the installed software footprint and attack surface. It does not mean removing error detection or security: those are essential to patient safety.

## 3. Essential services on the central database server

The database server must retain:
- Process execution and resource controls for database, backup and replication services.
- Reliable file-system and block-I/O support, journaling, durable writes and recovery.
- Network communication through authenticated, controlled APIs.
- Error detection, integrity checks, monitoring, backup and tested restoration.
- Identity management, role-based access control (RBAC), encryption and audit logging.
- Accounting and capacity monitoring to identify resource exhaustion and abnormal access.

A database that is available but returns corrupted or unauthorized patient records is not acceptable. Durability, integrity, confidentiality and availability must be designed together. Redundant storage and clustered fail-over reduce single-machine failure risk, but do not replace independent backups or recovery testing.

## 4. How the OS protects one patient’s records from another user’s programs

Protection is enforced at multiple layers:

1. Each user and service receives an authenticated identity.
2. The OS isolates processes using separate virtual address spaces and privilege levels.
3. Database access is checked against roles and permissions for every operation; applications do not receive unrestricted database administrator credentials.
4. Records are encrypted in transit and at rest, with keys protected separately.
5. Access and administrative changes are audited; unusual access can be investigated.
6. Backups and recovery copies are access-controlled and tested.

A user-interface filter alone is insufficient. Authorization must be enforced by the application service and database, because a program can bypass a visual screen and attempt direct requests.

## 5. Alternative concept: full desktop OS on every nurses’ tablet

A full desktop OS with every service enabled would add desktop shell components, background services, drivers, update agents and general-purpose applications. Compared with a managed handheld OS, this usually increases memory use, storage footprint, startup work and background power demand.

| Measure | Reduced managed handheld OS | Full desktop OS with all services | Evaluation |
|---|---|---|---|
| Memory | Only essential OS and approved clinical apps need to remain resident | Extra services and desktop components consume additional RAM | More resident memory can reduce headroom for clinical apps |
| Storage | Smaller OS image and controlled app set | Larger OS image, drivers, caches, logs and extra applications | More storage is consumed and updates require more space |
| Start-up time | Fewer services and a focused startup sequence | More services and components may initialize | More startup work can increase boot time |
| Battery life | Fewer background tasks and power-aware mobile scheduling | More background work can increase average power | Runtime can fall if average power rises |
| Security/maintenance | Smaller, managed application and service set | More components to patch, configure and protect | Larger attack surface and maintenance burden |

### Complexity and measurement model

Let:
- (M_h), (S_h), (P_h) be the handheld OS's resident memory, storage footprint and average power.
- (M_d), (S_d), (P_d) be the corresponding desktop OS values.

The extra resource requirements are:
- Extra memory: (ΔM = M_d - M_h).
- Extra storage: (ΔS = S_d - S_h).
- Extra average power: (ΔP = P_d - P_h).

If battery energy capacity is (E), idealized runtime is (T = E/P_{avg}). Therefore, if the desktop configuration raises average power, its runtime falls. This is a relationship, not a measured claim about a particular tablet.

If (k) additional startup components each require initialization work, the extra startup work is approximately proportional to (k), or (O(k)), when each component's work is treated as bounded. Actual boot time also depends on dependencies, parallel startup, storage speed and hardware.

For (n) concurrently managed tablets, aggregate extra resident memory is approximately (O(n\Delta M)), and aggregate storage for separate local images is approximately (O(n\Delta S)). Centralized deployment can reduce duplicated administration/storage, but not the per-device runtime memory and power cost.

No tablet-specific numerical benchmark was supplied for this task, so exact MB, GB, seconds or battery-hour differences are not invented. They should be measured on the actual tablet using the same hardware, workload, network conditions and battery test procedure.

## 6. Final evaluation

Use a minimal, validated OS service set on bedside monitors; a managed handheld OS on nurses’ tablets; a full but controlled desktop service set on doctors’ workstations; a hardened, redundant server OS for the patient database; a high-throughput server configuration for MRI processing; and a secured gateway/distributed communication service for partner hospitals.

The service set must match each environment rather than enabling every service everywhere. This reduces unnecessary resource use and attack surface while retaining the safety, recovery, communication and protection services that the hospital requires.
