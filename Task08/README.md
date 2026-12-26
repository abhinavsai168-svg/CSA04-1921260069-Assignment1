# Task 08 – Evaluate CPU States and Protection

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069

## 1. User mode, kernel mode and the mode bit

The CPU executes ordinary applications in **user mode**, with restricted privileges. The operating-system kernel runs in **kernel/supervisor mode**, where privileged instructions and direct hardware-management operations are allowed. A hardware privilege state (often taught as a mode bit) indicates the current privilege level. A user program cannot simply set itself to kernel mode; it must enter through a controlled system call, interrupt or exception path.

Privileged operations include changing interrupt-control state, configuring memory-management hardware and controlling protected devices. The kernel validates requests before performing them.

## 2. Interrupts, traps and timer interrupts

- **Interrupt:** asynchronous event from hardware, such as a sensor or network device notifying the CPU.
- **Trap/system call:** intentional synchronous transfer to the kernel, requested by an instruction such as a system-call instruction.
- **Exception:** synchronous event caused by the current instruction, such as a page fault or invalid operation.
- **Timer interrupt:** periodic hardware event that lets the kernel regain control, update scheduling/accounting and pre-empt a running task.

The kernel saves the execution context, runs the appropriate handler, and resumes or schedules a process. Interrupt handlers should be short; lengthy work is deferred to a schedulable context.

## 3. Why applications must not disable interrupts

If an ordinary monitor application could disable interrupts, it could prevent the scheduler and device handlers from running. A faulty or stuck application might delay sensor processing and the 10 ms alarm deadline, while also blocking other critical tasks. Only trusted kernel code should control interrupt masking, and any critical section must be bounded. The complete sensor-to-alarm path still needs worst-case latency testing and priority-inversion control.

## 4. Memory protection between programs

Each process receives a virtual address space. The memory-management unit (MMU) translates virtual addresses to physical memory and checks page permissions. User pages are marked user-accessible; kernel pages are privileged. One process cannot read another process's pages unless the OS deliberately maps shared memory or grants access. A protection fault is raised for an invalid access. This prevents an unrelated workstation application from directly reading another process's patient-record buffers, although application/database authorization is still required.

## 5. Alternative: polling instead of interrupts

Let:
- (P) = polling interval in seconds,
- (L_p) = time to process a detected reading,
- (L_i) = interrupt delivery plus handler latency.

An abnormal reading arriving just after a poll waits almost one full interval. Thus the worst-case polling detection delay is approximately:

[
D_{poll,max} \approx P + L_p
]

For an interrupt-driven design:

[
D_{interrupt} \approx L_i + L_p
]

The interrupt path is preferable when its worst-case latency is bounded and validated. If the system polls every (P) seconds, it performs approximately (t/P) checks over duration (t), even when no event occurs. If each check consumes (c) CPU-seconds, CPU time is approximately ((t/P)c); average CPU utilization from polling is approximately (c/P), and the repeated wakeups also consume energy. These are models, not measured values for a particular monitor.

**Evaluation:** use interrupt-driven sensor acquisition for the primary alarm path, with a bounded handler and a separate low-frequency health check if needed. Polling is simpler but trades detection delay and recurring CPU/power use against interrupt handling.
