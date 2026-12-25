# Smart Hospital Operating-System Design – CO1 Assignment

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Course:** Operating Systems  
**GitHub repository:** https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1

## Assignment contents
- Task01 – Requirements of each computing environment
- Task02 – Operating-system types
- Task03 – Operating-system structures
- Task04 – Operating-system services
- Task05 – System calls and read demonstration
- Task06 – System-call cost and buffered file copy
- Task07 – Process control using fork, execlp and waitpid
- Task08 – CPU states and protection
- Task09 – Memory hierarchy and I/O
- Task10 – Linux measurements
- Task11 – Recommended hospital OS plan
- Task12 – Remote monitoring and cloud-records design challenge

Each task has its own folder and README. C programs, benchmark scripts and the Linux CI workflow are included where applicable.

## Build commands
Use GCC with warnings enabled:

```sh
gcc -std=c11 -Wall -Wextra -O2 Task05/read_demo.c -o read_demo
gcc -std=c11 -Wall -Wextra -O2 Task06/copy_syscalls.c -o copy_syscalls
gcc -std=c11 -Wall -Wextra -O2 Task07/shell_jobs.c -o shell_jobs
gcc -std=c11 -Wall -Wextra -O2 -pthread Task10/process_thread_bench.c -o process_thread_bench
```

Example runs:

```sh
printf 'hello\n' | ./read_demo
./shell_jobs
./copy_syscalls source.bin destination.bin 4096
./process_thread_bench
```

## Environment details to fill from the machine used for the final run
- Linux distribution and version: **record from** `cat /etc/os-release`
- Kernel: **record from** `uname -r`
- GCC version: **record from** `gcc --version`
- CPU model: **record from** `lscpu`

Do not claim a local environment version until the commands have been run on that machine.

## Automated Linux checks
The workflow at `.github/workflows/linux-assignment-checks.yml` compiles the C programs, checks the Task05 and Task07 output, runs the Task10 measurements on an Ubuntu Linux runner, and uploads raw logs as an Actions artifact.

Open the repository **Actions** tab → **Linux build and assignment checks** → latest successful run → **Artifacts** → download `task10-linux-evidence`.

The Actions runner is a separate Linux virtual machine. Label its measurements as CI-runner measurements. If the instructor requires execution on your own Linux laptop/WSL, run `sh Task10/run_benchmarks.sh` there and update the environment details and raw results.

## Submission evidence checklist
- [ ] Verify each task explanation against the assignment PDF.
- [ ] Review and understand every C source file.
- [ ] Download and preserve the successful Actions artifact.
- [ ] If required, execute the benchmark on the student's own Linux environment and retain terminal screenshots.
- [ ] Add the final measured values to the report; never substitute estimates.
- [ ] Add the repository URL to the report cover page.
- [ ] Share the public repository URL with the course faculty (or add the faculty as a collaborator if the repository is made private).

**Evidence integrity:** Written analyses and starter programs are committed. Measured results and screenshots must come from a real execution and are not fabricated in this repository.
