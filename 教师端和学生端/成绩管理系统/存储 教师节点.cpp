#include"struct.h"

//文件名称		teacher.txt
//文件内容		教师姓名 教师工号 教师密码

void saveteacher(teacher* const head)
{
	FILE* fp;

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/teacher.txt", "w") != 0)
	{
		printf("teacher.txt存储失败");
		return;
	}

	//存储节点数据
	teacher* tch = head->next;
	while (tch->next != tch)
	{
		fprintf(fp, "%s %s %s\n", tch->name, tch->id, tch->psd);
		tch = tch->next;
	}

	//关闭文件
	fclose(fp);
}