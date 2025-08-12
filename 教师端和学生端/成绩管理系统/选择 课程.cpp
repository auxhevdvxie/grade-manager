#include"struct.h"
#include"function.h"

typedef struct SHOW_LESSON
{
	lesson* lesson = NULL;
	int visible = 1;
}show_lesson;

void choose_lesson(student* const stu, lesson* const head_l)
{
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印“课程名”“课程号”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(30, 30, 30));
	settextstyle(25, 0, _T("宋体"));
	outtextxy(100, 150, "课程名");
	outtextxy(500, 150, "课程号");


	//打印“返回”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//打印“下一页”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(50, 0, _T("微软雅黑"));
	outtextxy(450, 650, "下一页");

	//打印未选课程
	show_lesson showed_lesson[5];
	for (int i = 0; i < 5; i++)
	{
		showed_lesson[i].lesson = head_l;
		for (int j = 0; j <= i; j++)
		{
			showed_lesson[i].lesson = showed_lesson[i].lesson->next;

			//判断是否已经选择
			while (student_choosed_lesson(stu, showed_lesson[i].lesson))
			{
				showed_lesson[i].lesson = showed_lesson[i].lesson->next;
			}
		}

		//判断是否能打印
		if (showed_lesson[i].lesson->next == showed_lesson[i].lesson)
		{
			showed_lesson[i].visible = 0;
		}
		else
		{
			showed_lesson[i].visible = 1;
		}

		//打印
		if (showed_lesson[i].visible)
		{
			setbkmode(TRANSPARENT);
			settextcolor(RGB(0, 0, 0));
			settextstyle(30, 0, _T("宋体"));
			outtextxy(100, 200 + 60 * i, showed_lesson[i].lesson->name);
			outtextxy(500, 200 + 60 * i, showed_lesson[i].lesson->id);
			outtextxy(900, 200 + 60 * i, "选课");
		}
	}

	//操作
	ExMessage msg;
	int have_next = 1;
	int unchosed[5] = { 1,1,1,1,1 };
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

			//选择“下一页”
			if (mousematch(msg, 450, 650, 600, 700))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(50, 0, _T("微软雅黑"));
				outtextxy(450, 650, "下一页");

				//判断鼠标状态
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 450, 650, 600, 700))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN && have_next)
						{
							//还原选择
							for (int i = 0; i < 5; i++)
							{
								unchosed[i] = 1;
							}

							//打印背景
							putimage(0, 0, &bk);

							//打印“课程名”“课程号”
							setbkmode(TRANSPARENT);
							settextcolor(RGB(30, 30, 30));
							settextstyle(25, 0, _T("宋体"));
							outtextxy(100, 150, "课程名");
							outtextxy(500, 150, "课程号");

							//打印“返回”
							setbkmode(TRANSPARENT);
							settextcolor(RGB(0, 0, 0));
							settextstyle(25, 0, _T("黑体"));
							outtextxy(25, 25, "返回");

							//打印“下一页”
							setbkmode(TRANSPARENT);
							settextcolor(RGB(0, 0, 0));
							settextstyle(50, 0, _T("微软雅黑"));
							outtextxy(450, 650, "下一页");

							//打印课程
							lesson* tmp_head_l = showed_lesson[4].lesson;
							for (int i = 0; i < 5; i++)
							{
								showed_lesson[i].lesson = tmp_head_l;
								for (int j = 0; j <= i; j++)
								{
									showed_lesson[i].lesson = showed_lesson[i].lesson->next;

									//判断是否已经选择
									while (student_choosed_lesson(stu, showed_lesson[i].lesson))
									{
										showed_lesson[i].lesson = showed_lesson[i].lesson->next;
									}
								}

								//判断是否能打印
								if (showed_lesson[4].lesson->next->next == showed_lesson[4].lesson->next)
								{
									have_next = 0;
								}
								if (showed_lesson[i].lesson->next == showed_lesson[i].lesson)
								{
									showed_lesson[i].visible = 0;
									have_next = 0;
								}
								else
								{
									showed_lesson[i].visible = 1;
								}

								//打印
								if (showed_lesson[i].visible)
								{
									setbkmode(TRANSPARENT);
									settextcolor(RGB(0, 0, 0));
									settextstyle(30, 0, _T("宋体"));
									outtextxy(100, 200 + 60 * i, showed_lesson[i].lesson->name);
									outtextxy(500, 200 + 60 * i, showed_lesson[i].lesson->id);
									outtextxy(900, 200 + 60 * i, "选课");
								}
							}
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(50, 0, _T("微软雅黑"));
				outtextxy(450, 650, "下一页");
			}

			//点击第一个按钮
			if (mousematch(msg, 900, 200, 960, 230) && showed_lesson[0].visible && unchosed[0])
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(30, 0, _T("宋体"));
				outtextxy(900, 200, "选课");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 900, 200, 960, 230))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							//已选择
							unchosed[0] = 0;

							student_lesson* cell_sl = (student_lesson*)malloc(sizeof(student_lesson));
							lesson_student* cell_ls = (lesson_student*)malloc(sizeof(lesson_student));

							//接入 学生->课程 链表
							cell_sl->belong = stu;
							cell_sl->mark = 0;
							cell_sl->essential = 0;
							cell_sl->lesson = showed_lesson[0].lesson;
							cell_sl->next = stu->fir_l->next;
							stu->fir_l->next = cell_sl;

							//接入 课程->学生 链表
							cell_ls->student = cell_sl;
							cell_ls->next = showed_lesson[0].lesson->fir_s->next;
							showed_lesson[0].lesson->fir_s->next = cell_ls;
						}
					}
				}

				//还原显示
				if (unchosed[0])
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(0, 0, 0));
					settextstyle(30, 0, _T("宋体"));
					outtextxy(900, 200, "选课");
				}
			}

			//点击第二个按钮
			if (mousematch(msg, 900, 260, 960, 290) && showed_lesson[1].visible && unchosed[1])
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(30, 0, _T("宋体"));
				outtextxy(900, 260, "选课");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 900, 260, 960, 290))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							unchosed[1] = 0;

							student_lesson* cell_sl = (student_lesson*)malloc(sizeof(student_lesson));
							lesson_student* cell_ls = (lesson_student*)malloc(sizeof(lesson_student));

							//接入 学生->课程 链表
							cell_sl->belong = stu;
							cell_sl->mark = 0;
							cell_sl->essential = 0;
							cell_sl->lesson = showed_lesson[1].lesson;
							cell_sl->next = stu->fir_l->next;
							stu->fir_l->next = cell_sl;

							//接入 课程->学生 链表
							cell_ls->student = cell_sl;
							cell_ls->next = showed_lesson[1].lesson->fir_s->next;
							showed_lesson[1].lesson->fir_s->next = cell_ls;
						}
					}
				}

				//还原显示
				if (unchosed[1])
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(0, 0, 0));
					settextstyle(30, 0, _T("宋体"));
					outtextxy(900, 260, "选课");
				}
			}

			//点击第三个按钮
			if (mousematch(msg, 900, 320, 960, 350) && showed_lesson[2].visible && unchosed[2])
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(30, 0, _T("宋体"));
				outtextxy(900, 320, "选课");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 900, 320, 960, 350))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							unchosed[2] = 0;

							student_lesson* cell_sl = (student_lesson*)malloc(sizeof(student_lesson));
							lesson_student* cell_ls = (lesson_student*)malloc(sizeof(lesson_student));

							//接入 学生->课程 链表
							cell_sl->belong = stu;
							cell_sl->mark = 0;
							cell_sl->essential = 0;
							cell_sl->lesson = showed_lesson[2].lesson;
							cell_sl->next = stu->fir_l->next;
							stu->fir_l->next = cell_sl;

							//接入 课程->学生 链表
							cell_ls->student = cell_sl;
							cell_ls->next = showed_lesson[2].lesson->fir_s->next;
							showed_lesson[2].lesson->fir_s->next = cell_ls;
						}
					}
				}

				//还原显示
				if (unchosed[2])
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(0, 0, 0));
					settextstyle(30, 0, _T("宋体"));
					outtextxy(900, 320, "选课");
				}
			}

			//点击第四个按钮
			if (mousematch(msg, 900, 380, 960, 410) && showed_lesson[3].visible && unchosed[3])
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(30, 0, _T("宋体"));
				outtextxy(900, 380, "选课");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 900, 380, 960, 410))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							unchosed[3] = 0;

							student_lesson* cell_sl = (student_lesson*)malloc(sizeof(student_lesson));
							lesson_student* cell_ls = (lesson_student*)malloc(sizeof(lesson_student));

							//接入 学生->课程 链表
							cell_sl->belong = stu;
							cell_sl->mark = 0;
							cell_sl->essential = 0;
							cell_sl->lesson = showed_lesson[3].lesson;
							cell_sl->next = stu->fir_l->next;
							stu->fir_l->next = cell_sl;

							//接入 课程->学生 链表
							cell_ls->student = cell_sl;
							cell_ls->next = showed_lesson[3].lesson->fir_s->next;
							showed_lesson[3].lesson->fir_s->next = cell_ls;
						}
					}
				}

				//还原显示
				if (unchosed[3])
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(0, 0, 0));
					settextstyle(30, 0, _T("宋体"));
					outtextxy(900, 380, "选课");
				}
			}

			//点击第五个按钮
			if (mousematch(msg, 900, 440, 960, 470) && showed_lesson[4].visible && unchosed[4])
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(30, 0, _T("宋体"));
				outtextxy(900, 440, "选课");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 900, 440, 960, 470))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							unchosed[4] = 0;

							student_lesson* cell_sl = (student_lesson*)malloc(sizeof(student_lesson));
							lesson_student* cell_ls = (lesson_student*)malloc(sizeof(lesson_student));

							//接入 学生->课程 链表
							cell_sl->belong = stu;
							cell_sl->mark = 0;
							cell_sl->essential = 0;
							cell_sl->lesson = showed_lesson[4].lesson;
							cell_sl->next = stu->fir_l->next;
							stu->fir_l->next = cell_sl;

							//接入 课程->学生 链表
							cell_ls->student = cell_sl;
							cell_ls->next = showed_lesson[4].lesson->fir_s->next;
							showed_lesson[4].lesson->fir_s->next = cell_ls;
						}
					}
				}

				//还原显示
				if (unchosed[4])
				{
					setbkmode(TRANSPARENT);
					settextcolor(RGB(0, 0, 0));
					settextstyle(30, 0, _T("宋体"));
					outtextxy(900, 440, "选课");
				}
			}
		}
	}
}