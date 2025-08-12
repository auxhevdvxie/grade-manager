#include"struct.h"

//判断教师是否已经拥有该课程
int teacher_had_lesson(teacher* const target_t, lesson* const target_l)
{
	int rlt = 0;
	teacher_lesson* p = target_t->fir_l->next;
	while (p->next != p)
	{
		if (p->lesson == target_l)
		{
			rlt = 1;
			break;
		}
		p = p->next;
	}
	return rlt;
}