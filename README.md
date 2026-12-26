# Smart Hospital Operating-System Design – CO1 Assignment

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Course:** Operating Systems  
**Repository:** https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1

## Assignment contents

| Folder | Task |
|---|---|
| Task01 | Requirements of each computing environment |
| Task02 | Types of operating systems |
| Task03 | Operating-system structures |
| Task04 | Operating-system services |
| Task05 | System calls and read demonstration |
| Task06 | System-call cost and buffered file copy |
| Task07 | Process control system calls |
| Task08 | CPU states and protection |
| Task09 | Memory hierarchy and I/O |
| Task10 | Linux measurements |
| Task11 | Final recommended hospital OS plan |
| Task12 | Remote monitoring and cloud-records design challenge |

Each task has its own README with analysis and evaluation. C source files and executable test/benchmark scripts are included for Tasks 05, 06, 07 and 10. Task 07 includes a five-trial 1,000-command fork/exec versus posix_spawn benchmark; see [Task07 results](Task07/results.md).

## Consolidated assignment report

The report brings together the task-by-task evaluation, key evidence tables, measured outputs, complexity discussion, diagrams/flows and submission checklist.

- [Open Assignment_Report.md](Assignment_Report.md)
- Individual task evidence remains in each Task folder.

## Build requirements and commands

Linux environment with GCC; Task 10 also uses POSIX threads, `strace` and GNU `time`.

```sh
gcc -std=c11 -Wall -Wextra -Werror Task05/read_demo.c -o read_demo
gcc -std=c11 -Wall -Wextra -O2 Task06/copy_syscalls.c -o copy_syscalls
gcc -std=c11 -Wall -Wextra -O2 Task07/shell_jobs.c -o shell_jobs
gcc -std=c11 -Wall -Wextra -O2 Task07/spawn_bench.c -o spawn_bench
gcc -std=c11 -Wall -Wextra -O2 -pthread Task10/process_thread_bench.c -o process_thread_bench
```

Run examples:

```sh
./read_demo < Task05/input.txt
./shell_jobs
./spawn_bench
sh Task10/run_benchmarks.sh
```

## Linux execution evidence

The GitHub Actions workflow compiles all four C programs, verifies Task 05 input/output, checks Task 07 exit statuses, runs the Task 10 benchmark suite and uploads raw evidence as the `task10-linux-evidence` artifact.

Latest workflow: [Linux build and assignment checks](https://github.com/abhinavsai168-svg/CSA04-1921260069-Assignment1/actions).

The recorded benchmark environment is the GitHub-hosted Ubuntu Linux virtual runner (Ubuntu 26.04.1 LTS, Linux 7.0.0-1024-azure, GCC 15.2.0). These are CI-runner measurements, not measurements from the student's laptop or a production hospital server. Keep that label in the report. If faculty explicitly requires local WSL execution, rerun the same scripts locally and attach genuine local outputs.

## Submission reminders

- Add the repository URL to the cover page of the final report.
- Share this public repository URL with the course faculty.
- Review and understand every task and source file for viva.
- Keep the Actions artifact/raw results available.
- Do not claim CI-runner measurements as laptop measurements or claim unperformed local tests.
