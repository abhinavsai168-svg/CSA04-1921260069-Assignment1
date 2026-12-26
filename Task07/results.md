# Task 07 – 1,000-command startup benchmark

**Evidence source:** GitHub Actions run #48, successful Linux build and assignment checks.  
**Environment:** Ubuntu 26.04.1 LTS, Linux x86-64 GitHub-hosted virtual runner.  
**Method:** launch `/bin/true` 1,000 times sequentially, wait for each child, repeat five trials per method, and report the median elapsed time.

## Results

| Method | Trial 1 | Trial 2 | Trial 3 | Trial 4 | Trial 5 | Median |
|---|---:|---:|---:|---:|---:|---:|
| fork + exec + wait | 0.584865 s | 0.590883 s | 0.574978 s | 0.576571 s | 0.573300 s | **0.576571 s** |
| posix_spawn + wait | 0.502584 s | 0.497341 s | 0.493215 s | 0.494689 s | 0.501900 s | **0.497341 s** |

In this run, `posix_spawn()` was approximately 13.7% faster than the fork/exec path for 1,000 sequential trivial commands. Both methods create a separate process, so they retain process-level address-space isolation. This result is specific to the runner, command (`/bin/true`), kernel and workload; it is not a universal performance guarantee.

## Evaluation

- Both methods perform O(k) process-start/wait work for k commands, excluding the command runtime.
- `fork()` creates a child with copy-on-write mappings; physical pages are copied only when modified. `exec()` then replaces the child program image.
- `posix_spawn()` combines process creation and file-action/attribute setup in one interface and can reduce implementation overhead, while preserving a separate process.
- Threads can share code, heap and global data and are often cheaper to create, but unrelated commands running as threads do not have equivalent memory/fault isolation. Each thread also needs its own stack and metadata.
- The benchmark launches trivial `/bin/true` commands sequentially. Real command runtime, I/O, redirection, pipelines, security setup and concurrent workloads will change the result.

## Raw evidence

The five trial values above are taken from the successful Actions job log. The workflow also saves `Task07/spawn-benchmark.txt` in the `task10-linux-evidence` artifact on subsequent runs. These are CI virtual-runner results, not measurements from the student's laptop.
