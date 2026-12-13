# Linux System Stats

A lightweight Linux system monitoring and logging tool written in C++ that collects CPU, memory, process, and GPU statistics and stores them in CSV files for further analysis.

The project uses native Linux interfaces such as `/proc` and `/sys` to retrieve system statistics with minimal external dependencies.

## Features

### System Monitoring

- Overall CPU utilization
- 1-minute, 5-minute, and 15-minute load averages
- Total, available, and used RAM
- RAM utilization percentage
- Most CPU-intensive process
- Most memory-intensive process

### GPU Monitoring

- Optional GPU monitoring using the `--gpu` flag
- Automatic GPU detection
- NVIDIA and AMD GPU support
- Multiple GPU monitoring
- GPU utilization
- GPU temperature
- Total and used VRAM
- GPU power consumption
- PCI address identification

### CSV Logging

- Separate CSV files for system and GPU statistics
- Timestamps with millisecond precision
- Automatic CSV header generation
- Automatic creation of the data directory
- Configurable sampling interval
- Persistent logging across executions

## GPU Compatibility

| Vendor | Support | Interface |
|---|---|---|
| NVIDIA | Supported | `nvidia-smi` |
| AMD | Experimental | Linux sysfs (`amdgpu`) |

NVIDIA monitoring has been tested on an NVIDIA GeForce RTX 4050 Laptop GPU. AMD monitoring is implemented but has not been tested on physical AMD hardware.

Unavailable GPU measurements are intended to be represented by `-1`.

## Requirements

- Linux operating system
- GCC with C++20 or newer support
- NVIDIA drivers and `nvidia-smi` for NVIDIA GPU monitoring
- `amdgpu` kernel driver for AMD GPU monitoring

No third-party C++ libraries are required.

## Installation

Clone the repository:

```bash
git clone https://github.com/chandra-samal/linux-system-stats.git
cd linux-system-stats/src
```

Compile the program:

```bash
g++ -std=c++20 -O2 main.cpp -o main.out
```

## Usage

### Default System Monitoring

```bash
./main.out
```

Monitors CPU, RAM, load averages, and processes with the default interval of one second.

### Enable GPU Monitoring

```bash
./main.out --gpu
```

Enables GPU monitoring alongside system monitoring.

### Set a Custom Sampling Interval

```bash
./main.out --interval 5
```

Sets the sleep interval between sampling cycles to five seconds.

### Combine GPU Monitoring and Custom Interval

```bash
./main.out --gpu --interval 5
```

Command-line arguments can be provided in any order.

### Command-Line Arguments

| Argument | Description | Default |
|---|---|---|
| `--gpu` | Enables GPU monitoring | Disabled |
| `--interval <seconds>` | Sets the sleep interval between sampling cycles | 1 second |

The interval must be a positive integer. The actual time between samples also includes the time required to collect and write statistics.

Press `Ctrl+C` to stop monitoring.

## Output

All collected statistics are stored in the `data/` directory, which is automatically created if it does not exist.

```text
linux-system-stats/
├── src/
│   ├── main.cpp
│   └── gpu.hpp
├── data/
│   ├── system_stats.csv
│   └── gpu_stats.csv
├── .gitignore
└── README.md
```

### System Statistics — system_stats.csv

| Column | Description |
|---|---|
| timestamp | Time of collection |
| cpu_usage | CPU utilization (%) |
| load_1m | 1-minute load average |
| load_5m | 5-minute load average |
| load_15m | 15-minute load average |
| total_ram_kb | Total RAM |
| available_ram_kb | Available RAM |
| used_ram_kb | Used RAM |
| ram_usage | RAM utilization (%) |
| top_cpu_pid | PID of the most CPU-intensive process |
| top_cpu_name | Name of the most CPU-intensive process |
| top_cpu_usage | Process CPU utilization (%) |
| top_mem_pid | PID of the most memory-intensive process |
| top_mem_name | Name of the most memory-intensive process |
| top_mem_usage_kb | Memory consumed by the process |

### GPU Statistics — gpu_stats.csv

Generated or updated only when GPU monitoring is enabled using the `--gpu` flag.

| Column | Description |
|---|---|
| timestamp | Time of collection |
| gpu_name | Linux DRM card identifier |
| vendor | GPU manufacturer |
| pci_address | PCI device address |
| gpu_usage_percent | GPU utilization (%) |
| temperature_c | GPU temperature (°C) |
| total_vram_bytes | Total VRAM in bytes |
| used_vram_bytes | Used VRAM in bytes |
| power_w | GPU power consumption in watts |

Each supported GPU is recorded in a separate row during every GPU sampling cycle. All GPUs within the same sampling cycle share a common timestamp.

Unsupported GPU vendors are excluded from GPU logging.

## How It Works

The program collects statistics using Linux kernel interfaces and vendor-specific utilities.

| Component | Data Source |
|---|---|
| CPU utilization | `/proc/stat` |
| Load averages | `/proc/loadavg` |
| Memory statistics | `/proc/meminfo` |
| Process statistics | `/proc/[pid]/stat` |
| Process names | `/proc/[pid]/comm` |
| GPU detection | `/sys/class/drm/` |
| NVIDIA statistics | `nvidia-smi` |
| AMD statistics | Linux sysfs and hwmon |

CPU utilization is calculated by comparing CPU time counters across two snapshots.

When GPU monitoring is enabled, the program detects available GPUs at startup. GPU statistics are collected through vendor-specific implementations and stored using a common data structure.

Collected statistics are appended to their respective CSV files without overwriting previous measurements.


## Contributing

Contributions, bug reports, and suggestions are welcome. Hardware compatibility reports are particularly appreciated.
