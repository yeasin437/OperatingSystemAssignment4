#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Total number of disk requests
#define REQUEST_COUNT 1000

// Disk cylinders go from 0 to 9999
#define DISK_SIZE 9999

/*
    This function sorts the requests from smallest to largest.
*/
void sortArray(int arr[])
{
    for (int i = 0; i < REQUEST_COUNT - 1; i++)
    {
        for (int j = i + 1; j < REQUEST_COUNT; j++)
        {
            if (arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

/*
    FCFS = First Come First Serve

    Requests are serviced in the same order
    they were generated.
*/
int fcfs(int requests[], int startHead)
{
    int totalMovement = 0;

    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        // Add distance between current head and next request
        totalMovement += abs(startHead - requests[i]);

        // Move head to the new position
        startHead = requests[i];
    }

    return totalMovement;
}

/*
    SCAN algorithm

    The disk head moves toward larger cylinders first.
    After reaching the end, it reverses direction.
*/
int scan(int requests[], int startHead)
{
    int totalMovement = 0;
    int sortedRequests[REQUEST_COUNT];

    // Copy original requests
    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        sortedRequests[i] = requests[i];
    }

    // Sort requests
    sortArray(sortedRequests);

    int currentHead = startHead;

    // Service larger requests first
    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        if (sortedRequests[i] >= startHead)
        {
            totalMovement += abs(currentHead - sortedRequests[i]);
            currentHead = sortedRequests[i];
        }
    }

    // Move to the last cylinder
    totalMovement += abs(currentHead - DISK_SIZE);
    currentHead = DISK_SIZE;

    // Service smaller requests while moving backward
    for (int i = REQUEST_COUNT - 1; i >= 0; i--)
    {
        if (sortedRequests[i] < startHead)
        {
            totalMovement += abs(currentHead - sortedRequests[i]);
            currentHead = sortedRequests[i];
        }
    }

    return totalMovement;
}

/*
    C-SCAN algorithm

    The head moves in one direction only.
    After reaching the end, it jumps back to 0.
*/
int cscan(int requests[], int startHead)
{
    int totalMovement = 0;
    int sortedRequests[REQUEST_COUNT];

    // Copy original requests
    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        sortedRequests[i] = requests[i];
    }

    // Sort requests
    sortArray(sortedRequests);

    int currentHead = startHead;

    // Service larger requests first
    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        if (sortedRequests[i] >= startHead)
        {
            totalMovement += abs(currentHead - sortedRequests[i]);
            currentHead = sortedRequests[i];
        }
    }

    // Move to the end of disk
    totalMovement += abs(currentHead - DISK_SIZE);

    // Jump back to cylinder 0
    totalMovement += DISK_SIZE;
    currentHead = 0;

    // Continue servicing smaller requests
    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        if (sortedRequests[i] < startHead)
        {
            totalMovement += abs(currentHead - sortedRequests[i]);
            currentHead = sortedRequests[i];
        }
    }

    return totalMovement;
}

int main(int argc, char *argv[])
{
    /*
        The program expects one command-line argument.

        Example:
        ./disk 5000
    */
    if (argc != 2)
    {
        printf("Usage: %s head_position\n", argv[0]);
        return 1;
    }

    int headPosition = atoi(argv[1]);

    // Make sure head position is valid
    if (headPosition < 0 || headPosition > DISK_SIZE)
    {
        printf("Head position must be between 0 and 9999\n");
        return 1;
    }

    int requests[REQUEST_COUNT];

    // Generate random numbers
    srand(time(NULL));

    for (int i = 0; i < REQUEST_COUNT; i++)
    {
        requests[i] = rand() % 10000;
    }

    // Run all algorithms
    int fcfsResult = fcfs(requests, headPosition);
    int scanResult = scan(requests, headPosition);
    int cscanResult = cscan(requests, headPosition);

    // Print results
    printf("\nInitial Head Position: %d\n", headPosition);

    printf("\n----------------------------------\n");
    printf("Algorithm\tTotal Movement\n");
    printf("----------------------------------\n");

    printf("FCFS\t\t%d\n", fcfsResult);
    printf("SCAN\t\t%d\n", scanResult);
    printf("C-SCAN\t\t%d\n", cscanResult);

    printf("----------------------------------\n");

    return 0;
}
