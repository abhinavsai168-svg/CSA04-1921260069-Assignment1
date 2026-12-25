#!/bin/sh
set -eu
gcc -std=c11 -Wall -Wextra -O2 ../Task06/copy_syscalls.c -o copy_syscalls
gcc -std=c11 -Wall -Wextra -O2 process_thread_bench.c -pthread -o process_thread_bench
dd if=/dev/urandom of=input.bin bs=1M count=64 status=none
for size in 1 512 4096 65536 1048576; do
 echo "===== BUFFER SIZE: $size ====="
 strace -c -e trace=read,write ./copy_syscalls input.bin output.bin "$size"
 cmp input.bin output.bin
 /usr/bin/time -v ./copy_syscalls input.bin output.bin "$size"
done
echo "===== PROCESS / THREAD BENCHMARK ====="
./process_thread_bench
