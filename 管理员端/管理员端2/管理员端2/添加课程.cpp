#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include<conio.h>
#include"function.h"
int inspect_lesson_count(char* a);
int inspect_lesson_day(char* a);
int inspect_lesson_id(char* a, lesson* head);
teacher* search_teacher(teacher* head, char* a);
void add_lesson(lesson* head, teacher* teacher_head)   
{
    lesson* p = (lesson*)malloc(sizeof(struct lesson));
    teacher* teacher_p = teacher_head->next;
    if (teacher_p->next == teacher_p)   //若教师链为空
    {
        printf("暂无教师信息，无法添加课程");
        system("pause");
        system("cls");
        return;
    }
    printf("***************************************************\n");
    printf("输入其他返回主菜单\n");
    printf("***************************************************\n\n\n");
    printf("***************************************************\n");
    printf("输入[1] 添加单个课程\n\n");
    printf("输入[2] 批量导入课程\n");
    char cin_first;
    getchar();
    cin_first = _getch();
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
            int flag = 0;
            printf("请输入您需要批量添加的课程名单所在的文件名称：\n");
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
        char printCount[99];
        char printDay[99];
        char printExamMonth[99];
        char printExamDay[99];
        char printExamLocation[99];
        char printBKMonth[99];
        char printBKDay[99];
        char printBKLocation[99];
        char inspect_gets[99];
        if (fscanf(file, "%20s %20s %20s %20s %20s %20s %20s %20s %20s %20s", printName, printID, printCount, printDay, printExamMonth, printExamDay, printExamLocation, printBKMonth, printBKDay, printBKLocation) != 10 || fgets(inspect_gets, 80, file) == NULL)
        {
            printf("\n***************************************************\n");
            printf("文件数据格式不正确\n");
            printf("***************************************************\n");
            system("pause");
            system("cls");
            return add_lesson(head, teacher_head);
        }
        rewind(file);//复位文件指针
        while (fscanf(file, "%20s %20s %20s %20s %20s %20s %20s %20s %20s %20s", printName, printID, printCount, printDay, printExamMonth, printExamDay, printExamLocation, printBKMonth, printBKDay, printBKLocation) == 10)
        {
            char DAY_ = ' ';
            if (atoi(printDay) == 7)
                char DAY_ = '日';
            else
                char DAY_ = printDay[0];
            if (printExamDay != 0)
                printf("No%d.课程名：%s  课程编号：%s  学分：%s  上课时间：星期%c  \n%s月%s日在%s考试 %s月%s日可以在%s补考\n", i, printName, printID, printCount, DAY_, printExamMonth, printExamDay, printExamLocation, printBKMonth, printBKDay, printBKLocation);
            if (printExamDay == 0)
                printf("No%d.课程名：%s  课程编号：%s  学分：%s  上课时间：星期%c (无考试信息) \n", i, printName, printID, printCount, DAY_);
            i++;
            printf("\n************************************************************\n");
        }
        printf("是否要导入这些教师信息？确认请输入1,输入其他默认为取消\n");
        char cin2[100];
        scanf("%s", cin2);
        if (strcmp(cin2, "1") == 0)
        {
            rewind(file);
            while (fscanf_s(file, "%21s%21s%21s%21s%21s%21s%21s%21s%21s%21s", printName, printID, printCount, printDay, printExamMonth, printExamDay, printExamLocation, printBKMonth, printBKDay, printBKLocation)==10)
            {
                lesson* p = (lesson*)malloc(sizeof(lesson));
                strcpy_s(p->name, printName);
                strcpy_s(p->id, printID);
                p->count = atoi(printCount);
                p->day = atoi(printDay);
                p->ex_month = atoi(printExamMonth);
                p->ex_date = atoi(printExamDay);
                strcpy_s(p->ex_location, printExamLocation);
                p->mk_month = atoi(printBKMonth);
                p->mk_date = atoi(printBKDay);
                strcpy_s(p->mk_location, printBKLocation);
                lesson* move = head->next;
                while (move->next->next != move->next)
                {
                    move = move->next;
                }
                p->next = move->next;
                move->next = p;
                printf("\n添加叫%s的课程\n", printName);
            }

            printf("添加成功！");
            fclose(file);
            system("pause");
            system("cls");
            return;
        }
    }
    if (cin_first == '1')
    {
        char cin_id[100];
        while (1)
        {
            system("cls");
            printf("***************************************************\n");
            printf("输入B返回\n");
            printf("***************************************************\n");
            printf("请输入要添加的九位课程编号：");
           
            scanf("%s", cin_id);
            if (strcmp(cin_id, "b") == 0 || strcmp(cin_id, "B") == 0)   //输入b则返回
            {
                system("cls");
                return;
            }
            if ((inspect_lesson_id(cin_id, head)) == 2)
            {
                printf("\n***************************************************\n");
                printf("请输入九位编号！");
                printf("\n***************************************************\n");
                system("pause");
            }
            if ((inspect_lesson_id(cin_id, head)) == 3)
            {
                printf("\n***************************************************\n");
                printf("请输入数字及大小写字母组合编号！");
                printf("\n***************************************************\n");
                system("pause");
            }
            if ((inspect_lesson_id(cin_id, head)) == 4)
            {
                printf("\n***************************************************\n");
                printf("该编号已存在，请更换编号！");
                printf("\n***************************************************\n");
                system("pause");
            }
            if ((inspect_lesson_id(cin_id, head)) == 1)
                break;
        }
            printf("\n***************************************************\n");
            printf("请输入要添加的课程名称：");
            char cin_name[100];
            scanf("%s", cin_name);
            printf("\n***************************************************\n");
           
            char cin_count[100];
            while (1)
            {
                printf("请输入要添加的课程学分：");
                scanf("%s", cin_count);
                if ((inspect_lesson_count(cin_count)) == 3 || (inspect_lesson_count(cin_count)) == 2)
                {
                    printf("\n***************************************************\n");
                    printf("请输入数字（不超过2位的整数）！");
                    printf("\n***************************************************\n");
                    system("pause");
                }
                if (inspect_lesson_count(cin_count) == 1)
                    break;
            }
                printf("\n***************************************************\n");
                char cin_day[100];
             while (1)
             {
                    printf("请输入要添加的课程上课时间（输入一位数字，如星期日则输入7）：");
                    
                    scanf("%s", cin_day);
                    if (inspect_lesson_day(cin_day) == 2 || inspect_lesson_day(cin_day) == 3)
                    {
                        printf("\n***************************************************\n");
                        printf("请输入正确的数字！");
                        printf("\n***************************************************\n");
                        system("pause");
                        
                    }
                    if (inspect_lesson_day(cin_day) == 1)
                        break;
             }
            
            printf("\n***************************************************\n");  //打印老师列表
            while (teacher_p->next != teacher_p)
            {
                printf("%s号%s", teacher_p->id, teacher_p->name);
                printf("\n***************************************************\n");
                teacher_p = teacher_p->next;
            }
            
            char cin_teacher_id[100];
            while (1)
            {
                printf("请指认该课程的任课老师编号：(输入B返回)");
                scanf("%s", cin_teacher_id);
                if (strcmp(cin_teacher_id, "B") == 0 || strcmp(cin_teacher_id, "b") == 0)
                {
                    system("cls");
                    return;
                }
                teacher_p = search_teacher(teacher_head, cin_teacher_id);//检索到此教师ID
                if (teacher_p == NULL)
                {
                    printf("\n***************************************************\n");
                    printf("未找到此教师！");
                    printf("\n***************************************************\n");
                    system("pause");

                }
                else
                    break;
            }
            p->teacher = teacher_p;
            strcpy_s(p->id, cin_id);
            strcpy_s(p->name, cin_name);
            p->count = atoi(cin_count);
            p->day = atoi(cin_day);
            p->fir_s = NULL;
            p->ex_date = 0;
            p->ex_month = 0;
            p->mk_date = 0;
            lesson* move = head->next;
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
        else
        {
            system("cls");
            return;
        }
}
