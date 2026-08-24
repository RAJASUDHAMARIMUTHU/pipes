#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define FIFO "/tmp/number_fifo"

int main()
{
    int fd;
    int n;

    printf("CONSUMER PROCESS\n");

    // Open FIFO for reading
    fd = open(FIFO, O_RDONLY);

    if (fd == -1)
    {
        perror("FIFO open failed");
        return 1;
    }

    // Receive number of elements
    if (read(fd, &n, sizeof(n)) == -1)
    {
        perror("Read failed");
        close(fd);
        return 1;
    }

    // Dynamically allocate memory
    int *arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL)
    {
        printf("Memory allocation failed\n");
        close(fd);
        return 1;
    }

    // Receive array
    if (read(fd, arr, n * sizeof(int)) == -1)
    {
        perror("Read failed");
        free(arr);
        close(fd);
        return 1;
    }

    close(fd);

    printf("Data received from producer.\n");

    int sum = 0;
    int even = 0;
    int odd = 0;

    for (int i = 0; i < n; i++)
    {
        sum += arr[i];

        if (arr[i] % 2 == 0)
            even++;
        else
            odd++;
    }

    float average = (float)sum / n;

    printf("\nRESULTS\n");
    printf("Sum          = %d\n", sum);
    printf("Average      = %.2f\n", average);
    printf("Even numbers = %d\n", even);
    printf("Odd numbers  = %d\n", odd);

    // Free consumer memory
    free(arr);

    return 0;
}
