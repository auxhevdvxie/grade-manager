#ifndef MYSTRUCT_H
#define MYSTRUCT_H

#include<stdio.h>





/*学生链结构体*/

//学生节点
struct student
{
	char name[21] = "";								//学生姓名
	int sex = 1;									//学生性别（1 男生    0 女生）
	char id[11] = "";								//学生学号  学院 2位 + 入学年数 2位 + 班级 2位 + 学号 2位
	char psd[21] = "";								//学生密码	默认123456
	char coll_id[3] = { '0','0','\0' };						//学生学院

	struct student_Quality* fir_q = NULL;
	struct student_lesson* fir_l = NULL;
	struct student* next = NULL;
};

//学生->课程 节点
struct student_lesson
{
	int mark = 0;									//学生该科的成绩
	int essential = 0;								//课程对该学生是否必修 （1 必修		0 选修）

	struct student* belong = NULL;
	struct lesson* lesson = NULL;
	struct student_lesson* next = NULL;
};

//学生->素质类 节点
struct student_Quality
{
	struct Quality* Quality = NULL;
	struct student* belong = NULL;
	struct student_Quality* next = NULL;
};




/*素质类链结构体*/
struct Quality
{
	int type = 0;									//素质类类型	（0 论文  1 项目）
	int mark = 0;									//素质类加分

	//论文信息
	char paper_name[101] = "";						//论文名称
	char paper_id[31] = "";							//论文编号
	char magazine_name[101] = "";					//期刊名称
	int publish_year = 0;							//发布年份
	int publish_month = 0;							//发布月份
	int publish_date = 0;							//发布日期
	char paper_level[11] = "";						//论文级别

	//项目信息
	char project_name[101] = "";						//项目名称
	char project_id[31] = "";						//项目编号
	int set_year = 0;								//立项年份
	int set_month = 0;								//立项月份
	int set_date = 0;								//立项日期
	int end_year = 0;								//结项年份
	int end_month = 0;								//结项月份
	int end_date = 0;								//结项日期
	struct teacher* teacher = NULL;					//指导老师

	struct Quality* next = NULL;
	struct Quality_student* fir_s = NULL;		
};

struct Quality_student
{
	student* student = NULL;				
	Quality* belong = NULL;		
	Quality_student* next = NULL;
};





/*课程链结构体*/

//课程节点
struct lesson
{
	char name[21] = "";								//该课程的名字
	char id[11] = "";								//课程号	"L"+随机8位数
	int count = 0;									//学分
	int day = 0;									//周几上课
	int ex_month = 0;								//几月考试
	int ex_date = 0;								//几号考试
	char ex_location[101] = "";						//考试地点
	int mk_month = 0;								//几月补考
	int mk_date = 0;								//几号补考
	char mk_location[101] = "";						//考试补考

	struct lesson_student* fir_s = NULL;
	struct teacher* teacher = NULL;
	struct lesson* next = NULL;
};

//课程->学生 节点
struct lesson_student
{
	struct student_lesson* student = NULL;
	struct lesson_student* next = NULL;
};





/*教师链结构体*/

//教师节点
struct teacher
{
	char name[21] = "";								//教师姓名
	char id[11] = "";								//教师工号	随机8位数
	char psd[21] = "";								//教师密码，默认123456

	struct teacher_lesson* fir_l = NULL;
	struct teacher* next = NULL;
};

//教师->课程 节点
struct teacher_lesson
{
	struct lesson* lesson = NULL;
	struct teacher* belong = NULL;
	struct teacher_lesson* next = NULL;
};





typedef struct student student;
typedef struct lesson lesson;
typedef struct teacher teacher;
typedef struct Quality Quality;

typedef struct student_Quality student_Quality;
typedef struct student_lesson student_lesson;
typedef struct lesson_student lesson_student;
typedef struct teacher_lesson teacher_lesson;





#endif // !MYSTRUCT_H