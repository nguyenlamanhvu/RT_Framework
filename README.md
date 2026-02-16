# High-Performance Real-Time Scheduler for UAV Control Systems

A template-based, ultra-low jitter Real-Time Scheduler implementation in C++, specifically designed for deterministic 500Hz-1000Hz Quadrotor flight control loops.

## 🚀 Key Features

- **Kernel-Level Timing**: Utilizes Linux `timerfd` and `CLOCK_MONOTONIC` to ensure precise periodic wakeups without long-term time drift.
- **Zero-Overhead Abstraction**: Employs C++ Templates for task execution, allowing the compiler to perform full **Inlining**, eliminating `std::function` or virtual call overhead.
- **Real-Time Hardening**: 
    - **SCHED_FIFO (99)**: Automatically elevates process priority to the highest level (Priority 99).
    - **Memory Locking**: Implements `mlockall` to prevent page faults and swapping jitter.
    - **CPU Affinity**: Supports **Thread Pinning** to isolate tasks on specific P-Cores, avoiding migration jitter.
- **Jitter-Aware**: Built-in microsecond-level jitter measurement provided to every control cycle for safety monitoring.

## 📊 Benchmark Results & Stress Test

Tested on **Ubuntu 24.04 LTS**, CPU: **Intel Core Ultra 5 125H (Meteor Lake)**.  
Target Frequency: **500 Hz** (2.0 ms period).

### 1. Jitter Statistics (100,000 Samples)
| Scenario | Average Jitter | Peak Jitter (Max) | Reliability |
| :--- | :--- | :--- | :--- |
| **Normal Load** | **14.14 μs** | **550.00 μs** | Flight Ready |
| **Heavy Stress** | **1133.29 μs** | **~7000 μs** | Cycle Dropping |

### 2. Deep Analysis
- **Idle vs. Hardened**: Under normal conditions, the system maintains a jitter average of **< 15μs** (~0.75% of the control period), which is world-class for a non-RT patched Linux kernel.
- **Stress Impact**: Under extreme compute stress, the system exhibits "Step-Response" jitter at multiples of the 2ms period. This identifies the preemption limits of the standard Linux scheduler.
- **Histogram Distribution**: Results show a tight distribution near zero for 99.9% of samples, with long tails occurring during high-priority system interrupts.

### Build instruction
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Run Benchmark
```bash
# Usage: sudo ./jitter_export [CPU_ID] [OUTPUT_FILE] [ITERATIONS]
sudo ./jitter_export 2 jitter_data.txt 100000
```

### Analysis with Python
```bash
# Usage: python3 plot_jitter.py [INPUT_FILE] [OUTPUT_IMAGE]
python3 benchmarks/plot_jitter.py jitter_data.txt analysis.png
```