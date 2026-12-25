# Task 03 – Operating-System Structures

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Structure | Reliability | Performance | Updating |
|---|---|---|---|
| Monolithic/simple | Driver fault can affect whole kernel | Fast internal calls | Riskier broad changes |
| Layered | Clear boundaries aid reasoning | Layer crossings add overhead | Easier to isolate |
| Microkernel | Services isolated outside small kernel | IPC/context switches add cost | Services can be restarted separately |
| Modular | Kernel with loadable modules | Near-monolithic performance | Drivers/modules can be updated independently |
| Hybrid | Combines approaches | Often high performance | Depends on implementation |

Choose a small validated real-time platform with isolated services for monitors, provided worst-case timing and driver quality are proven. Choose maintained modular Linux for the database due to mature storage/network drivers, observability and performance; achieve reliability through clustering, backups and controlled updates.

Linux is monolithic but modular. Windows has a hybrid kernel design. Android uses the Linux kernel plus Android framework/services. FreeRTOS is a small RTOS kernel; QNX is microkernel-based.

**Alternative: monolithic monitor kernel.** A service may execute through a direct kernel entry and internal calls, avoiding IPC overhead. A microkernel may add message passing and context switches, but keeps more services outside privileged space. A faulty monolithic driver can crash or corrupt the entire system; isolated services reduce the fault domain. Both can be O(1) for a fixed service operation, but constants and worst-case latency differ. Compare measured latency and memory on target hardware.
