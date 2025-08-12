#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"function.h"
#include"struct.h"

//文件名称		student_lesson.txt
//文件内容		学生编号 课程编号 课程成绩 必选

void readstudent_lesson(student* const head_s, lesson* const head_l)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student_lesson.txt", "r") != 0)
	{
		printf("student_lesson.txt打开失败\n");
		return;
	}

	//读取文件内容
	int cnts = 0, cntl = 0, mark = 0, essential = 0;
	while (fscanf_s(fp, "%d%d%d%d", &cnts, &cntl, &mark, &essential) != EOF)
	{
		//存在错误数据——头节点
		int err = 0;
		if (cnts == 0 || cntl == 0)
		{
			printf("student_lesson.txt存在错误数据——头节点\n");
			return;
		}


		//找到目标学生节点
		student* target_s = head_s;
		for (int i = 0; i < cnts; i++)
		{
			target_s = target_s->next;

			//目标节点为尾节点，报错
			if (target_s->next == target_s)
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
			printf("student_lesson.txt存在错误数据——尾节点\n");
			return;
		}

		//创建链接节点
		student_lesson* cell_s_l = (student_lesson*)malloc(sizeof(student_lesson));
		lesson_student* cell_l_s = (lesson_student*)malloc(sizeof(lesson_student));

		//连接 学生->课程 指针
		cell_s_l->mark = mark;
		cell_s_l->essential = essential;
		cell_s_l->belong = target_s;
		cell_s_l->lesson = target_l;
		cell_s_l->next = target_s->fir_l->next;
		target_s->fir_l->next = cell_s_l;

		//链接 课程->学生 指针
		cell_l_s->student = cell_s_l;
		cell_l_s->next = target_l->fir_s->next;
		target_l->fir_s->next = cell_l_s;
	}

	//关闭文件
	fclose(fp);
}