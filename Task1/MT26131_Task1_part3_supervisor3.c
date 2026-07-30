#include <stdio.h>
#include <unistd.h>

int main()
{
    pid_t p1 = fork();
    if (p1 == 0)
        execl("/bin/sleep", "sleep", "5", NULL);

    pid_t p2 = fork();
    if (p2 == 0)
        execl("/bin/ls", "ls", "-l", NULL);

    printf("Supervisor PID %d alive, not reaping children\n", getpid());
    sleep(30); // parent alive, never calls wait()
    return 0;
}