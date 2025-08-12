#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
teacher* search_teacher(teacher* head, char* a);
void print_teacher(teacher* head, Quality* head_q)
{
    teacher* p = head->next;
    printf("\n***************************************************\n");  //打印列表
    int i = 1;
    while (p->next != p)
    {
        printf("No%d.%s号%s，密码：%s", i, p->id, p->name, p->psd);
        printf("\n***************************************************\n");
        p = p->next;
        i++;
    }
    char cin_id[100];
    while (1)
    {
        printf("\n***************************************************\n");
        printf("请输入要查询的教师编号(输入B返回):");
        scanf("%s", cin_id);
        if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)
        {
            system("cls");
            return;
        }
        p = search_teacher(head, cin_id);
        if (p == NULL)
        {
            printf("\n***************************************************\n");
            printf("未找到此教师，请重新输入！\n");
            system("pause");
        }
        else
        {
            break;
        }
    }
    printf("\n\n\n\n                  您查找的教师:\n");
    printf("***************************************************\n");
    printf("              教师姓名：%s\n", p->name);
    printf("              教师编号:%s\n", p->id);
    teacher_lesson* p2 = p->fir_l->next;
    if (p2->next == p2)
    {
        printf("\n***************************************************\n");
        printf("该老师未教任何课程\n");
        printf("***************************************************\n");
    }
    else
    {
        printf("任教课程:\n");
        printf("***************************************************\n");
        int i = 1;
        while (p2->next != p2)
        {
            printf("No.%d 课程:%s\n", i, p2->lesson->name);
            p2 = p2->next;
            i++;
        }
        printf("***************************************************\n");
    }
    Quality* p3 = head_q->next;
    printf("\n指导的素质类信息：\n");
    int flag = 0;   //表明是否有指导的素质类
    if (p3->next != p3)
    {
        while (p3->next != p3)
        {
            if (p3->teacher==p)
            {
                flag = 1;
                printf("\n***************************************************\n");
                if (p3->type == 0)
                {
                    printf("论文:  %s", p3->paper_name);
                }
                if (p3->type == 1)
                {
                    printf("项目:  %s", p3->project_name);
                }
            }
            p3 = p3->next;
        }
    }
    if (flag == 0)
    {
        printf("\n***************************************************\n");
        printf("暂无");
    }
    printf("\n***************************************************\n");
    printf("\n\n\n\n点击[1]继续查询,点击其他任意键退出\n\n");
    getchar();
    char a = _getch();
    if (a == '1')
    {
        return print_teacher(head, head_q);
    }
    else
    {
    system("cls");
    return;
    }
   
}