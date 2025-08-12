#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
int inspect_student_id(char* a, student* head);
void add_student(student* head)
{
    student* p = (student*)malloc(sizeof(struct student));
    printf("***************************************************\n");
    printf("输入其他返回主菜单\n");
    printf("***************************************************\n\n\n");
    printf("***************************************************\n");
    printf("输入[1] 添加单个学生\n\n");
    printf("输入[2] 批量导入学生\n");
    char cin_first;
    getchar();
    cin_first = _getch();
    if (cin_first == '1')
    {
       
        char cin_id[100];
        while (1)
        { 
        system("cls");
        printf("***************************************************\n");
        printf("输入B返回主菜单\n");
        printf("***************************************************\n\n\n");
        printf("请输入要添加的学生学号：");
            scanf("%s", cin_id);
            if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)   //输入b则返回
            {
                system("cls");
                return;
            }
            if ((inspect_student_id(cin_id, head)) == 2)
            {
                printf("\n***************************************************\n");
                printf("请输入正确的前两位学号（学院信息）！");
                printf("\n***************************************************\n");
                system("pause");
                
            }
            if ((inspect_student_id(cin_id, head)) == 3)
            {
                printf("\n***************************************************\n");
                printf("请输入八位数字学号！");
                printf("\n***************************************************\n");
                system("pause");
                
            }
            if ((inspect_student_id(cin_id, head)) == 4)
            {
                printf("\n***************************************************\n");
                printf("该学号已被占用，请更换！");
                printf("\n***************************************************\n");
                system("pause");
                
            }
            if ((inspect_student_id(cin_id, head)) == 1)
                break;
        }
        printf("\n***************************************************\n");
        printf("请输入要添加的学生姓名：");
        char cin_name[100];
        scanf("%s", cin_name);
        char cin_sex[100];
        while (1)
        {
            printf("\n***************************************************\n");
            printf("请输入要添加的学生性别（男生输入1，女生输入0）：");
            scanf("%s", cin_sex);
            if (strcmp(cin_sex, "1") != 0 && strcmp(cin_sex, "0") != 0)
            {
                printf("\n***************************************************\n");
                printf("请输入1或0！");
                printf("\n***************************************************\n");
                system("pause");

            }
            else break;
        }
        printf("\n***************************************************\n");
        printf("请输入要添加的学生登录密码：");
        char cin_psd[100];
        scanf("%s", cin_psd);
        strcpy_s(p->id, cin_id);
        strcpy_s(p->name, cin_name);
        p->sex = atoi(cin_sex);
        strcpy_s(p->psd, cin_psd);
        student* move = head->next;
        while (move->next->next != move->next)
        {
            move = move->next;
        }
        p->next = move->next;
        move->next = p;
        printf("\n***************************************************\n");
        printf("添加成功！");
        printf("\n***************************************************\n");
        system("pause");
        system("cls");
        return;
    }
    if (cin_first == '2')
    {
        system("cls");
        printf("***************************************************\n");
        printf("输入B主菜单\n");
        printf("***************************************************\n\n\n");
        FILE* file;
        char filename[1000];     //读取文件名称
        while (1)
        {
            printf("请输入您需要批量添加的学生名单所在的文件名称：\n");
            scanf("%s", filename);
            if (strcmp(filename, "b") == 0 || strcmp(filename, "B") == 0)
            {
                system("cls");
                return;
            }
            if (errno_t err = fopen_s(&file, filename, "r+") != 0)
            {
                printf("\n\n***************************************************");
                printf("\n无法打开文件！请检查文件名是否输入有误\n");
                printf("***************************************************\n");
                system("pause");
            }
            else
            {
                break;
            }
        }
        int i = 1;
        printf("\n***************************************************\n");
        char printName[99];
        char printID[99];
        char printPSD[99];
        char printSEX[99];
        char inspect_gets[99];
        if (fscanf(file, "%21s %21s %21s %21s", printName, printID, printPSD,printSEX) != 4)
        {
            printf("\n***************************************************\n");
            printf("文件数据格式不正确\n");
            printf("***************************************************\n");
            system("pause");
            system("cls");
            fclose(file);
            return add_student(head);
        }
        rewind(file);//复位文件指针
        while (fscanf(file, "%21s %21s %21s %21s", printName, printID, printPSD,printSEX) == 4)
        {
            if(printSEX[0] == '0')
            printf("No.%d %s ID:%s 密码:%s 女\n", i, printName, printID, printPSD);
            if (printSEX[0] == '1')
                printf("No.%d %s ID:%s 密码:%s 男\n", i, printName, printID, printPSD);
            if (printSEX[0] != '1'&& printSEX[0] != '0')
                printf("No.%d %s ID:%s 密码:%s 性别信息有误\n", i, printName, printID, printPSD);
            i++;
        }
        printf("\n***************************************************\n");
        printf("是否要导入这些学生信息？确认请输入1,输入其他默认为取消\n");
        char cin2[100];
        scanf("%s", cin2);
        if (strcmp(cin2, "1") == 0)
        {
            rewind(file);
            char Name[20];
            char ID[20];
            char PSD[20];
            char SEX[20];
            while (fscanf_s(file, "%s%s%s", Name, 21, ID, 11, PSD, 21, SEX,21) ==3)
            {
                
                student* p = (student*)malloc(sizeof(student));
                strcpy_s(p->name, Name);
                strcpy_s(p->id, ID);
                strcpy_s(p->psd, PSD);
                p->sex = atoi(SEX);
                student* move = head->next;
                while (move->next->next != move->next)
                {
                    move = move->next;
                }
                p->next = move->next;
                move->next = p;
            }

            printf("添加成功！");
            fclose(file);
            system("pause");
            system("cls");
            return;
        }
        else {
            fclose(file);
            system("cls");
            return;
        }
    }
}