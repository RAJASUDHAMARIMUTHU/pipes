#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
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

    // Dynamically allocate memory for employee structure
    struct Employee *emp;

    emp = (struct Employee *)malloc(sizeof(struct Employee));

    if (emp == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Open FIFO for reading
    fd = open(FIFO, O_RDONLY);

    if (fd == -1)
    {
        perror("FIFO open failed");
        free(emp);
        return 1;
    }

    // Receive employee structure
    read(fd, emp, sizeof(struct Employee));

    // Calculate annual salary
    float annual_salary = emp->salary * 12;

    // Determine salary category
    char *category;

    if (annual_salary >= 1000000)
    {
        category = "High Salary";
    }
    else if (annual_salary >= 500000)
    {
        category = "Medium Salary";
    }
    else
    {
        category = "Low Salary";
    }

    printf("\nEMPLOYEE DETAILS\n");
    printf("-------------------------\n");
    printf("Employee ID   : %d\n", emp->id);
    printf("Name          : %s\n", emp->name);
    printf("Department    : %s\n", emp->department);
    printf("Monthly Salary: %.2f\n", emp->salary);
    printf("Annual Salary : %.2f\n", annual_salary);
    printf("Category      : %s\n", category);

    close(fd);

    free(emp);

    return 0;
}
