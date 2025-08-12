#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
lesson* search_lesson(lesson* head, char* a);
void print_lesson(lesson* head)
{
    lesson* p = head->next;
    
    printf("\n***************************************************\n");  //打印列表
    int i = 1;
    while (p->next != p)
    {
        if (p->ex_date != 0)
            printf("No%d.%s号%s，教师：%s, %d月%d日在%s考试", i, p->id, p->name, p->teacher->name, p->ex_month, p->ex_date, p->ex_location);
        else
            printf("No%d.%s号%s，教师：%s", i, p->id, p->name, p->teacher->name);
        printf("\n***************************************************\n");
        p = p->next;
        i++;
    }
    
        char cin_id[100];
        while (1)
        {
            printf("\n***************************************************\n");
            printf("请输入要查询的课程编号(输入B返回):");
            scanf("%s", cin_id);
            if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)
            {
                system("cls");
                return;
            }
            p = search_lesson(head, cin_id);
            if (p == NULL)
            {
                printf("\n***************************************************\n");
                printf("未找到此课程，请重新输入！\n");
                system("pause");
            }
            else
            {
                break;
            }
        }
        system("cls");
        lesson*p3 = head->next;
        lesson_student* p2 = p3->fir_s->next;
        if (p2->next == p2)
        {
            printf("\n***************************************************\n");
            printf("没有学生选择此课程\n");
            printf("***************************************************\n");
        }
        else
        {
            int i = 0;
            while (p2->next != p2)
            {
                i++;
                printf("\n***************************************************\n");
                printf("No.%d %s%s", i,p2->student->belong->id, p2->student->belong->name);
                p2 = p2->next;
            }
            printf("\n***************************************************\n");
            printf("               课程:%s", p->name);
            printf("\n***************************************************\n");
            printf("              共有%d名学生选择此课程", i);
        }
        printf("\n***************************************************\n");
        printf("               学分：%d\n", p->count);
        if (p->day == 7)
            printf("\n               周日上课\n");
        else
            printf("\n               周%d上课\n", p->day);
        printf("\n               教师：%s\n", p->teacher);
        if (p->ex_date == 0)
        {
            printf("\n               无考试信息\n");
            printf("***************************************************\n\n");
        }
        else
        {
            printf("\n%d月%d日在%s考试\n", p->ex_month, p->ex_date, p->ex_location);
            printf("\n%d月%d日在%s补考\n", p->mk_month, p->mk_date, p->mk_location);
            printf("\n***************************************************\n\n");
        }
        printf("继续查询请点击[1],按其他任意键返回\n\n");
        char a;
        getchar();
        a = _getch();
        if (a != '1')
        {
            system("cls");
            return;
        }
        if (a == '1')
        {
            system("cls");
            return print_lesson(head);
        }
}