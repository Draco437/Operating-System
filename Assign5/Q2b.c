
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t pid = fork();

    if(pid == 0)
    {
        printf("Child Process Exiting\n");
        return 0;
    }
    else
    {
        printf("Parent Sleeping\n");
        sleep(20);

        wait(NULL);
        printf("Child Process Reaped\n");
    }

    return 0;
}
