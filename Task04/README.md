# Task 04 – Operating-System Services

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Service | Monitor | Tablet | Workstation | Database | MRI server | Partner link |
|---|---|---|---|---|---|---|
| User interface | Minimal status/alarm | Touch UI | Full GUI | Admin console only | Operator console | API/service status |
| Program execution | Fixed validated tasks | Clinical apps | Clinical apps | DB services | Reconstruction pipeline | Gateway/replication services |
| I/O | Sensor, alarm, display | Touch/Wi-Fi | Keyboard/display | Storage/network | Scanner/high-speed storage | Network interfaces |
| File system | Minimal config/log | Managed cache | Managed file system | Journaled redundant storage | High-throughput volumes | Secure logs/config |
| Communication | Authenticated gateway | Secure sync | LAN/VPN | Replication/API | Scanner/archive network | Authenticated encrypted links |
| Error detection | Watchdog/sensor checks | Health monitor | Logs/endpoint tools | Checksums/recovery | ECC/driver checks | Link health/retry monitoring |
| Resource allocation | Fixed priorities | Power-aware | Fair scheduler | CPU/memory/I/O controls | Parallel scheduling | Bandwidth/rate limits |
| Accounting | Alarm/event audit | Device/user audit | User audit | Transaction logs | Job logs | Cross-site access audit |
| Protection/security | Least privilege/secure boot | MDM/encryption | MFA/endpoint controls | RBAC/audit/encryption | Segmentation/least privilege | Mutual TLS, API authorization |

Remove a desktop shell, consumer apps, unused print services and unnecessary listeners from monitors. Retain sensor drivers, alarm logic, watchdog, secure update, authenticated communication and protected event logs. Database essentials include process management, memory protection, durable storage, networking, authentication, authorization, auditing, backup/restore and resource controls.

Protect patient records with authenticated identities, role-based authorization enforced at service/database boundaries, least privilege, encryption in transit/at rest, audit logs, session timeouts and separation of duties. A UI filter alone is not security.

A full desktop OS on tablets adds background services, drivers, storage and RAM use, startup work, attack surface and battery drain. A managed mobile OS with clinical apps and restricted work profile is preferable. If a full desktop image adds k startup components, boot work grows roughly with O(k); extra resident services increase memory/storage footprint. More background work raises average power, so battery runtime (capacity divided by average power) falls. Exact values require measurements on the tablet hardware.
