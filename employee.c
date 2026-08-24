#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO "/tmp/employee_fifo"

struct Employee
{
    int id;
    char name[50];
    char department[50];
    float salary;
};

int main()
{
    int fd;

    // Create named pipe
    mkfifo(FIFO, 0666);

    // Dynamically allocate memory for employee structure
    struct Employee *emp;

    emp = (struct Employee *)malloc(sizeof(struct Employee));

    if (emp == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Read employee details
    printf("Enter Employee ID: ");
    scanf("%d", &emp->id);

    getchar();

    printf("Enter Employee Name: ");
    fgets(emp->name, sizeof(emp->name), stdin);
    emp->name[strcspn(emp->name, "\n")] = '\0';

    printf("Enter Department: ");
    fgets(emp->department, sizeof(emp->department), stdin);
    emp->department[strcspn(emp->department, "\n")] = '\0';

    printf("Enter Monthly Salary: ");
    scanf("%f", &emp->salary);

    // Open FIFO for writing
    fd = open(FIFO, O_WRONLY);

    if (fd == -1)
    {
        perror("FIFO open failed");
        free(emp);
        return 1;
    }

    // Send employee structure
    write(fd, emp, sizeof(struct Employee));

    printf("\nEmployee record sent successfully.\n");

    close(fd);

    free(emp);

    return 0;
}
