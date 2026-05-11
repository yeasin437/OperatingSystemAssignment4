```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_REQUESTS 1000
#define MAX_CYLINDER 9999

// Function for FCFS
int fcfs(int requests[], int head)
{
    int total = 0;

    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        total = total + abs(head - requests[i]);

        // move head to current request
        head = requests[i];
    }

    return total;
}

// Function for SCAN
int scan(int requests[], int head)
{
    int total = 0;
    int temp[MAX_REQUESTS];

    // copy requests into another array
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        temp[i] = requests[i];
    }

    // sort array
    for (int i = 0; i < MAX_REQUESTS - 1; i++)
    {
        for (int j = i + 1; j < MAX_REQUESTS; j++)
        {
            if (temp[i] > temp[j])
            {
                int swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    int current = head;

    // service requests larger than head
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        if (temp[i] >= head)
        {
            total = total + abs(current - temp[i]);
            current = temp[i];
        }
    }

    // move to end
    total = total + abs(current - MAX_CYLINDER);
    current = MAX_CYLINDER;

    // service smaller requests while moving back
    for (int i = MAX_REQUESTS - 1; i >= 0; i--)
    {
        if (temp[i] < head)
        {
            total = total + abs(current - temp[i]);
            current = temp[i];
        }
    }

    return total;
}

// Function for C-SCAN
int cscan(int requests[], int head)
{
    int total = 0;
    int temp[MAX_REQUESTS];

    // copy array
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        temp[i] = requests[i];
    }

    // sort array
    for (int i = 0; i < MAX_REQUESTS - 1; i++)
    {
        for (int j = i + 1; j < MAX_REQUESTS; j++)
        {
            if (temp[i] > temp[j])
            {
                int swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    int current = head;

    // move toward larger requests
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        if (temp[i] >= head)
        {
            total = total + abs(current - temp[i]);
            current = temp[i];
        }
    }

    // move to end
    total = total + abs(current - MAX_CYLINDER);

    // jump to beginning
    total = total + MAX_CYLINDER;

    current = 0;

    // continue servicing smaller requests
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        if (temp[i] < head)
        {
            total = total + abs(current - temp[i]);
            current = temp[i];
        }
    }

    return total;
}

int main(int argc, char *argv[])
{
    // check command line argument
    if (argc != 2)
    {
        printf("Usage: %s head_position\n", argv[0]);
        return 1;
    }

    int head = atoi(argv[1]);

    // check valid range
    if (head < 0 || head > MAX_CYLINDER)
    {
        printf("Head position must be between 0 and 9999\n");
        return 1;
    }

    int requests[MAX_REQUESTS];

    // random number seed
    srand(time(NULL));

    // generate random requests
    for (int i = 0; i < MAX_REQUESTS; i++)
    {
        requests[i] = rand() % 10000;
    }

    // call algorithms
    int fcfs_total = fcfs(requests, head);
    int scan_total = scan(requests, head);
    int cscan_total = cscan(requests, head);

    // print result table
    printf("\nInitial Head Position: %d\n", head);

    printf("\n----------------------------------\n");
    printf("Algorithm\tTotal Movement\n");
    printf("----------------------------------\n");

    printf("FCFS\t\t%d\n", fcfs_total);
    printf("SCAN\t\t%d\n", scan_total);
    printf("C-SCAN\t\t%d\n", cscan_total);

    printf("----------------------------------\n");

    return 0;
}
```
