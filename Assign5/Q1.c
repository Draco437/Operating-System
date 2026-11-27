
#include <stdio.h>
#include <unistd.h>

int main()
{
    pid_t pid;

    pid = fork();

    if(pid < 0)
    {
        printf("Fork failed");
    }
    else if(pid == 0)
    {
        printf("Child Process\n");
        printf("PID = %d\n", getpid());
        printf("PPID = %d\n", getppid());
    }
    else
    {
        printf("Parent Process\n");
        printf("PID = %d\n", getpid());
        printf("PPID = %d\n", getppid());
    }

    return 0;
}
