#include"struct.h"

//文件名称		lesson.txt
//文件内容		课程名 课程号 课程学分 课程日 考试月份 考试日期 考试地点 补考月份 补考日期 补考地点

void savelesson(lesson* const head)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/lesson.txt", "w") != 0)
	{
		printf("lesson.txt存储失败");
		return;
	}

	//存储节点数据
	lesson* les = head->next;
	while (les->next != les)
	{
		fprintf(fp,"%s %s %d %d %d %d %s %d %d %s\n", les->name, les->id, les->count, les->day, les->ex_month, les->ex_date, les->ex_location, les->mk_month, les->mk_date, les->mk_location);
		les = les->next;
	}

	//关闭文件
	fclose(fp);
}