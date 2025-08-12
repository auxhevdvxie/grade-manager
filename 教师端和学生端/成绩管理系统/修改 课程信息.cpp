#include"struct.h"
#include"function.h"

void teacher_revise_lesson(teacher_lesson* const target_tl)
{
	setbkcolor(WHITE);
	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	settextcolor(BLACK);
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");
	outtextxy(400, 100, "您教的课程：");
	//画表
	setcolor(BLACK);
	settextstyle(40, 0, _T("黑体"));
	outtextxy(250, 300, "课程名称");
	outtextxy(250, 400, "课程编号");
	outtextxy(700, 500, "修改");
	outtextxy(250, 500, "上课时间");
	outtextxy(250, 600, "学分");
	rectangle(200, 200, 1050, 700);
	line(450, 200, 450, 200);

	teacher_lesson* p = target_tl;
	outtextxy(500, 300, p->lesson->name);
	outtextxy(500, 400, p->lesson->id);
	char day[3] = "";
	_itoa_s(p->lesson->day, day, 10);
	char a[15] = "星期";
	if (p->lesson->day == 7)
	{
		strcat_s(a, "日");
	}
	else
	{
		strcat_s(a, day);
	}
	outtextxy(500, 500, a);
	char c[3] = "";
	_itoa_s(p->lesson->count, c, 10);
	outtextxy(500, 600, c);
	//操作
	ExMessage msg;
	int state = 0;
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
					//选中“修改”
					if (mousematch(msg, 700, 500, 800, 600))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(40, 0, _T("黑体"));
						outtextxy(700, 500, "修改");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 500, 500, 800, 600))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{
									char cinn[30];
									InputBox(cinn, 2, "请输入星期几上课(星期日为7)：");
									if (cinn[0] > '7' || cinn[0] < '1')
									{
										MessageBox(NULL, _T("请输入正确的日期"), _T("提示"), MB_ICONEXCLAMATION | MB_SETFOREGROUND);
										teacher_revise_lesson(target_tl);
										return;
									}
									int day = atoi(cinn);
									p->lesson->day = day;
									teacher_revise_lesson(target_tl);
									return;
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(40, 0, _T("黑体"));
						outtextxy(700, 500, "修改");
					}
				}
			}
		}
}