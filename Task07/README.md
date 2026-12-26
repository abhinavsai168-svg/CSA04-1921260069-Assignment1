# Task 07 – Evaluate Process Control System Calls

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Environment:** POSIX/Linux, GCC; execution evidence is the terminal screenshot in this folder.

## 1. Process-control calls

- `fork()` creates a child process. On Linux, pages are initially shared using copy-on-write (COW); a physical page is copied only if one process writes to it.
- `execlp()` searches `PATH` and replaces the calling child process image with the selected program. It does not create another process.
- `waitpid()` waits for a specified child and collects its status, preventing a zombie from remaining unreaped.
- `exit()` performs normal C-library termination, including flushing stdio streams; `_exit()` terminates immediately without flushing inherited stdio buffers.

## 2. How a shell runs a command

1. The shell parses the command and prepares its arguments/environment.
2. It calls `fork()` to create a child.
3. The child calls an `exec`-family function such as `execlp()`; on success the old child program image is replaced.
4. The parent calls `waitpid()` for a foreground command.
5. The kernel reports termination status; the shell checks `WIFEXITED`, `WEXITSTATUS` or `WIFSIGNALED` and reports the result.

A **zombie** is a child that has terminated but whose parent has not yet collected its status. `wait()`/`waitpid()` reaps it. An **orphan** is a still-running child whose parent terminates; it is adopted by the system's designated reaper/subreaper.

## 3. Process flow

```mermaid
flowchart TD
 A[Shell parses command] --> B[fork]
 B -->|Child| C[execlp]
 C --> D[New program runs]
 D --> E[Child terminates]
 B -->|Parent| F[waitpid]
 E --> F
 F --> G[Decode exit or signal status]
 G --> H[Shell reports status]
```

## 4. Completed program and execution

`shell_jobs.c` completes the required `fork()`, `execlp()` and `waitpid()` logic and checks the returned exit status.

Compile and run from the repository root:

```sh
gcc -std=c11 -Wall -Wextra -O2 Task07/shell_jobs.c -o shell_jobs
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

The screenshot `Task07.png` records the real terminal output. Job 2 intentionally exits with status 3 to demonstrate that the parent obtains a non-zero exit code correctly.

## 5. Why stdout is flushed before fork

When stdout is redirected to a file, it is normally fully buffered. If the parent has unflushed text when it calls `fork()`, the child receives a copy of that buffer. If both processes later flush it, the same text appears twice. Calling `fflush(stdout)` before each fork ensures that the buffer is empty at the fork boundary.

The requested experiment is explained as follows: remove the second `fflush(stdout)`, change the child's `_exit(3)` to `exit(3)`, and redirect output to a file. The child's normal `exit()` flushes the inherited copy of `shell: running job 2`; the parent later flushes its own copy, so that line appears twice. The child uses `_exit(127)` after an exec failure to avoid flushing copied stdio state.

## 6. Why fork followed by exec

The two-step design separates process creation from program replacement. Between `fork()` and `exec()`, the child can set up redirection, pipes, working directory, credentials and other per-command state. The parent remains independent and can wait or continue scheduling other work. This flexibility and isolation explain why shells use this model.

## 7. Alternative: posix_spawn or threads

`posix_spawn()` combines process creation and program execution setup through one API. It can avoid some of the overhead and complexity of running arbitrary code in a post-fork child, especially in a multithreaded parent. It still creates a separate process with a separate address space and exit status. A shell can use it for ordinary commands, supplying file actions for redirection.

Threads share the process address space, code, heap and open-file table, so creating a worker thread can be cheaper than creating a process. But running unrelated commands as threads weakens isolation: a crash or memory bug in one command can corrupt the shell or another command's data. Processes are preferred for database-server commands that require fault and privilege separation.

### Executed 1,000-command comparison

The additional program `spawn_bench.c` launches `/bin/true` 1,000 times sequentially using (a) `fork()` + `execl()` + `waitpid()` and (b) `posix_spawn()` + `waitpid()`. It performs five trials per method and reports the median. The CI workflow compiles and runs this program; measured five-trial results are recorded in [results.md](results.md), and raw output is preserved in the `task10-linux-evidence` Actions artifact as `Task07/spawn-benchmark.txt`. These measurements are runner-specific and should not be presented as laptop measurements.

Compile and run locally on Linux:

```sh
gcc -std=c11 -Wall -Wextra -O2 Task07/spawn_bench.c -o spawn_bench
./spawn_bench
```

### Complexity and 1,000-command comparison

For (k) sequential commands, process/thread creation and waiting work is (O(k)), excluding each command's own runtime. The fork/exec path performs a fork and an exec for each command; `posix_spawn()` performs one spawn request per command and may reduce setup overhead, but exact time is OS- and workload-dependent.

With fork, COW means the parent address space is initially mapped/shared rather than eagerly copied in full; modified pages become private. With threads, code/data/heap are shared, while each thread needs its own stack and thread-control metadata. Thus threads can use less duplicated memory, but do not provide equivalent isolation. The executed benchmark found a median of 0.466039 s for fork+exec+wait and 0.389013 s for posix_spawn+wait over 1,000 sequential `/bin/true` launches (about 16.5% lower elapsed time for posix_spawn in this runner). It measures startup plus process exit/wait, not the runtime of substantial clinical applications. See [results.md](results.md).

**Evaluation:** use process-based execution (fork/exec or posix_spawn) for independent hospital utilities because robust isolation is more important than the possible creation-time saving of threads.
