#include<stdio.h>
#include <string.h>
#include <mysql.h>
struct Course {
    int id;
    char name[50];
    int duration;
    int fees;
    int teacher_id;
};

void clearInput() {
    int c = getchar();
    while(c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);

    int i = 0;

    while(str[i] != '\0' && str[i] != '\n')
        i++;

    if(str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}


void addCourse(MYSQL *conn) {

    struct Course c;

    char escaped_name[101];
    char query[512];

    printf("Course ID: ");
    scanf("%d", &c.id);
    clearInput();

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

    
    sprintf(query,
        "INSERT INTO courses (id, name, duration, fees, teacher_id) "
        "VALUES (%d, '%s', %d, %d, %d)",
        c.id, escaped_name, c.duration, c.fees, c.teacher_id);

    
    if(mysql_query(conn, query) == 0) {
        printf("Course added successfully!\n");
    }
    else {
        printf("Error: %s\n", mysql_error(conn));
    }
}


void printAllCourses(MYSQL *conn) {

    MYSQL_RES *result;
    MYSQL_ROW row;

    if(mysql_query(conn, "SELECT * FROM courses") != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if(mysql_num_rows(result) == 0) {
        printf("No courses found\n");
        mysql_free_result(result);
        return;
    }

    printf("\n%-10s %-20s %-12s %-10s %-12s\n",
           "ID", "Course Name", "Duration", "Fees", "Teacher ID");

    while((row = mysql_fetch_row(result)) != NULL) {

        printf("%-10s %-20s %-12s %-10s %-12s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    mysql_free_result(result);
}



int findIndex(struct Course c[], int count, int id) {

    for(int i = 0; i < count; i++) {

        if(c[i].id == id)
            return i;
    }

    return -1;
}


void searchCourse(MYSQL *conn) {

    int id;
    char query[200];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("Enter Course ID to search: ");
    scanf("%d", &id);

    sprintf(query, "SELECT * FROM courses WHERE id = %d", id);

    if(mysql_query(conn, query) != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);

    if(row == NULL) {
        printf("Course not found\n");
    }
    else {
        printf("\nCourse ID   : %s\n", row[0]);
        printf("Course Name : %s\n", row[1]);
        printf("Duration    : %s months\n", row[2]);
        printf("Fees        : %s\n", row[3]);
        printf("Teacher ID  : %s\n", row[4]);
    }

    mysql_free_result(result);
}


void updateCourse(MYSQL *conn) {

    int id, choice, value;
    char query[300];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("Enter Course ID to update: ");
    scanf("%d", &id);

    sprintf(query, "SELECT * FROM courses WHERE id = %d", id);

    if(mysql_query(conn, query) != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);

    if(row == NULL) {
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

    switch(choice) {

        case 1:
            printf("Enter new duration: ");
            scanf("%d", &value);

            sprintf(query,
                "UPDATE courses SET duration = %d WHERE id = %d",
                value, id);
            break;

        case 2:
            printf("Enter new fees: ");
            scanf("%d", &value);

            sprintf(query,
                "UPDATE courses SET fees = %d WHERE id = %d",
                value, id);
            break;

        case 3:
            printf("Enter new Teacher ID: ");
            scanf("%d", &value);

            sprintf(query,
                "UPDATE courses SET teacher_id = %d WHERE id = %d",
                value, id);
            break;

        default:
            printf("Wrong choice\n");
            return;
    }

    if(mysql_query(conn, query) == 0) {
        printf("Course updated successfully\n");
    }
    else {
        printf("Error: %s\n", mysql_error(conn));
    }
}


void deleteCourse(MYSQL *conn) {

    int id;
    char query[200];

    printf("Enter Course ID to delete: ");
    scanf("%d", &id);

    sprintf(query, "DELETE FROM courses WHERE id = %d", id);

    if(mysql_query(conn, query) != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if(mysql_affected_rows(conn) > 0) {
        printf("Course deleted successfully\n");
    }
    else {
        printf("Course not found\n");
    }
}



int main() {

    MYSQL *conn;

    conn = mysql_init(NULL);

    if(conn == NULL) {
        printf("MySQL initialization failed\n");
        return 1;
    }

    if(mysql_real_connect(conn, "localhost", "root", "kunal2007",
                          "college_management", 3306, NULL, 0) == NULL) {

        printf("Connection failed: %s\n", mysql_error(conn));

        mysql_close(conn);
        return 1;
    }

    printf("Connected to MySQL successfully!\n");

    int choice;

    do {

        printf("\nCourse Management system\n");

        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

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

    mysql_close(conn);

    return 0;
}

