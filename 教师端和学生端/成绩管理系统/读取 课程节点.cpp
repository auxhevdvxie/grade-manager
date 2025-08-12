#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"


//文件名称		lesson.txt
//文件内容		课程名 课程号 课程学分 课程日 考试月份 考试日期 考试地点 补考月份 补考日期 补考地点

void readlesson(lesson* const head)
{
	FILE* fp;

	//创建尾节点
	if (1)
	{
		lesson* tail = (lesson*)malloc(sizeof(lesson));
		tail->next = tail;
		head->next = tail;
	}

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/lesson.txt", "r") != 0)
	{
		printf("lesson.txt打开失败\n");
		return;
	}

	//读取文件内容
	char name[21] = "EMP", id[11] = "EMP";
	int count = 0, day = 0;
	int ex_month = 0, ex_date = 0;
	char ex_location[31] = "EMP";
	int mk_month = 0, mk_date = 0;
	char mk_location[31] = "EMP";
	while (fscanf_s(fp, "%s%s%d%d%d%d%s%d%d%s", name, 21, id, 11, &count, &day, &ex_month, &ex_date, ex_location, 31, &mk_month, &mk_date, mk_location, 31) != EOF)
	{
		//新建节点，将内容赋值给节点
		lesson* les = (lesson*)malloc(sizeof(lesson));
		strcpy_s(les->name, name);
		strcpy_s(les->id, id);
		les->count = count;
		les->day = day;
		les->ex_month = ex_month;
		les->ex_date = ex_date;
		strcpy_s(les->ex_location, ex_location);
		les->mk_month = mk_month;
		les->mk_date = mk_date;
		strcpy_s(les->mk_location, mk_location);

		//初始化节点 课程->学生 指针
		lesson_student* tail_s = (lesson_student*)malloc(sizeof(lesson_student));
		tail_s->next = tail_s;
		les->fir_s = (lesson_student*)malloc(sizeof(lesson_student));
		les->fir_s->next = tail_s;

		//找到链表尾节点
		lesson* tail = head;
		while (tail->next->next != tail->next)
		{
			tail = tail->next;
		}

		//加入链表
		les->next = tail->next;
		tail->next = les;
	}

	//关闭文件
	fclose(fp);
}