#include <stdio.h>

void employeeMenu(void);
void courseMenu(void);
void studentMenu(void);

int main(void)
{
    int choice;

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
            while ((ch = getchar()) != '\\n' && ch != EOF) { }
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

    return 0;
}
