*This project has been created as part of the 42 curriculum by gustde-s.*

# Codexion

## Description

**Codexion** is a concurrency and resource-synchronization simulation written in C using POSIX threads (`pthreads`), mutexes, and condition variables.

Multiple coders sit in a circular co-working hub sharing a limited set of USB dongles (one dongle between each pair of coders). To compile their quantum code, a coder must simultaneously hold both their left and right dongles. After compiling, the coder releases both dongles—which then enter a mandatory cooldown period—and proceeds to debug and refactor before attempting to compile again.

When multiple coders compete for the same dongle, access is arbitrated using a custom binary min-heap priority queue supporting two scheduling policies:
- **FIFO** (First In, First Out)
- **EDF** (Earliest Deadline First, based on `last_compile_start + time_to_burnout` with a deterministic tie-breaker)

A dedicated monitor thread tracks each coder's deadline to detect burnout within 10 ms and stops the simulation once either a coder burns out or every coder completes the required number of compilations.

## Instructions

### Compilation

Build the `codexion` binary from the repository root using `make`:

```bash
make
```

Additional Makefile rules:

```bash
make clean   # Remove object files
make fclean  # Remove object files and the codexion binary
make re      # Rebuild from scratch
```

The project compiles with `cc -Wall -Wextra -Werror -pthread`.

### Execution

All 8 arguments are mandatory:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
    time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

- `number_of_coders`: Number of coders and dongles (positive integer `>= 1`).
- `time_to_burnout`: Maximum time in ms without starting a compile before burning out.
- `time_to_compile`: Duration of compilation in ms (while holding two dongles).
- `time_to_debug`: Duration of debugging in ms.
- `time_to_refactor`: Duration of refactoring in ms.
- `number_of_compiles_required`: Number of compilations each coder must complete to end the simulation successfully.
- `dongle_cooldown`: Cooldown time in ms after a dongle is released before it can be acquired again.
- `scheduler`: Arbitration policy — must be strictly `fifo` or `edf`.

Example:

```bash
./codexion 4 800 200 200 200 5 50 edf
```

## Blocking cases handled

- **Deadlock prevention (Coffman's conditions)**: A deadlock requires mutual exclusion, hold-and-wait, no preemption, and circular wait simultaneously. In `src/dongle.c` (`acquire_both_dongles`), circular wait is broken by imposing a global lock-acquisition order based on `dongle->id` (every coder always acquires the lower-ID dongle before the higher-ID dongle). If the simulation stops while waiting for the second dongle, the first dongle is immediately released.
- **Single-coder edge case**: When `number_of_coders == 1`, only one dongle exists on the table. `run_single_coder()` in `src/coder.c` acquires that dongle, waits until the monitor detects burnout, and releases it cleanly.
- **Starvation prevention & fair arbitration**: Each dongle manages a waiting queue implemented as a custom binary min-heap (`src/heap.c`, `src/heap_ops.c`). A coder may acquire a dongle only when it is free, its cooldown has elapsed, and the coder's request is at the root of the heap. Under `fifo`, requests are ordered by a monotonic arrival sequence number (`arrival_order`); under `edf`, requests are ordered by earliest `deadline = last_compile_start + time_to_burnout` with `arrival_order` as a deterministic tie-breaker.
- **Dongle cooldown handling**: On release (`release_dongle`), `dongle->cooldown_until` is set to `get_time_ms() + dongle_cooldown` and waiters are woken via `pthread_cond_broadcast`. If the highest-priority waiter wakes while `now < cooldown_until`, it sleeps until the exact cooldown expiration using `pthread_cond_timedwait` (no busy-waiting).
- **Precise burnout detection & clean shutdown**: A dedicated monitor thread (`src/monitor.c`) polls coder deadlines every 500 microseconds, ensuring burnout is logged well within the 10 ms precision requirement. On termination (burnout or all coders reaching `number_of_compiles_required`), the monitor sets `stop = 1` and broadcasts on every dongle's condition variable (`wake_all_dongles`) so all blocked threads unblock and exit cleanly before `pthread_join` and `cleanup_sim`.
- **Log serialization**: `src/log.c` serializes all `stdout` output with `sim->log_mutex` so messages never interleave. `log_burnout` sets `stop = 1` and prints `burned out` while holding `log_mutex`, guaranteeing no status line is printed after burnout.

## Thread synchronization mechanisms

- **Per-dongle mutex and condition variable (`dongle->mutex`, `dongle->cond`)**: Protect `in_use`, `cooldown_until`, `next_order`, and the min-heap `queue`. Coders lock `dongle->mutex` only while pushing/peeking/popping requests or waiting on `dongle->cond`—never while compiling—minimizing contention.
- **Per-coder state mutex (`coder->state_mutex`)**: Prevents data races between each coder thread (which updates `last_compile_start` and `compile_count`) and the monitor thread (which reads both fields to detect burnout and completion).
- **Simulation stop mutex (`sim->stop_mutex`)**: Protects the shared `sim->stop` flag accessed through `is_sim_stopped()` and `stop_simulation()`.
- **Log mutex (`sim->log_mutex`)**: Serializes all console logging and establishes a strict lock ordering (`log_mutex` -> `stop_mutex`) so logging and shutdown never deadlock.
- **Thread-safe coder/monitor communication**: Coders compute their EDF deadline under `state_mutex` before locking `dongle->mutex`, and `wake_all_dongles()` locks each `dongle->mutex` before calling `pthread_cond_broadcast()` to prevent lost wakeups during shutdown.

## Resources

- POSIX Threads Programming (man pages: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_timedwait(3)`)
- *Operating Systems: Three Easy Pieces* (Remzi H. Arpaci-Dusseau & Andrea C. Arpaci-Dusseau) — Concurrency, Locks, Condition Variables, and Deadlocks
- Edsger W. Dijkstra — *Hierarchical Ordering of Sequential Processes* (Dining Philosophers Problem)
- Liu & Layland (1973) — *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment* (Earliest Deadline First)

### AI Usage

AI assistance was used to design the project folder structure, review subject requirements, and scaffold initial boilerplate files. All architecture decisions, concurrency logic, and code are reviewed and validated step by step.
