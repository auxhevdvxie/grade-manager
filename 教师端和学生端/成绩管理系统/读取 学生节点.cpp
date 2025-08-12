#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"

//文件名称		student.txt
//文件内容		姓名 学号 密码 性别

void readstudent(student* const head)
{
	FILE* fp;

	//创建尾节点
	if (1)
	{
		student* tail = (student*)malloc(sizeof(student));
		tail->next = tail;
		head->next = tail;
	}

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student.txt", "r") != 0)
	{
		printf("student.txt打开失败\n");
		return;
	}

	//读取文件内容
	char name[21] = "EMP", id[11] = "EMP", psd[21] = "EMP";
	int sex = 1;
	char college[3] = "";
	while (fscanf_s(fp, "%s%s%s%d%s", name, 21, id, 11, psd, 21, &sex, college, 3) != EOF)
	{
		//新建节点，将内容赋值给节点
		student* stu = (student*)malloc(sizeof(student));
		strcpy_s(stu->name, name);
		stu->sex = sex;
		strcpy_s(stu->id, id);
		strcpy_s(stu->psd, psd);
		strcpy_s(stu->coll_id, college);

		//初始化节点 学生->素质类 指针
		student_Quality* tail_q = (student_Quality*)malloc(sizeof(student_Quality));
		tail_q->next = tail_q;
		stu->fir_q = (student_Quality*)malloc(sizeof(student_Quality));
		stu->fir_q->next = tail_q;

		//初始化节点 学生->课程 指针
		student_lesson* tail_l = (student_lesson*)malloc(sizeof(student_lesson));
		tail_l->next = tail_l;
		stu->fir_l = (student_lesson*)malloc(sizeof(student_lesson));
		stu->fir_l->next = tail_l;

		//找到链表尾节点
		student* tail = head;
		while (tail->next->next != tail->next)
		{
			tail = tail->next;
		}

		//加入链表
		stu->next = tail->next;
		tail->next = stu;
	}

	//关闭文件
	fclose(fp);
}