#define _CRT_SECURE_NO_WARNINGS 1
#include"struct.h"

//文件名称		student_Quality.txt
//文件内容		学生编号 素质类编号

void savestudent_Quality(student* const head_s, Quality* const head_q)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student_Quality.txt", "w") != 0)
	{
		printf("student_Quality.txt存储失败");
		return;
	}

	//存储 学生->素质类 指针
	int cnts = 1, cntq = 1;
	student* target_s = head_s->next;
	Quality* search_q = head_q->next;

	//教师节点 遍历
	while (target_s->next != target_s)
	{
		//学生->素质 节点 遍历
		student_Quality* cell_s_q = target_s->fir_q->next;
		while (cell_s_q->next != cell_s_q)
		{
			//素质 节点 遍历
			search_q = head_q->next;
			cntq = 1;
			while (search_q->next != search_q)
			{
				if (cell_s_q->Quality == search_q)
				{
					fprintf(fp, "%d %d\n", cnts, cntq);
					printf("win!\n");
					break;
				}
				search_q = search_q->next;
				cntq++;
			}
			cell_s_q = cell_s_q->next;
		}
		target_s = target_s->next;
		cnts++;
	}

	//关闭文件
	fclose(fp);
}