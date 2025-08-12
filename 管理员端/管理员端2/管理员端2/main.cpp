#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include"function.h"
int Change_Majors(student* Head_stu);
void add_lesson(lesson* head, teacher* teacher_head);
void add_exam(lesson* head);
void add_student(student* head);
void add_teacher(teacher* head);
void print_student(student* head);
void print_lesson(lesson* head);
void print_teacher(teacher* head,Quality*head_q);
void readfile(student* const head_s, lesson* const head_l, teacher* const head_t, Quality* const head_q);
void Quality_Give(student* head_s, Quality* head_q);
void deledt_teacher(teacher* Head_tea, lesson* Head_les);
void savestudent_Quality(student* const head_s, Quality* const head_q);
int Change_Majors(student* Head_stu);
int main()
{
    teacher* head_t = (teacher*)malloc(sizeof(teacher));
    student* head_s=(student*)malloc(sizeof(student));
    lesson* head_l = (lesson*)malloc(sizeof(lesson));
    Quality* head_q = (Quality*)malloc(sizeof(Quality));
    readfile(head_s, head_l, head_t,head_q);


    while (1)
    {
        printf("\n\n                    欢迎使用管理员端\n");
        printf("         *******************************************\n");
        printf("                   [1]加课程   [2]加考试\n");
        printf("\n                   [3]转专业   [4]加学生\n");
        printf("\n                   [5]打印学生   [6]加老师\n");
        printf("\n                  [7]查询课程   [8]查询老师\n");
        printf("\n                  [9]素质类操作   \n");
        printf("\n                  [A]删除课程   [B]删除老师\n");
        printf("\n                  [C]修改课程   [B]删除学生\n");
        printf("         *******************************************\n");
        char enter[100];
        scanf("%s", &enter);
        if (strlen(enter) > 1)
        {
            system("cls");
            continue;
        }
        if (enter[0] >= '0' && enter[0] <= '9' || enter[0] == 'X' || enter[0] == 'x' || enter[0] == 'a')
            switch (enter[0])
            {
            case '1':
                system("cls");
                add_lesson(head_l, head_t);
                break;
            case '2':
                system("cls");
                add_exam(head_l);
                break;

            case '3':
                system("cls");
                Change_Majors(head_s);  
                break;
            case '4':
                system("cls");
                add_student(head_s);
                break;
            case '5':
                system("cls");
                print_student(head_s);
                break;
            case '6':
                system("cls");
                add_teacher(head_t);
                break;
            case'7':
                system("cls");
                print_lesson(head_l);
                break;
            case'8':
                system("cls");
                print_teacher(head_t, head_q);
                break;
            case'9':
                system("cls");
                Quality_Give(head_s, head_q);
                break;
            case'x':
                savestudent_Quality(head_s, head_q);
                break;
            case'a':
                deledt_teacher(head_t, head_l);
                break;
            case'X':
                return 0;
            }
        else
        {
            system("cls");
            continue;
        }
    }
 
}