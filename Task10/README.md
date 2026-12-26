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

## Evaluation and alternative memory comparison

For n bytes and fixed buffer b, copying is O(n) time and O(b) user-space buffer memory; read calls grow approximately as ceil(n/b), plus EOF and possible retries. Larger buffers reduce call overhead until I/O, cache and memory effects dominate. Process/thread creation measurements are O(k) for k lifecycles.

The five-trial benchmark found median times of 0.094615 s for 1,000 sequential process create/wait lifecycles and 0.025443 s for 1,000 sequential thread create/join lifecycles. Threads were about 3.7 times faster in this test, but the test does not measure simultaneous execution or the cost of running full commands.

**Memory trade-off:** fork initially uses copy-on-write mappings, so the child does not immediately duplicate every physical page of the parent's address space. Pages become private when written; each process also needs kernel process metadata and its own execution state. The benchmark's pthread configuration requests a 256 KiB stack per thread. For 1,000 threads, that is 256 MiB of stack address-space reservation in total, plus thread metadata; it is not necessarily 256 MiB of resident physical RAM because stack pages are committed/touched as needed. Threads share code, heap and global data. A process generally has stronger address-space isolation but can incur additional page-table and private-page costs. The benchmark did not measure peak RSS, so these are design/memory-model estimates, not measured RAM figures.

**Decision:** threads are cheaper for tightly related tasks that safely share memory; separate processes remain preferable for independent hospital commands where fault containment and security isolation matter.

**Important:** The GitHub runner is a separate virtual Linux machine. If the instructor explicitly requires results from your own laptop, rerun the same script on your own Linux/WSL environment and label the machine's actual OS, kernel, compiler and CPU.
