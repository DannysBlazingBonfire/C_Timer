#ifndef TIMER_H
#define TIMER_H

#include <time.h>

/*
Description: A Timer library to be used when measuring elapsed time between two timestamps. To be used when
benchmarking (measuring time of execution) or to be used in realtime-applications such as games to calculate framerate
and adding DeltaTime calculations per frame. Sets errno values for errors
*/

typedef struct Timer
{
    time_t start_sec;
    time_t end_sec;
    long start_nano_sec;
    long end_nano_sec;
} Timer;

typedef enum Postfix
{
    MS = 1U,
    SEC,
    NANO,
} Postfix;

// Starts the `timer`. Returns `-1` if failed.
int timer_start(Timer *p_timer);
// Stops the `timer`. Returns `-1` if failed.
int timer_stop(Timer *p_timer);
/*
Returns: Elapsed time from `timer` (start to stop) with chosen `postfix` or a negative value if an error occurs.
`Seconds` will be truncated to a whole number.
*/
double timer_get_elapsed_time(const Timer *p_timer, const Postfix pf);
/*
Returns: Elapsed time from `timer` (start to stop) in seconds (as a fraction). Returns a negative value upon error.
Note: Recommended use in realtime-critical applications like games (deltaTime / frame) as this function skips an
internal function call used in `timer_get_elapsed_time()` to handle `postfix`.
*/
double timer_get_elapsed_sec_raw(const Timer *p_timer);
/*
Returns: Elapsed time from `timer` (start to stop) in milliseconds. Returns a negative value upon error.
Note: Recommended use in realtime-critical applications like games (deltaTime / frame) as this function skips an
internal function call used in `timer_get_elapsed_time()` to handle `postfix`.
*/
double timer_get_elapsed_ms_raw(const Timer *p_timer);
// Prints elapsed time from `timer` start to stop with chosen postfix. Returns `-1` if failed.
int timer_print(const Timer *p_timer, const Postfix pf);

#endif
