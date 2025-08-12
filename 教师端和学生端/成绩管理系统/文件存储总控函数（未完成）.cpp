#include"struct.h"

//存储 学生节点
void savestudent(student* const head);

//存储 课程节点
void savelesson(lesson* const head);

//存储 教师节点
void saveteacher(teacher* const head);

//存储 学生<->课程节点
void savestudent_lesson(student* const head_s, lesson* const head_l);

//存储 教师<->课程节点
void saveteacher_lesson(teacher* const head_t, lesson* const head_l);

//文件存储总控函数
void savefile(student* const head_s, lesson* const head_l, teacher* const head_t)
{
	savestudent(head_s);
	savelesson(head_l);
	saveteacher(head_t);
	savestudent_lesson(head_s, head_l);
	saveteacher_lesson(head_t, head_l);
}