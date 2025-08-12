#include"struct.h"

//文件名称		teacher_lesson.txt
//文件内容		教师编号 课程编号

void saveteacher_lesson(teacher* const head_t, lesson* const head_l)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/teacher_lesson.txt", "w") != 0)
	{
		printf("teacher_lesson.txt存储失败");
		return;
	}

	//存储 教师->课程 指针
	int cntt = 1, cntl = 1;
	teacher* target_t = head_t->next;
	lesson* search_l = head_l->next;

	//教师节点 遍历
	while (target_t->next != target_t)
	{
		//教师->课程 节点 遍历
		teacher_lesson* cell_t_l = target_t->fir_l->next;
		while (cell_t_l->next != cell_t_l)
		{
			//课程 节点 遍历
			search_l = head_l->next;
			cntl = 1;
			while (search_l->next != search_l)
			{
				if (cell_t_l->lesson == search_l)
				{
					fprintf(fp, "%d %d\n", cntt, cntl);
					break;
				}
				search_l = search_l->next;
				cntl++;
			}
			cell_t_l = cell_t_l->next;
		}
		target_t = target_t->next;
		cntt++;
	}

	//关闭文件
	fclose(fp);
}