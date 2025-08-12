#include"function.h"
#include"struct.h"





char str_agv1[20];
char str_g[20];
void find_lession_g(student_lesson*& p1, student* target_student) {

	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");


	if (p1->next == p1)
	{

		settextcolor(RGB(0, 0, 0));
		settextstyle(25, 0, _T("黑体"));
		outtextxy(500, 400, "没有更多数据，请返回！！");
		return;
	}


	//打印“下一页”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(50, 0, _T("微软雅黑"));
	outtextxy(1000, 700, "下一页");


	settextstyle(30, 0, _T("楷体"));
	settextcolor(RGB(130, 130, 130));
	char welcome[101] = "欢迎，";
	strcat_s(welcome, target_student->name);
	strcat_s(welcome, "同学查看你的成绩和GPA信息");
	outtextxy(25, 60, welcome);



	outtextxy(150, 150, "课程名称");				//课程名称

	outtextxy(500, 150, "考试成绩");			//考试成绩


	outtextxy(800, 150, "是否必选");		//是否必选

	settextstyle(50, 0, _T("微软雅黑"));
	outtextxy(100, 700, "平均学分绩：");
	outtextxy(300, 700, str_agv1);
	outtextxy(500, 700, "平均绩点(GPA)：");
	outtextxy(780, 700, str_g);

	int i = 0;
	for (int j = 0; j < 3;) {

		if (p1->next == p1)
		{
			break;
		}
		//打印信息
		setcolor(BLACK);
		if (p1->mark < -1) {
			p1 = p1->next;
			continue;
		}


		outtextxy(100, 200 + i, p1->lesson->name);				//课程名称

		int ex_mark = p1->mark;
		int essential = p1->essential;
		char essential_s[10];
		if (essential == 0) {

			sprintf_s(essential_s, "%s", "选修");
		}
		else if (essential == 1)
		{
			sprintf_s(essential_s, "%s", "必选");
		}
		else
		{
			sprintf_s(essential_s, "%s", "未知");
		}

		char str_ex_ex_mark[10];
		sprintf_s(str_ex_ex_mark, "%d", ex_mark);



		outtextxy(530, 200 + i, str_ex_ex_mark);			//考试成绩


		outtextxy(800, 200 + i, essential_s);		//是否必选


		i += 100;
		j++;
		setlinecolor(BLACK);
		p1 = p1->next;

	}

}
float get_GPA(student_lesson* p1, float& agv1) {
	float g = 0;
	int count = 0;
	int sum1 = 0;
	while (true) {

		if (p1->next == p1)
		{
			break;
		}
		//打印信息
		if (p1->mark < -1) {
			p1 = p1->next;
			continue;
		}


		if (p1->essential == 1) {	 //只计算必选课的绩点
			sum1 += p1->mark * p1->lesson->count;
			count += p1->lesson->count;
		}

		p1 = p1->next;

	}
	agv1 = sum1 / count;
	g = agv1 / 10 - 5;

	return g;
}
// 查询学生考试信息
void search_mark(student* target_student) {
	//initgraph(1280, 780, 1);
	//打印背景
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	settextstyle(30, 0, _T("楷体"));
	settextcolor(RGB(130, 130, 130));
	char welcome[101] = "欢迎，";
	strcat_s(welcome, target_student->name);
	strcat_s(welcome, "同学查看你的成绩和GPA信息！");
	outtextxy(25, 60, welcome);


	//"返回"操作
	ExMessage msg;
	student* p = target_student;
	student_lesson* q = p->fir_l;
	float avg1 = 0.0;
	float g = get_GPA(q, avg1);


	sprintf_s(str_agv1, "%.2f", avg1);
	sprintf_s(str_g, "%.2f", g);
	student_lesson* p1 = p->fir_l;

	find_lession_g(p1, target_student);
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
							student_mainsystem(target_student);
							return;
						}
					}
				//还原显示
				settextcolor(RGB(0, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(25, 25, "返回");
			}

			//选择“下一页”
			if (mousematch(msg, 1000, 700, 1150, 900))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(50, 0, _T("微软雅黑"));
				outtextxy(1000, 700, "下一页");

				//判断鼠标状态
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 1000, 700, 1150, 900))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN && 1)
						{

							find_lession_g(p1, target_student);

							//打印“下一页”
						}
					}
				}
				/*还原显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(50, 0, _T("微软雅黑"));
				outtextxy(100, 700, "下一页");*/
			}
		}

}


