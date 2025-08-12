#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
student* search_student(student* head, char* a);
void Quality_Give(student* head_s, Quality* head_q)
{
    getchar();
    printf("\n***************************************************\n");
    printf("            点击[1]查询素质类情况\n\n");
    printf("          点击[2]给学生分配素质类奖项");
    printf("\n***************************************************\n");
    char a = _getch();
    if (a == '2')
    {
        Quality* p2 = head_q->next;
        if (p2->next == p2)
        {
            printf("无素质类数据！\n");
            system("pause");
            system("cls");
            return;
        }
        student* p = head_s->next;
        printf("\n***************************************************\n");  //打印列表
        int i = 1;
        while (p->next != p)
        {
            printf("No%d.%s号%s", i, p->id, p->name);
            printf("\n***************************************************\n");
            p = p->next;
            i++;
        }
        char cin_id[1000];
        while (1)
        {
            printf("请输入要添加素质类的学生编号（输入B返回）：");

            scanf("%s", cin_id);
            if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)   //输入b则返回
            {
                system("cls");
                return;
            }
            if (strlen(cin_id) != 8)
            {
                printf("\n\n***************************************************\n");
                printf("请输入正确的编号！");
                printf("\n***************************************************\n");
                system("pause");
                
            }
            p = search_student(head_s, cin_id);
            if (p == NULL)
            {
                printf("\n\n***************************************************\n");
                printf("未找到此学生，请重新输入编号！");
                printf("\n***************************************************\n");
                system("pause");
                
            }
            if (p != NULL)
                break;
        }
        system("cls");

        printf("\n***************************************************\n");
        while (p2->next != p2)
        {
            if (p2->type == 1)
                printf("项目:%s,ID:%s", p2->project_name, p2->project_id);
            if (p2->type == 0)
                printf("论文:%s,ID:%s", p2->paper_name, p2->paper_id);
            printf("\n***************************************************\n");
            p2 = p2->next;
        }
        printf("\n请输入要添加的素质类项目编号(输入B返回)：");
        while (1)
        {
            char cin_id2[1000];
            scanf("%s", cin_id2);
            if (strcmp(cin_id2, "b") || strcmp(cin_id2, "B") == 0)
                p2 = head_q->next;
            int flag = 0;//标识是否找到此素质类
            while (p2->next != p2)
            {
                if (strcmp(p2->paper_id, cin_id2) == 0 || strcmp(p2->project_id, cin_id2) == 0)
                {
                    flag = 1;
                    break;
                }
                p2 = p2->next;
            }
            if (flag == 0)
            {
                printf("\n\n***************************************************\n");
                printf("未找到此素质类项目，请重新输入编号！");
                printf("\n***************************************************\n");
                printf("\n请输入要添加的素质类项目编号(输入B返回)：");
            }
            if (flag == 1)
            {
                student_Quality* p_sq = p->fir_q->next;
                while (p_sq->next != p_sq)
                {
                    p_sq = p_sq->next;
                }
                p_sq->Quality = p2;
                student_Quality* p_sq2 = (student_Quality*)malloc(sizeof(student_Quality));
                p_sq->next = p_sq2;
                p_sq2->next = p_sq2;
                break;
            }
        }

        printf("\n\n***************************************************\n");
        printf("添加成功！点击1继续添加，点击其他返回");
        printf("\n***************************************************\n");
        char a = _getch();
        if (a == '1')
            return Quality_Give(head_s, head_q);
        else
        {
            system("cls");
            return;
        }
    }
    if (a == '1')
    {
        while (1)
        {
            Quality* p2 = head_q->next;
            printf("\n***************************************************\n");
            while (p2->next != p2)
            {
                if (p2->type == 1)
                    printf("项目:%s,ID:%s", p2->project_name, p2->project_id);
                if (p2->type == 0)
                    printf("论文:%s,ID:%s", p2->paper_name, p2->paper_id);
                printf("\n***************************************************\n");
                p2 = p2->next;
            }
            char cin_id2[1000];
            while (1)
            {
                printf("\n请输入要查询的素质类项目编号(输入B返回)：");
                scanf("%s", cin_id2);
                if (strcmp(cin_id2, "b") ==0|| strcmp(cin_id2, "B") == 0)
                {
                    system("cls");
                    return;
                }
                p2 = head_q->next;
                int flag = 0;//标识是否找到此素质类
                while (p2->next != p2)
                {
                    if (strcmp(p2->paper_id, cin_id2) == 0 || strcmp(p2->project_id, cin_id2) == 0)
                    {
                        flag = 1;
                        break;
                    }
                    p2 = p2->next;
                }
                if (flag == 0)
                {
                    printf("\n\n***************************************************\n");
                    printf("未找到此素质类项目，请重新输入编号！");
                    printf("\n***************************************************\n");
                    system("pause");
                }
                if (flag == 1)
                    break;
            }
            system("cls");
            if (p2->type == 0)
            {
                printf("\n***************************************************\n");
                printf("%s\n", p2->paper_name);
                printf("ID:%s,论文类\n", p2->paper_id);
                printf("出版日期：%d年%d月%d日\n", p2->publish_year, p2->publish_month, p2->publish_date);
                printf("指导教师：%s\n", p2->teacher);
                printf("期刊名称：%s\n", p2->magazine_name);
                printf("论文等级：%s\n", p2->paper_level);
                printf("分值：%.1f", (float)p2->mark / 10);
                printf("\n***************************************************\n");
            }
            if (p2->type == 1)
            {
                printf("\n***************************************************\n");
                printf("%s\n", p2->project_name);
                printf("ID:%s,项目类\n", p2->project_id);
                printf("立项日期：%d年%d月%d日\n", p2->set_year, p2->set_month, p2->set_date);
                printf("结项日期：%d年%d月%d日\n", p2->end_year, p2->end_month, p2->end_date);
                printf("指导教师：%s\n", p2->teacher);
                printf("分值：%.1f", (float)p2->mark / 10);
                printf("\n***************************************************\n");
            }
            printf("点击[1]继续查询，点击其他返回\n\n\n");
            getchar();
            a = _getch();
            if (a != '1')
            {
                system("cls");
                break;
            }
        }
    }
}