#include"function.h"
#include"struct.h"

void student_login(student* const head_s, lesson* const head_l, teacher* const head_t)
{
	//创建窗口
	int windows_width = 350;
	int windows_height = 420;
	initgraph(windows_width, windows_height);

	//打印背景
	IMAGE img;
	loadimage(&img, "./Picture/登录界面_学生.jpg", windows_width, windows_height);
	putimage(0, 0, &img);

	//打印“学号”“密码”“可见性”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("宋体"));
	outtextxy(25, 100, "学号：");
	outtextxy(25, 150, "密码：");
	outtextxy(315, 150, "V");

	//打印输入框
	setlinecolor(RGB(0, 0, 0));
	setfillcolor(RGB(225, 240, 240));
	fillrectangle(100, 100, 300, 125);
	fillrectangle(100, 150, 300, 175);

	//打印“登录”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(100, 100, 100));
	settextstyle(50, 0, _T("黑体"));
	outtextxy(125, 225, "登录");

	//打印“切换为教师端”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(80, 80, 80));
	settextstyle(20, 0, _T("黑体"));
	outtextxy(225, 390, "切换为教师端");

	//操作
	ExMessage msg;

	char id[11] = "", psd[21] = "";

	int state = 0;
	//事件状态
	bool visiable = false;
	//密码可视性
	while (1)
		while (peekmessage(&msg))
		{
			//未选中
			while (!state)
			{
				//吸收未选中时输入的字符
				if (_kbhit())
					char t = _getch();

				//获取鼠标信息
				if (peekmessage(&msg))
				{
					//点击学号输入框
					if (mousematch(msg, 100, 100, 300, 125) && msg.message == WM_LBUTTONDOWN)
					{
						state = 1;
						break;
					}

					//点击密码输入框
					if (mousematch(msg, 100, 150, 300, 175) && msg.message == WM_LBUTTONDOWN)
					{
						state = 2;
						break;
					}

					//点击可视性按钮
					if (mousematch(msg, 315, 150, 340, 175) && msg.message == WM_LBUTTONDOWN)
					{
						//密码可见
						if (visiable)
						{
							setbkmode(TRANSPARENT);
							settextcolor(RGB(0, 0, 0));
							settextstyle(25, 0, _T("宋体"));
							outtextxy(315, 150, "V");
							visiable = false;

							//重新打印
							setfillcolor(RGB(225, 240, 240));
							fillrectangle(100, 150, 300, 175);
							settextcolor(RGB(0, 0, 0));
							settextstyle(20, 0, _T("宋体"));
							if (visiable)
								outtextxy(100 + 5, 150 + 5, psd);
							else
							{
								char star[20] = "";
								for (int i = 0; i < strlen(psd); i++)
									star[i] = '*';
								star[strlen(psd)] = '\0';
								outtextxy(100 + 5, 150 + 5, star);
							}
							FlushBatchDraw();
						}
						//密码不可见
						else
						{
							setbkmode(TRANSPARENT);
							settextcolor(RGB(255, 0, 0));
							settextstyle(25, 0, _T("宋体"));
							outtextxy(315, 150, "V");
							visiable = true;

							//重新打印
							setfillcolor(RGB(225, 240, 240));
							fillrectangle(100, 150, 300, 175);
							settextcolor(RGB(0, 0, 0));
							settextstyle(20, 0, _T("宋体"));
							if (visiable)
								outtextxy(100 + 5, 150 + 5, psd);
							else
							{
								char star[20] = "";
								for (int i = 0; i < strlen(psd); i++)
									star[i] = '*';
								star[strlen(psd)] = '\0';
								outtextxy(100 + 5, 150 + 5, star);
							}
							FlushBatchDraw();
						}
					}

					//鼠标停放在登录按钮上
					/*接入学生登录函数*/
					if (mousematch(msg, 125, 225, 225, 275))
					{
						//高亮字体
						setbkmode(TRANSPARENT);
						settextcolor(RGB(255, 0, 0));
						settextstyle(50, 0, _T("黑体"));
						outtextxy(125, 225, "登录");

						//检测鼠标状态
						while (1)
							if (peekmessage(&msg))
							{
								//鼠标离开
								if (!mousematch(msg, 125, 225, 225, 275))
									break;

								//鼠标点击,登录
								if (msg.message == WM_LBUTTONDOWN)
								{
									student* p = head_s->next;
									int flag = 0;
									while (p->next != p)
									{
										if (elstr(id, p->id) && elstr(psd, p->psd))
										{
											flag = 1;
											break;
										}
										else
											p = p->next;
									}
									if (flag)//检测到匹配密码
									{
										closegraph();
										per_student_mainsystem(p, head_l);
										return;
									}
									settextcolor(RGB(255, 0, 0));
									settextstyle(20, 0, _T("黑体"));
									outtextxy(100, 50, "学号密码不匹配……");
								}

							}

						//还原字体
						setbkmode(TRANSPARENT);
						settextcolor(RGB(100, 100, 100));
						settextstyle(50, 0, _T("黑体"));
						outtextxy(125, 225, "登录");
					}

					//鼠标停放在“切换”按钮上
					if (mousematch(msg, 225, 390, 345, 410))
					{
						//高亮字体
						setbkmode(TRANSPARENT);
						settextcolor(RGB(255, 0, 0));
						settextstyle(20, 0, _T("黑体"));
						outtextxy(225, 390, "切换为教师端");

						while (1)
							if (peekmessage(&msg))
							{
								//鼠标离开
								if (!mousematch(msg, 225, 390, 345, 410))
									break;

								//鼠标点击,切换
								if (msg.message == WM_LBUTTONDOWN)
								{
									//关闭当前学生界面窗口
									closegraph();
									teacher_login(head_s, head_l, head_t);
									return;
								}

							}

						//还原字体
						setbkmode(TRANSPARENT);
						settextcolor(RGB(80, 80, 80));
						settextstyle(20, 0, _T("黑体"));
						outtextxy(225, 390, "切换为教师端");

					}

				}
			}

			//点击学号输入框
			if (state == 1)
			{
				//高亮显示输入框
				BeginBatchDraw();
				setfillcolor(RGB(255, 255, 255));
				fillrectangle(100, 100, 300, 125);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("宋体"));
				outtextxy(100 + 5, 100 + 5, id);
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
							state = 2;
							break;
						}

						else if (strlen(id) < 10) // 检查输入文本长度是否超过上限
							if ('a' <= ch && ch <= 'z' || 'A' <= ch && ch <= 'Z' || '0' <= ch && ch <= '9')
							{
								int len = strlen(id);
								id[len] = ch;
								id[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(100, 100, 300, 125);

						//在输入框中显示文本
						settextcolor(RGB(0, 0, 0));
						settextstyle(20, 0, _T("宋体"));
						outtextxy(100 + 5, 100 + 5, id);
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 100, 100, 300, 125) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							if (mousematch(msg, 100, 150, 300, 175)) state = 2;
							else state = 0;
							break;
						}

				}

				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(100, 100, 300, 125);
				outtextxy(100 + 5, 100 + 5, id);
				FlushBatchDraw();
				EndBatchDraw();

			}

			//点击密码输入框
			if (state == 2)
			{
				//高亮显示输入框
				BeginBatchDraw();
				setfillcolor(RGB(255, 255, 255));
				fillrectangle(100, 150, 300, 175);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("宋体"));
				if (visiable)
					outtextxy(100 + 5, 150 + 5, psd);
				else
				{
					char star[20] = "";
					for (int i = 0; i < strlen(psd); i++)
						star[i] = '*';
					star[strlen(psd)] = '\0';
					outtextxy(100 + 5, 150 + 5, star);
				}
				FlushBatchDraw();
				FlushBatchDraw();


				//循环检测键盘输入
				while (1)
				{
					if (_kbhit())
					{
						//读取键盘输入
						char ch = _getch();

						if (ch == '\b' && strlen(psd) > 0)//输入退格
							psd[strlen(psd) - 1] = '\0';//删除最后一个字符

						//输入回车
						else if (ch == '\r')
						{
							state = 0;
							break;
						}

						else if (strlen(psd) < 19) // 检查输入文本长度是否超过上限
							if ('a' <= ch && ch <= 'z' || 'A' <= ch && ch <= 'Z' || '0' <= ch && ch <= '9')
							{
								int len = strlen(psd);
								psd[len] = ch;
								psd[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(100, 150, 300, 175);

						//在输入框中显示文本*

						settextcolor(RGB(0, 0, 0));
						settextstyle(20, 0, _T("宋体"));
						if (visiable)
							outtextxy(100 + 5, 150 + 5, psd);
						else
						{
							char star[20] = "";
							for (int i = 0; i < strlen(psd); i++)
								star[i] = '*';
							star[strlen(psd)] = '\0';
							outtextxy(100 + 5, 150 + 5, star);
						}
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 100, 150, 300, 175) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							if (mousematch(msg, 100, 100, 300, 125)) state = 1;
							else state = 0;
							break;
						}

				}

				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(100, 150, 300, 175);
				if (visiable)
					outtextxy(100 + 5, 150 + 5, psd);
				else
				{
					char star[20] = "";
					for (int i = 0; i < strlen(psd); i++)
						star[i] = '*';
					star[strlen(psd)] = '\0';
					outtextxy(100 + 5, 150 + 5, star);
				}
				FlushBatchDraw();
				EndBatchDraw();

			}

		}


}