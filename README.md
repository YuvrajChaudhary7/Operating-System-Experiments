# Operating System Experiments

This folder contains 12 experiments. The original source files and Windows `.exe` files are retained in each renamed folder. The C and C++ source files are the best reference when rebuilding for another machine.

## Experiments

| Folder | Programs |
| --- | --- |
| `Experiment 1` | FCFS, non-preemptive SJF, and preemptive SJF (SRTF) CPU scheduling |
| `Experiment 2` | Round Robin CPU scheduling |
| `Experiment 3` | Mutex and semaphore demonstration |
| `Experiment 4` | Producer-consumer using semaphores |
| `Experiment 5` | Dining philosophers |
| `Experiment 6` | Banker's safety algorithm |
| `Experiment 7` | FIFO page replacement |
| `Experiment 8` | LRU page replacement |
| `Experiment 9` | Optimal page replacement |
| `Experiment 10` | FCFS disk scheduling |
| `Experiment 11` | SSTF disk scheduling |
| `Experiment 12` | Mini OS menu simulator |

## Sample input and output

Each experiment has a `samples` folder. Each `.input.txt` file contains the standard input for one example run; its matching `.output.txt` contains the program's captured standard output. Experiment 1 has one pair for each of its three programs. Experiments 3–6 take no keyboard input, so their input files are empty.

The thread scheduling order in Experiments 4 and 5 can vary between runs. The saved output is one observed run.

## Build and run

The existing executables were kept as they were. To build from source on Windows with MinGW, use `gcc` for `.c` files and `g++` for `.cpp` files. For example, from `Experiment 1` in PowerShell:

```powershell
g++ -std=gnu++17 .\fcfs.cpp -o .\fcfs.exe
cmd /c ".\fcfs.exe < .\samples\fcfs.input.txt"
```

For a C program, replace `g++` with `gcc -std=c11` and use the corresponding source and sample file names. Experiments 3–5 use the Windows API and need a Windows toolchain that provides `windows.h`.
