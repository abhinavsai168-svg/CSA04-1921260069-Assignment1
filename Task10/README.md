# Task 10 – Measure and Compare

**Student:** Galla Abhinav Sai | **Register:** 1921260069

This is an evidence-driven task. Benchmark sources and a shell script are included, but measurements must be collected on your Linux environment. No timings are fabricated.

1. Record Linux version: cat /etc/os-release; uname -a; gcc --version.
2. Compile programs using commands in this repository.
3. Run copy benchmark under strace -c for 1, 512, 4096, 65536 and 1048576-byte buffers.
4. Use /usr/bin/time -v for elapsed time and user/system CPU time.
5. Run process/thread creation benchmark for 1,000 and repeat at least five times; report median.
6. Save raw output in results/ and complete the table.

| Experiment | Configuration | Actual measurement |
|---|---|---|
| Copy | 1-byte buffer | Pending Linux run |
| Copy | 4 KiB buffer | Pending Linux run |
| Copy | 64 KiB buffer | Pending Linux run |
| Copy | 1 MiB buffer | Pending Linux run |
| Processes | 1,000 fork/wait | Pending Linux run |
| Threads | 1,000 pthreads | Pending Linux run |

Copy work is O(n) bytes and fixed-buffer memory O(b). Creating k processes/threads is O(k). Threads generally share code/data/heap and are often cheaper; processes offer stronger isolation. Actual results depend on kernel, CPU, memory and system load. Run ./run_benchmarks.sh and preserve the terminal output. Explain differences between expected trends and observed results.
