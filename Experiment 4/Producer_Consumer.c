#include <stdio.h>
#include <windows.h>

#define BUFFER_SIZE 5
#define ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

HANDLE empty;
HANDLE full;
HANDLE mutex;

DWORD WINAPI producer(LPVOID arg)
{
    int item;

    for (item = 1; item <= ITEMS; item++)
    {
        // Wait for an empty space
        WaitForSingleObject(empty, INFINITE);

        // Enter critical section0
        
        WaitForSingleObject(mutex, INFINITE);

        buffer[in] = item;
        printf("Produced: %d\n", item);

        in = (in + 1) % BUFFER_SIZE;

        // Leave critical section
        ReleaseMutex(mutex);

        // Signal that an item is available
        ReleaseSemaphore(full, 1, NULL);

        Sleep(100);
    }

    return 0;
}

DWORD WINAPI consumer(LPVOID arg)
{
    int item;
    int i;

    for (i = 1; i <= ITEMS; i++)
    {
        // Wait for an available item
        WaitForSingleObject(full, INFINITE);

        // Enter critical section
        WaitForSingleObject(mutex, INFINITE);

        item = buffer[out];
        printf("Consumed: %d\n", item);

        out = (out + 1) % BUFFER_SIZE;

        // Leave critical section
        ReleaseMutex(mutex);

        // Signal that an empty space is available
        ReleaseSemaphore(empty, 1, NULL);

        Sleep(150);
    }

    return 0;
}

int main()
{
    HANDLE producerThread;
    HANDLE consumerThread;

    // Create semaphores
    empty = CreateSemaphore(
        NULL,
        BUFFER_SIZE,
        BUFFER_SIZE,
        NULL
    );

    full = CreateSemaphore(
        NULL,
        0,
        BUFFER_SIZE,
        NULL
    );

    // Create mutex
    mutex = CreateMutex(
        NULL,
        FALSE,
        NULL
    );

    printf("Producer-Consumer Problem using Semaphore\n\n");

    // Create threads
    producerThread = CreateThread(
        NULL,
        0,
        producer,
        NULL,
        0,
        NULL
    );

    consumerThread = CreateThread(
        NULL,
        0,
        consumer,
        NULL,
        0,
        NULL
    );

    // Wait for both threads
    WaitForSingleObject(producerThread, INFINITE);
    WaitForSingleObject(consumerThread, INFINITE);

    // Close handles
    CloseHandle(producerThread);
    CloseHandle(consumerThread);
    CloseHandle(empty);
    CloseHandle(full);
    CloseHandle(mutex);

    printf("\nProducer-Consumer execution completed.\n");

    return 0;
}