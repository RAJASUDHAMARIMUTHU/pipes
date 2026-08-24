#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
    int n;
    int fd;

    printf("READER PROCESS\n");

    // Open named pipe for reading
    fd = open("student_pipe", O_RDONLY);

    // Receive number of students
    read(fd, &n, sizeof(n));

    // Dynamically allocate memory
    int *marks = (int *)malloc(n * sizeof(int));

    if (marks == NULL)
    {
        printf("Memory allocation failed\n");
        close(fd);
        return 1;
    }

    // Receive marks
    read(fd, marks, n * sizeof(int));

    int sum = 0;
    int max = marks[0];
    int min = marks[0];

    for (int i = 0; i < n; i++)
    {
        sum += marks[i];

        if (marks[i] > max)
            max = marks[i];

        if (marks[i] < min)
            min = marks[i];
    }

    float average = (float)sum / n;

    printf("\nMarks received successfully.\n");

    printf("Average = %.2f\n", average);
    printf("Maximum = %d\n", max);
    printf("Minimum = %d\n", min);

    close(fd);
    free(marks);

    return 0;
}
