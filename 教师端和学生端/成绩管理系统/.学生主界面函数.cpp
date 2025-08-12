#include"function.h"
#include"struct.h"

//"基础信息查询"（叶&吴&薛）
//"课程信息查询"（叶）（已完成）
//"成绩信息查询"（吴&薛）
//"素质类信息查询"（吴&薛）
//"考试信息查询"（薛）
//"补考信息查询"（薛）
//"课程选择"（张）（已完成）
//"课程退选"（张）（已完成）
//"修改密码"（张）（已完成）

lesson* head_lesson;	//课程链头节点

//学生主函数前置函数
void per_student_mainsystem(student* const stu, lesson* const temp_head_l)
{
	initgraph(1280, 780, 1);
	head_lesson = temp_head_l;
	student_mainsystem(stu);
}

void student_mainsystem(student* const stu)
{
	//打印背景
	IMAGE bk;
	loadimage(&bk, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);

	//打印欢迎标语
	setbkmode(TRANSPARENT);
	if (1)
	{
		IMAGE rabbit;
		loadimage(&rabbit, "./Picture/小兔子.jpg", 30, 30);
		putimage(30, 30, &rabbit);
	}
	settextstyle(30, 0, _T("楷体"));
	settextcolor(RGB(130, 130, 130));
	char welcome[101] = "欢迎，";
	strcat_s(welcome, stu->name);
	strcat_s(welcome, "同学！");
	outtextxy(70, 30, welcome);
	
	//打印功能按钮
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("宋体"));
	settextcolor(RGB(0, 0, 0));
	outtextxy(100, 150, "基础信息查询");
	outtextxy(340, 150, "课程信息查询");
	outtextxy(580, 150, "成绩信息查询");
	outtextxy(820, 150, "素质类信息查询");
	outtextxy(100, 220, "考试信息查询");
	outtextxy(340, 220, "补考信息查询");
	outtextxy(130, 360, "课程选择");
	outtextxy(370, 360, "课程退选");
	outtextxy(130, 500, "修改密码");

	//打印“退出”按钮
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("华文中宋"));
	settextcolor(RGB(60, 60, 60));
	outtextxy(1200, 730, "退出");

	//操作
	ExMessage msg;
	while (1)
	{
		while (peekmessage(&msg))
		{
			//"基础信息查询"
			if (mousematch(msg, 100, 150, 280, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(100, 150, "基础信息查询");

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
							basicinfo_s(stu, head_lesson);
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(100, 150, "基础信息查询");
			}

			//"课程信息查询"
			if (mousematch(msg, 340, 150, 520, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(340, 150, "课程信息查询");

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
							lesson_print(stu);
							printf("课程信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(340, 150, "课程信息查询");
			}

			//"成绩信息查询"
			if (mousematch(msg, 580, 150, 760, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(580, 150, "成绩信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 580, 150, 760, 180))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							search_mark(stu);
							printf("成绩信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(580, 150, "成绩信息查询");
			}

			//"素质类信息查询"
			if (mousematch(msg, 820, 150, 1030, 180))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(820, 150, "素质类信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 820, 150, 1030, 180))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							chakansuzhilei(stu);
							printf("素质类信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(820, 150, "素质类信息查询");
			}

			//"考试信息查询"
			if (mousematch(msg, 100, 220, 280, 250))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(100, 220, "考试信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 100, 220, 280, 250))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							queryExamInfo(stu);
							printf("考试信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(100, 220, "考试信息查询");
			}

			//"补考信息查询"
			if (mousematch(msg, 340, 220, 520, 250))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(340, 220, "补考信息查询");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 340, 220, 520, 250))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							queryRetestInfo(stu);
							printf("补考信息查询");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(340, 220, "补考信息查询");
			}

			//"课程选择"
			if (mousematch(msg, 130, 360, 250, 390))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(130, 360, "课程选择");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 130, 360, 250, 390))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							choose_lesson(stu, head_lesson);
							printf("课程选择");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(130, 360, "课程选择");
			}

			//"课程退选"
			if (mousematch(msg, 370, 360, 490, 390))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(370, 360, "课程退选");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 370, 360, 490, 390))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							dischoose_lesson(stu, head_lesson);
							printf("课程退选");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(370, 360, "课程退选");
			}

			//"修改密码"
			if (mousematch(msg, 130, 500, 250, 530))
			{
				//高亮显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(255, 0, 0));
				outtextxy(130, 500, "修改密码");

				//操作
				while (1)
				{
					if (peekmessage(&msg))
					{
						//鼠标离开
						if (!mousematch(msg, 130, 500, 250, 530))
						{
							break;
						}

						//鼠标点击
						if (msg.message == WM_LBUTTONDOWN)
						{
							psdshift_s(stu);
							printf("修改密码");/*测试*/
							return;
						}
					}
				}

				//还原显示
				setbkmode(TRANSPARENT);
				settextstyle(30, 0, _T("宋体"));
				settextcolor(RGB(0, 0, 0));
				outtextxy(130, 500, "修改密码");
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
		}
	}
}