#include"function.h"
#include"struct.h"

student* head_s = (student*)malloc(sizeof(student));
lesson* head_l = (lesson*)malloc(sizeof(lesson));
teacher* head_t = (teacher*)malloc(sizeof(teacher));
Quality* head_q = (Quality*)malloc(sizeof(Quality));

int main()
{
	//读取文件
	readfile(head_s, head_l, head_t, head_q);

	Quality* p = head_q->next;
	while (p != p->next)
	{
		if (!p->type)
		{
			printf("%s %s\n", p->paper_name, p->paper_level);
		}
		else
		{
			printf("%s %s\n", p->project_name, p->teacher->name);
		}
		p = p->next;
	}


	student_login(head_s, head_l, head_t);

	//保存文件
	 savefile(head_s, head_l, head_t);
}