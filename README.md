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

- `number_of_coders`: Number of coders and dongles (positive integer).
- `time_to_burnout`: Maximum time in ms without starting a compile before burning out.
- `time_to_compile`: Duration of compilation in ms (while holding two dongles).
- `time_to_debug`: Duration of debugging in ms.
- `time_to_refactor`: Duration of refactoring in ms.
- `number_of_compiles_required`: Number of compilations each coder must complete to end the simulation successfully.
- `dongle_cooldown`: Cooldown time in ms after a dongle is released before it can be acquired again.
- `scheduler`: Arbitration policy — must be `fifo` or `edf`.

Example:

```bash
./codexion 4 800 200 200 200 5 50 edf
```

## Blocking cases handled

*(To be detailed with implementation specifics as modules are completed.)*

- **Deadlock prevention (Coffman's conditions)**: Breaking circular wait via ordered dongle acquisition and handling the single-coder edge case.
- **Starvation prevention & liveness**: Fair arbitration using a custom binary min-heap priority queue supporting `fifo` and deterministic `edf` scheduling.
- **Dongle cooldown handling**: Timed waiting (`pthread_cond_timedwait`) until a dongle's cooldown timestamp elapses without busy-waiting.
- **Precise burnout detection**: Dedicated monitor thread detecting missed deadlines within the 10 ms requirement and broadcasting shutdown to unblock waiting threads.
- **Log serialization**: Dedicated logging mutex ensuring state transitions never interleave on stdout.

## Thread synchronization mechanisms

*(To be detailed with concrete code examples once synchronization modules are implemented.)*

- **Dongle synchronization**: Per-dongle `pthread_mutex_t`, `pthread_cond_t`, and min-heap request queue coordinating exclusive ownership, cooldown timing, and priority arbitration.
- **Coder state synchronization**: Per-coder `pthread_mutex_t` protecting `last_compile_start` and `compile_count` against data races between coder threads and the monitor thread.
- **Simulation stop flag**: Dedicated `stop_mutex` coordinating clean termination across all threads.
- **Log serialization**: Dedicated `log_mutex` ensuring atomic, ordered output formatting.

## Resources

- POSIX Threads Programming (man pages: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_timedwait(3)`)
- *Operating Systems: Three Easy Pieces* (Remzi H. Arpaci-Dusseau & Andrea C. Arpaci-Dusseau) — Concurrency, Locks, Condition Variables, and Deadlocks
- Edsger W. Dijkstra — *Hierarchical Ordering of Sequential Processes* (Dining Philosophers Problem)
- Liu & Layland (1973) — *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment* (Earliest Deadline First)

### AI Usage

AI assistance was used to design the project folder structure, review subject requirements, and scaffold initial boilerplate files. All architecture decisions, concurrency logic, and code are reviewed and validated step by step.
