#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT/Task10"
mkdir -p results
{
  echo "=== SYSTEM INFORMATION ==="
  date -u
  cat /etc/os-release
  uname -a
  gcc --version | head -n 1
  (grep -m1 'model name' /proc/cpuinfo || true)
  echo
} | tee results/system-info.txt

gcc -std=c11 -Wall -Wextra -O2 ../Task06/copy_syscalls.c -o copy_syscalls
gcc -std=c11 -Wall -Wextra -O2 process_thread_bench.c -pthread -o process_thread_bench

# The 10,000-byte fixture reproduces the assignment's expected read() counts.
dd if=/dev/zero of=small-input.bin bs=10000 count=1 status=none
for size in 1 512 4096; do
  echo "=== READ SYSCALL COUNT: buffer=$size ==="
  strace -c -e trace=read ./copy_syscalls small-input.bin small-output.bin "$size" >"results/read-count-$size.txt" 2>&1
  cat "results/read-count-$size.txt"
  cmp small-input.bin small-output.bin
done

# Use a larger file for meaningful elapsed-time comparisons; avoid the impractical
# 1-byte buffer on a large file.
dd if=/dev/zero of=large-input.bin bs=1M count=64 status=none
for size in 512 4096 65536 1048576; do
  echo "=== COPY TIMING: buffer=$size ==="
  /usr/bin/time -f 'elapsed=%e user=%U system=%S max_rss_kb=%M' -o "results/time-$size.txt" \
    ./copy_syscalls large-input.bin large-output.bin "$size"
  cat "results/time-$size.txt"
  cmp large-input.bin large-output.bin
done

echo "=== 1,000 PROCESS / THREAD BENCHMARK ==="
./process_thread_bench | tee results/process-thread.txt
echo "Raw results saved under Task10/results/."
