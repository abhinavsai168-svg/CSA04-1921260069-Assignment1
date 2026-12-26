# Task 06 – Cost of System Calls

**Student:** Galla Abhinav Sai | **Register:** 1921260069

A normal function call usually stays within the process and privilege level. A system call crosses into the kernel, validates arguments and permissions, may block or schedule, and may access devices. It therefore costs more than a simple function call.

For an input of n bytes and buffer b, a copy loop needs approximately ceil(n/b) read calls and ceil(n/b) write calls, plus open/close and possible short-I/O retries. Larger buffers reduce syscall count but consume more memory; gains eventually diminish and cache effects matter.

## Implementation

Completed source: `copy_syscalls.c`. It accepts source, destination and buffer size, handles partial writes and retries interrupted system calls (`EINTR`), and reports its own read-call count. The final EOF read is included in that count.

Compile:

```sh
gcc -std=c11 -Wall -Wextra -O2 copy_syscalls.c -o copy_syscalls
```

Run the comparison on Linux:

```sh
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

## Measured results and recommendation

The measured results are recorded in [results.md](results.md). They include:

- `strace -c` read-call counts for 1 B, 512 B, 4 KiB, 64 KiB and 1 MiB buffers on a 10,000-byte fixture.
- Five elapsed-time trials per buffer size for a 64 MiB copy, with medians.
- User/kernel CPU-time observations and the benchmark environment.

The measurements were collected by the repository's Ubuntu GitHub Actions runner using this task's `copy_syscalls.c`; they are not measurements from the student's laptop or a production hospital server.

**Recommended starting buffer for hospital backup: 64 KiB.** In the measured 64 MiB test, 64 KiB and 1 MiB tied at a 0.21-second median, while 64 KiB uses one-sixteenth the buffer memory. This is a practical starting point, not a universal optimum. Validate it on the actual backup server, storage and concurrent workload before deployment.

## Library buffering

A library such as stdio can collect small application writes in a user-space buffer and issue fewer underlying system calls. Direct `read()`/`write()` code must manage its own buffer. This reduces repeated user/kernel transitions, although the library eventually still performs system calls to transfer data.

## Alternative: mmap

`mmap()` maps file pages into the process address space and can avoid explicit read/write calls for each chunk and sometimes an extra user-space copy. Page faults, filesystem work and dirty-page writeback still require kernel work. Mapping a huge file consumes virtual address space and can create memory pressure; bounded windows can be used for very large files.

## Complexity

- Copy time: O(n), because every byte is read and written.
- Streaming buffer memory: O(b).
- Approximate application read calls: ceil(n/b) + 1 EOF read, assuming full reads and no interruptions.
- Whole-file mmap virtual address range: O(n); a windowed mapping can bound the mapped range.
