#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"function.h"
#include"struct.h"

void readstudent_Quality(student* head_s, Quality* head_q)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student_Quality.txt", "r") != 0)
	{
		printf("student_Quality.txt打开失败\n");
		return;
	}

	//读取文件内容
	int cnts = 0, cntq = 0;
	while (fscanf_s(fp, "%d%d", &cnts, &cntq) != EOF)
	{
		//存在错误数据——头节点
		int err = 0;
		if (cnts == 0 || cntq == 0)
		{
			printf("student_Quality.txt存在错误数据——头节点\n");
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
				printf("student_Quality.txt存在错误数据——学生尾节点\n");
				return;
			}
		}

		//找到目标素质类节点
		Quality* target_q = head_q;
		for (int i = 0; i < cntq; i++)
		{
			target_q = target_q->next;

			//目标节点为尾节点，报错
			if (target_q->next == target_q)
			{
				printf("student_Quality.txt存在错误数据——素质类尾节点\n");
				return;
			}
		}

		//创建链接节点
		student_Quality* cell_s_q = (student_Quality*)malloc(sizeof(student_Quality));
		Quality_student* cell_q_s = (Quality_student*)malloc(sizeof(Quality_student));

		//链接 学生->素质类 指针
		cell_s_q->belong = target_s;
		cell_s_q->Quality = target_q;
		cell_s_q->next = target_s->fir_q->next;
		target_s->fir_q->next = cell_s_q;

		//链接 素质类->学生 指针
		cell_q_s->belong = target_q;
		cell_q_s->student = target_s;
		cell_q_s->next = target_q->fir_s->next;
		target_q->fir_s->next = cell_q_s;
	}

	//关闭文件
	fclose(fp);
}