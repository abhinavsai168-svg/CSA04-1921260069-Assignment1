# Task 05 – System Calls

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Category | Examples | Hospital use |
|---|---|---|
| Process control | fork, execve, waitpid, exit | Launch backup/imaging jobs |
| File management | openat, read, write, close, stat | Records and logs |
| Device management | ioctl, read, write | Sensors and scanners |
| Information maintenance | getpid, clock_gettime, uname | Monitoring/timestamps |
| Communication | socket, connect, send, recv | Partner APIs |
| Protection | chmod, chown, access controls | Restrict records/configuration |

A read operation: (1) application calls the C library wrapper; (2) wrapper arranges syscall number/arguments using the platform ABI; (3) syscall/trap switches from user to kernel mode; (4) kernel validates descriptor, permissions and user buffer; (5) kernel obtains data from cache/storage/device and copies it as required; (6) return value/error is placed in the ABI return location; (7) execution returns to user mode.

On Linux x86-64, syscall arguments are conventionally passed in registers; other ABIs differ. Structures can be passed by pointer to memory. The user stack is used by ordinary calls before the wrapper arranges syscall arguments.

Use: strace -e trace=read,write,openat,close ./program. Aggregate counts: strace -c ./program. Tracing adds overhead, so use it to understand calls, not as perfect timing.

Alternative: fopen/fread/fwrite are C library functions with user-space buffering. For n bytes and buffer b, calls are roughly ceil(n/b), rather than one call per byte; 4 KiB buffering gives about ceil(n/4096), plus open/close and retries. The library uses approximately b bytes per stream. Buffered stdio is convenient for bulk I/O; direct descriptors are useful when exact control is required.
