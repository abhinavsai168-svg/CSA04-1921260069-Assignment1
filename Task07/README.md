# Task 07 – Process Control System Calls

**Student:** Galla Abhinav Sai | **Register:** 1921260069

fork creates a child with a logically separate address space, commonly using copy-on-write. exec replaces the calling process image; it does not create a process. wait/waitpid collects child status and releases its process-table entry. exit terminates a process and makes status available to the parent.

A shell parses a command, forks or spawns, the child executes the program, and the parent waits for foreground jobs. It decodes wait status to obtain the exit code. A zombie is a terminated child not yet reaped. An orphan is a running child whose parent exited; it is adopted by a system reaper/subreaper.

Completed source: shell_jobs.c. It uses fork, execlp and waitpid.

Flush stdout before fork because redirected stdout is often fully buffered. If text remains buffered at fork, parent and child inherit copies; both may flush the same line. _exit avoids flushing inherited stdio buffers after exec failure. If the second flush is removed and _exit(3) becomes exit(3), a child may flush a copied buffer on exit, duplicating “shell: running job 2” in redirected output.

Alternative posix_spawn can combine creation and program setup and may be more efficient on some systems. Threads share address space and resources, so are often cheaper but do not isolate commands from memory corruption. Processes provide stronger isolation. Creating/waiting for k jobs is O(k); copy-on-write avoids eager copying, while threads share code/data/heap but need stacks and thread metadata. Benchmark actual target system.
