# linux-systems-shorts

Small, self-contained C/Linux systems-programming demos written while working
through the CU Boulder AESD / ECEA Linux coursework. Each one isolates a single
concept so it can be built, run, and poked at under gdb.

> Lecture-illustration snippets only — graded assignment solutions live in
> separate private repos and are intentionally not here.

## Build

Needs only `build-essential` and `gdb`:

    sudo apt install -y build-essential gdb

Then `make` inside any snippet directory, or `make` at the top if a top-level
Makefile is present.

## Snippets

| Directory / file   | Concept |
|--------------------|---------|
| buffer-overrun/    | Unchecked strcpy, stack smashing, canaries, gdb RIP corruption |
| segfaulter         | Core dumps and `gdb bt` / `info locals` |
| timer_thread.c     | POSIX timers, SIGEV_THREAD, dropped-tick behavior |
| sighandler         | Async-signal-safe handlers, `volatile sig_atomic_t` |
| readfile.c         | Blocking vs non-blocking reads |
| sparcefile.c       | Sparse files and holes |
| run-pipe-*.sh      | Named pipes / blocking reads |

## License

MIT — see LICENSE.
