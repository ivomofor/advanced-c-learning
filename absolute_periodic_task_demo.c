#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <string.h>

#define PERIOD_NS INT64_C(100000000)
#define SIMULATED_WORK_NS INT64_C(120000000)
#define NUMBER_OF_EXECUTIONS 10U

static int64_t timespec_to_ns(const struct timespec *time)
{
    return ((int64_t)time->tv_sec * INT64_C(1000000000)) +
           (int64_t)time->tv_nsec;
}

int main(void)
{
    struct timespec start_time;
    struct timespec deadline;
    struct timespec actual_time;
    struct timespec completion_time;

    const struct timespec simulated_work = {
        .tv_sec = 0,
        .tv_nsec = 120000000L
    };

    printf("PERIODIC TASK DEADLINE MONITORING\n");
    printf("=================================\n");
    printf("Task period: 100 ms\n");
    printf("Task execution time: %.3f ms\n\n",
           (double)SIMULATED_WORK_NS / 1000000.0);

    if (clock_gettime(CLOCK_MONOTONIC, &start_time) != 0)
    {
        perror("clock_gettime");
        return 1;
    }

    deadline = start_time;

    for (uint32_t iteration = 1U;
         iteration <= NUMBER_OF_EXECUTIONS;
         iteration++)
    {
        deadline.tv_nsec += 100000000L;

        if (deadline.tv_nsec >= 1000000000L)
        {
            deadline.tv_sec++;
            deadline.tv_nsec -= 1000000000L;
        }

        int result = clock_nanosleep(
            CLOCK_MONOTONIC,
            TIMER_ABSTIME,
            &deadline,
            NULL
        );

        if (result != 0)
        {
            fprintf(stderr,
                    "clock_nanosleep: %s\n",
                    strerror(result));
            return 1;
        }

        if (clock_gettime(CLOCK_MONOTONIC, &actual_time) != 0)
        {
            perror("clock_gettime");
            return 1;
        }

        int64_t scheduled_ns = timespec_to_ns(&deadline);
        int64_t actual_ns = timespec_to_ns(&actual_time);

        /*
         * The completion deadline is one period
         * after the scheduled task start.
         */
        int64_t task_deadline_ns = scheduled_ns + PERIOD_NS;

        /*
         * Simulate task execution.
         */
        if (nanosleep(&simulated_work, NULL) != 0)
        {
            perror("nanosleep");
            return 1;
        }

        if (clock_gettime(CLOCK_MONOTONIC, &completion_time) != 0)
        {
            perror("clock_gettime");
            return 1;
        }

        int64_t completion_ns = timespec_to_ns(&completion_time);

        int64_t start_lateness_ns = actual_ns - scheduled_ns;
        int64_t completion_lateness_ns =
            completion_ns - task_deadline_ns;

        printf("Execution %u\n", iteration);

        printf("  Scheduled start: %.3f ms\n",
               (double)(scheduled_ns -
                        timespec_to_ns(&start_time)) / 1000000.0);

        printf("  Actual start:    %.3f ms\n",
               (double)(actual_ns -
                        timespec_to_ns(&start_time)) / 1000000.0);

        printf("  Start lateness:  %.3f ms\n",
               (double)start_lateness_ns / 1000000.0);

        printf("  Completion:      %.3f ms\n",
               (double)(completion_ns -
                        timespec_to_ns(&start_time)) / 1000000.0);

        printf("  Deadline:        %.3f ms\n",
               (double)(task_deadline_ns -
                        timespec_to_ns(&start_time)) / 1000000.0);

        printf("  Completion lateness: %.3f ms\n",
               (double)completion_lateness_ns / 1000000.0);

        if (completion_lateness_ns > 0)
        {
            printf("  STATUS: DEADLINE MISSED\n\n");
        }
        else
        {
            printf("  STATUS: DEADLINE MET\n\n");
        }
    }

    printf("Deadline monitoring demonstration complete.\n");

    return 0;
}