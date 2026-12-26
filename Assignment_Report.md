# Operating Systems CO1 Assignment Report
## Evaluate and Justify the Operating-System Design of a Smart Hospital

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Course:** Operating Systems  
**Repository:** https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1  
**Total assignment marks:** 50

---

## 1. Scenario and overall design

The design supports a 500-bed hospital that scales from one ward to one hospital and then to three partner hospitals. The six environments are bedside monitors, nurses' tablets, doctors' workstations, the central patient database, the MRI imaging server and inter-hospital communication.

**Overall decision:** use a specialized OS type and configuration for each environment, connected through secured distributed services. Keep time-critical alarm processing local and independent of the network/cloud.

## 2. Task-by-task evidence and evaluation

### Task 01 – Requirements of each computing environment (4 marks)

The ranked requirements are response time and reliability for bedside monitors; battery and security for tablets; security and integrity for workstations; availability, durability and security for the database; throughput for MRI; and security/integrity and availability for partner-hospital links.

The monitor alarm deadline is 10 ms and is patient-safety critical. A general-purpose scheduler cannot by itself prove a hard upper bound on scheduling delay. The selected design is RTOS for monitors, handheld OS for tablets, desktop OS for workstations, clustered server OS for the database, multiprocessor OS for MRI and secure distributed services for partner hospitals.

**Alternative:** one general-purpose OS everywhere simplifies administration but increases monitor/tablet footprint and does not guarantee the 10 ms worst-case alarm deadline. Memory footprint and administration trade-offs are discussed in the task README.

Evidence: [Task01 README](Task01/README.md).

### Task 02 – Types of operating systems (3 marks)

The evaluation compares mainframe, desktop, multiprocessor, distributed, clustered, real-time and handheld systems, and maps each to the hospital workload. Specialized choices are preferred where timing, battery, parallel processing, availability or cross-site communication dominate.

Evidence: [Task02 README](Task02/README.md).

### Task 03 – Operating-system structures (4 marks)

The comparison covers monolithic, layered, microkernel, modular and hybrid structures. A monolithic kernel may have lower direct-call overhead; a microkernel can isolate services and drivers, potentially containing failures but adding IPC/context-switch overhead. Kernel footprint must be distinguished from total system memory. The recommendation uses a validated real-time platform for monitors and a maintained modular server OS for the database.

Evidence: [Task03 README](Task03/README.md).

### Task 04 – Operating-system services (4 marks)

A service matrix covers user interface, program execution, I/O, file systems, communication, error detection, resource allocation, accounting, protection and security across all six environments. Unnecessary desktop and consumer services are removed from monitors while watchdog, alarm, sensor, security and recovery services remain. The database retains durable storage, integrity checks, access control, audit, replication and tested backups.

The alternative full desktop OS on tablets is evaluated for memory, storage, startup work and battery power. No unsupported device-specific benchmark values are claimed.

Evidence: [Task04 README](Task04/README.md).

### Task 05 – System calls (4 marks)

The report explains all six system-call categories and the steps from the C library wrapper through the syscall/trap, kernel validation and work, return value and user-mode continuation. On Linux x86-64, arguments are passed in registers; structures can be passed by pointer. The actual C program reads from stdin and writes the same bytes to stdout, handling EINTR and partial writes.

**Captured strace evidence:**

```text
read(0, "Smart hospital system call demon"..., 128) = 41
write(1, "Smart hospital system call demon"..., 41) = 41
+++ exited with 0 +++
```

The dynamic loader also performs a startup read. Buffered stdio can reduce underlying calls to approximately ceil(n/b) data-transfer calls for n bytes and buffer b, at the cost of about b bytes of buffer space per stream.

Evidence: [Task05 README](Task05/README.md), [captured strace results](Task05/results.md), [terminal screenshot](Task05/Screenshot%202026-12-26%20112232.png).

### Task 06 – Cost of system calls (4 marks)

