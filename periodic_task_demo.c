#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <time.h>

int main(void)
{
    struct timespec start_time;
    struct timespec end_time;

    printf("REAL-TIME TASK TIMING DEMONSTRATION\n");
    printf("===================================\n");

    /*
     * Capture the starting timestamp.
     */
    if (clock_gettime(CLOCK_MONOTONIC, &start_time) != 0)
    {
        perror("clock_gettime");
        return 1;
    }

    /*
     * Simulate some application work.
     */
    volatile uint64_t counter = 0U;

    for (uint64_t i = 0U; i < UINT64_C(10000000); i++)
    {
        counter++;
    }

    /*
     * Capture the ending timestamp.
     */
    if (clock_gettime(CLOCK_MONOTONIC, &end_time) != 0)
    {
        perror("clock_gettime");
        return 1;
    }

    /*
     * Calculate elapsed time in nanoseconds.
     */
    int64_t start_ns =
        ((int64_t)start_time.tv_sec * INT64_C(1000000000)) +
        (int64_t)start_time.tv_nsec;

    int64_t end_ns =
        ((int64_t)end_time.tv_sec * INT64_C(1000000000)) +
        (int64_t)end_time.tv_nsec;

    int64_t elapsed_ns = end_ns - start_ns;

    printf("\nTIMING RESULTS\n");
    printf("---------------\n");

    printf("Counter: %llu\n",
           (unsigned long long)counter);

    printf("Elapsed time: %lld nanoseconds\n",
           (long long)elapsed_ns);

    printf("Elapsed time: %.3f milliseconds\n",
           (double)elapsed_ns / 1000000.0);

    return 0;
}
