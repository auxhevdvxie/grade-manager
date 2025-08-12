#include"function.h"
#include"struct.h"


void find_retest_lession(student_lesson*& p1, student* target_student) {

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
	strcat_s(welcome, "同学查看补考信息！");
	outtextxy(25, 60, welcome);

	outtextxy(100, 150, "补考课程名称");				//课程名称

	outtextxy(360, 150, "本次成绩");				//课程名称

	outtextxy(500, 150, "补考考试时间");			//考试时间


	outtextxy(800, 150, "补考考试地点");		//考试地点



	int i = 0;
	for (int j = 0; j < 3;) {

		if (p1->next == p1)
		{
			break;
		}
		//打印信息
		setcolor(BLACK);
		if (p1->mark < -1 || p1->mark >= 60) {
			p1 = p1->next;
			continue;
		}


		outtextxy(100, 200 + i, p1->lesson->name);				//课程名称

		int mark = p1->mark;
		char str_mk_mark[20];
		sprintf_s(str_mk_mark, "%d", mark);
		outtextxy(400, 200 + i, str_mk_mark);				//成绩

		int ex_month = p1->lesson->ex_month;
		int day = p1->lesson->ex_month;


		int mk_month = p1->lesson->mk_month;

		int mk_date = p1->lesson->mk_date;


		char str_mk_month[20];
		sprintf_s(str_mk_month, "%d", mk_month);

		char str_mk_date[20];
		sprintf_s(str_mk_date, "%d", mk_date);


		outtextxy(520, 200 + i, _T(str_mk_month));			//补考考试时间
		outtextxy(540, 200 + i, "-");			//考试时间
		outtextxy(560, 200 + i, _T(str_mk_date));

		outtextxy(800, 200 + i, p1->lesson->mk_location);		//考试地点


		i += 100;
		j++;
		setlinecolor(BLACK);
		p1 = p1->next;

	}

}

// 查询学生考试信息
void queryRetestInfo(student* target_student) {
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
	strcat_s(welcome, "同学查看考试信息！");
	outtextxy(25, 60, welcome);


	//"返回"操作
	ExMessage msg;
	student* p = target_student;
	student_lesson* p1 = p->fir_l;

	find_retest_lession(p1, target_student);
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

							find_retest_lession(p1, target_student);

							//打印“下一页”
						}
					}
				}
			}
		}

}
