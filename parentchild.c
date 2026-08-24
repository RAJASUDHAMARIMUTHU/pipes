#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    int n;

    // Two pipes
    int pipe1[2];   // Parent -> Child
    int pipe2[2];   // Child -> Parent

    // Create first pipe
    if (pipe(pipe1) == -1)
    {
        printf("Pipe 1 creation failed\n");
        return 1;
    }

    // Create second pipe
    if (pipe(pipe2) == -1)
    {
        printf("Pipe 2 creation failed\n");
        return 1;
    }

    // Create child process
    pid_t pid = fork();

    if (pid < 0)
    {
        printf("Fork failed\n");
        return 1;
    }

    if (pid > 0)
    {
        // ================= PARENT PROCESS =================

        // Parent writes to pipe1
        close(pipe1[0]);

        // Parent reads from pipe2
        close(pipe2[1]);

        printf("PARENT PROCESS\n");

        printf("Enter number of elements: ");
        scanf("%d", &n);

        // Dynamic memory allocation
        int *arr = (int *)malloc(n * sizeof(int));

        if (arr == NULL)
        {
            printf("Memory allocation failed\n");
            return 1;
        }

        printf("Enter %d integer values:\n", n);

        for (int i = 0; i < n; i++)
        {
            scanf("%d", &arr[i]);
        }

        // Send number of elements
        write(pipe1[1], &n, sizeof(n));

        // Send array to child
        write(pipe1[1], arr, n * sizeof(int));

        printf("\nArray sent to child.\n");

        // Receive sorted array from child
        read(pipe2[0], arr, n * sizeof(int));

        printf("\nSorted array received from child:\n");

        for (int i = 0; i < n; i++)
        {
            printf("%d ", arr[i]);
        }

        printf("\n");

        // Free memory
        free(arr);

        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
    }
    else
    {
        // ================= CHILD PROCESS =================

        // Child reads from pipe1
        close(pipe1[1]);

        // Child writes to pipe2
        close(pipe2[0]);

        int count;

        // Receive number of elements
        read(pipe1[0], &count, sizeof(count));

        // Allocate memory for received array
        int *arr = (int *)malloc(count * sizeof(int));

        if (arr == NULL)
        {
            printf("Child memory allocation failed\n");
            return 1;
        }

        // Receive array
        read(pipe1[0], arr, count * sizeof(int));

        printf("\nCHILD PROCESS\n");
        printf("Array received from parent.\n");

        // Sort array using bubble sort
        for (int i = 0; i < count - 1; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }

        printf("Array sorted by child.\n");

        // Send sorted array back to parent
        write(pipe2[1], arr, count * sizeof(int));

        free(arr);

        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}
