#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
    int n;
    int fd;

    // Create named pipe
    mkfifo("student_pipe", 0666);

    printf("WRITER PROCESS\n");

    printf("Enter number of students: ");
    scanf("%d", &n);

    // Dynamically allocate memory
    int *marks = (int *)malloc(n * sizeof(int));

    if (marks == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Enter marks of %d students:\n", n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &marks[i]);
    }

    // Open FIFO for writing
    fd = open("student_pipe", O_WRONLY);

    // Send number of students
    write(fd, &n, sizeof(n));

    // Send marks
    write(fd, marks, n * sizeof(int));

    printf("\nMarks sent successfully through pipe.\n");

    close(fd);
    free(marks);

    return 0;
}
