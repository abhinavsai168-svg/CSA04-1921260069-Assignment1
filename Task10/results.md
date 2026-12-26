# Task 10 – Measured Linux Results (GitHub Actions runner)

**Evidence source:** Successful GitHub Actions run #20, commit `c829bb9`; artifact `task10-linux-evidence` (available until 26 March 2027).  
**Important:** These are real measurements from the workflow's Ubuntu Linux virtual runner, not from the student's laptop. They are valid Linux execution evidence, but must be labelled as CI-runner measurements.

## Environment
- Distribution: Ubuntu 26.04.1 LTS
- Kernel: Linux 7.0.0-1024-azure, x86_64
- Compiler: GCC 15.2.0
- CPU reported by runner: AMD EPYC 9V45 96-Core Processor
- File timing test: 64 MiB copied; five trials per buffer size
- Process/thread test: five trials, 1,000 sequential lifecycles each

## System-call counts
The input fixture contains 10,000 bytes. The program reports its own `read()` calls, including the final EOF read.

| Buffer size | Program read() calls | strace total read() calls |
|---:|---:|---:|
| 1 byte | 10,001 | 10,002 |
| 512 bytes | 21 | 22 |
| 4,096 bytes | 4 | 5 |
| 65,536 bytes | 2 | 3 |
| 1,048,576 bytes | 2 | 3 |

The `strace -c` total is one call higher in each case because it also observes a startup read by the dynamic loader. The program's own counter isolates reads performed by the copy loop. The trend is clear: increasing the buffer sharply reduces the number of application reads.

## 64 MiB copy timings
All values are seconds. The raw trial files are retained in the downloadable Actions artifact.

| Buffer | Trial 1 | Trial 2 | Trial 3 | Trial 4 | Trial 5 | Median elapsed |
|---:|---:|---:|---:|---:|---:|---:|
| 512 B | 0.19 | 0.43 | 0.45 | 0.53 | 0.39 | 0.43 |
| 4 KiB | 0.26 | 0.23 | 0.26 | 0.26 | 0.24 | 0.26 |
| 64 KiB | 0.22 | 0.22 | 0.21 | 0.21 | 0.21 | 0.21 |
| 1 MiB | 0.20 | 0.21 | 0.21 | 0.22 | 0.21 | 0.21 |

The 64 KiB and 1 MiB buffers had the lowest median elapsed time in this runner, tied at the reported 0.01-second precision. A 64 KiB buffer is the practical recommendation: it achieves the same measured median as 1 MiB while using one-sixteenth the buffer memory. These results are specific to this virtual runner and workload; repeat on the target backup server before deployment.

## 1,000 process/thread lifecycle measurements
Five trials, seconds:

| Trial | 1,000 fork()+waitpid() | 1,000 pthread create+join |
|---:|---:|---:|
| 1 | 0.094615 | 0.025682 |
| 2 | 0.092915 | 0.025443 |
| 3 | 0.094695 | 0.026250 |
| 4 | 0.090708 | 0.025435 |
| 5 | 0.094814 | 0.025309 |
| **Median** | **0.094615** | **0.025443** |

On this runner, sequential thread lifecycles took about 27% of the time of sequential process lifecycles (roughly 3.7 times faster). Threads share an address space and resources, while processes have separate virtual address spaces and stronger isolation. The test measures sequential create+join lifecycles, not 1,000 simultaneously running tasks.

## User-mode and kernel-mode time

GNU `/usr/bin/time` reports:
- **User time:** CPU time spent executing the program's instructions in user mode.
- **System time:** CPU time spent executing kernel code on behalf of the process, including system-call work.

The recorded output prints these values to two decimal places. The following table makes the observed ranges explicit without implying more precision than the logs provide.

| Buffer size | User CPU time (observed range) | System CPU time (observed range) |
|---:|---:|---:|
| 512 B | 0.00–0.01 s | 0.19–0.20 s |
| 4 KiB, 64 KiB and 1 MiB | 0.00–0.01 s | 0.02–0.07 s |

The grouped system-time range for buffers above 512 B is reported across the larger-buffer trials; the available rounded summary does not support a reliable separate median for each size. The raw per-trial `time-*-trial-*.txt` files in the `task10-linux-evidence` Actions artifact contain the individual measurements. System time is much higher for the smallest buffer because the program makes many more read/write system calls. User time is close to the display's rounding floor. Shared-runner scheduling and filesystem cache affect these short measurements.

## Evaluation
The results support the expectation that small buffers increase system-call overhead. Larger buffers reduce call count and kernel time, but gains level off: 64 KiB and 1 MiB have the same median elapsed time here. Threads are cheaper to create in this sequential lifecycle test, but separate processes remain preferable when command isolation and fault containment matter. These measurements are supporting evidence, not a real-time guarantee.

## Reproducibility
Run `sh Task10/run_benchmarks.sh` on Linux. The workflow artifact named `task10-linux-evidence` contains system information, each raw read-count report, five timing trials per buffer, five process/thread trials, and the Task05 strace trace. Open **Actions → Linux build and assignment checks → run #11 → Artifacts** to download it.
