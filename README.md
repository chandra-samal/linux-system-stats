# Linux System Stats

![License](https://img.shields.io/badge/License-MIT-green)
![Language](https://img.shields.io/badge/C%2B%2B-20-blue)
![Platform](https://img.shields.io/badge/Platform-Linux-orange)
[![Fedora COPR](https://img.shields.io/badge/Fedora-COPR-294172)](https://copr.fedorainfracloud.org/coprs/5ekhar/linux-system-stats/)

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
- Automatic creation of the output directory
- Configurable sampling interval
- Configurable monitoring duration
- Persistent logging across executions

## GPU Compatibility

| Vendor | Support | Interface |
|---|---|---|
| NVIDIA | Supported | `nvidia-smi` |
| AMD | Experimental | Linux sysfs (`amdgpu`) |

NVIDIA monitoring has been tested on an NVIDIA GeForce RTX 4050 Laptop GPU. AMD monitoring is implemented but has not been tested on physical AMD hardware.

Unavailable GPU measurements are intended to be represented by `-1`.

## Installation

### Method 1: Fedora (COPR)

`linux-system-stats` is available through Fedora COPR.

Enable the repository and install the package:

```bash
sudo dnf copr enable 5ekhar/linux-system-stats
sudo dnf install linux-system-stats
```

[View COPR Repository](https://copr.fedorainfracloud.org/coprs/5ekhar/linux-system-stats/)

#### Update

```bash
sudo dnf upgrade linux-system-stats
```

#### Uninstall

```bash
sudo dnf remove linux-system-stats
```

### Method 2: Build from Source

#### Requirements

- Linux operating system
- GCC with C++20 support
- GNU Make
- Git
- GNU Coreutils

No third-party C++ libraries are required.

For optional GPU monitoring:

- NVIDIA drivers and `nvidia-smi` for NVIDIA GPUs
- `amdgpu` kernel driver for AMD GPUs

#### Clone the Repository

```bash
git clone https://github.com/chandra-samal/linux-system-stats.git
cd linux-system-stats
```

#### Compile and Install

```bash
make
sudo make install
```

The executable and manual page will be installed automatically.

The default executable installation path is `/usr/local/bin/lsstats`.

Alternatively, run the program without installing it:

```bash
./lsstats
```

#### Uninstall

From the cloned repository directory, run:

```bash
sudo make uninstall
```

## Usage

### Default System Monitoring

```bash
lsstats
```

Monitors CPU, RAM, load averages, and processes with the default interval of one second.

### Enable GPU Monitoring

```bash
lsstats --gpu
```

Enables GPU monitoring alongside system monitoring.

### Set a Custom Sampling Interval

```bash
lsstats --interval 5
```

Sets the sleep interval between sampling cycles to five seconds.

### Set a Monitoring Duration

```bash
lsstats --timer 60
```

Monitors the system for approximately 60 seconds before terminating automatically.

### Combine Multiple Options

```bash
lsstats --gpu --interval 2 --timer 60
```

Enables GPU monitoring with a two-second sampling interval and a monitoring duration of 60 seconds.

Command-line arguments can be provided in any order.

### Command-Line Options

| Argument | Description | Default |
|---|---|---|
| `--gpu` | Enables GPU monitoring | Disabled |
| `--interval <seconds>` | Sets the sleep interval between sampling cycles | 1 second |
| `--timer <seconds>` | Sets the monitoring duration | Unlimited |

The interval and duration should be positive integers. The actual time between samples also includes the time required to collect and write statistics.

Press `Ctrl+C` to stop monitoring manually.

### Documentation

Access the manual page using:

```bash
man lsstats
```

## Output

All collected statistics are stored in the `~/linux-system-stats/` directory, which is automatically created if it does not exist.

```text
~/linux-system-stats/
├── system_stats.csv
└── gpu_stats.csv
```

The GPU statistics file is generated or updated only when GPU monitoring is enabled.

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

## Project Structure

```text
linux-system-stats/
├── src/
│   ├── main.cpp
│   ├── general.hpp
│   └── gpu.hpp
├── man/
│   └── lsstats.1
├── .gitignore
├── LICENSE
├── Makefile
└── README.md
```

## Contributing

Contributions, bug reports, and suggestions are welcome. Hardware compatibility reports are particularly appreciated.

Report issues through the [GitHub Issues](https://github.com/chandra-samal/linux-system-stats/issues) page.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.