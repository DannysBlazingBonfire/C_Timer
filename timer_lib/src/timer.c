#include "timer.h"
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <stdint.h>
#include <math.h>

// Macros
#define SEC_TO_MILLISEC_MULTIPLIER 1000.0L
#define SEC_TO_NANOSEC_MULTIPLIER 1000000000.0L
#define NANOSEC_TO_MILLISEC_DIVISOR 1000000.0L
#define NANOSEC_TO_SEC_DIVISOR 1000000000.0L

// Helper-Function

static double get_postfix_delta_time(const Timer *p_timer, const Postfix pf)
{
    double delta_time = 0.0;

    switch(pf) {
        case SEC:
        delta_time = (
            ((double)(p_timer->end_sec - p_timer->start_sec)) +
            (((double)(p_timer->end_nano_sec - p_timer->start_nano_sec)) / NANOSEC_TO_SEC_DIVISOR)
        );
        delta_time = floor(delta_time);
        break;

        case MS:
        delta_time = (
            (((double)(p_timer->end_sec - p_timer->start_sec)) * SEC_TO_MILLISEC_MULTIPLIER) +
            (((double)(p_timer->end_nano_sec - p_timer->start_nano_sec)) / NANOSEC_TO_MILLISEC_DIVISOR)
        );
        break;

        case NANO:
        delta_time = (
            (((double)(p_timer->end_sec - p_timer->start_sec)) * SEC_TO_NANOSEC_MULTIPLIER) +
            (((double)(p_timer->end_nano_sec - p_timer->start_nano_sec)))
        );
        break;

        default:
        break;
    }

    return delta_time;
}

// Timer functions

int timer_start(Timer *p_timer)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1;
    }

    struct timespec ts;
    if(clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        perror("Timer Failed");
        return -1;
    }

    p_timer->start_sec = ts.tv_sec;
    p_timer->start_nano_sec= ts.tv_nsec;

    return 0;
}

int timer_stop(Timer *p_timer)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1;
    }

    struct timespec ts;
    if(clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        perror("Timer Failed");
        return -1;
    }

    p_timer->end_sec = ts.tv_sec;
    p_timer->end_nano_sec = ts.tv_nsec;

    return 0;
}

double timer_get_elapsed_time(const Timer *p_timer, const Postfix pf)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1.0;
    }

    double delta_time = get_postfix_delta_time(p_timer, pf);

    return delta_time;
}

double timer_get_elapsed_sec_raw(const Timer *p_timer)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1.0;
    }

    double delta_time = (
        (((double)(p_timer->end_sec - p_timer->start_sec))) +
        (((double)(p_timer->end_nano_sec - p_timer->start_nano_sec)) / NANOSEC_TO_SEC_DIVISOR)
    );

    return delta_time;
}

double timer_get_elapsed_ms_raw(const Timer *p_timer)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1.0;
    }

    double delta_time = (
        (((double)(p_timer->end_sec - p_timer->start_sec)) * SEC_TO_MILLISEC_MULTIPLIER) +
        (((double)(p_timer->end_nano_sec - p_timer->start_nano_sec)) / NANOSEC_TO_MILLISEC_DIVISOR)
    );

    return delta_time;
}

int timer_print(const Timer *p_timer, const Postfix pf)
{
    if(p_timer == NULL) {
        errno = EINVAL;
        perror("Input was NULL");
        return -1;
    }

    double delta_time = 0.0;

    const char *postfix[] = {"sec", "ms", "ns"};

    uint8_t postfix_pick = 0;
    if(pf == SEC) {postfix_pick = 0;}
    else if (pf == MS) {postfix_pick = 1;}
    else if (pf == NANO) {postfix_pick = 2;}
    else {}

    delta_time = get_postfix_delta_time(p_timer, pf);

    if(fprintf(stdout, "Elapsed time: %.0f%s\n", delta_time, postfix[postfix_pick]) < 0) {
        perror("Print error");
    }
    if(fflush(stdout) != 0) {
        perror("Flush error");
        return -1;
    }
}
