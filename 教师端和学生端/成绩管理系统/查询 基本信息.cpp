#include"function.h"
#include"struct.h"
float get_GPA(student_lesson* p1, float& agv1);
void basicinfo_s(student* const target, lesson* const head_l)
{
	//打印背景
	IMAGE BK;
	loadimage(&BK, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &BK);

	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//准备信息
	char name[31] = "姓名：";
	strcat_s(name, target->name);

	char id[31] = "学号：";
	strcat_s(id, target->id);

	char sex[31] = "性别：";
	if (target->sex) strcat_s(sex, "男");
	else  strcat_s(sex, "女");

	char count[31] = "总学分：";
	int sum = 0;
	student_lesson* p1 = target->fir_l;
	while (p1->next != p1)
	{
		if (p1->mark >= 60)
			sum += p1->lesson->count;
		p1 = p1->next;
	}
	char SUM[101] = "";
	_itoa_s(sum, SUM, 100, 10);
	strcat_s(count, SUM);


	//学院信息
	char college[20]="学院：";
	if (strcmp(target->coll_id, "00") == 0)
		strcat_s(college, "文学院");
	if (strcmp(target->coll_id, "01") == 0)
		strcat_s(college, "理学院");
	if (strcmp(target->coll_id, "02") == 0)
		strcat_s(college, "工学院");
	//素质类加分
	int flag = 0;
	int sum1 = 0, sum2 = 0, mark_sum = 0;
	char Quality[100] = "素质类：";
	student_Quality* p = target->fir_q->next;
	if (p->next == p)
	{
		strcat_s(Quality, "无");
	}
	else
	{
		flag = 1;//说明有素质类加分
		while (p->next != p)
		{
			if (p->Quality->type == 0)
				sum1++;
			if (p->Quality->type == 1)
				sum2++;
			mark_sum += p->Quality->mark;
			p = p->next;
		}
		if (sum1 != 0)
		{
			char char_sum1[10];
			_itoa_s(sum1, char_sum1, 10);
			strcat_s(Quality, "  ");
			strcat_s(Quality, char_sum1);
			strcat_s(Quality, "项论文");
		}
		if (sum2 != 0)
		{
			char char_sum2[10];
			_itoa_s(sum2, char_sum2, 10);
			strcat_s(Quality, "  ");
			strcat_s(Quality, char_sum2);
			strcat_s(Quality, "个项目");
		}
		strcat_s(Quality, " 共加");
		if (mark_sum >= 5)
			strcat_s(Quality, " 0.5绩点");
		else
		{
			float QualityGPA = mark_sum / 10;
			char QualityGPA_char[10];
			sprintf_s(QualityGPA_char, "%.1f", QualityGPA);
			strcat_s(Quality, QualityGPA_char);
			strcat_s(Quality, "绩点");
		}
		//GPA信息
		student_lesson* q = target->fir_l;
		float GRADE = 0.0;
		float GPA_COUNT = get_GPA(q, GRADE);
		if (flag == 1)
		{
			if (mark_sum >= 0.5)
				GPA_COUNT += 0.5;
			else
				GPA_COUNT += mark_sum;
		}
		char GPA[31] = "GPA：";
		char GPATemp[30];
		sprintf_s(GPATemp, "%.2f", GPA_COUNT);
		strcat_s(GPA, GPATemp);

		//打印信息
		setcolor(BLACK);
		line(700, 100, 700, 200);
		line(200, 200, 1000, 200);
		line(200, 300, 1000, 300);
		line(200, 400, 1000, 400);
		line(200, 500, 1000, 500);
		line(200, 600, 1000, 600);
		line(200, 700, 1000, 700);
		settextcolor(RGB(0, 0, 0));
		settextstyle(40, 0, _T("黑体"));
		outtextxy(300, 130, name);
		outtextxy(765, 130, sex);
		outtextxy(300, 230, id);
		outtextxy(300, 330, count);
		outtextxy(300, 430, college);
		outtextxy(300, 530, GPA);
		settextstyle(30, 0, _T("黑体"));
		outtextxy(300, 630, Quality);
		setlinecolor(BLACK);
		rectangle(200, 100, 1000, 700);

		//"返回"操作
		ExMessage msg;
		while (1)
			while (peekmessage(&msg))
			{
				if (mousematch(msg, 25, 25, 75, 50))
				{
					//高亮显示
					settextcolor(RGB(255, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(25, 25, "返回");
					while (1)
						if (peekmessage(&msg))
						{
							if (!mousematch(msg, 25, 25, 75, 50))
								break;
							if (msg.message == WM_LBUTTONDOWN)
							{
								student_mainsystem(target);
								return;
							}
						}
					//还原显示
					settextcolor(RGB(0, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(25, 25, "返回");
				}
			}
	}
}
