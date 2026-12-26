# Task 06 – System-call measurements and buffer recommendation

**Evidence source:** Successful Ubuntu GitHub Actions benchmark. The workflow compiled and ran this task's `Task06/copy_syscalls.c`; the measurements are therefore from the submitted copy program. These are CI virtual-runner results, not measurements from the student's laptop or the hospital's eventual backup server.

## Environment and method

- Ubuntu 26.04.1 LTS, Linux 7.0.0-1024-azure, x86_64
- GCC 15.2.0
- Read-count fixture: 10,000 bytes
- Timing fixture: 64 MiB, five trials for each buffer size
- Each copy was checked with `cmp` to confirm that the destination matched the source.
- `strace -c` counts include a startup read performed by the dynamic loader. The program's own counter reports reads made by the copy loop, including its final EOF read.

## Read system-call counts (10,000-byte input)

| Buffer size | Program read() calls | strace total read() calls |
|---:|---:|---:|
| 1 byte | 10,001 | 10,002 |
| 512 bytes | 21 | 22 |
| 4 KiB | 4 | 5 |
| 64 KiB | 2 | 3 |
| 1 MiB | 2 | 3 |

The 1-byte case requires approximately one read per byte, plus the EOF read. Increasing the buffer to 4 KiB cuts the program's read count from 10,001 to 4. At 64 KiB and 1 MiB, the count has reached the minimum observed for this fixture: one data read and one EOF read.

## 64 MiB copy timings

Elapsed time in seconds, from five trials per buffer size:

| Buffer size | Trial 1 | Trial 2 | Trial 3 | Trial 4 | Trial 5 | Median |
|---:|---:|---:|---:|---:|---:|---:|
| 512 B | 0.19 | 0.43 | 0.45 | 0.53 | 0.39 | 0.43 |
| 4 KiB | 0.26 | 0.23 | 0.26 | 0.26 | 0.24 | 0.26 |
| 64 KiB | 0.22 | 0.22 | 0.21 | 0.21 | 0.21 | 0.21 |
| 1 MiB | 0.20 | 0.21 | 0.21 | 0.22 | 0.21 | 0.21 |

The 64 KiB and 1 MiB buffers tie at a median elapsed time of 0.21 seconds at the reported precision. In the recorded `/usr/bin/time` output, system time is much higher for the 512-byte case (about 0.19–0.20 seconds) and falls to about 0.02–0.07 seconds for larger buffers. User time rounds to 0.00–0.01 seconds at the command's two-decimal display precision. These CPU-time figures are approximate because the raw command output rounds to two decimal places.

## Recommendation for hospital backup

**Recommended starting buffer: 64 KiB.** In this test it matched the 1 MiB buffer's median elapsed time while using one-sixteenth as much buffer memory. It also reduced the application read count to two calls for the 10,000-byte fixture. This is a measured starting point, not a universal optimum: benchmark on the actual backup server and storage, include concurrent workload and reliability checks, and adjust if local results differ. A 4 KiB buffer already removes most of the one-byte overhead, but was slower in this particular 64 MiB timing test.

## Why system calls cost more, and library buffering

A normal function call stays in user mode. A system call crosses the user/kernel boundary and requires kernel entry/exit, argument and permission checks, and potentially scheduling or device/filesystem work. Repeating tiny reads and writes therefore adds overhead. A library such as stdio can buffer many small application writes and issue fewer underlying system calls; direct `read()`/`write()` code must choose and manage its own buffer.

## Alternative: mmap

`mmap()` maps file pages into the process address space, so the program can access file contents through memory operations instead of issuing a read call for every chunk. This can reduce explicit read/write calls and may avoid an extra user-space copy. It does not eliminate kernel work: page faults, filesystem activity and dirty-page writeback still occur. Mapping a whole large file reserves a large virtual address range and can increase memory pressure; bounded mapping windows are safer for very large files. For this streaming copy, the measured 64 KiB read/write buffer is a simple, low-memory choice.

## Complexity

For an input of n bytes and buffer size b:

- Copy time: O(n), because every byte is read and written.
- Streaming buffer memory: O(b).
- Approximate application read calls: ceil(n/b) + 1 EOF read, assuming full reads and no interruptions.
- Whole-file mmap virtual address range: O(n); a windowed mapping can bound the mapped range.

## Reproduce

From the repository root on Linux:

```sh
gcc -std=c11 -Wall -Wextra -O2 Task06/copy_syscalls.c -o copy_syscalls
# Small fixture: compare syscall counts, including the 1-byte buffer.
dd if=/dev/zero of=small.bin bs=10000 count=1 status=none
for b in 1 512 4096 65536 1048576; do
  echo "SYSCALL BUFFER=$b"
  strace -c -e trace=read,write ./copy_syscalls small.bin small-out.bin "$b"
  cmp small.bin small-out.bin
done

# Large fixture: time practical buffer sizes (the 1-byte case is intentionally excluded).
dd if=/dev/zero of=input.bin bs=1M count=64 status=none
for b in 512 4096 65536 1048576; do
  echo "TIMING BUFFER=$b"
  /usr/bin/time -v ./copy_syscalls input.bin output.bin "$b"
  cmp input.bin output.bin
done
```

The 1-byte case is included for syscall-count comparison and can be very slow on a 64 MiB file. The recorded timing comparison therefore starts at 512 bytes.
