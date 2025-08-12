#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"function.h"
#include"struct.h"

//文件名称		teacher_lesson.txt
//文件内容		教师编号 课程编号

void readteacher_lesson(teacher* const head_t, lesson* const head_l)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/teacher_lesson.txt", "r") != 0)
	{
		printf("teacher_lesson.txt打开失败\n");
		return;
	}

	//读取文件内容
	int cntt = 0, cntl = 0;
	while (fscanf_s(fp, "%d%d", &cntt, &cntl) != EOF)
	{
		//存在错误数据——头节点
		int err = 0;
		if (cntt == 0 || cntl == 0)
		{
			printf("teacher_lesson.txt存在错误数据——头节点");
			return;
		}

		//找到目标教师节点
		teacher* target_t = head_t;
		for (int i = 0; i < cntt; i++)
		{
			target_t = target_t->next;

			//目标节点为尾节点，报错
			if (target_t->next == target_t)
			{
				err = 1;
				break;
			}
		}

		//找到目标课程节点
		lesson* target_l = head_l;
		for (int i = 0; i < cntl; i++)
		{
			target_l = target_l->next;

			//目标节点为尾节点，报错
			if (target_l->next == target_l)
			{
				err = 1;
				break;
			}
		}

		//存在错误数据——尾节点
		if (err)
		{
			printf("teacher_lesson.txt存在错误数据——尾节点\n");
			return;
		}

		//创建链接节点
		teacher_lesson* cell_t_l = (teacher_lesson*)malloc(sizeof(teacher_lesson));

		//连接 教师->课程 指针
		cell_t_l->lesson = target_l;
		cell_t_l->belong = target_t;
		cell_t_l->next = target_t->fir_l->next;
		target_t->fir_l->next = cell_t_l;

		//连接 课程->教师 指针
		target_l->teacher = target_t;
	}

	//关闭文件
	fclose(fp);
}