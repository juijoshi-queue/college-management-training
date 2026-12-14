#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <mysql.h>

#define MAX 100

// Access MySQL connection from main.c
extern MYSQL *conn;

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

// Execute SQL Query
int executeQuery(char query[])
{
    if(mysql_query(conn, query))
    {
        printf("\nMySQL Error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

// 1. Add Employee
void addEmployee()
{
    struct Employee e;
    char query[2048];
    char name[101], address[201], phone[31];

    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", e.name);

    printf("Enter Department ID: ");
    scanf("%d", &e.dept_id);

    printf("Enter Salary: ");
    scanf("%d", &e.salary);

    printf("Enter Address: ");
    scanf(" %99[^\n]", e.address);

    printf("Enter Employee Age: ");
    scanf("%d", &e.age);

    printf("Enter Phone Number: ");
    scanf("%14s", e.phone);

    mysql_real_escape_string(conn, name, e.name, strlen(e.name));
    mysql_real_escape_string(conn, address, e.address, strlen(e.address));
    mysql_real_escape_string(conn, phone, e.phone, strlen(e.phone));

    snprintf(query, sizeof(query),
        "INSERT INTO employees "
        "(id,name,dept_id,salary,address,age,phone) "
        "VALUES (%d,'%s',%d,%d,'%s',%d,'%s')",
        e.id, name, e.dept_id, e.salary,
        address, e.age, phone);

    if(executeQuery(query))
        printf("\nEmployee Added Successfully!");
}

// 2. View All Employees
void viewEmployees()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if(!executeQuery("SELECT * FROM employees"))
        return;

    result = mysql_store_result(conn);

    if(result == NULL)
    {
        printf("\nUnable to fetch records: %s", mysql_error(conn));
        return;
    }

    if(mysql_num_rows(result) == 0)
        printf("\nNo Employee Found!");

    while((row = mysql_fetch_row(result)) != NULL)
    {
        printf("\n\nEmployee ID: %s", row[0]);
        printf("\nName: %s", row[1]);
        printf("\nDepartment ID: %s", row[2]);
        printf("\nSalary: %s", row[3]);
        printf("\nAddress: %s", row[4]);
        printf("\nAge: %s", row[5]);
        printf("\nPhone: %s", row[6]);
    }

    mysql_free_result(result);
}

// 3. Search Employee
void searchEmployee()
{
    int id;
    char query[200];
    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query),
        "SELECT * FROM employees WHERE id=%d", id);

    if(!executeQuery(query))
        return;

    result = mysql_store_result(conn);

    if(result == NULL)
        return;

    if((row = mysql_fetch_row(result)) != NULL)
    {
        printf("\nEmployee Found!");
        printf("\nID: %s", row[0]);
        printf("\nName: %s", row[1]);
        printf("\nDepartment ID: %s", row[2]);
        printf("\nSalary: %s", row[3]);
        printf("\nAddress: %s", row[4]);
        printf("\nAge: %s", row[5]);
        printf("\nPhone: %s", row[6]);
    }
    else
        printf("\nEmployee Not Found!");

    mysql_free_result(result);
}

// 4. Update Employee
void updateEmployee()
{
    int id;
    struct Employee e;

    char query[2048];
    char name[101], address[201], phone[31];

    printf("\nEnter Employee ID to Update: ");
    scanf("%d", &id);

    printf("\nEnter New Name: ");
    scanf(" %49[^\n]", e.name);

    printf("Enter New Department ID: ");
    scanf("%d", &e.dept_id);

    printf("Enter New Salary: ");
    scanf("%d", &e.salary);

    printf("Enter New Address: ");
    scanf(" %99[^\n]", e.address);

    printf("Enter New Age: ");
    scanf("%d", &e.age);

    printf("Enter New Phone: ");
    scanf("%14s", e.phone);

    mysql_real_escape_string(conn, name, e.name, strlen(e.name));
    mysql_real_escape_string(conn, address, e.address, strlen(e.address));
    mysql_real_escape_string(conn, phone, e.phone, strlen(e.phone));

    snprintf(query, sizeof(query),
        "UPDATE employees SET name='%s',dept_id=%d,"
        "salary=%d,address='%s',age=%d,phone='%s' WHERE id=%d",
        name, e.dept_id, e.salary,
        address, e.age, phone, id);

    if(executeQuery(query))
    {
        if(mysql_affected_rows(conn) > 0)
            printf("\nEmployee Updated Successfully!");
        else
            printf("\nEmployee Not Found or No Changes Made!");
    }
}

// 5. Delete Employee
void deleteEmployee()
{
    int id;
    char query[200];

    printf("\nEnter Employee ID to Delete: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query),
        "DELETE FROM employees WHERE id=%d", id);

    if(executeQuery(query))
    {
        if(mysql_affected_rows(conn) > 0)
            printf("\nEmployee Deleted Successfully!");
        else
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
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: printf("\nExiting Employee Management System..."); break;
            default: printf("\nInvalid Choice!");
        }

    } while(choice != 6);
}
