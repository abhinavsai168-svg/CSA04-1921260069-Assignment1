# Task 09 – Evaluate the Memory Hierarchy and I/O Systems

**Student:** Galla Abhinav Sai  
**Register number:** 1921260069

## 1. Memory hierarchy

Access times are representative orders of magnitude, not guaranteed device specifications. Actual values depend on CPU, cache state, storage type, queue depth, network and workload.

| Level | Typical access time | Typical capacity scale | Hospital use |
|---|---:|---:|---|
| CPU registers | About 1 CPU cycle (sub-ns to a few ns) | Bytes to KB per core | Current instructions and operands |
| L1 cache | ~0.5–2 ns | Tens of KB per core | Most frequently used data |
| L2 cache | ~2–10 ns | Hundreds of KB to a few MB | Nearby working data |
| L3 cache | ~10–50 ns | Several to tens of MB | Shared hot data |
| DRAM | ~50–100 ns | GBs | Database working set and MRI processing |
| NVMe SSD | ~20–200 µs (device/workload dependent) | Hundreds of GB to TB | Active MRI images, indexes and hot records |
| HDD | ~5–15 ms seek/rotation scale | TBs | Large archive and backup tier |
| Network/object storage | ~1 ms to 100+ ms depending on network/service | Scalable | Cross-site records and long-term archive |

The general principle is that faster storage is smaller and more expensive per byte; larger, slower storage holds durable bulk data.

## 2. Data placement

| Data | Primary location | Supporting levels and reason |
|---|---|---|
| MRI images | NVMe SSD during ingest/processing; redundant archive after validation | DRAM for reconstruction buffers; cache for active image blocks; network/object storage for replicated long-term archive |
| Patient records | Durable redundant SSD-backed database storage | DRAM/cache for hot indexes and recent records; encrypted independent backups and replicated site/cloud copies |
| Monitor readings | Local RAM/ bounded queue for immediate processing; local durable event log for critical readings | Forward asynchronously to central/cloud records; alarm generation must remain local and not depend on WAN or cloud latency |

Caching can turn repeated record lookups into DRAM/cache hits rather than storage/network reads. If a lookup takes (T_h) on a cache hit, (T_m) on a miss, and hit ratio is (h), average lookup latency is approximately:

[
T_{avg}=hT_h+(1-h)T_m
]

Caching improves speed, but patient data requires access control, encryption, expiry/invalidation and consistency rules so that stale or unauthorized cached records are not used.

## 3. Programmed I/O, interrupt-driven I/O and DMA

- **Programmed I/O (polling):** CPU repeatedly checks device status and performs transfers. Simple, but wastes CPU cycles while waiting.
- **Interrupt-driven I/O:** device interrupts when it needs service or a transfer completes. Suitable for asynchronous events and moderate transfer rates.
- **Direct Memory Access (DMA):** device/controller transfers a block directly between device and memory using descriptors; CPU configures the transfer and handles completion/error interrupts. Suitable for large, high-throughput MRI image transfers.

Use DMA for bulk MRI acquisition, with bounded aligned buffers or scatter/gather descriptors, completion/error checks and back-pressure. Use interrupt-driven I/O for sensor events and device completion notifications. Avoid busy-wait programmed I/O for long transfers.

## 4. Alternative: one interrupt per word instead of DMA

Assume “500 MB” means 500,000,000 bytes and a word is 4 bytes:

[
N_{words}=\frac{500,000,000}{4}=125,000,000
]

One interrupt per word would therefore cause about **125 million interrupts** for one image. If each interrupt and its handler consumed an illustrative 1–5 microseconds of CPU time, the total CPU time would be:

[
T_{CPU}=125,000,000\times(1\text{ to }5)\,\mu s
=125\text{ to }625\text{ seconds}
]

This is an illustrative cost model, not a measured hardware result. It shows why interrupt-per-word transfer is impractical for a large image. A 500 MiB interpretation would be about 131.1 million 4-byte words.

With DMA, the CPU configures a small number of block descriptors and receives completion/error interrupts per block or transfer, rather than per word. If block size is (B), the approximate number of block completions is (lceil 500,000,000/B\rceil). For example, with 4 MiB blocks this is about 120 completions (plus setup/error events), not 125 million.

### Buffer memory

A word-at-a-time interrupt design still needs a device/driver staging buffer and application destination buffer; it does not eliminate the need to store the full image. A DMA design can use a bounded ring of reusable buffers. For example, four 4 MiB DMA buffers use 16 MiB of transfer-buffer memory, while the completed 500 MB image is written to storage in chunks. The 16 MiB value is an illustrative design choice, not a hardware measurement.

**Evaluation:** DMA sharply reduces per-word CPU intervention and is the appropriate method for MRI bulk transfer. Interrupt-driven I/O remains useful for low-volume events and DMA completion notifications.
