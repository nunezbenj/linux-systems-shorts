# linux-systems-shorts

Small, self-contained C/Linux systems-programming demos written while working
through the CU Boulder AESD / ECEA Linux coursework. Each one isolates a single
concept so it can be built, run, and inspected under gdb.

> Lecture-illustration snippets only. Graded assignment solutions live in
> separate private repos and are intentionally not here.

## Build

Needs only `build-essential` and `gdb`:

    sudo apt install -y build-essential gdb

Run `make` inside a snippet directory, or `make` at the top level for the
loose `.c` files.

## Snippets

| Path | Concept |
|------|---------|
| `buffer-overrun/` | Unchecked `strcpy`, stack layout, stack canary on vs off |
| `segfaulter/` | Core dumps, `gdb` backtrace and locals |
| `sighandler/` | Signal handlers, `volatile sig_atomic_t` flags |
| `time/` | Periodic work four ways: `sleep`, `nanosleep`, `SIGEV_SIGNAL`, `SIGEV_THREAD` (`r1`..`r4`) |
| `timer_thread.c` | POSIX timer with `SIGEV_THREAD`, one thread per expiry |
| `readfile.c`, `readfile_simple.c` | `read()` loops; `emptyfile.txt` is test input |
| `run-pipe-read.sh`, `run-pipe-read-nonblocking.sh` | Blocking vs non-blocking reads from a pipe |
| `sparcefile.c` | Sparse files: apparent size vs allocated blocks |

## Debugging in VS Code

`.vscode/` holds ready-made configs for the C/C++ extension (gdb):

- **Debug current C file**: builds with `make` in the open file's directory and
  debugs the binary of the same name.
- **buffer-overrun (with input)**: prompts for the input string.

Works locally, in WSL, or over Remote-SSH.

## License

MIT, see LICENSE.
