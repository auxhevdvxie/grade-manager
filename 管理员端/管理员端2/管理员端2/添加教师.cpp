#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
void add_teacher(teacher* head)
{
    printf("***************************************************\n");
    printf("输入其他返回主菜单\n");
    printf("***************************************************\n\n\n");
    printf("***************************************************\n");
    printf("输入[1] 添加单个教师\n\n");
    printf("输入[2] 批量导入教师\n");
    char cin_first;
    getchar();
    cin_first = _getch();
    if (cin_first == '1')
    {
        system("cls");
        teacher* p = (teacher*)malloc(sizeof(struct teacher));
        printf("***************************************************\n");
        printf("输入B返回主菜单\n");
        printf("***************************************************\n\n\n");
    char cin_id[100];
    while (1)
    {
        printf("***************************************************\n");
        printf("请输入要添加的教师编号：");
        scanf("%s", cin_id);
        if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)   //输入b则返回
        {
            system("cls");
            return;
        }
        if (strlen(cin_id) != 8)
        {
            printf("\n***************************************************\n");
            printf("请输入八位编号！");
            printf("\n***************************************************\n");
            system("pause");
        }
        else
            break;
    }

    char cin_name[100];
        printf("\n***************************************************\n");
        printf("请输入要添加的教师姓名：");
        scanf("%s", cin_name);
        printf("\n***************************************************\n");
        printf("请输入要添加的教师登陆密码：");
        char cin_psd[100];
        scanf("%s", cin_psd);
        strcpy_s(p->name, cin_name);
        strcpy_s(p->id, cin_id);
        strcpy_s(p->psd, cin_psd);
        teacher* move = head->next;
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
            printf("请输入您需要批量添加的教师名单所在的文件名称：\n");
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
        char inspect_gets[99];
        if (fscanf(file, "%20s %20s %20s", printName, printID, printPSD) != 3 || fgets(inspect_gets, 80, file) == NULL)
        {
            printf("\n***************************************************\n");
            printf("文件数据格式不正确\n");
            printf("***************************************************\n");
            system("pause");
            system("cls");
            return add_teacher(head);
        }
        rewind(file);//复位文件指针
        while (fscanf(file, "%20s %20s %20s", printName, printID, printPSD) == 3)
        {
            printf("No.%d %s ID:%s 密码:%s\n", i, printName, printID, printPSD);
            i++;
        }
        printf("\n***************************************************\n");
        printf("是否要导入这些教师信息？确认请输入1,输入其他默认为取消\n");
        char cin2[100];
        scanf("%s", cin2);
        if (strcmp(cin2, "1") == 0)
        {
            rewind(file);
            char Name[21];
            char ID[20];
            char PSD[21];
            while (fscanf_s(file, "%s%s%s", Name, 21, ID, 11, PSD, 21) ==3)
            {
                teacher* p = (teacher*)malloc(sizeof(teacher));
                strcpy_s(p->name, Name);
                strcpy_s(p->id, ID);
                strcpy_s(p->psd, PSD);
                teacher* move = head->next;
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
    else
    {
        system("cls");
        return;
    }
}