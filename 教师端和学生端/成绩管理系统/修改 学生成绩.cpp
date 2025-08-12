#include"function.h"
#include"struct.h"

void student_grade_to_revise(teacher_lesson* target_tl, student_lesson* target_sl)
{
	setbkcolor(WHITE);
	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	settextcolor(BLACK);
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");
	char student_name[30] = "";
	strcpy_s(student_name, target_sl->belong->name);
	settextstyle(50, 0, _T("黑体"));
	char text1[100] = "您正在修改";
	strcat_s(text1, student_name);
	strcat_s(text1, "的成绩");
	outtextxy(400, 200, text1);
	char text2[100] = "原成绩为";
	char text3[20];
	_itoa_s(target_sl->mark, text3, 10);
	strcat_s(text2, text3);
	outtextxy(560, 260, text2);
	char lessonname[30] = "课程：";
	strcat_s(lessonname, target_tl->lesson->name);
	outtextxy(400, 100, lessonname);
	//打印输入框
	outtextxy(250, 350, "将成绩修改为");
	outtextxy(570, 500, "修改");
	setlinecolor(RGB(0, 0, 0));
	setfillcolor(RGB(225, 240, 240));
	fillrectangle(570, 350, 770, 400);
	//操作
	int state = 0;
	ExMessage msg;
	char grade[100] = "";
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
									revise_student_grade(target_tl);
									return;
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(25, 25, "返回");
					}
					//选中“修改”
					if (mousematch(msg, 550, 480, 630, 580))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(50, 0, _T("黑体"));
						outtextxy(570, 500, "修改");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 550, 480, 630, 580))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{
									int int_grade = atoi(grade);
									if (int_grade > 100)
									{
										settextcolor(RGB(255, 0, 0));
										settextstyle(25, 0, _T("黑体"));
										outtextxy(570, 420, "请输入正确的成绩");
									}
									if (int_grade <= 100 && int_grade >= 0)
									{
										int before_mark = target_sl->mark;
										target_sl->mark = int_grade;
										printf("%s老师在%s课程中将%s%s的成绩由%d修改为%d\n", target_tl->lesson->teacher, target_tl->lesson->name, target_sl->belong->id, target_sl->belong->name, before_mark, target_sl->mark);
										student_grade_to_revise(target_tl, target_sl);
									}
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(50, 0, _T("黑体"));
						outtextxy(570, 500, "修改");
					}
				}
				//点击输入框
				if (mousematch(msg, 570, 350, 770, 400) && msg.message == WM_LBUTTONDOWN)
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
				fillrectangle(570, 350, 770, 400);
				settextcolor(RGB(0, 0, 0));
				settextstyle(40, 0, _T("宋体"));
				outtextxy(570 + 5, 350 + 5, grade);
				FlushBatchDraw();

				while (1)
				{
					//循环检测键盘输入
					if (_kbhit())
					{
						//读取键盘输入
						char ch = _getch();

						if (ch == '\b' && strlen(grade) > 0)//输入退格
							grade[strlen(grade) - 1] = '\0';//删除最后一个字符

						else if (ch == '\r')//输入回车
						{
							state = 0;
							break;
						}

						else if (strlen(grade) < 3) // 检查输入文本长度是否超过上限
							if ('0' <= ch && ch <= '9')
							{
								int len = strlen(grade);
								grade[len] = ch;
								grade[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(570, 350, 770, 400);

						//在输入框中显示文本
						settextcolor(RGB(0, 0, 0));
						settextstyle(40, 0, _T("宋体"));
						outtextxy(570 + 5, 350 + 5, grade);
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 570, 350, 770, 400) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							state = 0;
							break;
						}

				}
				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(570, 350, 770, 400);
				outtextxy(570 + 5, 350 + 5, grade);
				FlushBatchDraw();
				EndBatchDraw();
			}


		}
}
void revise_student_grade2(teacher_lesson* target_tl, lesson_student* target)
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
	outtextxy(875, 150, "输入要修改成绩的学生学号");
	outtextxy(1000, 300, "修改");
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
									revise_student_grade2(target_tl, tmp);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
					//选中“修改”
					if (mousematch(msg, 970, 270, 1070, 370))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "修改");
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
											printf("%s老师在%s课程想要修改%s%s的成绩\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id, p2->student->belong->name);
											break;

										}
										p2 = p2->next;
									}
									if (flag == 1)
									{
										char cin[30];
										student_grade_to_revise(target_tl, p2->student);
									}
									if (flag == 0)
									{
										printf("%s老师在%s课程想要修改%s的成绩,不存在此学生\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id);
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
						outtextxy(1000, 300, "修改");
					}
					//还原显示
					settextcolor(RGB(0, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(1000, 300, "修改");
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
void revise_student_grade(teacher_lesson* target_tl)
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
		outtextxy(100, 170 + 60 * i, p->student->belong->name);
		outtextxy(340, 170 + 60 * i, p->student->belong->id);
		char a[30] = " ";
		_itoa_s(p->student->mark, a, 10);
		outtextxy(570, 170 + 60 * i, a);
		p = p->next;
		i++;
	}
	//打印输入框
	outtextxy(875, 150, "输入要修改成绩的学生学号");
	outtextxy(1000, 300, "修改");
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
									revise_student_grade2(target_tl, tmp);
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(950, 600, "下一页");
					}
					//选中“修改”
					if (mousematch(msg, 970, 270, 1070, 370))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(25, 0, _T("黑体"));
						outtextxy(1000, 300, "修改");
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
											printf("%s老师在%s课程想要修改%s%s的成绩\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id, p2->student->belong->name);
											break;

										}
										p2 = p2->next;
									}
									if (flag == 1)
									{
										char cin[30];
										student_grade_to_revise(target_tl, p2->student);
									}
									if (flag == 0)
									{
										printf("%s老师在%s课程想要修改%s的成绩,不存在此学生\n", target_tl->lesson->teacher->name, target_tl->lesson->name, id);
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
						outtextxy(1000, 300, "修改");
					}
					//还原显示
					settextcolor(RGB(0, 0, 0));
					settextstyle(25, 0, _T("黑体"));
					outtextxy(1000, 300, "修改");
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