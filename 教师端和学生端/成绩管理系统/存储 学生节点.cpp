#include"struct.h"

//文件名称		student.txt
//文件内容		姓名 学号 密码 性别

void savestudent(student* const head)
{
	FILE* fp;
	
	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/student.txt", "w") != 0)
	{
		printf("student.txt存储失败");
		return;
	}

	//存储节点数据
	student* stu = head->next;
	while (stu->next != stu)
	{
		fprintf(fp, "%s %s %s %d\n", stu->name, stu->id, stu->psd, stu->sex);
		stu = stu->next;
	}

	//关闭文件
	fclose(fp);
}