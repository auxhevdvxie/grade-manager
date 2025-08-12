#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
void print_student(student* head)
{
    student* p = head->next;
    printf("\n***************************************************\n");  //´òÓ¡ÁÐ±í
    int i = 1;
    while (p->next != p)
    {
        printf("No%d.%sºÅ%s,%s %s", i, p->id, p->name, p->coll_id, p->sex);
        printf("\n***************************************************\n");
        p = p->next;
        i++;
    }
    system("pause");
    system("cls");
    return;
}