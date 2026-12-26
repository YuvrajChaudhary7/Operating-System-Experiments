#include <stdio.h>
#include <windows.h>

#define N 5

HANDLE chopstick[N];

DWORD WINAPI philosopher(LPVOID num)
{
    int id = *(int *)num;

    printf("Philosopher %d is thinking.\n", id);

    // Pick up left chopstick
    WaitForSingleObject(chopstick[id - 1], INFINITE);

    // Pick up right chopstick
    WaitForSingleObject(chopstick[id % N], INFINITE);

    printf("Philosopher %d is eating.\n", id);

    Sleep(1000);

    // Put down right chopstick
    ReleaseSemaphore(chopstick[id % N], 1, NULL);

    // Put down left chopstick
    ReleaseSemaphore(chopstick[id - 1], 1, NULL);

    printf("Philosopher %d finished eating.\n", id);

    return 0;
}

int main()
{
    HANDLE threads[N];
    int id[N];
    int i;

    // Initialize semaphores
    for (i = 0; i < N; i++)
    {
        chopstick[i] = CreateSemaphore(
            NULL,   // Security attributes
            1,      // Initial count
            1,      // Maximum count
            NULL    // Name
        );
    }

    printf("Dining Philosopher Problem\n");

    // Create philosopher threads
    for (i = 0; i < N; i++)
    {
        id[i] = i + 1;

        threads[i] = CreateThread(
            NULL,
            0,
            philosopher,
            &id[i],
            0,
            NULL
        );
    }

    // Wait for all philosophers
    WaitForMultipleObjects(N, threads, TRUE, INFINITE);

    // Close handles
    for (i = 0; i < N; i++)
    {
        CloseHandle(threads[i]);
        CloseHandle(chopstick[i]);
    }

    printf("All philosophers have completed eating.\n");

    return 0;
}