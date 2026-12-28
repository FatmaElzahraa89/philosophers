<h1 align="center">Philosophers</h1>

<p align="center">
  The dining philosophers problem in C, with threads and mutexes:<br>
  keep every philosopher alive without deadlocks or data races.<br>
  <sub>42 Luxembourg · Common Core · by <b>fabdelba</b> (Fatma Elzahraa Abdelbary)</sub>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/concurrency-pthreads%20%2B%20mutexes-555" alt="pthreads and mutexes">
  <img src="https://img.shields.io/badge/ThreadSanitizer-no%20data%20races-2EA44F" alt="ThreadSanitizer: no data races">
  <img src="https://img.shields.io/badge/Valgrind-no%20leaks-2EA44F" alt="Valgrind: no leaks">
  <img src="https://img.shields.io/badge/42-Luxembourg-000?logo=42&logoColor=white" alt="42 Luxembourg">
</p>

<p align="center">
  <img src="assets/philo_timeline.png" alt="Timeline of two real runs: five philosophers taking turns eating, sleeping and thinking without anyone starving; then four philosophers with too little time, where one dies at 312 ms and the simulation stops" width="900">
  <br><sub>Drawn from the real output of two runs.</sub>
</p>

---

## The problem

A number of philosophers sit around a round table with a bowl of spaghetti. There's **one fork between each pair**, and a philosopher needs **both forks** to eat. They eat, then sleep, then think, and start again. If one goes too long without eating, they die and the simulation ends.

In the program, every philosopher is a **thread** and every fork is a **mutex**. The challenge is the same as in real concurrent software:

- **Deadlock:** if everyone picks up their left fork at the same moment, nobody can ever get a right one.
- **Starvation:** a philosopher must not be left out while the others keep eating.
- **Data races:** threads must never read and write the same variable at the same time without a lock.
- **Timing:** a death must be reported within 10 ms, and nothing may be printed after it.

## Usage

```bash
git clone https://github.com/FatmaElzahraa89/philosophers.git
cd philosophers
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

All times are in milliseconds. The last argument is optional. When it's given, the simulation stops once every philosopher has eaten at least that many times.

```bash
./philo 5 800 200 200       # nobody should die
./philo 5 800 200 200 7     # stops after everyone has eaten 7 times
./philo 4 310 200 100       # one philosopher dies
./philo 1 800 200 200       # one fork only: dies at 800 ms
```

Output format, one line per event:

```
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
400 1 is thinking
312 1 died
```

## How it works

```
main thread                         philosopher threads (one per philosopher)
───────────                         ─────────────────────────────────────────
parse and check arguments           even ids wait 1 ms first, so neighbours don't
create forks (mutexes)              all reach for the same fork at once
start one thread per philosopher    loop:
                                      think
monitor loop, every 1 ms:             take left fork, then try the right one
  anyone past time_to_die? → "died"   eat: update last_meal, sleep time_to_eat
  everyone ate enough?     → stop     put both forks back
                                      sleep time_to_sleep
join all threads, free everything   stop as soon as the simulation is over
```

- **No deadlock:** a philosopher holds the left fork and only *tries* the right one (`pthread_mutex_trylock`). With even ids starting 1 ms later, the philosophers take turns naturally. With a single philosopher there's only one fork, so they wait and die at `time_to_die`, as expected.
- **Precise timing:** `smart_sleep` sleeps in small 100 µs steps and checks whether the simulation has ended, so threads stop quickly instead of sleeping through a death.
- **A separate monitor:** the main thread checks every philosopher's `last_meal` about every millisecond. In testing, deaths were reported 1–2 ms after `time_to_die`.
- **Clean output:** `print_status` uses a print mutex and checks the "simulation over" flag, so lines never mix and nothing is printed after a death.

### Protecting shared data

| Shared data | Written by | Protected by |
|---|---|---|
| each fork | the two neighbours | its own mutex |
| `last_meal`, `meals_eaten` | the philosopher | `death_mutex` (read by the monitor) |
| "simulation over" flag | the monitor | written while holding `death_mutex` **and** `print_mutex`, read through `sim_over()` or under `print_mutex` |
| the terminal | everyone | `print_mutex` |

The mutexes are always locked in the same order (`death_mutex`, then `print_mutex`), so they can't deadlock each other.

## Testing

| Check | Result |
|---|---|
| `1 800 200 200` | dies at 801 ms |
| `4 310 200 100` | one dies at ~311 ms, nothing printed afterwards |
| `5 800 200 200`, `4 410 200 200`, `2 400 200 200` | nobody dies |
| `5 800 200 200 7` | stops once everyone has eaten 7 times |
| Invalid arguments (`0`, negative, letters, over 200 philosophers, overflow) | clear error message, exit code 1 |
| **ThreadSanitizer** (`-fsanitize=thread`), 8 scenarios up to 200 philosophers | no data races |
| **Valgrind** | no memory leaks |

With 200 philosophers, results depend on the number of CPU cores. Test on a multi-core machine.

## Project structure

| File | Contents |
|---|---|
| `philo.c` | `main`, setting up data, forks and philosophers, starting and joining threads |
| `routine.c` | what each philosopher does: take forks, eat, sleep, think |
| `monitor.c` | death detection, the "everyone ate" check, `sim_over()` |
| `utils.c` | time, `smart_sleep`, printing, argument checks |
| `clean.c` | destroying mutexes and freeing memory |
| `philo.h` | structures and prototypes |

## What I learned

- Creating and joining threads with `pthread_create` and `pthread_join`
- Using mutexes to protect shared data, and finding data races with ThreadSanitizer
- Recognising and avoiding deadlocks, starvation and race conditions
- Working with precise time (`gettimeofday`) and why a plain `usleep` isn't accurate enough
- Designing a monitor that watches other threads without slowing them down
- Making a program shut down cleanly when many threads are running
