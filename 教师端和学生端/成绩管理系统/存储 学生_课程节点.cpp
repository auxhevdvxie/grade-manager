#include"struct.h"

//文件名称		student_lesson.txt
//文件内容		学生编号 课程编号 课程成绩 必选

void savestudent_lesson(student* const head_s, lesson* const head_l)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student_lesson.txt", "w") != 0)
	{
		printf("student_lesson.txt存储失败");
		return;
	}

	//存储 学生->课程 指针 （对称存储 课程->学生 指针）
	int cnts = 1, cntl = 1;
	student* target_s = head_s->next;
	lesson* search_l = head_l->next;
	
	//学生节点 遍历
	while (target_s->next != target_s)
	{
		//学生->课程 节点 遍历
		student_lesson* cell_s_l = target_s->fir_l->next;
		while (cell_s_l->next != cell_s_l)
		{
			//课程节点遍历
			search_l = head_l->next;
			cntl = 1;
			while (search_l->next != search_l)
			{
				if (cell_s_l->lesson == search_l)
				{
					fprintf(fp, "%d %d %d %d\n", cnts, cntl, cell_s_l->mark, cell_s_l->essential);
					break;
				}
				search_l = search_l->next;
				cntl++;
			}
			cell_s_l = cell_s_l->next;
		}
		target_s = target_s->next;
		cnts++;
	}

	//关闭文件
	fclose(fp);
}