The completed copy program uses read/write, handles partial writes and EINTR, and reports read-call counts. A system call costs more than a normal function call because it crosses the user/kernel boundary, validates arguments and permissions and may perform filesystem/device work.

**Measured read calls for a 10,000-byte input:**

| Buffer | Program read calls | strace read calls |
|---:|---:|---:|
| 1 B | 10,001 | 10,002 |
| 512 B | 21 | 22 |
| 4 KiB | 4 | 5 |
| 64 KiB | 2 | 3 |
| 1 MiB | 2 | 3 |

The extra strace call is the dynamic loader's startup read.

**64 MiB copy elapsed time (median of five trials):**

| Buffer | Median |
|---:|---:|
| 512 B | 0.43 s |
| 4 KiB | 0.26 s |
| 64 KiB | 0.21 s |
| 1 MiB | 0.21 s |

**Recommendation:** 64 KiB is the practical starting buffer because it tied the 1 MiB median while using one-sixteenth of the buffer memory. This is a CI-runner measurement, not a production-server guarantee. The mmap alternative, page faults, reduced explicit copying and large-file virtual-memory trade-offs are analysed in the task README.

Evidence: [Task06 README](Task06/README.md), [measured results](Task06/results.md), [terminal screenshot](Task06/Task06.png).

### Task 07 – Process-control system calls (4 marks)

The completed shell-style C program uses fork(), execlp() and waitpid(), checks child exit status and uses _exit() after exec failure. It explains zombie/orphan processes, the shell's parent/child flow and why stdout must be flushed before fork. The requested duplicate-buffer experiment is explained: without the second fflush and with exit() instead of _exit(), both parent and child flush the inherited buffered line.

A second program launches 1,000 sequential /bin/true commands using fork+exec+wait and posix_spawn+wait, with five trials each. In successful Actions run #50, the CI-runner medians were 0.466039 s and 0.389013 s respectively; posix_spawn was about 16.5% faster in this run. Both methods preserve process isolation. Full trials are in Task07/results.md. Threads share code/data/heap and can be cheaper, but weaken fault isolation; fork uses copy-on-write rather than eagerly copying all pages. See Task07/results.md.

Evidence: [Task07 README](Task07/README.md), [source](Task07/shell_jobs.c), [terminal screenshot](Task07/Task07.png).

### Task 08 – CPU states and protection (3 marks)

User/kernel privilege levels, privileged instructions, mode state, interrupts, traps, exceptions and timer interrupts are explained. If applications could disable interrupts, a stuck process could block scheduling and delay the monitor's 10 ms alarm path. MMU page permissions and separate virtual address spaces isolate processes.

For polling interval P and processing latency Lp, worst-case detection is approximately P + Lp. Interrupt detection is approximately interrupt/handler latency + Lp. Polling consumes repeated CPU time and power even when no reading changes.

Evidence: [Task08 README](Task08/README.md).

### Task 09 – Memory hierarchy and I/O (4 marks)

The hierarchy covers registers, L1/L2/L3 cache, DRAM, NVMe SSD, HDD and network/object storage with representative latency/capacity scales. MRI images are processed from NVMe/DRAM and archived redundantly; patient records use durable redundant SSD storage and protected caches/backups; monitor readings are processed locally and forwarded asynchronously.

DMA is recommended for bulk MRI image transfer. For a 500,000,000-byte image and 4-byte words, one interrupt per word would cause 125,000,000 interrupts. At an illustrative 1–5 microseconds of CPU service per interrupt, that represents 125–625 seconds of CPU time. This is a model, not a hardware measurement. A bounded DMA buffer ring (illustratively four 4 MiB buffers = 16 MiB) supports block transfers with far fewer completion interrupts.

Evidence: [Task09 README](Task09/README.md).

### Task 10 – Measurement and comparison (4 marks)

Measurements were collected on the Ubuntu 26.04.1 LTS GitHub Actions Linux virtual runner (Linux 7.0.0-1024-azure, x86_64, GCC 15.2.0, AMD EPYC 9V45 96-Core Processor). They are explicitly labelled CI-runner results, not the student's laptop.

