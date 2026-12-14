#include<stdio.h>
#include<string.h>
#include<mysql.h>

extern MYSQL *conn;

int courseExists(int course_id)
{
    char query[100];

    snprintf(query, sizeof(query),
             "SELECT 1 FROM course WHERE id = %d", course_id);

    if(mysql_query(conn, query))
        return 0;

    MYSQL_RES *res = mysql_store_result(conn);

    if(res == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return 0;
    }

    int found = (mysql_num_rows(res) > 0);

    mysql_free_result(res);

    return found;
}

struct Course
{
    int id;
    char name[50];
    int duration;
    int fees;
    int teacher_id;
};

static void clearInput()
{
    int c = getchar();

    while(c != '\n' && c != EOF)
        c = getchar();
}

static void readLine(char str[], int size)
{
    if(fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    int i = 0;

    while(str[i] != '\0' && str[i] != '\n')
        i++;

    if(str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}


// Add new course
void addCourse(MYSQL *conn)
{
    struct Course c;

    char escaped_name[sizeof(c.name) * 2 + 1];
    char query[512];

    printf("Course ID: ");
    scanf("%d", &c.id);
    clearInput();

    if(courseExists(c.id))
    {
        printf("Course ID already exists.\n");
        return;
    }

    printf("Course Name: ");
    readLine(c.name, sizeof(c.name));

    printf("Duration (in months): ");
    scanf("%d", &c.duration);

    printf("Fees: ");
    scanf("%d", &c.fees);

    printf("Teacher ID: ");
    scanf("%d", &c.teacher_id);

    mysql_real_escape_string(conn, escaped_name,
                             c.name, strlen(c.name));

    snprintf(query, sizeof(query),
        "INSERT INTO course (id, name, duration, fees, teacher_id) "
        "VALUES (%d, '%s', %d, %d, %d)",
        c.id, escaped_name, c.duration, c.fees, c.teacher_id);

    if(mysql_query(conn, query) == 0)
    {
        printf("Course added successfully!\n");
    }
    else
    {
        printf("Error: %s\n", mysql_error(conn));
    }
}


// Display all courses
void printAllCourses(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if(mysql_query(conn, "SELECT * FROM course") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if(mysql_num_rows(result) == 0)
    {
        printf("No courses found\n");
        mysql_free_result(result);
        return;
    }

    printf("\n%-10s %-20s %-12s %-10s %-12s\n",
           "ID", "Course Name", "Duration", "Fees", "Teacher ID");

    while((row = mysql_fetch_row(result)) != NULL)
    {
        printf("%-10s %-20s %-12s %-10s %-12s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    mysql_free_result(result);
}


// Search course by ID
void searchCourse(MYSQL *conn)
{
    int id;
    char query[200];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("Enter Course ID to search: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query),
             "SELECT * FROM course WHERE id = %d", id);

    if(mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);

    if(row == NULL)
    {
        printf("Course not found\n");
    }
    else
    {
        printf("\nCourse ID   : %s\n", row[0]);
        printf("Course Name : %s\n", row[1]);
        printf("Duration    : %s months\n", row[2]);
        printf("Fees        : %s\n", row[3]);
        printf("Teacher ID  : %s\n", row[4]);
    }

    mysql_free_result(result);
}


// Update course details
void updateCourse(MYSQL *conn)
{
    int id, choice, value;
    char query[300];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("Enter Course ID to update: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query),
             "SELECT * FROM course WHERE id = %d", id);

    if(mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);

    if(row == NULL)
    {
        printf("Course not found\n");
        mysql_free_result(result);
        return;
    }

    printf("\nCourse ID   : %s\n", row[0]);
    printf("Course Name : %s\n", row[1]);
    printf("Duration    : %s months\n", row[2]);
    printf("Fees        : %s\n", row[3]);
    printf("Teacher ID  : %s\n", row[4]);

    mysql_free_result(result);

    printf("\nWhat do you want to update?\n");
    printf("1. Duration\n");
    printf("2. Fees\n");
    printf("3. Teacher ID\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Enter new duration: ");
            scanf("%d", &value);

            snprintf(query, sizeof(query),
                "UPDATE course SET duration = %d WHERE id = %d",
                value, id);
            break;

        case 2:
            printf("Enter new fees: ");
            scanf("%d", &value);

            snprintf(query, sizeof(query),
                "UPDATE course SET fees = %d WHERE id = %d",
                value, id);
            break;

        case 3:
            printf("Enter new Teacher ID: ");
            scanf("%d", &value);

            snprintf(query, sizeof(query),
                "UPDATE course SET teacher_id = %d WHERE id = %d",
                value, id);
            break;

        default:
            printf("Wrong choice\n");
            return;
    }

    if(mysql_query(conn, query) == 0)
    {
        printf("Course updated successfully\n");
    }
    else
    {
        printf("Error: %s\n", mysql_error(conn));
    }
}


// Delete course
void deleteCourse(MYSQL *conn)
{
    int id;
    char query[200];

    printf("Enter Course ID to delete: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query),
             "DELETE FROM course WHERE id = %d", id);

    if(mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if(mysql_affected_rows(conn) > 0)
    {
        printf("Course deleted successfully\n");
    }
    else
    {
        printf("Course not found\n");
    }
}


// Course menu
void coursemenu()
{
    int choice;

    do
    {
        printf("\nCourse Management System\n");

        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addCourse(conn);
                break;

            case 2:
                printAllCourses(conn);
                break;

            case 3:
                searchCourse(conn);
                break;

            case 4:
                updateCourse(conn);
                break;

            case 5:
                deleteCourse(conn);
                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 0);
}
