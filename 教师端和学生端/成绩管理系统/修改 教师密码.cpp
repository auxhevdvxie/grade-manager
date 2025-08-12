#include"function.h"
#include"struct.h"

//"修改密码"
void psdshift_t(teacher* const target, teacher_lesson* const target_tl)
{
	//打印背景
	IMAGE BK;
	loadimage(&BK, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &BK);

	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//打印“新密码”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("宋体"));
	outtextxy(125, 200, "新密码：");

	//打印输入框
	setlinecolor(RGB(0, 0, 0));
	setfillcolor(RGB(225, 240, 240));
	fillrectangle(225, 200, 500, 225);

	//打印“确认修改”
	setbkmode(TRANSPARENT);
	settextcolor(RGB(0, 0, 0));
	settextstyle(35, 0, _T("黑体"));
	outtextxy(275, 300, "确认修改");

	//操作
	ExMessage msg;
	char psd[21] = "";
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

					//选中“确认修改”
					if (mousematch(msg, 275, 300, 415, 335))
					{
						//高亮显示
						settextcolor(RGB(255, 0, 0));
						settextstyle(35, 0, _T("黑体"));
						outtextxy(275, 300, "确认修改");
						while (1)
							if (peekmessage(&msg))
							{
								if (!mousematch(msg, 275, 300, 415, 335))
									break;
								if (msg.message == WM_LBUTTONDOWN)
								{
									//密码长度不足
									if (strlen(psd) < 6)
									{
										settextcolor(RGB(255, 0, 0));
										settextstyle(25, 0, _T("宋体"));
										outtextxy(225, 150, "密码长度不足");
									}
									else
									{
										int len = strlen(psd);
										for (int i = 0; i <= len; i++)
											target->psd[i] = psd[i];
										teacher_mainsystem(target_tl);
										return;
									}
								}
							}
						//还原显示
						settextcolor(RGB(0, 0, 0));
						settextstyle(35, 0, _T("黑体"));
						outtextxy(275, 300, "确认修改");
					}

					//点击输入框
					if (mousematch(msg, 225, 200, 500, 225) && msg.message == WM_LBUTTONDOWN)
					{
						state = 1;
						break;
					}
				}
			}

			//选中输入框
			if (state == 1)
			{
				//高亮显示输入框
				BeginBatchDraw();
				setfillcolor(RGB(255, 255, 255));
				fillrectangle(225, 200, 500, 225);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("宋体"));
				outtextxy(225 + 5, 200 + 5, psd);
				FlushBatchDraw();

				while (1)
				{
					//循环检测键盘输入
					if (_kbhit())
					{
						//读取键盘输入
						char ch = _getch();

						if (ch == '\b' && strlen(psd) > 0)//输入退格
							psd[strlen(psd) - 1] = '\0';//删除最后一个字符

						else if (ch == '\r')//输入回车
						{
							state = 0;
							break;
						}

						else if (strlen(psd) < 16) // 检查输入文本长度是否超过上限
							if ('a' <= ch && ch <= 'z' || 'A' <= ch && ch <= 'Z' || '0' <= ch && ch <= '9')
							{
								int len = strlen(psd);
								psd[len] = ch;
								psd[len + 1] = '\0';
							}

						//清空输入框
						setfillcolor(RGB(255, 255, 255));
						fillrectangle(225, 200, 500, 225);

						//在输入框中显示文本
						settextcolor(RGB(0, 0, 0));
						settextstyle(20, 0, _T("宋体"));
						outtextxy(225 + 5, 200 + 5, psd);
						FlushBatchDraw();

					}

					//点击输入框外
					if (peekmessage(&msg))
						if (!mousematch(msg, 225, 200, 500, 225) && msg.message == WM_LBUTTONDOWN)
						{
							FlushBatchDraw();
							state = 0;
							break;
						}

				}
				//还原输入框
				setfillcolor(RGB(225, 240, 240));
				fillrectangle(225, 200, 500, 225);
				outtextxy(225 + 5, 200 + 5, psd);
				FlushBatchDraw();
				EndBatchDraw();
			}




		}
}