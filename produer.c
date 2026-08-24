#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO "/tmp/number_fifo"

int main()
{
    int fd;
    int n;

    // Create named pipe
    if (mkfifo(FIFO, 0666) == -1)
    {
        perror("mkfifo");
    }

    printf("PRODUCER PROCESS\n");

    printf("Enter number of integers: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid number of integers\n");
        unlink(FIFO);
        return 1;
    }

    // Dynamically allocate memory
    int *arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL)
    {
        printf("Memory allocation failed\n");
        unlink(FIFO);
        return 1;
    }

    // Generate values
    printf("Generated values:\n");

    for (int i = 0; i < n; i++)
    {
        arr[i] = i + 1;
        printf("%d ", arr[i]);
    }

    printf("\n");

    // Open FIFO for writing
    fd = open(FIFO, O_WRONLY);

    if (fd == -1)
    {
        perror("FIFO open failed");
        free(arr);
        unlink(FIFO);
        return 1;
    }

    // Send number of elements
    if (write(fd, &n, sizeof(n)) == -1)
    {
        perror("Write failed");
        close(fd);
        free(arr);
        unlink(FIFO);
        return 1;
    }

    // Send array
    if (write(fd, arr, n * sizeof(int)) == -1)
    {
        perror("Write failed");
        close(fd);
        free(arr);
        unlink(FIFO);
        return 1;
    }

    printf("Data sent successfully to consumer.\n");

    close(fd);

    // Free dynamically allocated memory
    free(arr);

    // Remove FIFO
    if (unlink(FIFO) == -1)
    {
        perror("unlink failed");
    }

    return 0;
}
