# Task 10 – Measure and Compare

**Student:** Galla Abhinav Sai | **Register:** 1921260069

This task requires measured evidence. The repository includes a reproducible Linux benchmark script and a GitHub Actions workflow that runs it on an Ubuntu Linux runner. These are CI-runner measurements, not measurements from the student's laptop; keep the environment label when reporting them.

## Experiments

1. Record distribution, kernel, GCC and CPU information.
2. Run the copy program under `strace -c` with 1-, 512-, 4096-, 65536- and 1048576-byte buffers on a 10,000-byte fixture. The program counts its own `read()` calls, including the final EOF read.
3. Compare elapsed, user and system time for a 64 MiB file using 512-, 4096-, 65536- and 1048576-byte buffers over five trials each.
4. Time 1,000 sequential `fork()+waitpid()` lifecycles and 1,000 sequential pthread create+join lifecycles over five trials. The thread benchmark requests a 256 KiB stack to make the memory assumption explicit.
5. Preserve raw output in the downloadable Actions artifact.

## Run locally on Linux

Install GCC, strace and GNU time, then:

```sh
sh Task10/run_benchmarks.sh
```

Or open the repository's **Actions** tab and inspect the latest **Linux build and assignment checks** run. Download the `task10-linux-evidence` artifact for the runner's raw logs.

## Results

See [results.md](results.md) for the measured system-call counts, five-trial copy timings, process/thread timings, environment details and evaluation. The results include a separate user CPU-time and system CPU-time table from `/usr/bin/time`; its rounding limits are explained. The raw per-trial files are retained in the `task10-linux-evidence` Actions artifact.

## Evaluation

For n bytes and fixed buffer b, copying is O(n) time and O(b) user-space buffer memory; read calls grow approximately as ceil(n/b), plus EOF and possible retries. Larger buffers reduce call overhead until I/O, cache and memory effects dominate. Process/thread creation measurements are O(k) for k lifecycles. Threads generally share process memory and are often cheaper; processes have separate address spaces and stronger isolation. Compare measured values and explain deviations due to kernel, CPU, filesystem cache, scheduler and runner load.

**Important:** The GitHub runner is a separate virtual Linux machine. If the instructor explicitly requires results from your own laptop, rerun the same script on your own Linux/WSL environment and replace the environment metadata and results with your own run.
