
#include <stdio.h>

#define P 3
#define R 4

int checkSafe(int avail[], int alloc[P][R],
              int need[P][R], int safeSeq[])
{
    int work[R];
    int finish[P] = {0};
    int count = 0;

    for(int i = 0; i < R; i++)
        work[i] = avail[i];

    while(count < P)
    {
        int found = 0;

        for(int i = 0; i < P; i++)
        {
            if(finish[i] == 0)
            {
                int j;

                for(j = 0; j < R; j++)
                {
                    if(need[i][j] > work[j])
                        break;
                }

                if(j == R)
                {
                    for(int k = 0; k < R; k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0)
            return 0;
    }

    return 1;
}

void printSafeSequence(int seq[])
{
    printf("Safe Sequence: ");

    for(int i = 0; i < P; i++)
        printf("P%d ", seq[i]);

    printf("\n");
}

void resourceRequest(int process, int request[],
                     int avail[], int alloc[P][R],
                     int need[P][R])
{
    int safeSeq[P];

    printf("\nResource Request by P%d\n", process);

    // Check request <= Need
    for(int i = 0; i < R; i++)
    {
        if(request[i] > need[process][i])
        {
            printf("Request exceeds maximum need.\n");
            return;
        }
    }

    // Check request <= Available
    for(int i = 0; i < R; i++)
    {
        if(request[i] > avail[i])
        {
            printf("Resources not available. Request denied.\n");
            return;
        }
    }

    // Temporarily allocate resources
    for(int i = 0; i < R; i++)
    {
        avail[i] -= request[i];
        alloc[process][i] += request[i];
        need[process][i] -= request[i];
    }

    // Check safety
    if(checkSafe(avail, alloc, need, safeSeq))
    {
        printf("Request Granted.\n");
        printSafeSequence(safeSeq);
    }
    else
    {
        // Rollback allocation
        for(int i = 0; i < R; i++)
        {
            avail[i] += request[i];
            alloc[process][i] -= request[i];
            need[process][i] += request[i];
        }

        printf("Request Denied. System becomes unsafe.\n");
    }
}

int main()
{
    int alloc[P][R] = {
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 1, 1, 0}
    };

    int max[P][R] = {
        {3, 2, 1, 1},
        {1, 2, 2, 2},
        {2, 2, 2, 1}
    };

    int need[P][R];
    int safeSeq[P];

    int avail[R] = {2, 2, 2, 2};

    int request[R] = {1, 0, 0, 0};

    // Calculate Need = MAX - Allocation
    for(int i = 0; i < P; i++)
    {
        for(int j = 0; j < R; j++)
        {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    printf("BANKER'S ALGORITHM\n");

    printf("\nNeed Matrix:\n");

    for(int i = 0; i < P; i++)
    {
        for(int j = 0; j < R; j++)
            printf("%d ", need[i][j]);

        printf("\n");
    }

    // CASE 1: Safe State
    printf("\n--- CASE 1: SAFE STATE ---\n");

    if(checkSafe(avail, alloc, need, safeSeq))
    {
        printf("System is in a SAFE state.\n");
        printSafeSequence(safeSeq);
    }
    else
    {
        printf("System is in an UNSAFE state.\n");
    }

    // Resource request by P0
    resourceRequest(0, request, avail, alloc, need);

    // CASE 2: Unsafe State
    printf("\n--- CASE 2: UNSAFE STATE ---\n");

    int avail2[R] = {0, 0, 0, 0};

    if(checkSafe(avail2, alloc, need, safeSeq))
    {
        printf("System is in a SAFE state.\n");
        printSafeSequence(safeSeq);
    }
    else
    {
        printf("System is in an UNSAFE state.\n");
        printf("No safe sequence exists.\n");
    }

    return 0;
}
