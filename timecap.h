/*
time capture header for collecting runtime data
you are ment to use a timer as a single timer, like using a stop watch.

TODO: maybe add a calibration that calculates the runtime of the start and stop functions itself
        on the development system, it measuers from 20-80ns.
*/


#ifndef TIMECAP_H
#define TIMECAP_H


// defining timers with ns resolution for different platforms
#if defined(__APPLE__)
    #define BENCH_CLOCK CLOCK_UPTIME_RAW
#elif defined(__linux__) && defined(CLOCK_MONOTONIC_RAW)
    #define BENCH_CLOCK CLOCK_MONOTONIC_RAW
#else
    #define BENCH_CLOCK CLOCK_MONOTONIC
#endif



#include <time.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct timespec timespec;

// function prototypes
int startTimer(timespec *ts);
int endTimer(timespec *ts);
timespec timerDiff(timespec start, timespec finish);
void timerDiv(timespec *timer, int divisor);
double printTimer(timespec *timer);

timespec *timer = malloc(sizeof(timespec));

int startTimer(timespec *ts)
{
    // error handling
    if(ts == NULL)
    {
        // printf("error starting timer: Timer is NULL\n");
        return -1;
    }
    // record the start time
    clock_gettime(BENCH_CLOCK, ts);
    return 0;
}


// modifies the incoming timespec to be have the final runtime
int endTimer(timespec *ts)
{
    if(timer == NULL){return -1;}

    timespec start = *ts;
    clock_gettime(BENCH_CLOCK, ts);

    // set the finishing time
    *ts = timerDiff(start, *ts);

    return 0;
}

/* returns a timer representing the time elapsed since the start */
timespec timerDiff(timespec start, timespec finish)
{
    // initialize the difference timer to 0;
    timespec ret;
    ret.tv_sec = 0; 
    ret.tv_nsec = 0;


    ret.tv_sec = finish.tv_sec - start.tv_sec;
    ret.tv_nsec = finish.tv_nsec - start.tv_nsec;

    // carry for the subtraction
    if (ret.tv_nsec < 0) {
        ret.tv_sec -= 1;
        ret.tv_nsec += 1000000000L;
    }

    return ret;
}

void timerDiv(timespec *timer, int divisor)
{
    timer->tv_sec /= divisor;
    timer->tv_nsec /= divisor;
}

/* returns a double represensting the number of seconds passed*/
double printTimer(timespec *timer)
{
    if(timer == NULL){return -1.0};

    printf("Time Elapsed: %lld.%09ld s ", (long long)timer->tv_sec, timer->tv_nsec);

    if (timer->tv_sec == 0 && timer->tv_nsec < 1000L) // < 1 us (0 - 999 ns)
    {
        printf("(%ld ns)\n", timer->tv_nsec);
    }
    else if (timer->tv_sec == 0 && timer->tv_nsec < 1000000L) // < 1 ms (1.000 - 999.999 us)
    {
        printf("(%.3f us)\n", timer->tv_nsec / 1e3);
    }
    else if (timer->tv_sec < 10) // 1 ms to 9.999 s (1.000 - 9999.999 ms)
    {
        printf("(%.3f ms)\n", (timer->tv_sec * 1000.0) + (timer->tv_nsec / 1e6));
    }
    else // >= 10 s (10.000+ s)
    {
        printf("(%.3f s)\n", timer->tv_sec + (timer->tv_nsec / 1e9));
    }

    return (double)timer->tv_sec + ((double)timer->tv_nsec / 1e9);
}




#endif // TIMECAP_H
