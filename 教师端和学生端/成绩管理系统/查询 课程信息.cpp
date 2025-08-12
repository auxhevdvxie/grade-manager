#include"struct.h"
#include"function.h"

void lesson_print(struct student* const target)
{

	struct student_lesson* p = target->fir_l->next;
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");
	settextcolor(RGB(130, 130, 130));
	//打印"下一页"
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(1150, 200, "下一页");
	settextcolor(RGB(130, 130, 130));
	//画表
	setcolor(BLACK);
	outtextxy(110, 100, "课程名称");
	outtextxy(350, 100, "课程编号");
	outtextxy(550, 100, "课程教师");
	outtextxy(750, 100, "上课时间");
	outtextxy(950, 100, "学分");
	rectangle(80, 80, 1050, 690);
	line(300, 80, 300, 690);
	for (int i = 1; i < 4; i++)
	{
		line(300 + 200 * i, 80, 300 + 200 * i, 690);
	}
	for (int i = 0; i < 9; i++)
	{
		line(80, 150 + 60 * i, 1050, 150 + 60 * i);
	}
	int i = 0;
	if (p->next == p)
	{
		outtextxy(200, 200, "暂无课程");
	}
	while (p->next != p && i < 9)
	{
		outtextxy(100, 170 + 60 * i, p->lesson->name);
		outtextxy(340, 170 + 60 * i, p->lesson->id);
		outtextxy(570, 170 + 60 * i, p->lesson->teacher->name);
		char a[30] = "星期";
		char b[3];
		char c[3];
		_itoa_s(p->lesson->day, b, 10);
		strcat_s(a, b);
		outtextxy(770, 170 + 60 * i, a);
		_itoa_s(p->lesson->count, c, 10);
		outtextxy(970, 170 + 60 * i, c);
		p = p->next;
		i++;
	}
	
	ExMessage msg;
	while (1)
		while (peekmessage(&msg))
		{
			//"下一页"操作
			if (mousematch(msg, 1150, 200, 1250, 250))
			{
				//高亮显示
				settextcolor(RGB(255, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一页");
				while (1)
					if (peekmessage(&msg))
					{
						if (!mousematch(msg, 1150, 200, 1250, 250))
							break;
						if (msg.message == WM_LBUTTONDOWN)
						{
							struct student_lesson* tmp = p;
							for (int i = 0; i < 9; i++)
							{
								tmp = tmp->next;
								
							}
							//打印背景
							putimage(0, 0, &bk);
							//打印“返回”
							settextcolor(RGB(0, 0, 0));
							settextstyle(25, 0, _T("黑体"));
							outtextxy(25, 25, "返回");
							settextcolor(RGB(130, 130, 130));
							//打印"下一页"
							settextcolor(RGB(0, 0, 0));
							settextstyle(25, 0, _T("黑体"));
							outtextxy(1150, 200, "下一页");
							settextcolor(RGB(130, 130, 130));
							//画表
							setcolor(BLACK);
							outtextxy(110, 100, "课程名称");
							outtextxy(350, 100, "课程编号");
							outtextxy(550, 100, "课程教师");
							outtextxy(750, 100, "上课时间");
							outtextxy(950, 100, "学分");
							rectangle(80, 80, 1050, 690);
							line(300, 80, 300, 690);
							for (int i = 1; i < 4; i++)
							{
								line(300 + 200 * i, 80, 300 + 200 * i, 690);
							}
							for (int i = 0; i < 9; i++)
							{
								line(80, 150 + 60 * i, 1050, 150 + 60 * i);
							}
							int i = 0;
							if (p->next == p)
							{
								outtextxy(100, 170, "此为全部");
							}
							while (p->next != p && i < 9)
							{
								outtextxy(100, 170 + 60 * i, p->lesson->name);
								outtextxy(340, 170 + 60 * i, p->lesson->id);
								outtextxy(570, 170 + 60 * i, p->lesson->teacher->name);
								char a[30] = "星期";
								char b[3];
								char c[3];
								_itoa_s(p->lesson->day, b, 10);
								strcat_s(a, b);
								outtextxy(770, 170 + 60 * i, a);
								_itoa_s(p->lesson->count, c, 10);
								outtextxy(970, 170 + 60 * i, c);
								p = p->next;
								i++;
							}
						}
					}
				//还原显示
				settextcolor(RGB(0, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一页");
			}

			//"返回"操作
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