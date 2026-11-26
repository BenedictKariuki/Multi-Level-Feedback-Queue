# Multi-Level Feedback Queue (MLFQ) Simulation

A C simulation of a Multi-Level Feedback Queue CPU scheduler. It models two jobs across three priority queues, tracks their execution over 100 ms, and renders a console-based Gantt-style chart.

## How It Works

- Jobs begin in priority queue `2` (the highest queue in this implementation).
- The scheduler always selects a ready job from the highest-priority queue.
- Within the same queue, the job that has been ready the longest is selected.
- Queue allotments are `10`, `20`, and `10` ms for queue levels `2`, `1`, and `0`, respectively.
- When a job exhausts its allotment, it moves down one priority level.
- Every 80 ms, all jobs are boosted back to the highest-priority queue.
- A job can enter the `BLOCKED` state while performing I/O and become ready again after its I/O duration expires.

## Scheduling Timeline

The simulation runs for 100 ms. Its included jobs are:

| Job | Arrival time | I/O frequency | I/O duration | Gantt symbol |
|---|---:|---:|---:|:---:|
| Job 0 | 0 ms | 0 (disabled) | 0 ms | Solid |
| Job 1 | 5 ms | 9 ms | 1 ms | Dashed |

The third Gantt state, dotted, is reserved for jobs using `DOTTED` in `create_job()`.

## Project Files

- `mlfq.c` — Scheduler implementation, job simulation, and Gantt-chart output.
- `job.h` — Constants, job structure, state and display types, and function declarations.
- `README.md` — Project documentation.

## Build and Run

A C compiler with C99 support is required.

```bash
gcc -std=c99 -Wall -Wextra -o mlfq mlfq.c
./mlfq
```

Example output:

```text
Q2 ██████████▒▒▒▒▒▒▒▒▒ ▒                                                           ██████████▒▒▒▒▒▒ ▒▒▒

Q1                    █ ███████████████████▒▒▒▒▒▒▒▒ ▒▒▒▒▒▒▒▒▒ ▒▒▒                                  █   

Q0                                                 █         █   ████████▒▒▒▒▒▒█▒▒▒                    

  ├─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┼
   0        10        20        30        40        50        60        70        80        90       100 (ms)

```

## Configuration

The simulation constants and sample jobs can be changed in `job.h` and `mlfq.c`:

- `PRIORITY_QUEUES` — Number of priority queues.
- `MAX_TIME` — Number of milliseconds simulated.
- `NUM_JOBS` — Number of jobs tracked by the scheduler.
- `QUEUE_ALLOTMENT` — CPU allotment for each queue level.
- `period` — Priority-boost interval (80 ms in `main`).
- `jobs[]` — Job arrival, I/O behavior, and Gantt style.

## States and Gantt Patterns

- `READY` — Waiting for CPU time.
- `RUNNING` — Executing on the CPU.
- `BLOCKED` — Waiting for I/O.
- `DONE` — No longer in the active workload.
- `SOLID` — CPU-bound job marker.
- `DASHED` — I/O-aware job marker.
- `DOTTED` — Alternate job marker.

## License

No license is currently specified for this repository.
