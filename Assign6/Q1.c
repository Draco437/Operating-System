
#include <stdio.h>

#define MAX 100
#define MAX_SEG 100000

struct Process
{
    int pid, at, bt, priority;
    int ct, wt, tat, rem;
};

struct Segment
{
    int pid;
    int start, end;
};

struct Process p[MAX];
struct Segment g[MAX_SEG];

int n, count = 0;

void addSegment(int pid, int start, int end)
{
    g[count].pid = pid;
    g[count].start = start;
    g[count].end = end;
    count++;
}

void display()
{
    float avgWT = 0, avgTAT = 0;

    printf("\nGantt Chart:\n");

    for(int i = 0; i < count; i++)
    {
        if(g[i].pid == -1)
            printf("| IDLE ");
        else
            printf("| P%d ", g[i].pid);
    }
    printf("|\n");

    printf("\nProcess\tAT\tBT\tPriority\tWT\tTAT\n");

    for(int i = 0; i < n; i++)
    {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
        p[i].pid, p[i].at, p[i].bt,
        p[i].priority, p[i].wt, p[i].tat);

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f\n", avgWT/n);
    printf("Average Turnaround Time = %.2f\n", avgTAT/n);
}

void FCFS()
{
    int done[MAX] = {0};
    int time = 0;

    count = 0;

    for(int k = 0; k < n; k++)
    {
        int idx = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i])
            {
                if(idx == -1 || p[i].at < p[idx].at)
                    idx = i;
            }
        }

        if(time < p[idx].at)
        {
            addSegment(-1, time, p[idx].at);
            time = p[idx].at;
        }

        int start = time;
        time += p[idx].bt;

        p[idx].ct = time;
        done[idx] = 1;

        addSegment(p[idx].pid, start, time);
    }
}

void SJF()
{
    int done[MAX] = {0};
    int time = 0;

    count = 0;

    for(int k = 0; k < n; k++)
    {
        int idx = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && p[i].at <= time)
            {
                if(idx == -1 || p[i].bt < p[idx].bt)
                    idx = i;
            }
        }

        if(idx == -1)
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!done[i])
                {
                    if(next == -1 || p[i].at < p[next].at)
                        next = i;
                }
            }

            addSegment(-1, time, p[next].at);
            time = p[next].at;
            k--;
            continue;
        }

        int start = time;
        time += p[idx].bt;

        p[idx].ct = time;
        done[idx] = 1;

        addSegment(p[idx].pid, start, time);
    }
}

void Priority()
{
    int done[MAX] = {0};
    int time = 0;

    count = 0;

    for(int k = 0; k < n; k++)
    {
        int idx = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && p[i].at <= time)
            {
                if(idx == -1 || p[i].priority < p[idx].priority)
                    idx = i;
            }
        }

        if(idx == -1)
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!done[i])
                {
                    if(next == -1 || p[i].at < p[next].at)
                        next = i;
                }
            }

            addSegment(-1, time, p[next].at);
            time = p[next].at;
            k--;
            continue;
        }

        int start = time;
        time += p[idx].bt;

        p[idx].ct = time;
        done[idx] = 1;

        addSegment(p[idx].pid, start, time);
    }
}

void RoundRobin()
{
    int queue[MAX_SEG];
    int front = 0, rear = 0;
    int time = 0, completed = 0;
    int quantum;

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    if(quantum <= 0)
    {
        printf("Invalid Time Quantum\n");
        return;
    }

    count = 0;

    for(int i = 0; i < n; i++)
        p[i].rem = p[i].bt;

    int added[MAX] = {0};

    while(completed < n)
    {
        for(int i = 0; i < n; i++)
        {
            if(!added[i] && p[i].at <= time)
            {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if(front == rear)
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!added[i])
                {
                    if(next == -1 || p[i].at < p[next].at)
                        next = i;
                }
            }

            addSegment(-1, time, p[next].at);
            time = p[next].at;
            continue;
        }

        int idx = queue[front++];

        int start = time;
        int run;

        if(p[idx].rem > quantum)
            run = quantum;
        else
            run = p[idx].rem;

        time += run;
        p[idx].rem -= run;

        addSegment(p[idx].pid, start, time);

        for(int i = 0; i < n; i++)
        {
            if(!added[i] && p[i].at <= time)
            {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if(p[idx].rem > 0)
        {
            queue[rear++] = idx;
        }
        else
        {
            p[idx].ct = time;
            completed++;
        }
    }
}

int main()
{
    int choice;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if(n <= 0 || n > MAX)
    {
        printf("Invalid number of processes\n");
        return 1;
    }

    printf("\nProcess\tArrival Time\tBurst Time\tPriority\n");

    for(int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        printf("P%d\t", i + 1);
        scanf("%d %d %d",
        &p[i].at, &p[i].bt, &p[i].priority);

        if(p[i].at < 0 || p[i].bt <= 0 || p[i].priority < 0)
        {
            printf("Invalid process details\n");
            return 1;
        }
    }

    printf("\nCPU Scheduling Algorithms\n");
    printf("1. FCFS\n");
    printf("2. Shortest Job First\n");
    printf("3. Priority Scheduling\n");
    printf("4. Round Robin\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            FCFS();
            break;

        case 2:
            SJF();
            break;

        case 3:
            Priority();
            break;

        case 4:
            RoundRobin();
            break;

        default:
            printf("Invalid Choice\n");
            return 1;
    }

    display();

    return 0;
}
