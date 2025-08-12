#include"function.h"
#include"struct.h"

void teacher_print_student_bacis(student* target, teacher_lesson* target_tl);
void print_all_student2(lesson_student* target, teacher_lesson* target_tl)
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
		outtextxy(100, 170 + 60 * i, p->student->belong->name);
		outtextxy(340, 170 + 60 * i, p->student->belong->id);
		char a[30] = " ";
		_itoa_s(p->student->mark, a, 10);
		outtextxy(570, 170 + 60 * i, a);
		p = p->next;
		i++;
	}
	//打印输入框
	outtextxy(875, 150, "输入要查找的学生学号");
	outtextxy(1000, 300, "查找");
	setlinecolor(RGB(0, 0, 0));
	setfillcolor(RGB(225, 240, 240));
	fillrectangle(825, 200, 1225, 250);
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
									print_all_student2(tmp, target_tl);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
					//选中“查找”
					if (mousematch(msg, 970, 270, 1070, 370))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "查找");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 970, 270, 1070, 370))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{

									int flag = 0;//判断是否找到此学生
									while (p2->next != p2)
									{
										if (elstr(id, p2->student->belong->id))
										{
											flag = 1;
											printf("%s老师在%s课程查找了%s%s\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id, p2->student->belong->name);
											break;

										}
										p2 = p2->next;
									}
									if (flag == 1)
									{
										teacher_print_student_bacis(p2->student->belong, target_tl);
									}
									if (flag == 0)
									{
										printf("%s老师在%s课程查找了%s,不存在此学生\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id);
										settextcolor(RGB(255, 0, 0));
										outtextxy(940, 350, "未找到此学生");
										p2 = target_tl->lesson->fir_s->next;
										break;
									}

								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "查找");
					}
					//还原显示
					settextcolor(RGB(0, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(1000, 300, "查找");
				}
				//点击输入框
				if (mousematch(msg, 825, 200, 1225, 250) && msg.message == WM_LBUTTONDOWN)
				{
					state = 1;
					break;
				}
			}
			//选中输入框

			if (state == 1)
			{
				//高亮显示输入框
				BeginBatchDraw();
				setfillcolor(RGB(255, 255, 255));
				fillrectangle(825, 200, 1225, 250);
				settextcolor(RGB(0, 0, 0));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(825 + 5, 200 + 5, id);
				FlushBatchDraw();

				while (1)
				{
					//循环检测键盘输入
					if (_kbhit())
					{
						//读取键盘输入
						char ch = _getch();

						if (ch == '\b' && strlen(id) > 0)//输入退格
							id[strlen(id) - 1] = '\0';//删除最后一个字符

						else if (ch == '\r')//输入回车
						{
							state = 0;
							break;
						}

						else if (strlen(id) < 9) // 检查输入文本长度是否超过上限
							if ('0' <= ch && ch <= '9')
							{
								int len = strlen(id);
								id[len] = ch;
								id[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(825, 200, 1225, 250);

						//在输入框中显示文本
						settextcolor(RGB(0, 0, 0));
						settextstyle(40, 0, _T("宋体"));
						outtextxy(825 + 5, 200 + 5, id);
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 825, 200, 1225, 250) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							state = 0;
							break;
						}

				}
				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(825, 200, 1225, 250);
				outtextxy(825 + 5, 200 + 5, id);
				FlushBatchDraw();
				EndBatchDraw();
			}

		}

}
void print_all_student(teacher_lesson* target_tl)//学生信息查询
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
		outtextxy(100, 170, "暂无选择此课的学生");
	}
	while (p->next != p && i < 9)
	{
		outtextxy(100, 170 + 60 * i, p->student->belong->name);
		outtextxy(340, 170 + 60 * i, p->student->belong->id);
		char a[30] = " ";
		_itoa_s(p->student->mark, a, 10);
		outtextxy(570, 170 + 60 * i, a);
		p = p->next;
		i++;
	}
	//打印输入框
	outtextxy(875, 150, "输入要查找的学生学号");
	outtextxy(1000, 300, "查找");
	setlinecolor(RGB(0, 0, 0));
	setfillcolor(RGB(225, 240, 240));
	fillrectangle(825, 200, 1225, 250);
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
									print_all_student2(tmp, target_tl);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
					//选中“查找”
					if (mousematch(msg, 970, 270, 1070, 370))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "查找");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 970, 270, 1070, 370))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{

									int flag = 0;//判断是否找到此学生
									while (p2->next != p2)
									{
										if (elstr(id, p2->student->belong->id))
										{
											flag = 1;
											printf("%s老师在%s课程查找了%s%s\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id, p2->student->belong->name);
											break;

										}
										p2 = p2->next;
									}
									if (flag == 1)
									{
										teacher_print_student_bacis(p2->student->belong, target_tl);
									}
									if (flag == 0)
									{
										printf("%s老师在%s课程查找了%s,不存在此学生\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id);
										settextcolor(RGB(255, 0, 0));
										outtextxy(940, 350, "未找到此学生");
										p2 = target_tl->lesson->fir_s->next;
										break;
									}

								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "查找");
					}
					//还原显示
					settextcolor(RGB(0, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(1000, 300, "查找");
				}
				//点击输入框
				if (mousematch(msg, 825, 200, 1225, 250) && msg.message == WM_LBUTTONDOWN)
				{
					state = 1;
					break;
				}
			}
			//选中输入框

			if (state == 1)
			{
				//高亮显示输入框
				BeginBatchDraw();
				setfillcolor(RGB(255, 255, 255));
				fillrectangle(825, 200, 1225, 250);
				settextcolor(RGB(0, 0, 0));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(825 + 5, 200 + 5, id);
				FlushBatchDraw();

				while (1)
				{
					//循环检测键盘输入
					if (_kbhit())
					{
						//读取键盘输入
						char ch = _getch();

						if (ch == '\b' && strlen(id) > 0)//输入退格
							id[strlen(id) - 1] = '\0';//删除最后一个字符

						else if (ch == '\r')//输入回车
						{
							state = 0;
							break;
						}

						else if (strlen(id) < 9) // 检查输入文本长度是否超过上限
							if ('0' <= ch && ch <= '9')
							{
								int len = strlen(id);
								id[len] = ch;
								id[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(825, 200, 1225, 250);

						//在输入框中显示文本
						settextcolor(RGB(0, 0, 0));
						settextstyle(40, 0, _T("宋体"));
						outtextxy(825 + 5, 200 + 5, id);
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 825, 200, 1225, 250) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							state = 0;
							break;
						}

				}
				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(825, 200, 1225, 250);
				outtextxy(825 + 5, 200 + 5, id);
				FlushBatchDraw();
				EndBatchDraw();
			}

		}

}
void teacher_print_student_bacis(student* target, teacher_lesson* target_tl)
{
	//打印背景
	IMAGE BK;
	loadimage(&BK, "./Picture/教师主界面.jpg", 1280, 780);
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

	char count[31] = "该课成绩：";
	lesson_student* p1 = target_tl->lesson->fir_s->next;
	while (p1->next != p1)
	{
		if (strcmp(p1->student->belong->id, target->id) == 0)
		{
			break;
		}
		p1 = p1->next;
	}
	char a[30] = "";
	_itoa_s(p1->student->mark, a, 10);
	strcat_s(count, a);

	//学院信息
	char collage[31] = "学院：";
	if (target->id[0] == '5' && target->id[1] == '0')
	{
		strcat_s(collage, "软件学院");
	}
	//是否必选
	char essential[30] = "该科对于该学生是：";
	if (p1->student->essential == 1)
	{
		strcat_s(essential, "必修");
	}
	if (p1->student->essential == 0)
	{
		strcat_s(essential, "选修");
	}
	//排名

	//打印信息
	setcolor(BLACK);
	line(700, 100, 700, 200);
	line(200, 200, 1000, 200);
	line(200, 300, 1000, 300);
	line(200, 400, 1000, 400);
	line(200, 500, 1000, 500);
	line(200, 600, 1000, 600);
	settextcolor(RGB(0, 0, 0));
	settextstyle(40, 0, _T("黑体"));
	outtextxy(300, 130, name);
	outtextxy(765, 130, sex);
	outtextxy(300, 230, id);
	outtextxy(300, 330, count);
	outtextxy(300, 430, collage);
	outtextxy(300, 530, essential);
	setlinecolor(BLACK);
	rectangle(200, 100, 1000, 600);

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
							print_all_student(target_tl);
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