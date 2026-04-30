This project has been created as part of the 42 curriculum by aoneil.
 
## Description
 
Philosophers is a simulation of the classic Dining Philosophers Problem, originally formulated by Edsger Dijkstra in 1965. The program creates N philosopher threads sitting at a round table, sharing N forks (one between each pair of neighbors). Each philosopher alternates between eating, sleeping, and thinking. To eat, a philosopher must hold both their left and right fork. The simulation ends when a philosopher dies of starvation or when all philosophers have eaten a required number of times.
 
The project explores concurrent programming concepts: thread creation and synchronization, mutex-based resource protection, and race condition prevention.
 
## Instructions
 
### Compilation
 
```
make
```
 
### Usage
 
```
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```
 
All time values are in milliseconds.
 
### Examples
 
```
./philo 5 800 200 200        # 5 philosophers, no one should die
./philo 1 800 200 200        # 1 philosopher, will die (only one fork)
./philo 4 410 200 200        # 4 philosophers, tight timing, no one dies
./philo 5 800 200 200 7      # stops after each philosopher eats 7 times
./philo 4 310 200 100        # someone will die
```
 
## Resources
 
- [Wikipedia, Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://hpc-tutorials.llnl.gov/posix/)
- [Linux man pages, pthread_create](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
- [Linux man pages, pthread_mutex_lock](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
- [ethan0905/philosopher,  think time formula reference](https://github.com/ethan0905/philosopher)
- [m3zh/philo, thread staggering approach](https://github.com/m3zh/philo)
### AI usage
 
AI was used as a learning and development tool throughout this project. Specifically:
 
- **Documentation**: translating the project subject and bringing a story with wider explanations of pthread mutex use cases and common mistakes, discussions on different ways of implementation of functions and comparison of the results
- **Code review**: identifying data races, deadlock scenarios
- **Debugging**: analyzing test output to find timing issues and synchronization bugs

