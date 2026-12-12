#include<stdio.h>

struct Course {
    int id;
    char course_name[50];
    int duration;
    int fees;
    int teacher_id;

};

void clearinput(){
    int c = getchar();
    while (c != '\n')
    {c = getchar();
    }
    
}

void readline(char str[],int size){
    fgets(str,size,stdin);
    int i = 0;
    while (str[i] != '\0' && str[i] !='\n')
    i++;
    if(str[i] == '\n')
    str[i] = '\0';
clearinput();
    
}
void addcourse(struct Course *c){
    printf("ID: ");
    scanf("%d",&c->id);
    clearinput();
    printf("Course Name: ");
    readline(c->course_name,sizeof(c->course_name));

    printf("course Duration ");
    scanf("%d",&c->duration);

}

