# Task 05 – Examine System Calls

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Environment:** Ubuntu 26.04.1 LTS, Linux x86-64, GCC 15.2.0 (GitHub Actions runner).

## 1. Categories of system calls

| Category | Examples | Hospital use |
|---|---|---|
| Process control | `fork`, `execve`, `waitpid`, `exit` | Launch backup and imaging jobs; wait for completion |
| File management | `openat`, `read`, `write`, `close`, `stat` | Read patient records and write logs |
| Device management | `ioctl`, `read`, `write` | Control and exchange data with sensors and scanners |
| Information maintenance | `getpid`, `clock_gettime`, `uname` | Identify processes, timestamp events and inspect system information |
| Communication | `socket`, `connect`, `send`, `recv` | Communicate with partner-hospital services |
| Protection | `chmod`, `chown`, permission checks | Restrict access to records and configuration |

## 2. What happens during read()

1. The application calls the C library `read()` wrapper.
2. The wrapper arranges the system-call number and arguments according to the platform ABI.
3. The wrapper executes the system-call instruction (on Linux x86-64, `syscall`), transferring control to the kernel.
4. The CPU changes privilege level to kernel mode; the kernel validates the file descriptor, access and user buffer.
5. The kernel obtains the requested data from the relevant file/device path and copies data to the user buffer as required.
6. The kernel returns a byte count or an error indication.
7. Control returns to user mode and the application continues.

On Linux x86-64, system-call arguments are conventionally passed in registers. Larger structures can be passed by pointer to memory. The stack is used by ordinary function calls and may hold local data; it is not the normal Linux x86-64 system-call argument channel. Calling conventions differ across architectures.

## 3. Program and execution

The supplied `read_demo.c` reads from standard input using `read()` and writes the same bytes to standard output using `write()`. It handles interrupted calls (`EINTR`) and partial writes.

Compile and run from the repository root:

```sh
gcc -std=c11 -Wall -Wextra -Werror Task05/read_demo.c -o read_demo
./read_demo < Task05/input.txt
```

Expected output:

```text
Smart hospital system call demonstration
```

The program's output should match the input file exactly.

## 4. strace evidence

Run:

```sh
strace -e trace=read,write -o Task05/strace-output.txt ./read_demo < Task05/input.txt
cat Task05/strace-output.txt
```

The captured trace in [results.md](results.md) shows the dynamic loader reading executable metadata, followed by the application reading 41 bytes from standard input and writing those same 41 bytes to standard output. The process exits with status 0. The screenshot in this folder shows the real Linux terminal execution and trace evidence.

For a summary of system-call counts, use `strace -c ./read_demo < Task05/input.txt`. Tracing adds overhead, so `strace` is used here to identify calls rather than to claim precise performance timings.

## 5. Alternative: buffered C library I/O

If the program used `fopen()`, `fread()` and `fwrite()`, the C library could buffer data in user space and combine many small application requests into fewer kernel calls.

For a file of \\(n\\) bytes and a user-space buffer of \\(b\\) bytes, the approximate number of data-transfer calls is:

[
N_{calls} \approx \left\lceil \frac{n}{b} \right\rceil
]

With a typical 4096-byte buffer this is approximately (lceil n/4096\rceil), plus calls for opening/closing, flushing, retries and other library/runtime work. Direct system calls with a buffer of (b) bytes also require approximately (lceil n/b\rceil) data-transfer calls; a one-byte-at-a-time design can require (O(n)) calls.

The library needs approximately \\(b\\) bytes of additional user-space buffer per buffered stream, so its extra space is \\(O(b)\\) per stream (or \\(O(kb)\\) for \\(k\\) streams with equal buffers). Buffered stdio is convenient for bulk file I/O; direct descriptor calls offer more explicit control over low-level I/O behaviour.

## 6. Evaluation

For ordinary file processing, buffered stdio can reduce the number of kernel transitions compared with issuing a system call for every small piece of data. The trade-off is extra user-space buffer memory and the need to flush buffered output at the correct time. For safety-critical hospital records, the application must also check errors and ensure data is flushed and durably stored according to the database's guarantees; a successful `fwrite()` alone does not prove durable storage.
