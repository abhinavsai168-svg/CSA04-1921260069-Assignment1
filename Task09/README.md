# Task 09 – Memory Hierarchy and I/O Systems

**Student:** Galla Abhinav Sai | **Register:** 1921260069

| Level | Typical access scale (illustrative) | Relative capacity | Use |
|---|---|---|---|
| Registers | cycles/sub-ns | Bytes–KB/core | Current operands |
| L1/L2/L3 cache | ~1–tens ns | KB–tens MB | Hot code/data |
| DRAM | ~tens–100 ns | GB | DB working set and image processing |
| NVMe SSD | ~tens–hundreds µs | TB | Hot records/indexes and active images |
| HDD | milliseconds | Multi-TB | Archive/backup tier |
| Network/object storage | ms to longer | Scalable | Replicated records and long-term archive |

Latency varies by device, queue depth and workload; measure deployment hardware. MRI images should be ingested to NVMe, processed in DRAM and archived redundantly with integrity checks. Patient records use DRAM caches and durable redundant SSD storage plus independent encrypted backups. Monitor readings are processed locally in RAM with bounded queues; critical events are persisted locally and forwarded securely. Alarms must not depend on network availability.

Programmed I/O makes the CPU poll/transfer repeatedly. Interrupt-driven I/O lets devices notify the CPU and suits asynchronous events. DMA transfers blocks between device and memory with limited CPU involvement, suitable for MRI acquisition. Caching speeds repeated record lookup but requires consistency and privacy controls.

Alternative: 500 MB / 4-byte words = about 125 million word transfers (decimal MB; about 131 million for 500 MiB). One interrupt per word causes huge CPU overhead. DMA transfers blocks and interrupts per completion, reducing interrupt count. Both need buffers; DMA commonly uses aligned buffers or scatter/gather descriptors. DMA is preferred for bulk MRI transfer with bounded buffer pools and back-pressure.
