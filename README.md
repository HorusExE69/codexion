*This project has been created as part of the 42 curriculum by habretag.*

# Codexion

## Description

Coders sit around a round table with one USB dongle between each pair. To compile, a coder needs both dongles next to them. After compiling, they debug, then refactor, then try again. A coder who doesn't start a compile within `time_to_burnout` ms burns out and the simulation stops. It also stops once every coder has compiled `number_of_compiles_required` times.

Each coder is a thread and a monitor thread watches for burnouts. When several coders want the same dongle, the dongle serves them in **FIFO** order (first come, first served) or **EDF** order (earliest deadline first, where deadline = last compile start + `time_to_burnout`).

## Instructions

```bash
make
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
./codexion 5 800 200 200 200 5 0 edf
```

All arguments are required. Numbers must be non-negative integers no larger than `INT_MAX`, there must be at least 1 coder, and `scheduler` must be `fifo` or `edf`. Any other input prints an error on stderr and the program exits with code 1.

## Blocking cases handled

- **Deadlock (Coffman's conditions):** a coder takes **both dongles at once or none**, so nobody ever holds one dongle while waiting for the other. That removes *hold and wait*. The two dongle mutexes are always locked lower index first, so the locks themselves can't wait on each other in a circle.
- **Starvation:** each dongle keeps a waiting queue, which is a binary min-heap ordered by `(priority, seq)`. A coder can only take its dongles when it is first in **both** queues. `seq` comes from one global counter, so the most urgent request is always first in both of its queues and can go as soon as its dongles are free. On the first request every deadline is equal, so odd coders go before even coders. Without that, the ring would form a chain where only one coder compiles at a time.
- **Cooldown:** a released dongle records `cntdwn_until = now + dongle_cooldown`. A coder that is first in both queues but blocked only by the cooldown sleeps until exactly that time with `pthread_cond_timedwait`.
- **Precise burnout detection:** the burnout timer starts when the simulation starts. The monitor checks every coder every 1 ms, so the message comes out at most about 1 ms late. All threads start together: they wait until every thread has been created, then the clock starts.
- **Log serialization:** every message goes through `log_lock`. The monitor sets `stop` while it holds `log_lock`, so nothing can be printed after `burned out`. A coder prints `is debugging` *before* putting its dongles back, so the log never shows two neighbours compiling at the same time.
- **Single coder:** they take the only dongle, can never compile, and burn out at `time_to_burnout`.
- **Failures:** every `malloc`, `pthread_mutex_init`, `pthread_cond_init` and `pthread_create` is checked. If a thread fails to start, the simulation is stopped, only the threads that were created are joined, and everything is freed.

## Thread synchronization mechanisms

| Primitive | Protects / role |
|---|---|
| `dongle.lock` (`pthread_mutex_t`) | the dongle's state: `taken`, `cntdwn_until` and its request heap |
| `state_lock` (`pthread_mutex_t`) | data shared with the monitor: `stop`, `started`, `next_seq`, and each coder's `last_compile_start` and `compiles_done` |
| `log_lock` (`pthread_mutex_t`) | `printf`, so lines never mix |
| per-coder event: `ev_lock` + `ev_cond` + `ev_flag` | lets a waiting coder sleep and be woken up |

**How the event works:** a waiting coder sleeps on its own `ev_cond`. A condition variable is tied to a single mutex, so a coder can't wait on two dongles at once. Instead, whoever releases a dongle calls `event_notify` on the two coders who share it, and `wake_all_coders` wakes everyone when the simulation stops. `event_notify` sets `ev_flag = 1` under `ev_lock` before signalling. A coder only goes to sleep if the flag is 0, so a wake-up sent just before it falls asleep is never lost. After every wake-up, the coder checks its condition again (`try_take`), so a spurious wake-up does no harm.

**Example of a race that is prevented:** the monitor reads `last_compile_start` while the coder writes it. Both accesses happen under `state_lock`, so the monitor never sees a half-written value. ThreadSanitizer, helgrind and drd report no errors.

**Lock order** (never reversed): lower-index dongle, then higher-index dongle. `log_lock` is taken before `state_lock`. No other lock is ever taken while a dongle lock is held.

## Resources

- `man pthread_mutex_lock`, `man pthread_cond_timedwait`
- E. W. Dijkstra, the Dining Philosophers problem; Coffman, Elphick, Shoshani, *System Deadlocks* (1971)
- Binary heap: Cormen et al., *Introduction to Algorithms*, ch. 6 (Heapsort / priority queues)
- Earliest Deadline First scheduling: Liu & Layland (1973)

**Use of AI:** an AI assistant (Claude) was used to review the code against the subject, to explain the binary heap and the condition-variable event pattern, to help implement the scheduler, the event wake-up system and the error handling, and to write a test suite (log checker, Valgrind, sanitizers, malloc-failure tests). Every part was reviewed, tested and understood before being kept.
