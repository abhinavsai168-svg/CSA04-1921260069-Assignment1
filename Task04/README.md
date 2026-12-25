# Task 04 – Operating-System Services

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Service | Monitor | Tablet | Workstation | Database | MRI |
|---|---|---|---|---|---|
| UI | Minimal status | Touch UI | Full GUI | Admin only | Operator console |
| Execution | Fixed validated tasks | Clinical apps | Clinical apps | DB services | Reconstruction pipeline |
| I/O | Sensor/alarm/display | Touch/Wi-Fi | Keyboard/display | Storage/network | Scanner/high-speed storage |
| File system | Minimal config/log | Managed cache | Full managed FS | Journaled redundant storage | High-throughput volumes |
| Communication | Authenticated gateway | Secure sync | LAN/VPN | Replication/API | Scanner/archive network |
| Error detection | Watchdog/sensor checks | Health monitor | Logs/endpoint tools | Checksums/recovery | ECC/driver checks |
| Resource allocation | Fixed priorities | Power-aware | Fair scheduler | CPU/memory/I/O controls | Parallel scheduling |
| Accounting | Event audit | Device/user audit | User audit | Transaction logs | Job logs |
| Protection | Least privilege/secure boot | MDM/encryption | MFA/endpoint controls | RBAC/audit/encryption | Segmentation/least privilege |

Remove a desktop shell, consumer apps, unused print services and unnecessary listeners from monitors. Retain sensor drivers, alarm logic, watchdog, secure update, authenticated communication and protected event logs. Database essentials include process management, memory protection, durable storage, networking, authentication, authorization, auditing, backup/restore and resource controls.

Protect patient records with authenticated identities, role-based authorization enforced at service/database boundaries, least privilege, encryption in transit/at rest, audit logs, session timeouts and separation of duties. A UI filter alone is not security.

A full desktop OS on tablets adds background services, drivers, storage and RAM use, startup work, attack surface and battery drain. A managed mobile OS with clinical apps and restricted work profile is preferable. Memory/storage footprint grows with installed components; startup depends on service initialization; battery life depends on average power consumption.
