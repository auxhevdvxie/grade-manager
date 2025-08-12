#include"struct.h"

//读取 学生节点
void readstudent(student* const head);

//读取 课程节点
void readlesson(lesson* const head);

//读取 教师节点
void readteacher(teacher* const head);

//读取 学生<->课程节点
void readstudent_lesson(student* const head_s, lesson* const head_l);

//读取 教师<->课程节点
void readteacher_lesson(teacher* const head_t, lesson* const head_l);

//读取 素质类节点
void readQuality(Quality* head_q, teacher* head_t);

//读取 学生<->素质类节点
void readstudent_Quality(student* head_s, Quality* head_q);

//文件读取总控函数
void readfile(student* const head_s, lesson* const head_l, teacher* const head_t, Quality* const head_q)
{
	readstudent(head_s);
	readlesson(head_l);
	readteacher(head_t);
	readstudent_lesson(head_s, head_l);
	readteacher_lesson(head_t, head_l);
	readQuality(head_q, head_t);
	readstudent_Quality(head_s, head_q);
}