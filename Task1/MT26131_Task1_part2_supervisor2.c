#include <stdio.h>
#include <unistd.h>

int main()
{
    pid_t p1 = fork();
    if (p1 == 0)
        execl("/bin/sleep", "sleep", "20", NULL);

    pid_t p2 = fork();
    if (p2 == 0)
        execl("/bin/ls", "ls", "-l", NULL);

    printf("Supervisor exiting now. Job1=%d Job2=%d\n", p1, p2);
    return 0; // no waitpid — parent dies immediately
}