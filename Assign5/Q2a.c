
#include <stdio.h>
#include <unistd.h>

int main()
{
    pid_t pid = fork();

    if(pid == 0)
    {
        printf("Child Process\n");
        printf("Before sleep PPID = %d\n", getppid());

        sleep(5);

        printf("After sleep PPID = %d\n", getppid());
    }
    else
    {
        printf("Parent Process Exiting\n");
    }

    return 0;
}
