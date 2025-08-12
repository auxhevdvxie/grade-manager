#include"struct.h"

//判断学生是否已经选择该课程
int student_choosed_lesson(student* const target_s, lesson* const target_l)
{
	student_lesson* p = target_s->fir_l->next;

	//遍历该学生的 学生->课程 节点
	while (p->next != p)
	{
		if (p->lesson == target_l)
		{
			return 1;
		}
		p = p->next;
	}
	return 0;
}