#include <stdio.h>
#include <unistd.h>
#include <signal.h>

void handler(int sig)
{
    printf("Job %d caught SIGTERM, cleaning up...\n", getpid());
    _exit(0);
}

int main()
{
    signal(SIGTERM, handler);
    printf("Job PID %d running...\n", getpid());
    while (1)
        sleep(1);
}