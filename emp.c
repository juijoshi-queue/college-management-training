#include <stdio.h>
#include <string.h>
#include<mysql.h>
#include<stdlib.h>



#define MAX 100

// Employee Structure
struct Employee
{
    int id;
    char name[50];
    int dept_id;
    int salary;
    char address[100];
    int age;
    char phone[15];
};

// Global Variables
struct Employee e[MAX];
int count = 0;


// 1. Add Employee
void addEmployee()
{
    int i;

    if(count == MAX)
    {
        printf("\nEmployee list is full!");
        return;
    }

    printf("\nEnter Employee ID: ");
    scanf("%d", &e[count].id);

    // Check duplicate ID
    for(i = 0; i < count; i++)
    {
        if(e[i].id == e[count].id)
        {
            printf("\nEmployee ID already exists!");
            return;
        }
    }

    printf("Enter Employee Name: ");
    scanf(" %[^\n]", e[count].name);

    printf("Enter Department ID: ");
    scanf("%d", &e[count].dept_id);

    printf("Enter Salary: ");
    scanf("%d", &e[count].salary);

    printf("Enter Address: ");
    scanf(" %[^\n]", e[count].address);

    printf("Enter Employee Age: ");
    scanf("%d", &e[count].age);

    printf("Enter Phone Number: ");
    scanf("%14s", e[count].phone);

    count++;

    printf("\nEmployee Added Successfully!");
}


// 2. View All Employees
void viewEmployees()
{
    int i;

    if(count == 0)
    {
        printf("\nNo Employee Found!");
        return;
    }

    for(i = 0; i < count; i++)
    {
        printf("\n\nEmployee ID: %d", e[i].id);
        printf("\nName: %s", e[i].name);
        printf("\nDepartment ID: %d", e[i].dept_id);
        printf("\nSalary: %d", e[i].salary);
        printf("\nAddress: %s", e[i].address);
        printf("\nAge: %d", e[i].age);
        printf("\nPhone: %s", e[i].phone);
    }
}


// 3. Search Employee
void searchEmployee()
{
    int id, i, found = 0;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &id);

    for(i = 0; i < count; i++)
    {
        if(e[i].id == id)
        {
            printf("\nEmployee Found!");
            printf("\nID: %d", e[i].id);
            printf("\nName: %s", e[i].name);
            printf("\nDepartment ID: %d", e[i].dept_id);
            printf("\nSalary: %d", e[i].salary);
            printf("\nAddress: %s", e[i].address);
            printf("\nAge: %d", e[i].age);
            printf("\nPhone: %s", e[i].phone);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nEmployee Not Found!");
    }
}


// 4. Update Employee
void updateEmployee()
{
    int id, i, found = 0;

    printf("\nEnter Employee ID to Update: ");
    scanf("%d", &id);

    for(i = 0; i < count; i++)
    {
        if(e[i].id == id)
        {
            printf("\nEnter New Name: ");
            scanf(" %[^\n]", e[i].name);

            printf("Enter New Department ID: ");
            scanf("%d", &e[i].dept_id);

            printf("Enter New Salary: ");
            scanf("%d", &e[i].salary);

            printf("Enter New Address: ");
            scanf(" %[^\n]", e[i].address);

            printf("Enter New Age: ");
            scanf("%d", &e[i].age);

            printf("Enter New Phone: ");
            scanf("%14s", e[i].phone);

            printf("\nEmployee Updated Successfully!");

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nEmployee Not Found!");
    }
}


// 5. Delete Employee
void deleteEmployee()
{
    int id, i, j, found = 0;

    printf("\nEnter Employee ID to Delete: ");
    scanf("%d", &id);

    for(i = 0; i < count; i++)
    {
        if(e[i].id == id)
        {
            for(j = i; j < count - 1; j++)
            {
                e[j] = e[j + 1];
            }

            count--;

            printf("\nEmployee Deleted Successfully!");

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nEmployee Not Found!");
    }
}


// 6. Employee Menu
void employeeMenu()
{
    int choice;

    do
    {
        printf("\n\n===== EMPLOYEE MANAGEMENT =====");
        printf("\n1. Add Employee");
        printf("\n2. View All Employees");
        printf("\n3. Search Employee");
        printf("\n4. Update Employee");
        printf("\n5. Delete Employee");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                viewEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 6:
                printf("\nExiting Employee Management System...");
                break;

            default:
                printf("\nInvalid Choice! Try Again.");
        }

    } while(choice != 6);
}


// Main Function
int main()
{
    employeeMenu();

    MYSQL *conn;

    conn = mysql_init(NULL);

    if(conn == NULL)
    {
        printf("Mysql initialization failed!\n");
        return 1;
    }

    if(mysql_real_connect(
        conn,
        "localhost",
        "root",
        "root",
        NULL,
        3306,
        NULL,
        0
    ) == NULL )
    {
        printf("connection failed: %s\n",mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    printf("My SQL Connected successfully! \n");

    printf("MySQL Version: %s\n",mysql_get_server_info(conn));

    mysql_close(conn);

    return 0;

}
