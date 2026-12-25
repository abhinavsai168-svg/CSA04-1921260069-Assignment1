# Task 08 – CPU States and Protection

**Student:** Galla Abhinav Sai | **Register:** 1921260069

The CPU provides privilege levels. User programs run with restricted rights; the kernel can execute privileged instructions and manage hardware. A mode/privilege state distinguishes execution levels. System calls, interrupts and exceptions transfer control to trusted kernel handlers. A timer interrupt lets the scheduler regain control even when a program does not yield.

If a monitor application could disable interrupts, it could prevent timely scheduling and delay critical work, violating the 10 ms alarm deadline. Interrupt control must remain privileged. Validate worst-case interrupt latency and priority inversion. Virtual memory and page permissions prevent one process from reading another process's memory unless access is explicitly granted; kernel/user separation and device isolation add protection.

Alternative polling: with interval P, an event just after a poll may wait nearly P plus processing delay. Worst-case detection is approximately P + processing latency. Interrupt detection is approximately interrupt latency + handler latency, assuming interrupts are not masked. Polling wastes CPU and power when nothing changes. Interrupt-driven acquisition with a bounded handler is preferred for the alarm path; polling can be a secondary health check.

Polling work grows with checks (O(t/P) over duration t); interrupt work grows with event count. Select based on event rate, bounded latency and measured power.
