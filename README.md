# Philosophers

The dining philosophers problem in C, solved twice: `philo` runs each philosopher as a thread with a mutex per fork, `philo_bonus` runs each one as a process sharing a counting semaphore of forks.

![philo and philo_bonus running in a terminal](assets/philo.gif)

## Example

Four philosophers with a 310 ms starvation limit, a 200 ms eating duration and a 100 ms sleeping duration. Two meals back to back on the same fork take 400 ms, longer than anyone can go without food:

```
$ ./philo 4 310 200 100
0 3 has taken a fork
0 3 has taken a fork
0 3 is eating
1 1 has taken a fork
1 1 has taken a fork
1 1 is eating
200 3 is sleeping
200 4 has taken a fork
201 1 is sleeping
201 2 has taken a fork
201 2 has taken a fork
201 2 is eating
201 4 has taken a fork
201 4 is eating
300 3 is thinking
301 1 is thinking
311 3 died
```

Philosopher 3 last ate at 0 and needs the forks that 2 and 4 pick up at 201. They would eat until 401, so 3 starves at 311; that death ends the simulation and cuts their meals short. The scheduler decides whether 1 or 3 eats first, so in the GIF's `philo` run it is 1 that dies. Nothing is printed after the death line.

The timeline below is drawn from that log and from a run where nobody dies:

![Timeline of two real runs: five philosophers eating, sleeping and thinking in turn for three meals each, and four philosophers where philosopher 3 dies at 311 ms](assets/timeline.svg)

## How it works

- Forks in `philo`: Each fork is a mutex. Odd-numbered philosophers pick up their two forks in the opposite order to even-numbered ones, so the table can never end up with everyone holding one fork and waiting for the next.
- Forks in `philo_bonus`: The forks are one named semaphore with a count equal to the number of philosophers. A second, binary semaphore is held while a process takes its two forks, so only one process picks up forks at a time and the circular wait cannot form.
- Staggered start: With an even count, even philosophers start `time_to_eat / 2` late. With an odd count greater than one, odd philosophers think first, and each thinking delay is `0.42 * max(0, 2 * time_to_eat - time_to_sleep)`. In the five-philosopher run that is the 84 ms offset visible in the timeline.
- Death check: In `philo` the main thread checks every philosopher, sleeps 0.5 ms and repeats; a philosopher is dead when more than `time_to_die` has passed since their last meal began. The death line sets the end flag while holding the print mutex, and every print checks that flag under the same mutex, so no line can follow it.
- Death in `philo_bonus`: Each process runs its own monitor thread on the same 0.5 ms loop. On a death it prints, keeps the print semaphore and exits with status 1; the parent sees the non-zero exit in `waitpid` and sends `SIGKILL` to the others. The parent sets the start time `2 * n + 20` ms ahead so all children start their clocks together.
- Sleeping: In `philo`, `ft_usleep` sleeps in 10 ms steps while more than 20 ms remain, then half the remaining time, then busy-waits the last millisecond, and stops early once the simulation has ended. `philo_bonus` sleeps for half the remaining duration while more than one millisecond remains, then busy-waits, with no simulation-end check.

## Build and run

```sh
cd philo && make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [meals]
```

`philo_bonus/` builds and runs the same way as `./philo_bonus`. Times are in milliseconds and must be at least 60. With `meals`, the run stops when every philosopher has completed that many meals or a death is reported. `./philo 1 800 200 200` takes one fork and dies once more than 800 ms have passed, so the death line reads 801 or later.
