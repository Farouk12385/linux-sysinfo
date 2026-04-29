# 🖥️ sysinfo

A lightweight C program that collects live system information by spawning concurrent child processes — one per metric — using `fork()` and `exec()`.

## Features

- **Parallel execution** — 4 child processes run simultaneously, each handling a separate system command
- **Clean output** — each section is clearly labeled with a header
- **Process lifecycle tracking** — the parent waits on every child with `waitpid()` and reports exit status

## System Information Collected

| # | Command | Output |
|---|---------|--------|
| 0 | `uname -a` | Kernel name, version, and architecture |
| 1 | `uptime` | How long the system has been running |
| 2 | `df -h` | Disk usage across all mounted filesystems |
| 3 | `free -h` | RAM and swap usage |

## How It Works

```
main()
 ├── fork() → child 0 → execlp("uname", "-a")
 ├── fork() → child 1 → execlp("uptime")
 ├── fork() → child 2 → execlp("df", "-h")
 ├── fork() → child 3 → execlp("free", "-h")
 └── waitpid() × 4 → report exit status of each child
```

The parent process forks all 4 children first, then waits for them in order. Each child calls `execlp()` to replace itself with the target system binary. If `exec` fails, the child prints an error and exits with code `1`.

## Getting Started

### Prerequisites

- GCC
- Make
- Linux (the commands used are standard Linux utilities)

### Build

```bash
make
```

### Run

```bash
./sysinfo
```

### Clean

```bash
make clean
```

## Example Output

```
=== KERNEL INFO (uname) ===
Linux hostname 6.5.0-35-generic #35-Ubuntu SMP ...

=== SYSTEM UPTIME ===
 10:42:01 up 3 days,  2:15,  1 user,  load average: 0.12, 0.08, 0.05

=== DISK USAGE ===
Filesystem      Size  Used Avail Use% Mounted on
/dev/sda1        50G   18G   30G  37% /
...

=== MEMORY USAGE ===
               total        used        free
Mem:            15Gi       4.2Gi        10Gi
Swap:          2.0Gi          0B       2.0Gi

Child 0 exited with status 0
Child 1 exited with status 0
Child 2 exited with status 0
Child 3 exited with status 0

=== ALL PROCESSES COMPLETED ===
```

## Concepts Demonstrated

- `fork()` — creating child processes
- `execlp()` — replacing a process image with a new program
- `waitpid()` — synchronizing the parent with its children
- `WIFEXITED` / `WEXITSTATUS` — inspecting child exit codes

## License

MIT
