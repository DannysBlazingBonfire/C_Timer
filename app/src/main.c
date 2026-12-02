#include "timer.h"
#include <math.h>

int main() {
    Timer timer;
    (void)timer_start(&timer);

    volatile double result = 0.0;

    for (long i = 1; i < 100000000; i++) {
        result += sin(i) * cos(i) + sqrt(i) * log(i + 1);
    }

    (void)timer_stop(&timer);

    (void)timer_print(&timer, SEC);
    (void)timer_print(&timer, MS);
    (void)timer_print(&timer, NANO);

    return 0;
}
