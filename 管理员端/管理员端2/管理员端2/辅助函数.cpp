#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include"function.h"
lesson* search_lesson(lesson* head, char* a)
{
    lesson* p = head->next;
    while (p->next != p)
    {
        if (strcmp(p->id, a) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
teacher* search_teacher(teacher* head, char* a)
{
    teacher* p = head->next;
    while (p->next != p)
    {
        if (strcmp(p->id, a) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
student* search_student(student* head, char* a)
{
    student* p = head->next;
    while (p->next != p)
    {
        if (strcmp(p->id, a) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
int inspect_lesson_id(char* a, lesson* head)
{
    if (strlen(a) != 9)
    {
        return 2;
    }
    for (int i = 0; a[i] != '\0'; i++)
    {
        if (!(a[i] >= '0' && a[i] <= '9' || a[i] >= 'a' && a[i] <= 'z' || a[i] >= 'A' && a[i] <= 'Z'))
        {
            return 3;
        }
    }
    lesson* p = head->next;
    while (p->next != p)
    {
        if (strcmp(p->id, a) == 0)
            return 4;
        p = p->next;
    }
    return 1;
}
int inspect_lesson_count(char* a)
{
    if (strlen(a) > 2 || strlen(a) == 0)
    {
        return 2;
    }
    for (int i = 0; a[i] != '\0'; i++)
    {
        if (!(a[i] >= '0' && a[i] <= '9'))
        {
            return 3;
        }
    }
    return 1;
}
int inspect_lesson_day(char* a)
{
    if (strlen(a) > 1 || strlen(a) == 0)
    {
        return 2;
    }
    for (int i = 0; a[i] != '\0'; i++)
    {
        if (!(a[i] >= '1' && a[i] <= '7'))
        {
            return 3;
        }
    }
    return 1;
}
int inspect_exam_month(char* a)
{
    if (strlen(a) > 2 || strlen(a) == 0)
    {
        return 2;
    }
    if (strlen(a) == 1)
    {
        if (a[0] < '1' || a[0]>'9')
        {
            return 3;
        }
    }
    if (strlen(a) == 2 && a[0] != '1')
        return 3;
    if (strlen(a) == 2)
    {
        if (a[1] != '0' && a[1] != '1' && a[1] != '2')
            return 3;
    }
    return 1;
}
int inspect_exam_day(int a, int month)
{
    if (a < 0 || a>31)
        return 2;
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        if (a > 30)
            return 2;
    }
    if (month == 2)
        if (a > 29)
            return 2;
    return 1;
}
int inspect_student_id(char *a, student* head)
{
    if (strlen(a) != 8)
        return 3;
    for (int i = 0; i < 8; i++)
    {
        if (a[i] > '9' || a[i] < '0')
            return 3;
    }
    if (a[0] != '5')
        return 2;
    if (a[1] != '0' && a[1] != '1' && a[1] != '2')
        return 2;
    student* p = head->next;
    while (p->next != p)
    {
        if (strcmp(p->id, a) == 0)
            return 4;
        p = p->next;
    }
    return 1;
}