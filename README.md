*This project has been created as part of the 42 curriculum by mosakura*

# Philosophers

<p align="center"><img src="assets/philo.gif" alt="philo and philo_bonus running in a terminal" width="760"></p>

## Description

The dining philosophers problem, solved twice:

- **`philo/`**: every philosopher is a thread and every fork is a mutex.
- **`philo_bonus/`**: every philosopher is a process and the forks are one counting semaphore.

Philosophers sit around a bowl of spaghetti and eat, sleep and think in turn. Eating takes two forks. The program logs every change of state and stops as soon as a philosopher dies, or once everyone has eaten the given number of meals.

## Instructions

```bash
cd philo
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

The bonus builds and runs the same way from `philo_bonus/` as `./philo_bonus`. Times are in milliseconds, 60 at least. Each output line reads `timestamp_in_ms philosopher action`.

| Command | What happens |
|---|---|
| `./philo 5 800 200 200` | nobody dies |
| `./philo 5 800 200 200 7` | stops once everyone has eaten 7 times |
| `./philo 4 310 200 100` | a philosopher dies at 311 ms |
| `./philo 1 800 200 200` | the only philosopher dies at 801 ms |

`make clean`, `make fclean` and `make re` work as usual.

## How it works

| | `philo` | `philo_bonus` |
|---|---|---|
| Philosopher | a thread | a process |
| Forks | one mutex each; odd and even philosophers pick them up in opposite order, so no deadlock | one counting semaphore; a second semaphore makes picking up two forks one step |
| Death check | the main thread checks everyone about every 0.5 ms | a monitor thread inside each process |
| After a death | the death line ends the simulation inside the print lock | the process keeps the print semaphore and exits; the parent kills the others |

With an odd number of philosophers, each one thinks for part of `2 * time_to_eat - time_to_sleep` so nobody takes a fork before their turn. With an even number, even philosophers start half a meal late.

## Resources

- [Dining philosophers problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [pthread.h](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/pthread.h.html)
- [pthread_mutex_init(3p)](https://man7.org/linux/man-pages/man3/pthread_mutex_init.3p.html)
- [sem_overview(7)](https://man7.org/linux/man-pages/man7/sem_overview.7.html)
- [fork(2)](https://man7.org/linux/man-pages/man2/fork.2.html)
