#include"function.h"
#include"struct.h"

void print_bukao_student2(teacher_lesson* target_tl, lesson_student* target)
{
	lesson_student* p = target;
	lesson_student* p2 = target_tl->lesson->fir_s->next;
	setbkcolor(WHITE);
	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	settextcolor(BLACK);
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");
	//画表
	setcolor(BLACK);
	outtextxy(110, 100, "学生姓名");
	outtextxy(350, 100, "学生学号");
	outtextxy(550, 100, "该科成绩");
	outtextxy(950, 600, "下一页");
	rectangle(80, 80, 700, 690);
	line(300, 80, 300, 690);
	for (int i = 1; i < 3; i++)
	{
		line(300 + 200 * i, 80, 300 + 200 * i, 690);
	}
	for (int i = 0; i < 9; i++)
	{
		line(80, 150 + 60 * i, 700, 150 + 60 * i);
	}
	int i = 0;
	if (p->next == p)
	{
		outtextxy(100, 170, "此为全部学生");
	}
	while (p->next != p && i < 9)
	{
		if (p->student->mark < 60)
		{
			outtextxy(100, 170 + 60 * i, p->student->belong->name);
			outtextxy(340, 170 + 60 * i, p->student->belong->id);
			char a[30] = " ";
			_itoa_s(p->student->mark, a, 10);
			outtextxy(570, 170 + 60 * i, a);
			i++;
		}
		p = p->next;
	}
	//操作
	char id[100] = "";
	int state = 0;
	ExMessage msg;
	while (1)
		while (peekmessage(&msg))
		{
			//未选中
			while (!state)
			{
				//吸收未选中时的输入
				if (_kbhit())
					char t = _getch();

				//检测鼠标信息
				if (peekmessage(&msg))
				{
					//选中“返回”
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
									teacher_mainsystem(target_tl);
									return;
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(25, 25, "返回");
					}
					//选中"下一页”
					if (mousematch(msg, 900, 550, 1050, 700))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 900, 550, 1050, 700))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{
									struct lesson_student* tmp = p;
									print_bukao_student2(target_tl, tmp);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
				}
			}

		}

}
void print_bukao_student(teacher_lesson* target_tl)
{
	lesson_student* p = target_tl->lesson->fir_s->next;
	lesson_student* p2 = target_tl->lesson->fir_s->next;
	setbkcolor(WHITE);
	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	settextcolor(BLACK);
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");
	//画表
	setcolor(BLACK);
	outtextxy(110, 100, "学生姓名");
	outtextxy(350, 100, "学生学号");
	outtextxy(550, 100, "该科成绩");
	outtextxy(950, 600, "下一页");
	rectangle(80, 80, 700, 690);
	line(300, 80, 300, 690);
	for (int i = 1; i < 3; i++)
	{
		line(300 + 200 * i, 80, 300 + 200 * i, 690);
	}
	for (int i = 0; i < 9; i++)
	{
		line(80, 150 + 60 * i, 700, 150 + 60 * i);
	}
	int i = 0;
	if (p->next == p)
	{
		outtextxy(100, 170, "暂无学生");
	}
	while (p->next != p && i < 9)
	{
		if (p->student->mark < 60)
		{
			outtextxy(100, 170 + 60 * i, p->student->belong->name);
			outtextxy(340, 170 + 60 * i, p->student->belong->id);
			char a[30] = " ";
			_itoa_s(p->student->mark, a, 10);
			outtextxy(570, 170 + 60 * i, a);
			i++;
		}
		p = p->next;
	}
	//操作
	char id[100] = "";
	int state = 0;
	ExMessage msg;
	while (1)
		while (peekmessage(&msg))
		{
			//未选中
			while (!state)
			{
				//吸收未选中时的输入
				if (_kbhit())
					char t = _getch();

				//检测鼠标信息
				if (peekmessage(&msg))
				{
					//选中“返回”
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
									teacher_mainsystem(target_tl);
									return;
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(25, 25, "返回");
					}
					//选中"下一页”
					if (mousematch(msg, 900, 550, 1050, 700))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 900, 550, 1050, 700))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{
									struct lesson_student* tmp = p;
									print_bukao_student2(target_tl, tmp);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
				}
			}

		}

}