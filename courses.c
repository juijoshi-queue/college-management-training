
#include<stdio.h>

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

void addCourse(struct Course *c) {

    printf("Course ID: ");
    scanf("%d", &c->id);
    clearInput();

    printf("Course Name: ");
    readLine(c->name, sizeof(c->name));

    printf("Duration (in months): ");
    scanf("%d", &c->duration);

    printf("Fees: ");
    scanf("%d", &c->fees);

    printf("Teacher ID: ");
    scanf("%d", &c->teacher_id);
}


void printAllCourses(struct Course c[], int count) {

    if(count == 0) {
        printf("No courses added yet\n");
        return;
    }

    printf("\n%-10s %-20s %-12s %-10s %-12s\n",
        "ID", "Course Name", "Duration", "Fees", "Teacher ID");

    for(int i = 0; i < count; i++) {

        printf("%-10d %-20s %-12d %-10d %-12d\n",
            c[i].id,
            c[i].name,
            c[i].duration,
            c[i].fees,
            c[i].teacher_id);
    }
}

int findIndex(struct Course c[], int count, int id) {

    for(int i = 0; i < count; i++) {

        if(c[i].id == id)
            return i;
    }

    return -1;
}

void printCourse(struct Course *c) {

    printf("\nCourse ID    : %d\n", c->id);
    printf("Course Name  : %s\n", c->name);
    printf("Duration     : %d\n", c->duration);
    printf("Fees         : %d\n", c->fees);
    printf("Teacher ID   : %d\n", c->teacher_id);
}

void updateCourse(struct Course *c) {

    int choice;

    printf("\nWhat do you want to update?\n");
    printf("1. Duration\n");
    printf("2. Fees\n");
    printf("3. Teacher ID\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice) {

        case 1:
            printf("Enter new duration: ");
            scanf("%d", &c->duration);
            break;

        case 2:
            printf("Enter new fees: ");
            scanf("%d", &c->fees);
            break;

        case 3:
            printf("Enter new Teacher ID: ");
            scanf("%d", &c->teacher_id);
            break;

        default:
            printf("Wrong choice\n");
            return;
    }

    printf("Course updated successfully\n");
}

void deleteCourse(struct Course c[], int *count, int id) {

    int pos = findIndex(c, *count, id);

    if(pos == -1) {
        printf("Course with ID %d not found\n", id);
        return;
    }

    for(int i = pos; i < *count - 1; i++) {
        c[i] = c[i + 1];
    }

    (*count)--;

    printf("Course deleted successfully\n");
}

int main() {

    struct Course c[100];

    int count = 0, choice, id, pos;

    do {

        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch(choice) {

            case 1:

                if(count == 100)
                    printf("Course list is full\n");

                else {
                    addCourse(&c[count]);
                    count++;

                    printf("Course added successfully\n");
                }

                break;

            case 2:

                printAllCourses(c, count);
                break;

            case 3:

                printf("Enter Course ID to search: ");
                scanf("%d", &id);

                pos = findIndex(c, count, id);

                if(pos == -1)
                    printf("Course not found\n");

                else
                    printCourse(&c[pos]);

                break;

            case 4:

                printf("Enter Course ID to update: ");
                scanf("%d", &id);

                pos = findIndex(c, count, id);

                if(pos == -1)
                    printf("Course not found\n");

                else {
                    printCourse(&c[pos]);
                    updateCourse(&c[pos]);
                }

                break;

            case 5:

                printf("Enter Course ID to delete: ");
                scanf("%d", &id);

                deleteCourse(c, &count, id);
                break;

            case 0:

                printf("Exiting program\n");
                break;

            default:

                printf("Invalid choice\n");
        }

    } while(choice != 0);

    return 0;
}
