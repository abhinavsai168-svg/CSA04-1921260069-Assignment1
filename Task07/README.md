# Task 07 – Process Control System Calls

**Student:** Galla Abhinav Sai | **Register:** 1921260069

## What the calls do
- `fork()` creates a child process. Linux commonly implements the initial address-space duplication with copy-on-write.
- `execlp()` replaces the child process image with the requested program; it does not create a second process.
- `waitpid()` lets the parent collect the child status and reap it.
- `exit()` terminates a process and flushes C stdio buffers; `_exit()` terminates without flushing inherited stdio buffers.

A shell parses a command, creates a child, the child calls an exec-family function, and the parent waits for foreground jobs. It decodes the wait status to obtain the exit code. A zombie is a terminated child not yet reaped. An orphan is a running child whose parent exited; it is adopted by a system reaper/subreaper.

## Process flow
```mermaid
flowchart TD
  A[Shell prepares command] --> B[fork]
  B -->|child| C[execlp command]
  C --> D[Program runs]
  D --> E[exit status]
  B -->|parent| F[waitpid]
  E --> F
  F --> G[Shell reports status]
```

## Completed program
`shell_jobs.c` uses `fork()`, `execlp()` and `waitpid()`. Compile and run:

```sh
gcc -std=c11 -Wall -Wextra -O2 shell_jobs.c -o shell_jobs
./shell_jobs
```

Expected output:

```text
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```

## Why flush stdout before fork?
When stdout is redirected to a file it is normally fully buffered. If the parent has unflushed text at `fork()`, the child receives a copy of that buffer. Both processes may later flush the same text, duplicating the line. Calling `fflush(stdout)` before each fork prevents this. If the second flush is removed and the child changes from `_exit(3)` to `exit(3)`, the child flushes its inherited copy when it exits, so `shell: running job 2` appears twice in redirected output. The child uses `_exit(127)` if exec fails to avoid flushing copied stdio state.

## Alternative and complexity
`posix_spawn()` can combine process creation and setup and may be more efficient on some systems. Threads share code, data and heap, so they are often cheaper to create but provide weaker isolation: a faulty command can corrupt shared memory. Processes provide separate virtual address spaces and stronger fault isolation. For (k) jobs, lifecycle work is O(k); copy-on-write avoids eagerly copying all process memory, while each thread needs a stack and thread metadata. Measure on the target OS because constants and implementation details dominate.
