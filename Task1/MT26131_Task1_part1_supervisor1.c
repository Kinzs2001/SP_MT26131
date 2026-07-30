#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t p1 = fork();
    if (p1 == 0)
        execl("/bin/sleep", "sleep", "20", NULL);

    pid_t p2 = fork();
    if (p2 == 0)
        execl("/bin/ls", "ls", "-l", NULL);

    printf("Supervisor PID %d launched Job1=%d, Job2=%d\n", getpid(), p1, p2);

    int s1, s2;
    waitpid(p1, &s1, 0);
    waitpid(p2, &s2, 0);

    printf("=== Execution Summary ===\n");
    printf("Job1 exit code: %d\n", WEXITSTATUS(s1));
    printf("Job2 exit code: %d\n", WEXITSTATUS(s2));
    return 0;
}