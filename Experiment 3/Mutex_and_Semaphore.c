#include <stdio.h>
#include <windows.h>

int counter = 0;

HANDLE mutex;
HANDLE semaphore;

DWORD WINAPI mutex_task(LPVOID arg)
{
    WaitForSingleObject(mutex, INFINITE);

    printf("Mutex: Thread entered critical section.\n");

    counter++;
    printf("Mutex: Counter = %d\n", counter);

    ReleaseMutex(mutex);

    return 0;
}

DWORD WINAPI semaphore_task(LPVOID arg)
{
    WaitForSingleObject(semaphore, INFINITE);

    printf("Semaphore: Thread entered critical section.\n");

    counter++;
    printf("Semaphore: Counter = %d\n", counter);

    ReleaseSemaphore(semaphore, 1, NULL);

    return 0;
}

int main()
{
    HANDLE t1, t2;

    // Create mutex
    mutex = CreateMutex(
        NULL,
        FALSE,
        NULL
    );

    // Create semaphore with initial count 1
    semaphore = CreateSemaphore(
        NULL,
        1,
        1,
        NULL
    );

    printf("Mutex and Semaphore Demonstration\n");

    // Create mutex thread
    t1 = CreateThread(
        NULL,
        0,
        mutex_task,
        NULL,
        0,
        NULL
    );

    WaitForSingleObject(t1, INFINITE);
    CloseHandle(t1);

    // Create semaphore thread
    t2 = CreateThread(
        NULL,
        0,
        semaphore_task,
        NULL,
        0,
        NULL
    );

    WaitForSingleObject(t2, INFINITE);
    CloseHandle(t2);

    // Close synchronization objects
    CloseHandle(mutex);
    CloseHandle(semaphore);

    printf("Synchronization completed successfully.\n");

    return 0;
}