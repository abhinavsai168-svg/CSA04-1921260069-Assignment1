# Task 03 – Evaluate Operating-System Structures

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069  
**Task:** Evaluate OS structures for the smart hospital

## 1. Comparison of operating-system structures

| Structure | Design | Reliability and fault impact | Performance | Ease of updating |
|---|---|---|---|---|
| Simple / monolithic | Most OS services, including many drivers and file-system functions, execute in kernel space | A faulty kernel component or driver can crash or corrupt the whole system because it shares privileged space | Usually fast because components communicate through direct procedure calls with limited boundary-crossing overhead | Changes can affect many kernel components; careful testing and coordinated updates are needed |
| Layered | OS is organised into layers; each layer uses services from the layer below | Clear interfaces make components easier to reason about and test; a fault can still propagate through dependent layers | Layer crossings and strict interfaces can add overhead | Easier to modify one layer when its interface remains stable |
| Microkernel | Keeps a small kernel for core functions such as scheduling, basic memory management and inter-process communication; other services run in user space | Service isolation can contain faults; a failed user-space service may be restarted without crashing the kernel, although failures in core kernel functions remain serious | Message passing, context switches and address-space changes can add latency | User-space services can often be updated or restarted separately |
| Modular | A core kernel supports loadable modules, such as drivers and file systems | Modules are flexible, but a kernel-mode module still has high privileges; a faulty module can crash the kernel | Often close to monolithic performance because modules can call kernel functions directly | Modules can be loaded, unloaded or updated separately in supported configurations; compatibility and safe update procedures matter |
| Hybrid | Combines ideas from monolithic, microkernel and modular designs | Depends on which services run in kernel space and how well components are isolated | Aims to retain high performance while using selected modular or microkernel ideas | Depends on implementation; components may be updated independently where boundaries permit |

**Evaluation:** No structure is automatically best in every respect. Monolithic and modular designs often reduce communication overhead, while microkernels can improve fault isolation. Layering improves organisation, and hybrid designs make implementation-specific trade-offs. The hospital should choose according to the consequences of failure, timing needs, driver support and maintenance requirements.

## 2. Recommended structure for two hospital environments

### Bedside patient monitors: microkernel-style / small validated RTOS design

A microkernel-style design is preferred where the chosen platform supports the required device drivers and deterministic behaviour. Keeping non-essential services outside the privileged kernel can reduce the effect of a service failure. A small RTOS can also reduce memory footprint and support predictable scheduling.

The choice must be based on evidence from the actual monitor platform. A microkernel does not automatically guarantee a 10 ms alarm response: interrupt latency, scheduling, IPC, driver behaviour and the complete sensor-to-alarm path must be validated under worst-case load. If the selected certified monitor platform uses a different structure, its safety evidence and measured timing take priority over the label.

**Rejected alternatives:**
- A large general-purpose monolithic OS adds services that the monitor may not need and does not by itself provide a hard real-time guarantee.
- A modular kernel can be fast, but a faulty kernel-mode driver can still affect the whole kernel.
- A layered design may improve maintainability but extra boundaries must be assessed against the timing budget.

### Central patient database: modular Linux server kernel with clustered services

A maintained Linux server is a practical choice because it has mature storage, networking, security, monitoring and database support. Linux is technically a monolithic kernel with a modular design: many core services run in kernel space, while loadable modules provide features such as drivers.

Database availability should come from a properly designed cluster, replication, backups, redundant infrastructure and tested fail-over—not from the kernel structure alone. Controlled patching, staged updates and rollback procedures are essential.

**Rejected alternatives:**
- A small microkernel may offer isolation, but may not provide the same database, storage and driver ecosystem for the chosen deployment.
- A simple monolithic system without modular maintenance and operational controls makes controlled updates harder.
- A desktop-oriented OS is not the preferred server platform for a continuously available central database.

## 3. Examples: Linux, Windows, Android, FreeRTOS and QNX

| OS | General structure | Explanation and relevance |
|---|---|---|
| Linux | Monolithic, modular kernel | Core services execute in kernel space; loadable kernel modules support drivers and other features. Common on servers and embedded systems. |
| Windows NT family | Hybrid kernel design | Combines kernel-mode executive and kernel components with user-mode subsystems and services. Used on many desktop and server systems. |
| Android | Linux kernel with Android user-space framework and services | Uses the Linux kernel for process scheduling, memory, drivers and security, with Android-specific services, runtime and application framework above it. |
| FreeRTOS | Small real-time kernel | Provides task scheduling, queues, timers and synchronisation for embedded devices. It is compact; application tasks and drivers are not automatically isolated like separate microkernel user-space servers. |
| QNX Neutrino | Microkernel | Core functions are kept small, while many services and drivers operate as separate processes communicating by message passing. Designed for embedded and safety-related use cases. |

**Important distinction:** FreeRTOS is a small RTOS kernel, not necessarily a microkernel with protected user-space driver servers. QNX Neutrino is the clearer microkernel example. Actual reliability and timing depend on the configuration, hardware, drivers and application.

## 4. Alternative concept: monolithic kernel on bedside monitors instead of a microkernel

### Service-request time: direct call versus message passing

- In a monolithic kernel, an application makes a system call to enter the kernel. A service can then call another kernel component directly using an ordinary internal function call.
- In a microkernel design, a request to a separate user-space service may require IPC message transfer, scheduling the server, and potentially context or address-space switches before the reply returns.
- The monolithic path will often have lower constant overhead for a simple request. The microkernel path may have additional IPC overhead, but its services can be isolated and independently restarted.
- For a fixed-size operation, both paths can be modelled as O(1) with respect to the amount of input data; this Big-O description does not show the important constant latency difference. For operations processing n items, the processing part may be O(n) in either design. Real-time suitability must be decided using measured worst-case latency, not Big-O alone.

### Kernel memory and total memory

| Aspect | Monolithic kernel | Microkernel |
|---|---|---|
| Kernel-space footprint | Usually larger because more OS services and drivers execute in privileged space | Usually smaller because only essential mechanisms remain in the kernel |
| Other memory use | Some services share kernel memory and data structures | Separate user-space servers need their own code, stacks, data and IPC buffers |
| Total system RAM | Not necessarily lower; depends on drivers, services and workload | Not necessarily lower despite a smaller kernel; isolated services add process and message-buffer overhead |

A useful comparison is therefore **kernel footprint versus total system memory**. A microkernel generally aims for a smaller privileged kernel, but total RAM must be measured on the target monitor.

### Effect of a faulty driver

- **Monolithic kernel:** a faulty driver running in kernel mode can corrupt kernel memory, stop the OS or affect other devices. Recovery may require a full system restart.
- **Microkernel:** if the driver is an isolated user-space service, its failure may be contained and the service may be restarted. The device can still be unavailable during recovery, and a failure in a core kernel component can still stop the system.
- **Decision:** for a patient monitor, reducing the fault domain is valuable because an unrelated driver fault should not unnecessarily disable alarm processing. The selected implementation still needs trusted drivers, watchdog/recovery design and safety validation.

## 5. Final recommendation

Use a small, validated real-time platform with strong service isolation for bedside monitors where supported by the device's safety and timing evidence. Use a maintained modular Linux server for the central database, combined with clustering and disciplined update procedures. This balances predictable monitor response, fault containment, server performance, driver availability and maintainability.

**Validation note:** The structure comparison is a design evaluation, not a benchmark. To claim that one monitor design meets the 10 ms deadline, measure worst-case system-call/IPC latency, interrupt response and end-to-end alarm response on the actual hardware under representative worst-case load.
