*This project has been created as part of the 42 curriculum by mosakura*

# Philosophers Dining Problem

## Description

This project implements a solution to the classic **Dining Philosophers Problem**, a fundamental concurrency challenge in computer science. The problem demonstrates how to properly manage shared resources and synchronize multiple threads to prevent deadlocks and race conditions.

### Problem Overview

In this scenario, multiple philosophers sit around a circular table with a bowl of spaghetti in the center and one fork placed between each pair of adjacent philosophers. Each philosopher needs to:
1. **Think** for a certain amount of time
2. **Eat** when they have access to two forks (one on each side)
3. **Sleep** after eating

The goal is to simulate this scenario using multithreading while ensuring no philosopher starves (i.e., no deadlock occurs) and proper synchronization of shared resources (the forks).

### Learning Objectives

- Understanding concurrent programming with POSIX threads (`pthread`)
- Implementing mutex locks to protect shared resources
- Avoiding deadlocks through proper synchronization strategies
- Managing thread lifecycle and process timing
- Working with system time functions for accurate event simulation

## Instructions

### Compilation

To compile the project, navigate to the project directory and run:

```bash
cd philo
make
```

This will generate an executable named `philo`.

### Execution

Run the program with the following syntax:

```bash
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

**Arguments:**
- `number_of_philosophers` — The number of philosophers, and also the number of forks
- `time_to_die` — Time in milliseconds after which a philosopher dies if they haven't eaten
- `time_to_eat` — Time in milliseconds it takes a philosopher to eat
- `time_to_sleep` — Time in milliseconds a philosopher sleeps after eating
- `number_of_times_each_philosopher_must_eat` (optional) — If specified, the simulation ends once all philosophers have eaten this many times

**Example:**

```bash
./philo 5 800 200 200 7
```

This creates a simulation where:
- Five philosophers sit at the table with five forks
- Each philosopher dies if they don't eat within 800ms
- Each meal takes 200ms
- Each philosopher sleeps for 200ms after eating
- The simulation ends once each philosopher has eaten 7 times

### Cleaning Up

To remove all compiled files and objects:

```bash
make clean
```

To remove all compiled files and the executable:

```bash
make fclean
```

To recompile from scratch:

```bash
make re
```

## Implementation Details

The solution uses the following synchronization mechanisms:

- **Threads**: Each philosopher runs in its own thread, and the main thread acts as the monitor
- **Fork mutexes**: Each fork is protected by its own mutex
- **Fork order**: Odd and even philosophers pick up their forks in opposite order, so a circular wait (deadlock) cannot happen
- **Meal mutex**: Each philosopher has a mutex protecting the time of their last meal and whether they are full, read by the monitor
- **Monitor**: Checks every philosopher about every 0.5 ms and prints the death within the 10 ms limit
- **Write mutex**: Every log line is printed under one mutex, and the death message ends the simulation inside it, so no line can follow it
- **Desynchronization**: With an even count, even philosophers start half a meal later; with an odd count, philosophers think for part of `2 * time_to_eat - time_to_sleep` so nobody grabs a fork before their turn
- **System Time**: Uses `gettimeofday()` and a precise sleep that sleeps half of the remaining time, then waits out the last millisecond

## Resources

### Documentation
- [POSIX Threads Documentation](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/pthread.h.html)
- [pthread_mutex Tutorial](https://www.man7.org/linux/man-pages/man3/pthread_mutex_init.3p.html)
- [The Dining Philosophers Problem - Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [42 School Curriculum Documentation](https://42.fr)

### Related Articles
- [Concurrency Control Mechanisms](https://en.wikipedia.org/wiki/Concurrency_control)
- [Deadlock Detection and Prevention](https://en.wikipedia.org/wiki/Deadlock)
- [Thread Synchronization Techniques](https://en.wikipedia.org/wiki/Synchronization_(computer_science))

### AI Usage

AI (Copilot) was used for the README.
