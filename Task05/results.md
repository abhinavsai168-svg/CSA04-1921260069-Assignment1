# Task 05 – Captured strace evidence

The workflow ran:

```sh
strace -e trace=read,write -o Task05/results/read-demo-strace.txt ./read_demo < Task05/input.txt
```

Captured trace from the Ubuntu 26.04.1 GitHub Actions runner:

```text
read(3, "\177ELF\2\1\1\3\0\0\0\0\0\0\0\0\3\0>\0\1\0\0\0\340\252\2\0\0\0\0\0"..., 832) = 832
read(0, "Smart hospital system call demon"..., 128) = 41
write(1, "Smart hospital system call demon"..., 41) = 41
+++ exited with 0 +++
```

The trace shows the dynamic loader reading executable metadata, then the application reading 41 bytes from standard input and writing the same 41 bytes to standard output. The workflow verifies that the output file exactly matches the input file.
