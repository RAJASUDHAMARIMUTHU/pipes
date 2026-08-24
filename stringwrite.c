#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
    int fd;

    // Create named pipe (FIFO)
    mkfifo("myfifo", 0666);

    int size;

    printf("Enter maximum string size: ");
    scanf("%d", &size);

    getchar();  // remove newline

    // Dynamic memory allocation
    char *str = (char *)malloc(size * sizeof(char));

    if (str == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Enter a string: ");
    fgets(str, size, stdin);

    // Remove newline
    str[strcspn(str, "\n")] = '\0';

    // Open FIFO for writing
    fd = open("myfifo", O_WRONLY);

    // Write string into FIFO
    write(fd, str, strlen(str) + 1);

    printf("String sent successfully through FIFO.\n");

    close(fd);
    free(str);

    return 0;
}