| Measurement | Result |
|---|---:|
| 1,000 sequential fork()+waitpid() lifecycles, median | 0.094615 s |
| 1,000 sequential pthread create+join lifecycles, median | 0.025443 s |
| 64 MiB copy, 64 KiB buffer median | 0.21 s |
| 64 MiB copy, 1 MiB buffer median | 0.21 s |

The thread test took about 27% of the process lifecycle time (about 3.7 times faster). The benchmark requests a 256 KiB thread stack, so 1,000 threads reserve about 256 MiB of stack address space plus metadata; this is not necessarily resident RAM. Processes have separate address spaces, with copy-on-write sharing until pages are modified. User/system CPU time is recorded with the precision limitations explained in results.

Evidence: [Task10 README](Task10/README.md), [full results](Task10/results.md), [terminal screenshot](Task10/Task10.png), [Actions workflow run](https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1/actions/runs/51913933481).

### Task 11 – Final recommendation (4 marks)

The final plan specifies OS type/structure, services, protection and I/O for every environment, risks and mitigations, and suitability for three hospitals. The VM alternative evaluates hypervisor scheduling/interrupt overhead, guest memory and correlated host failure. Suitable server workloads may be virtualized with reservations and HA; monitor alarm control remains on validated dedicated RTOS devices.

Task 10 measurements are used as supporting evidence, with a clear warning that CI timings do not prove clinical real-time performance.

Evidence: [Task11 README](Task11/README.md).

### Task 12 – Day-4 design challenge (8 marks)

**Decision: MODIFY.** Retain local real-time alarms and existing hospital specialization. Add secure embedded home devices, unique device identity, mutual TLS, replay protection, offline buffering, API gateway/message queue, tenant-isolated cloud records, federated identity, encryption, audit, key rotation, backup and disaster recovery. Stale/delayed readings must be visibly distinguished from current data. Cloud/WAN access must never be a prerequisite for local safety alarms.

The analysis covers impact, original-design limitations, adapted architecture and evidence-based trade-offs.

Evidence: [Task12 README](Task12/README.md).

---

## 3. Build and execution evidence

The repository includes C source for Tasks 05, 06, 07 and 10, input data, shell benchmark script, screenshots, measured outputs and a GitHub Actions workflow. The workflow compiles the programs, verifies Task05 output against its input, checks Task07 exit statuses, runs the Linux measurements and uploads raw evidence as an Actions artifact.

Compiler command examples:

```sh
gcc -std=c11 -Wall -Wextra -Werror Task05/read_demo.c -o read_demo
gcc -std=c11 -Wall -Wextra -O2 Task06/copy_syscalls.c -o copy_syscalls
gcc -std=c11 -Wall -Wextra -O2 Task07/shell_jobs.c -o shell_jobs
gcc -std=c11 -Wall -Wextra -O2 -pthread Task10/process_thread_bench.c -o process_thread_bench
```

**Important evidence note:** the benchmark environment is the GitHub-hosted Ubuntu runner. Do not describe its measurements as laptop measurements. If the faculty specifically requires local WSL execution, rerun the scripts in the local environment and attach that genuine output.

## 4. Submission checklist

- [x] Public GitHub repository with Task01–Task12 folders.
- [x] Individual task README files with analysis and evaluation.
- [x] C source files and scripts for implementation/measurement tasks.
- [x] Real terminal screenshots included for Tasks 05, 06, 07 and 10.
- [x] strace and timing/benchmark evidence recorded.
- [x] Progressive task-specific commit history.
- [ ] Add the repository URL to the final report cover page if a separate cover page is required.
- [ ] Confirm whether the faculty requires local WSL measurements in addition to the recorded CI Linux evidence.
- [ ] Student must review and be able to explain the submitted work during viva.

**Repository URL:** https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1
