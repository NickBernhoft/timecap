# timecap.h

### This is a simple header for captureing high resolution times across multiple platforms. it requires C11 or higher, for use of the the timespec struct.

#### usage:
allocate a timespec struct to use as a timer<br>
use startTimer() to initialize the timer<br>
use stopTimer() to record the time since starting<br>
use printTimer() to see the time elapsed in console<br>

#### simple usage example:
```c
timespec *timer = malloc(sizeof(timespec));
startTimer(timer);
printf("hello world!\n");
stopTimer(timer);
printTimer(timer);
```


### Docs:

function descriptions:

```c
int startTimer(timespec *ts);
// sets the value of the timer to the current time
// returns 0 on success, -1 on error / null
```

```c
int endTimer(timespec *ts);
// finalizes the timer to represent the time elipsed since starting
// returns 0 on success, -1 on error / null
```

```c
timespec timerDiff(timespec start, timespec finish);
// calculates tie difference between start and finish
// used in endTimer()
```

```c
void timerDiv(timespec *timer, int divisor);
// divide time by divisor
// unused right now
```

```c
double printTimer(timespec *timer);
// prints the time represented in the timespec in human readable form
// adjusting to nearest unit (s, ms, us, ns), showing 3 additional places (ex 455.234 ms)
// nanosecond percision of return double is lost after 2^23 seconds.
```

timer overflow:<br>
on a 32 bit system the overflow of the timer is estimated to be about 68 years of uptime. on 64 but systems it is about 292 billion years.
