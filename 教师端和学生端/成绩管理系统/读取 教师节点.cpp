#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"


//文件名称		teacher.txt
//文件内容		教师姓名 教师工号 教师密码

void readteacher(teacher* const head)
{
	FILE* fp;

	//创建尾节点
	if (1)
	{
		teacher* tail = (teacher*)malloc(sizeof(teacher));
		tail->next = tail;
		head->next = tail;
	}

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/teacher.txt", "r") != 0)
	{
		printf("teacher.txt打开失败\n");
		return;
	}

	//读取文件内容
	char name[21] = "EMP", id[11] = "EMP", psd[21] = "EMP";
	while (fscanf_s(fp, "%s%s%s", name, 21, id, 11, psd, 21) != EOF)
	{
		//新建节点，将内容赋值给节点
		teacher* tch = (teacher*)malloc(sizeof(teacher));
		strcpy_s(tch->name, name);
		strcpy_s(tch->id, id);
		strcpy_s(tch->psd, psd);

		//初始化节点 教师->课程 指针
		teacher_lesson* tail_l = (teacher_lesson*)malloc(sizeof(teacher_lesson));
		tail_l->next = tail_l;
		tail_l->belong = tch;
		tch->fir_l = (teacher_lesson*)malloc(sizeof(teacher_lesson));
		tch->fir_l->next = tail_l;

		//找到链表尾节点
		teacher* tail = head;
		while (tail->next->next != tail->next)
		{
			tail = tail->next;
		}

		//加入链表
		tch->next = tail->next;
		tail->next = tch;
	}

	//关闭文件
	fclose(fp);
}