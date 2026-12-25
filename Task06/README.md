# Task 06 – Cost of System Calls

**Student:** Galla Abhinav Sai | **Register:** 1921260069

A normal function call usually stays within the process and privilege level. A system call crosses into the kernel, validates arguments and permissions, may block or schedule, and may access devices. It therefore costs more than a simple function call.

For n bytes and buffer b, a copy loop needs about ceil(n/b) read calls and ceil(n/b) write calls, plus open/close and possible short-I/O retries. Larger buffers reduce syscall count but consume more memory; gains eventually diminish and cache effects matter.

Completed source: copy_syscalls.c. It accepts source, destination and buffer size and handles partial writes and EINTR.

Compile:
    gcc -std=c11 -Wall -Wextra -O2 copy_syscalls.c -o copy_syscalls

Run:
    dd if=/dev/urandom of=input.bin bs=1M count=64 status=none
    for b in 1 512 4096 65536 1048576; do
      echo BUFFER=$b
      strace -c -e read,write ./copy_syscalls input.bin output.bin $b
      cmp input.bin output.bin
      /usr/bin/time -v ./copy_syscalls input.bin output.bin $b
    done

Expected trend: 1-byte buffers cause very many calls; 4 KiB and larger buffers reduce calls. Timings depend on storage, cache, kernel and CPU; record actual results in results.md rather than inventing values.

Alternative mmap maps file pages into the process address space and can avoid explicit read/write calls per chunk and sometimes an extra user-space copy. Page faults still require kernel work and dirty pages must be flushed. Mapping a huge file consumes virtual address range and can create memory pressure; use bounded windows when needed. Copy time is O(n); streaming memory is O(b); whole-file mapping reserves O(n) virtual address space.
