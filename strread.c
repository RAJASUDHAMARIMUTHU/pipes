#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    int fd;

    char str[1000];

    int vowels = 0;
    int consonants = 0;
    int digits = 0;
    int spaces = 0;

    // Open FIFO for reading
    fd = open("myfifo", O_RDONLY);

    // Read string from FIFO
    read(fd, str, sizeof(str));

    printf("String received: %s\n", str);

    // Process the string
    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = str[i];

        // Check vowels
        if (ch == 'a' || ch == 'e' || ch == 'i' ||
            ch == 'o' || ch == 'u' ||
            ch == 'A' || ch == 'E' || ch == 'I' ||
            ch == 'O' || ch == 'U')
        {
            vowels++;
        }

        // Check consonants
        else if ((ch >= 'a' && ch <= 'z') ||
                 (ch >= 'A' && ch <= 'Z'))
        {
            consonants++;
        }

        // Check digits
        else if (ch >= '0' && ch <= '9')
        {
            digits++;
        }

        // Check spaces
        else if (ch == ' ')
        {
            spaces++;
        }
    }

    printf("\nRESULTS\n");
    printf("Vowels     = %d\n", vowels);
    printf("Consonants = %d\n", consonants);
    printf("Digits     = %d\n", digits);
    printf("Spaces     = %d\n", spaces);

    close(fd);

    return 0;
}
