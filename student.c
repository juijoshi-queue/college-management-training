#include<stdio.h>
#include<stdlib.h>
#include<mysql.h>
extern MYSQL *conn;
int courseExists(int course_id);

struct student
{
    int id,course_id,age,year;
    char name[20],contact[15],email[50],add[50];
};

//Reads all students from db into array
int loadStudents(struct student stud[])
{
    int count=0;
    if(mysql_query(conn,"SELECT name,id,course_id,year,age,email,contact,address FROM student"))
    {
        printf("Load failed : %s\n",mysql_error(conn));
        return 0;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;
    while((row = mysql_fetch_row(res))!=NULL && count<100)
    {
        snprintf(stud[count].name,sizeof(stud[count].name),"%s",row[0]);
        stud[count].id = atoi(row[1]);
        stud[count].course_id = atoi(row[2]);
        stud[count].year = atoi(row[3]);
        stud[count].age = atoi(row[4]);
        snprintf(stud[count].email,sizeof(stud[count].email),"%s",row[5]);
        snprintf(stud[count].contact,sizeof(stud[count].contact),"%s",row[6]);
        snprintf(stud[count].add,sizeof(stud[count].add),"%s",row[7]);
        count++;
    }
    mysql_free_result(res);
    return count;
}

//saves 1 new student into db
int insertStudent(struct student *s)
{
    char query[500];
    snprintf(query,sizeof(query),"INSERT INTO student(name,id,course_id,year,age,email,contact,address)"
    "VALUES('%s',%d,%d,%d,%d,'%s','%s','%s')",
    s->name,s->id,s->course_id,s->year,s->age,s->email,s->contact,s->add);
    if(mysql_query(conn,query))
   {
      printf("Could not save to MYSQL : %s\n",mysql_error(conn));
      return 0;
   }
    return 1;
}

//saves changed details of 1 student to db
int updateStudentInDB(struct student *s)
{
    char query[500];
    snprintf(query,sizeof(query),"UPDATE student SET name='%s',course_id=%d,year=%d,age=%d,"
    "email='%s',contact='%s',address='%s' WHERE id = %d",s->name,s->course_id,s->year,s->age,s->email,s->contact,s->add,s->id);
    if(mysql_query(conn,query))
   {
     printf("Could not update in MYSQL : %s\n",mysql_error(conn));
     return 0;
   }
   return 1;
}

//deletes student with this id from db
int deleteStudentFromDB(int id)
{
    char query[100];
    snprintf(query,sizeof(query),"DELETE FROM student WHERE id = %d",id); 
    if(mysql_query(conn,query))
   {
     printf("Could not delete from MYSQL : %s\n",mysql_error(conn));
     return 0;
   }
   return 1;
}

//checks if student with this id already exists in db
int studentExists(int id)
{
    char query[100];
    snprintf(query,sizeof(query),"SELECT 1 FROM student WHERE id = %d",id);
    if (mysql_query(conn, query))
      return 0;
    MYSQL_RES *res = mysql_store_result(conn);
    int found = (mysql_num_rows(res) > 0);
    mysql_free_result(res);
    return found;
}

static void clearInput()
{
    int c=getchar();
    while(c!='\n'&&c!=EOF)
        c=getchar();
}

static void readLine(char str[],int size)
{
    if(fgets(str,size,stdin)==NULL)
    {
        str[0]='\0';
        return;
    }
    int i=0;
    while(str[i]!='\0'&&str[i]!='\n')
        i++;
    if(str[i]=='\n')
        str[i]='\0';
    else
        clearInput();
}

//takes details of n new students from user
void create_stud(struct student s[],int n)
{
   clearInput();  
   for(int i=0;i<n;i++)
   {
        printf("Enter name of student%d : ",i+1);
        readLine(s[i].name,sizeof(s[i].name));
        printf("Enter id of student%d : ",i+1);
        scanf("%d",&s[i].id);
        if(studentExists(s[i].id))
        {
            printf("student id already exists. Skipping\n");
            clearInput();
            continue;
        }
        printf("Enter course_id of student%d : ",i+1);
        scanf("%d",&s[i].course_id);
        if(!courseExists(s[i].course_id))
        {
            printf("Course does not exists skipping\n");
            clearInput();
            continue;
        }
        printf("Enter year of student%d : ",i+1);
        scanf("%d",&s[i].year);
        printf("Enter age of student%d : ",i+1);
        scanf("%d",&s[i].age);
        printf("Enter email of student%d : ",i+1);
        scanf("%s",s[i].email);
        printf("Enter contact of student%d : ",i+1);
        scanf("%s",s[i].contact);
        clearInput();
        printf("Enter address of student%d : ",i+1);
        readLine(s[i].add,sizeof(s[i].add));
        insertStudent(&s[i]);
    }

}
//displays all students in table
void view_all(struct student s[],int n)
{   
    printf("----All Student Records----\n");
    printf("-----------------------------------------------------------------------------------\n");
    printf("student | name  | id | course_id | year | age | email | contact | address\n");
    printf("-----------------------------------------------------------------------------------\n");
    for(int i=0;i<n;i++)
    {
     printf("%-8d %-18s %-8d %-10d %-8d %-6d %-25s %-15s %-25s\n",i+1,s[i].name,s[i].id,s[i].course_id,s[i].year,s[i].age,s[i].email,s[i].contact,s[i].add);
    }
    printf("-----------------------------------------------------------------------------------\n");
}

void linear_search(struct student s[],int n)
{
    int target,found=0;
    printf("Enter student id to search : ");
    scanf("%d",&target);
    for(int i=0;i<n;i++)
    {
        if(s[i].id==target)   
        {
            printf("\nRecord found\n");
            printf("student%d id : %d\n",i+1,s[i].id);
            printf("student%d name : %s\n",i+1,s[i].name);
            printf("student%d course_id : %d\n",i+1,s[i].course_id);
            printf("student%d year : %d\n",i+1,s[i].year);
            printf("student%d age : %d\n",i+1,s[i].age);
            printf("student%d email : %s\n",i+1,s[i].email);
            printf("student%d contact : %s\n",i+1,s[i].contact);
            printf("student%d address : %s\n",i+1,s[i].add);
            found=1;
            break;
        }
    }
        if(found==0)
        {
            printf("\nRecord Not found\n");
        }
}

//asks for student id & deletes that student from db & array
int delete(struct student s[],int n)
{
    int target,j;
    int found=0;
    printf("Enter id to delete data: ");
    scanf("%d",&target);
    for(int i=0;i<n;i++)
    {
        if(s[i].id==target)
        {
            found=1;
            if(!deleteStudentFromDB(target))
              return n;
        for(j=i;j<n-1;j++)
        {
            s[j]=s[j+1];
        }
        n--;
        printf("Data deleted.\n");
        break;
        }
    }
    if(found==0)
    {
        printf("student not found\n");
    }
    return n;
}

//asks for student id & lets the user change data
void update(struct student s[],int n)
{
    int ch,target,i;
    printf("Enter id to update data : ");
    scanf("%d",&target);

    //if id is invalid, shows student not found
    if(!studentExists(target))
    {
        printf("student not found\n");
        return;
    }
    do
    {
      printf("\n----Update data----\n");
      printf("1.Update name\n2.Update email\n3.Update age\n4.Update contact\n5.Update address\n6.Exit\n");
      printf("Where do you need to update? :");
      scanf("%d",&ch);
      for(i=0;i<n;i++)
    {
       if(s[i].id==target)
      {
         switch(ch)
       {
         case 1:clearInput();
         printf("Before updating name=%s\n",s[i].name);
         printf("Enter new name:");
         readLine(s[i].name,sizeof(s[i].name));
         printf("After updating name=%s\n",s[i].name);
         break;
         case 2:
         printf("Before updating email=%s\n",s[i].email);
         printf("Enter new email:");
         scanf("%s",s[i].email);
         printf("After updating email=%s\n",s[i].email);
         break;
         case 3:
         printf("Before updating age=%d\n",s[i].age);
         printf("Enter new age:");
         scanf("%d",&s[i].age);
         printf("After updating age=%d\n",s[i].age);
         break;
         case 4:
         printf("Before updating contact=%s\n",s[i].contact);
         printf("Enter new contact:");
         scanf("%s",s[i].contact);
         printf("After updating contact=%s\n",s[i].contact);
         break;
         case 5:clearInput();
         printf("Before updating address=%s\n",s[i].add);
         printf("Enter new address:");
         readLine(s[i].add,sizeof(s[i].add));
         printf("After updating address=%s\n",s[i].add);
         break;
         case 6:return;
         default:printf("Invalid choice\n");
       }
       updateStudentInDB(&s[i]);
    }
}
}while(ch!=6);
return;
}

//main menu for student operations
void studentMenu()
{  
    struct student s[100];
    int ch,n,total=0;
    total=loadStudents(s); 
    while(1)
    {
        printf("----Student Record Operations----\n");
        printf("1.Insert student Record\n2.Display all Records\n3.Display specific Record\n4.Delete record\n5.Update data\n6.Exit\n");
        printf("Enter choice : ");
        scanf("%d",&ch);  
        switch(ch)
        {
            case 1: 
            printf("Enter how many student records do you want to insert : ");
            scanf("%d",&n);
            if(total+n>100)
            {
                printf("Not enough space\n");
                break;
            }
            create_stud(s+total,n);
            total=loadStudents(s);
            break;
            case 2: view_all(s,total);
            break;
            case 3: linear_search(s,total);
            break;
            case 4:total = delete(s,total);
            break;
            case 5: update(s,total);
            break;
            case 6: return;
            default: printf("Invalid choice\n");
        }
    }
}