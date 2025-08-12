#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
lesson* search_lesson(lesson* head, char* a);
int inspect_exam_day(int a, int month);
int inspect_exam_month(char* a);
void add_exam(lesson* head)
{
    lesson* move = head->next;
    if (move->next == move)
    {
        printf("*****************************\n");
        printf("        暂无课程数据\n");
        printf("*****************************\n\n");
        system("pause");
        system("cls");
        return;
    }
    printf("***************************************************\n");
    printf("输入B返回主菜单\n");
    printf("***************************************************\n\n\n");        //打印课表
    printf("您的课程：\n");
    printf("***************************************************\n");
    int i = 1;
    while (move->next != move)
    {
        printf("No%d.%s号%s", i, move->id, move->name);
        if (move->ex_date != 0)
            printf("（已有考试信息）");
        printf("\n***************************************************\n");
        move = move->next;
        i++;
    }
    printf("请输入要添加考试的课程编号(输入b返回)：");
    char cin_id[100] = "";
    scanf("%s", cin_id);
    if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)   //输入b则返回
    {
        system("cls");
        return;
    }
    move = search_lesson(head, cin_id);
    if (move == NULL)
    {
        printf("\n***************************************************\n");
        printf("请输入正确的课程编码！");
        printf("\n***************************************************\n");
        system("pause");
        system("cls");
        return add_exam(head);
    }
    system("cls");
    printf("****************************************************\n");
    printf("正在给%s号 %s添加考试", move->id, move->name);
    printf("\n***************************************************\n");
   
    char cin_month[100] = "";
    while (1)
    { 
        printf("\n***************************************************\n");
        printf("请输入考试月份：");
        scanf("%s", cin_month);
        if (inspect_exam_month(cin_month) == 2 || inspect_exam_month(cin_month) == 3)
        {
            printf("\n***************************************************\n");
            printf("请输入正确的月份！");
            printf("\n***************************************************\n");
            system("pause");
        }
        if (inspect_exam_month(cin_month) == 1)
            break;
    }
    
    char cin_day[100] = "";
    while (1)
    {
        printf("\n***************************************************\n");
        printf("请输入考试日期：");
        scanf("%s", cin_day);
        if (inspect_exam_day(atoi(cin_day), atoi(cin_month)) != 1)
        {
            printf("\n***************************************************\n");
            printf("请输入正确的日期！");
            printf("\n***************************************************\n");
            system("pause");

        }
        else
            break;
    }
    printf("\n***************************************************\n");
    printf("请输入考试地点：");
    char cin_location[100] = "";
    scanf("%s", cin_location);  
    char cin_month2[100] = "";
    while (1)
    {
        printf("\n***************************************************\n");
        printf("请输入补考月份：");
        scanf("%s", cin_month2);
        if (inspect_exam_month(cin_month2) == 2 || inspect_exam_month(cin_month2) == 3)
        {
            printf("\n***************************************************\n");
            printf("请输入正确的月份！");
            printf("\n***************************************************\n");
            system("pause");
        }
        else
            break;
    }
    char cin_day2[100];
    while (1)
    {
        printf("\n***************************************************\n");
        printf("请输入补考日期：");

        scanf("%s", cin_day2);
        if (inspect_exam_day(atoi(cin_day2), atoi(cin_month)) != 1)
        {
            printf("\n***************************************************\n");
            printf("请输入正确的日期！");
            printf("\n***************************************************\n");
            system("pause");
        }
        else
            break;
    }
    printf("\n***************************************************\n");
    printf("请输入补考地点：");
    char cin_location2[100];
    scanf("%s", cin_location2);
    move->ex_date = atoi(cin_day);
    move->ex_month = atoi(cin_month);
    strcpy_s(move->ex_location, cin_location);
    move->mk_date = atoi(cin_day2);
    move->mk_month = atoi(cin_month2);
    strcpy_s(move->mk_location, cin_location2);

    printf("\n***************************************************\n");
    printf("考试添加成功！");
    printf("\n***************************************************\n");
    system("pause");
    system("cls");
}