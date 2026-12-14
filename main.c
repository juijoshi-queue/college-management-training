
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

/* Global MySQL connection */
MYSQL *conn;

/* Function declarations */
void connectDB(void);
void closeDB(void);

void employeeMenu(void);
void courseMenu(void);
void studentMenu(void);

/* MySQL connection function */
void connectDB(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        exit(1);
    }

    if (mysql_real_connect(
            conn,
            "127.0.0.1",
            "collegeuser",
            "kazuto",
            "college",
            3306,
            NULL,
            0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("Connected to MySQL database successfully!\n");
}

/* Close database connection */
void closeDB(void)
{
    if (conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
    }
}

/* Main function */
int main(void)
{
    int choice;

    connectDB();

    do
    {
        printf("\n====================================\n");
        printf("       COLLEGE MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Employee Management\n");
        printf("2. Course Management\n");
        printf("3. Student Management\n");
        printf("0. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            choice = -1;
            continue;
        }

        switch (choice)
        {
            case 1:
                employeeMenu();
                break;

            case 2:
                courseMenu();
                break;

            case 3:
                studentMenu();
                break;

            case 0:
                printf("\nThank you for using College Management System!\n");
                break;

            default:
                printf("Invalid choice! Please select again.\n");
        }

    } while (choice != 0);

    closeDB();

    return 0;
}
