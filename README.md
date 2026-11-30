# vitals-cli

A lightweight, real-time system and hardware sensor monitor for the Linux terminal, written in **C++23** with an **ncurses** TUI.

`vitals-cli` reads directly from the Linux `/proc` and `/sys/class/hwmon` virtual filesystems with minimal overhead, refreshing live every second.

## Features

- **CPU Utilization (`/proc/stat`)**
  - Tracks total (`cpu`) and per-thread (`cpu0`, `cpu1`, …) load between sampling intervals.
  - Color-coded TUI progress bars: **green** (`≤ 50%`), **yellow** (`50%–80%`), and **red** (`> 80%`).
- **Memory Usage (`/proc/meminfo`)**
  - Calculates active RAM consumption from `MemTotal` and `MemAvailable`, displayed both as a percentage bar and in `GB`.
- **Hardware Sensors (`/sys/class/hwmon`)**
  - Automatically enumerates all active `hwmon` devices and displays available sensor channels:
    - **Temperatures** (`temp*_input` in `°C`)
    - **Fan Speeds** (`fan*_input` in `RPM`)
    - **Voltages** (`in*_input` in `V`)
    - **Power Draw** (`power*_input` in `W`)

## Building & Running

### Prerequisites

- **Linux** (relies on `/proc/stat`, `/proc/meminfo`, and `/sys/class/hwmon`)
- **GCC 13+** (or Clang with C++23 `<format>` support)
- **ncurses** (`libncursesw`)

Install dependencies on common distributions:

```bash
# Debian / Ubuntu
sudo apt install g++ libncurses-dev

# Arch Linux
sudo pacman -S gcc ncurses

# Fedora
sudo dnf install gcc-c++ ncurses-devel
```

### Compile

```bash
g++ -std=c++23 -O3 src/*.cpp -o vitals-cli -lncursesw
```

### Run

```bash
./vitals-cli
```

Press **`q`** at any time to exit cleanly.

## Project Structure

```text
vitals-cli/
└── src/
    ├── main.cpp     # Polling loop & /proc and /sys/class/hwmon readers
    ├── cpu_data.h   # CPU jiffies parser and active/idle time calculation
    ├── ram_data.h   # Memory usage parser (MemTotal / MemAvailable)
    ├── ui.h         # UI data structures and function declarations
    └── ui.cpp       # ncurses initialization, color pairs, and TUI rendering
```
