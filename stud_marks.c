#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    int n;

    // Create unnamed pipe
    int fd[2];

    if (pipe(fd) == -1)
    {
        printf("Pipe creation failed\n");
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
        // -------- PARENT PROCESS --------

        close(fd[0]);   // Parent only writes

        printf("PARENT PROCESS\n");

        printf("Enter number of students: ");
        scanf("%d", &n);

        // Dynamic memory allocation
        int *marks = (int *)malloc(n * sizeof(int));

        if (marks == NULL)
        {
            printf("Memory allocation failed\n");
            close(fd[1]);
            return 1;
        }

        // Read marks
        printf("Enter marks of %d students:\n", n);

        for (int i = 0; i < n; i++)
        {
            scanf("%d", &marks[i]);
        }

        // Send number of students
        write(fd[1], &n, sizeof(n));

        // Send marks through pipe
        write(fd[1], marks, n * sizeof(int));

        printf("\nMarks sent to child through pipe.\n");

        // Free parent memory
        free(marks);

        close(fd[1]);

        // Wait for child
        wait(NULL);
    }
    else
    {
        // -------- CHILD PROCESS --------

        close(fd[1]);   // Child only reads

        int count;

        // Receive number of students
        read(fd[0], &count, sizeof(count));

        // Allocate memory in child
        int *marks = (int *)malloc(count * sizeof(int));

        if (marks == NULL)
        {
            printf("Memory allocation failed\n");
            close(fd[0]);
            return 1;
        }

        // Receive marks from pipe
        read(fd[0], marks, count * sizeof(int));

        printf("\nCHILD PROCESS\n");
        printf("Marks received from parent.\n");

        int sum = 0;
        int max = marks[0];
        int min = marks[0];

        // Calculate average, maximum and minimum
        for (int i = 0; i < count; i++)
        {
            sum = sum + marks[i];

            if (marks[i] > max)
                max = marks[i];

            if (marks[i] < min)
                min = marks[i];
        }

        float average = (float)sum / count;

        printf("Average = %.2f\n", average);
        printf("Maximum = %d\n", max);
        printf("Minimum = %d\n", min);

        free(marks);
        close(fd[0]);
    }

    return 0;
}
