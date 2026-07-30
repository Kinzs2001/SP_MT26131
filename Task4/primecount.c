#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define UPPER_LIMIT 100000000UL

typedef struct
{
    long start;
    long end;
    long count;
} ThreadArg;

int is_prime(long n)
{
    if (n < 2)
        return 0;
    for (long i = 2; i <= (long)sqrt((double)n); i++)
        if (n % i == 0)
            return 0;
    return 1;
}

void *worker(void *arg)
{
    ThreadArg *t = (ThreadArg *)arg;
    long local_count = 0;
    for (long i = t->start; i < t->end; i++)
        if (is_prime(i))
            local_count++;
    t->count = local_count;
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <num_threads>\n", argv[0]);
        return 1;
    }
    int num_threads = atoi(argv[1]);

    pthread_t threads[num_threads];
    ThreadArg args[num_threads];

    long range = UPPER_LIMIT / num_threads;

    for (int i = 0; i < num_threads; i++)
    {
        args[i].start = i * range;
        args[i].end = (i == num_threads - 1) ? UPPER_LIMIT : (i + 1) * range;
        args[i].count = 0;
        pthread_create(&threads[i], NULL, worker, &args[i]);
    }

    long total = 0;
    for (int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
        total += args[i].count;
    }

    printf("Total primes below %lu: %ld\n", (unsigned long)UPPER_LIMIT, total);
    return 0;
}