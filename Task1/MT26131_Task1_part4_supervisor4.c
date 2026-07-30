#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t p1 = fork();
    if (p1 == 0)
        execl("./job_signal", "job_signal", NULL);

    printf("Supervisor launched Job1 PID %d\n", p1);

    int status;
    waitpid(p1, &status, 0);

    if (WIFSIGNALED(status))
        printf("Job1 killed by signal %d\n", WTERMSIG(status));
    else if (WIFEXITED(status))
        printf("Job1 exited normally, code %d\n", WEXITSTATUS(status));
    return 0;
}
