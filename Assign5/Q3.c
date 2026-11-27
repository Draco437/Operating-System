
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    if(argc != 3)
    {
        printf("Enter two numbers\n");
        return 1;
    }

    int a = atoi(argv[1]);
    int b = atoi(argv[2]);

    if(a < 0 || a >= 50 || b < 0 || b >= 50)
    {
        printf("Numbers must be between 0 and 49\n");
        return 1;
    }

    pid_t pid = fork();

    if(pid == 0)
    {
        int sum = a + b;
        exit(sum);
    }
    else
    {
        int status;
        wait(&status);

        if(WIFEXITED(status))
        {
            printf("Sum = %d\n", WEXITSTATUS(status));
        }
    }

    return 0;
}
