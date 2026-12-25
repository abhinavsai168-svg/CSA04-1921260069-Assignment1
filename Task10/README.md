# Task 10 – Measure and Compare

**Student:** Galla Abhinav Sai | **Register:** 1921260069

This task requires measured evidence. The repository now includes a reproducible Linux benchmark script and a GitHub Actions workflow that runs it on an Ubuntu Linux runner. These are CI-runner measurements, not measurements from the student's laptop; keep the environment label when reporting them.

## Experiments
1. Record distribution, kernel, GCC and CPU information.
2. Run the copy program under `strace -c` with 1-, 512-, 4096-, 65536- and 1048576-byte buffers on a 10,000-byte fixture. The program counts its own `read()` calls, including the final EOF read.
3. Compare elapsed, user and system time for a 64 MiB file using 512-, 4096-, 65536- and 1048576-byte buffers over five trials each.
4. Time 1,000 sequential `fork()+waitpid()` lifecycles and 1,000 sequential pthread create+join lifecycles over five trials. The thread benchmark requests a 256 KiB stack to make the memory assumption explicit.
5. Preserve raw output under `Task10/results/`.

## Run locally on Linux
Install GCC, strace and GNU time, then:

```sh
sh Task10/run_benchmarks.sh
```

Or open the repository's **Actions** tab and inspect the latest **Linux build and assignment checks** run. Download the `task10-linux-evidence` artifact for the runner's raw logs.

## Results table
Fill this table from the raw logs; do not copy guessed values.

| Experiment | Configuration | Actual measurement |
|---|---|---|
| Copy read count | 1-byte buffer, 10,000-byte file | Read from `results/read-count-1.txt` |
| Copy read count | 512-byte buffer | Read from `results/read-count-512.txt` |
| Copy read count | 4096-byte buffer | Read from `results/read-count-4096.txt` |\n| Copy read count | 65536-byte buffer | Read from `results/read-count-65536.txt` |\n| Copy read count | 1048576-byte buffer | Read from `results/read-count-1048576.txt` |
| Copy timing | 512 bytes to 1 MiB, five trials each | Read from `results/time-*-trial-*.txt` |
| Processes | 1,000 fork+wait lifecycles, five trials | Read from `results/process-thread-trial-*.txt` |
| Threads | 1,000 create+join lifecycles, five trials | Read from `results/process-thread-trial-*.txt` |

## Evaluation
For n bytes and fixed buffer b, copying is O(n) time and O(b) user-space buffer memory; read calls grow approximately as ceil(n/b), plus EOF and possible retries. Larger buffers reduce call overhead until I/O, cache and memory effects dominate. Process/thread creation measurements are O(k) for k lifecycles. Threads generally share process memory and are often cheaper; processes have separate address spaces and stronger isolation. Compare the measured values and explain deviations due to kernel, CPU, filesystem cache, scheduler and runner load.

**Important:** The GitHub runner is a separate virtual Linux machine. If the instructor explicitly requires results from your own laptop, rerun the same script on your own Linux/WSL environment and replace the environment metadata and results with your own run.
