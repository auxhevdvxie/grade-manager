#include"function.h"
#include"struct.h"

//"班级成绩查询"（吴）
//"学生信息查询"（叶）
//"补考学生信息查询"（叶）
//"学生成绩修改"（叶）
//"课程信息修改"（叶）（已完成）
//"考试信息修改"（吴）（已完成）
//"补考信息修改"（吴）（已完成）
//"修改密码"（张）（已完成）

void teacher_mainsystem(teacher_lesson* const target_tl)
{
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印欢迎欢迎标语
	setbkmode(TRANSPARENT);
	if (1)
	{
		IMAGE rabbit;
		loadimage(&rabbit, "./Picture/小兔子.jpg", 30, 30);
		putimage(30, 30, &rabbit);
	}
	settextstyle(30, 0, _T("楷体"));
	settextcolor(RGB(170, 220, 250));
	char welcome[101] = "欢迎，";
	strcat_s(welcome, target_tl->belong->name);
	strcat_s(welcome, "老师！");
	outtextxy(70, 30, welcome);
	
	//打印当前"课程名称："
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("黑体"));
	settextcolor(RGB(0, 0, 0));
	outtextxy(790, 50, "当前课程名称：");

	//打印当前课程名称
	ExMessage msg;
	if (target_tl->next != target_tl)
	{
		setbkmode(TRANSPARENT);
		settextstyle(30, 0, _T("宋体"));
		settextcolor(RGB(30, 30, 30));
		outtextxy(1000, 50, target_tl->lesson->name);
	}
	//该教师无课程
	else
	{
		setbkmode(TRANSPARENT);
		settextstyle(30, 0, _T("宋体"));
		settextcolor(RGB(30, 30, 30));
		outtextxy(1000, 50, "无课程");
		setbkmode(TRANSPARENT);
		settextstyle(50, 0, _T("黑体"));
		settextcolor(RGB(30, 30, 30));
		outtextxy(400, 350, "点击鼠标左键以退出……");
		while (1)
		{
			while (peekmessage(&msg))
			{
				if (msg.message == WM_LBUTTONDOWN)
				{
					return;
				}
			}
		}
	}


	//打印功能按钮
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("宋体"));
	settextcolor(RGB(0, 0, 0));
	outtextxy(100, 150, "班级成绩查询");
	outtextxy(340, 150, "学生信息查询");
	outtextxy(550, 150, "补考学生信息查询");
	outtextxy(100, 290, "学生成绩修改");
	outtextxy(340, 290, "课程信息修改");
	outtextxy(580, 290, "考试信息修改");
	outtextxy(820, 290, "补考信息修改");
	outtextxy(130, 430, "修改密码");
	
	//打印“退出”按钮
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("华文中宋"));
	settextcolor(RGB(60, 60, 60));
	outtextxy(1200, 730, "退出");

	//操作
	while (1)
	{
		while (peekmessage(&msg))
		{
			//"班级成绩查询"
			if (mousematch(msg, 100, 150, 280, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(100, 150, "班级成绩查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 100, 150, 280, 180))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							classgrade_print(target_tl->belong, target_tl);
							printf("班级成绩查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(100, 150, "班级成绩查询");
			}

			//"学生信息查询"
			if (mousematch(msg, 340, 150, 520, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(340, 150, "学生信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 340, 150, 520, 180))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							print_all_student(target_tl);
							printf("学生信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(340, 150, "学生信息查询");
			}

			//"补考学生信息查询"
			if (mousematch(msg, 550, 150, 790, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(550, 150, "补考学生信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 550, 150, 790, 180))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							print_bukao_student(target_tl);
							printf("补考学生信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(550, 150, "补考学生信息查询");
			}

			//"学生成绩修改"
			if (mousematch(msg, 100, 290, 280, 320))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(100, 290, "学生成绩修改");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 100, 290, 280, 320))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							revise_student_grade(target_tl);
							printf("学生成绩修改");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(100, 290, "学生成绩修改");
			}

			//"课程信息修改"
			if (mousematch(msg, 340, 290, 520, 320))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(340, 290, "课程信息修改");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 340, 290, 520, 320))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							teacher_revise_lesson(target_tl);
							printf("课程信息修改");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(340, 290, "课程信息修改");
			}

			//"考试信息修改"
			if (mousematch(msg, 580, 290, 760, 320))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(580, 290, "考试信息修改");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 580, 290, 760, 320))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							Modify_exam_information(target_tl->lesson, target_tl);
							printf("考试信息修改");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(580, 290, "考试信息修改");
			}

			//"补考信息修改"
			if (mousematch(msg, 820, 290, 1000, 320))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(820, 290, "补考信息修改");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 820, 290, 1000, 320))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							Modify_mu_exam_information(target_tl->lesson,target_tl);
							printf("补考信息修改");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(820, 290, "补考信息修改");
			}

			//"修改密码"
			if (mousematch(msg, 130, 430, 250, 460))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(130, 430, "修改密码");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 130, 430, 250, 460))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							psdshift_t(target_tl->belong, target_tl);
							printf("修改密码");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(130, 430, "修改密码");
			}

			//"退出"
			if (mousematch(msg, 1200, 730, 1260, 760))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("华文中宋"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(1200, 730, "退出");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 1200, 730, 1260, 760))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("华文中宋"));
				settextcolor(RGB(60, 60, 60));
				outtextxy(1200, 730, "退出");
			}

			//"课程名称："
			if (mousematch(msg, 1000, 50, 1000 + strlen(target_tl->lesson->name) * 30, 80))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(1000, 50, target_tl->lesson->name);

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 1000, 50, 1000 + strlen(target_tl->lesson->name) * 30, 80))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							//不是最后一个节点
							if (target_tl->next->next != target_tl->next)
							{
								teacher_mainsystem(target_tl->next);
							}
							//是最后一个节点
							else
							{
								teacher_mainsystem(target_tl->belong->fir_l->next);
							}
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(30, 30, 30));
				outtextxy(1000, 50, target_tl->lesson->name);
			}
		}
	}
}

//前置窗口创建函数
void per_teacher_mainsystem(teacher_lesson* const target_tl)
{
	initgraph(1280, 780, 1);
	teacher_mainsystem(target_tl);
}
