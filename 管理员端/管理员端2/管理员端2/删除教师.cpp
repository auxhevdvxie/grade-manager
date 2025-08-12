#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include<graphics.h>
#include<conio.h>
#include <tchar.h>
#include"struct.h"
#include"function.h"
void deledt_teacher(teacher* Head_tea, lesson* Head_les);
void deledt_teacher(teacher* Head_tea, lesson* Head_les) {
	char ready_teacher[11];
	printf_s("请按照提示输入您要删除的教师编码。\n");
	while (1) {
		printf_s("按0开始修改，按1取消修改\n");
		int decide_ss;
		scanf_s("%d", &decide_ss);
		getchar();
		if (decide_ss == 1)

			return;                 //连接上一级函数
		else if (decide_ss != 0)

		{
			printf("请输入正确选项！\n");
			continue;
		}
		break;
	}
	teacher* temp_search_teacher = Head_tea;
	teacher* front_teacher = Head_tea;
	int flag1 = 0;
	while (1) {
		printf_s("请输入您要删除的教师编码（输入“取消输入”取消修改）：\n");
		gets_s(ready_teacher);
		if (strcmp(ready_teacher, "取消修改") == 0)
			return;   //链接上一层函数
		while (temp_search_teacher->next != temp_search_teacher) {
			if (strcmp(temp_search_teacher->id, ready_teacher) == 0) {
				flag1 = 1;
				break;
			}
			front_teacher = temp_search_teacher;
			temp_search_teacher = temp_search_teacher->next;
		}
		if (flag1 == 1)
			break;
		else
			printf("该教师不存在！请输入正确的教师编码！\n");
	}    //读入教师信息
	int flag2 = 0;
	while (1) {
		printf_s("请确认是否删除教师：");
		printf_s("%s  %s\n", temp_search_teacher->id, temp_search_teacher->name);
		printf_s("输入0确认删除，输入1取消删除\n");
		scanf_s("%s", flag2);
		getchar();
		if (flag2 == 0)
			break;
		else if (flag2 == 1)
			return;
		else
			printf("请输入正确选项！");
	}     //确认修改

	//开始修改

	//将该教师任课课程的教师指针赋空
	teacher_lesson* delete_teacher_lesson = temp_search_teacher->fir_l->next;
	lesson* reacord_lesson = NULL;
	while (delete_teacher_lesson != delete_teacher_lesson->next) {
		reacord_lesson = delete_teacher_lesson->lesson;
		reacord_lesson->teacher = NULL;    //将该教师对应的课程的指向教师的指针赋空
		delete_teacher_lesson = delete_teacher_lesson->next;
	}      //将该教师对应的每一个课程的指向教师的指针赋空

	//在教师链中删掉该教师
	if (front_teacher == temp_search_teacher)
		Head_tea = temp_search_teacher->next;        //如果该教师就是第一位教师
	else
		front_teacher->next = temp_search_teacher->next;        //如果该教师不是第一位教师

	printf_s("删除成功！\n");
	printf_s("等待两秒后自动退出\n");
	Sleep(1500);
	return;  //连接上一级函数
}