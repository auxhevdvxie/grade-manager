#include"struct.h"
#include"function.h"

void dischoose_lesson(student* const stu, lesson* const head_l)
{
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印已选课程
	ExMessage msg;
	if (stu->fir_l->next->next == stu->fir_l->next)
	{
		//该学生无课程
		setbkmode(TRANSPARENT);
		settextstyle(50, 0, _T("黑体"));
		settextcolor(RGB(30, 30, 30));
		outtextxy(400, 250, "当前无课程");
		outtextxy(400, 350, "点击鼠标左键以退出……");
		while (1)
		{
			while (peekmessage(&msg))
			{
				if (msg.message == WM_LBUTTONDOWN)
				{
					student_mainsystem(stu);
					return;
				}
			}
		}
	}
	student_lesson* showed_lesson = stu->fir_l->next;
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("微软雅黑"));
	settextcolor(RGB(30, 30, 30));
	char opt[101] = "";
	strcpy_s(opt, " 课程名称：");
	strcat_s(opt, showed_lesson->lesson->name);
	outtextxy(250, 200, opt);
	strcpy_s(opt, "课程号：");
	strcat_s(opt, showed_lesson->lesson->id);
	outtextxy(600, 200, opt);
	strcpy_s(opt, "课程教师：");
	strcat_s(opt, showed_lesson->lesson->teacher->name);
	outtextxy(450, 260, opt);
	if (1)
	{
		char mark[5] = "";
		_itoa_s(showed_lesson->mark, mark, 10);
		strcpy_s(opt, "当前课程分数：");
		strcat_s(opt, mark);
		outtextxy(450, 320, opt);
	}
	
	//打印“返回”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//打印"下一页"
	setbkmode(TRANSPARENT);
	settextcolor(RGB(30, 30, 30));
	settextstyle(40, 0, _T("宋体"));
	outtextxy(1100, 700, "下一页");

	//打印“退选”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(80, 10, 10));
	settextstyle(40, 0, _T("宋体"));
	outtextxy(490, 600, "退选");

	//操作
	int un_dischoose = 1;
	while (1)
	{
		while (peekmessage(&msg))
		{
			//选择“返回”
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
							student_mainsystem(stu);
							return;
						}
					}
				//还原显示
				settextcolor(RGB(0, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(25, 25, "返回");
			}

			//选择"下一页"
			if (mousematch(msg, 1100, 700, 1220, 740))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(1100, 700, "下一页");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 1100, 700, 1220, 740))
						{
							break;
						}
						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							//不为尾节点
							if (showed_lesson->next->next != showed_lesson->next)
							{
								un_dischoose = 1;

								//打印背景
								IMAGE bk;
								loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
								putimage(0, 0, &bk);

								//打印已选课程
								showed_lesson = showed_lesson->next;
								setbkmode(TRANSPARENT);
								settextstyle(30, 0, _T("微软雅黑"));
								settextcolor(RGB(30, 30, 30));
								char opt[101] = "";
								strcpy_s(opt, " 课程名称：");
								strcat_s(opt, showed_lesson->lesson->name);
								outtextxy(250, 200, opt);
								strcpy_s(opt, "课程号：");
								strcat_s(opt, showed_lesson->lesson->id);
								outtextxy(600, 200, opt);
								strcpy_s(opt, "课程教师：");
								strcat_s(opt, showed_lesson->lesson->teacher->name);
								outtextxy(450, 260, opt);
								if (1)
								{
									char mark[5] = "";
									_itoa_s(showed_lesson->mark, mark, 10);
									strcpy_s(opt, "当前课程分数：");
									strcat_s(opt, mark);
									outtextxy(450, 320, opt);
								}

								//打印“返回”
								setbkmode(TRANSPARENT);
								settextcolor(RGB(0, 0, 0));
								settextstyle(25, 0, _T("黑体"));
								outtextxy(25, 25, "返回");

								//打印"下一页"
								setbkmode(TRANSPARENT);
								settextcolor(RGB(30, 30, 30));
								settextstyle(40, 0, _T("宋体"));
								outtextxy(1100, 700, "下一页");

								//打印“退选”
								setbkmode(TRANSPARENT);
								settextcolor(RGB(80, 10, 10));
								settextstyle(40, 0, _T("宋体"));
								outtextxy(490, 600, "退选");
							}
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(30, 30, 30));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(1100, 700, "下一页");
			}

			//选择“退选”
			if (mousematch(msg, 490, 600, 570, 640) && un_dischoose)
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(490, 600, "退选");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 490, 600, 570, 640))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							un_dischoose = 0;

							//找到当前节点的前节点
							student_lesson* tmp_sl = stu->fir_l;
							while (tmp_sl->next != showed_lesson)
							{
								tmp_sl = tmp_sl->next;
							}

							tmp_sl->next = showed_lesson->next;
						}
					}
				}

				//还原显示
				if (un_dischoose)
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(80, 10, 10));
					settextstyle(40, 0, _T("宋体"));
					outtextxy(490, 600, "退选");
				}
			}
		}
	}
}