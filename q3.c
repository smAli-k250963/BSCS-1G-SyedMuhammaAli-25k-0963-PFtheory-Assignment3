#include <stdio.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    char designation[50];
    int salary;
};

void displayEmployees(struct Employee employees[], int n)
{
    printf("\n---------------------------------------------------------------\n");
    printf("%-10s %-20s %-20s %-10s\n", "EmpID", "Name", "Designation", "Salary");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        printf("%-10d %-20s %-20s %-10d\n",
               employees[i].id, employees[i].name, employees[i].designation, employees[i].salary);
    }

    printf("---------------------------------------------------------------\n");
}

void findHighestSalary(struct Employee employees[], int n)
{
    int max = 0;
    int found;

    for(int i=0; i<n; i++)
    {
        int val = employees[i].salary;
        if(val > max)
        {
            max = val;
            found = i;
        }
    }

    printf("Details of Employee with Highest Salary: \n");
    printf("Name: %s\n", employees[found].name);
    printf("ID: %d\n", employees[found].id);
    printf("Designation: %s\n", employees[found].designation);
    printf("Salary: %d\n", employees[found].salary);
}

int searchEmployee(struct Employee employees[], int n)
{
    char name[50];
    int id;
    int choice;

    printf("Enter 1 to search by name or enter 0 to search by ID: \n");
    scanf("%d", &choice);
    if(choice == 1)
    {
        printf("Enter name to search: \n");
        scanf("%s", name);

        for(int i=0; i<n; i++)
        {
            if((strcmp(name, employees[i].name)) == 0)
            {
                printf("Name found at index: %d\n", i);
                return 0;
            }
        }
    }
    else
    {
        if(choice == 0)
        {
            printf("Enter id to search\n");
            scanf("%d", &id);
            for(int i=0 ; i<n; i++)
            {
                if(id == employees[i].id)
                {
                    printf("ID found at index: %d\n", i);
                    return 0;
                }
            }
        }
    }
    printf("Employee not found.\n");
    return -1;
}

void applyBonus(struct Employee emp[], int n, float threshold)
{
    for (int i = 0; i < n; i++)
    {
        if (emp[i].salary < threshold)
        {
            emp[i].salary = emp[i].salary * 1.10;
        }
    }
}



int main()
{

    int choice;
    int n;
    printf("Enter the number of employees to add: \n");
    scanf("%d", &n);

    struct Employee thisEmployee[n];
    for(int i=0; i<n; i++)
    {
        printf("Enter name: ");
        scanf("%s", thisEmployee[i].name);
        printf("Enter id: ");
        scanf("%d", &thisEmployee[i].id);
        printf("Enter designation: ");
        scanf("%s", thisEmployee[i].designation);
        printf("Enter salary: ");
        scanf("%d", &thisEmployee[i].salary);
    }

     do
    {
        printf("\n EMPLOYEE MANAGEMENT MENU \n");
        printf("1. Display All Employees\n");
        printf("2. Find Employee With Highest Salary\n");
        printf("3. Search Employee (By ID or Name)\n");
        printf("4. Apply 10%% Bonus (Salary < Threshold)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            displayEmployees(thisEmployee, n);
            break;

        case 2:
            findHighestSalary(thisEmployee, n);
            break;

        case 3:
            searchEmployee(thisEmployee, n);
            break;

        case 4:
        {
            float threshold;
            printf("Enter salary threshold: ");
            scanf("%f", &threshold);

            applyBonus(thisEmployee, n, threshold);
        }
        break;

        case 5:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid option! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}

