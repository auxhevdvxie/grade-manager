#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include<graphics.h>
#include<conio.h>
#include <tchar.h>
#include"struct.h"
#include"function.h"
void chakansuzhilei2(student* const target,student_Quality* target_sq)
{
	student_Quality* p = target_sq->next;
	//打印背景
	IMAGE BK;
	loadimage(&BK, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &BK);

	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//打印"下一项"
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(1150, 200, "下一项");
	settextcolor(RGB(130, 130, 130));

	//画表
	setlinecolor(BLACK);
	rectangle(200, 100, 1000, 700);
	line(700, 100, 700, 200);
	line(200, 200, 1000, 200);
	line(200, 300, 1000, 300);
	line(200, 400, 1000, 400);
	line(200, 500, 1000, 500);
	line(200, 600, 1000, 600);
	line(200, 700, 1000, 700);

	if (p->next == p)
	{
		settextcolor(RGB(0, 0, 0));
		settextstyle(40, 0, _T("黑体"));
		outtextxy(300, 130, "此为全部");
	}
	else if (p->Quality->type == 0)
	{
		//论文编号
		char id[100] = "论文编号：";
		strcat_s(id, p->Quality->paper_id);
		//发布日期
		char date[100] = "发布时间：";
		char date1[100];
		char month1[100];
		char year1[100];
		_itoa_s(p->Quality->publish_month, month1, 10);
		_itoa_s(p->Quality->publish_year, year1, 10);
		_itoa_s(p->Quality->publish_date, date1, 10);
		strcat_s(date, year1);
		strcat_s(date, "年");
		strcat_s(date, month1);
		strcat_s(date, "月");
		strcat_s(date, date1);
		strcat_s(date, "日");
		//论文级别
		char level1[100] = "论文级别:";
		strcat_s(level1, p->Quality->paper_level);
		//期刊
		char QK[100] = "期刊：";
		strcat_s(QK, p->Quality->magazine_name);
		//加分
		char markplus[100] = "绩点增加：";
		char mark[100];
		float markfloat = (float) p->Quality->mark/10;
		sprintf_s(mark, "%.1f", markfloat);
		strcat_s(markplus, mark);
		//打印信息
		settextcolor(RGB(0, 0, 0));
		settextstyle(23, 0, _T("黑体"));
		outtextxy(210, 140, p->Quality->paper_name);
		settextstyle(30, 0, _T("黑体"));
		outtextxy(765, 130, "论文");
		outtextxy(300, 230, id);
		outtextxy(300, 330, date);
		outtextxy(300, 430, level1);
		outtextxy(300, 530, QK);
		outtextxy(300, 630, markplus);
	}
	else if (p->Quality->type == 1)
	{
		//项目编号
		char id[100] = "项目编号：";
		strcat_s(id, p->Quality->project_id);
		//立项日期
		char LX[100] = "立项日期：";
		char lxyear[100];
		char lxmonth[100];
		char lxday[100];
		_itoa_s(p->Quality->set_date, lxday, 10);
		_itoa_s(p->Quality->set_month, lxmonth, 10);
		_itoa_s(p->Quality->set_year, lxyear, 10);
		strcat_s(LX, lxyear);
		strcat_s(LX, "年");
		strcat_s(LX, lxmonth);
		strcat_s(LX, "月");
		strcat_s(LX, lxday);
		strcat_s(LX, "日");
		//结项日期
		char JX[100] = "结项日期：";
		char jxyear[100];
		char jxmonth[100];
		char jxday[100];
		_itoa_s(p->Quality->end_date, jxday, 10);
		_itoa_s(p->Quality->end_month, jxmonth, 10);
		_itoa_s(p->Quality->end_year, jxyear, 10);
		strcat_s(JX, jxyear);
		strcat_s(JX, "年");
		strcat_s(JX, jxmonth);
		strcat_s(JX, "月");
		strcat_s(JX, jxday);
		strcat_s(JX, "日");
		//指导老师
		char teacher[100] = "指导老师：";
		strcat_s(teacher, p->Quality->teacher->name);
		//加分
		char markplus[100] = "绩点增加：";
		char mark[100];
		float markfloat = (float)p->Quality->mark/10;
		sprintf_s(mark, "%.1f", markfloat);
		strcat_s(markplus, mark);
		//打印信息
		settextcolor(RGB(0, 0, 0));
		settextstyle(23, 0, _T("黑体"));
		outtextxy(210, 140, p->Quality->project_name);
		settextstyle(30, 0, _T("黑体"));
		outtextxy(765, 130, "项目");
		outtextxy(300, 230, id);
		outtextxy(300, 330, LX);
		outtextxy(300, 430, JX);
		outtextxy(300, 530, teacher);
		outtextxy(300, 630, markplus);
	}

	ExMessage msg;
	while (1)
		while (peekmessage(&msg))
		{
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
			//下一项
			if (mousematch(msg, 1150, 200, 1250, 250))
			{
				//高亮显示
				settextcolor(RGB(255, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一项");
				while (1)
					if (peekmessage(&msg))
					{
						if (!mousematch(msg, 1150, 200, 1250, 250))
							break;
						if (msg.message == WM_LBUTTONDOWN)
						{
							chakansuzhilei2(target, p);
						}
					}
				//还原显示
				settextcolor(RGB(0, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一项");
			}
		}
}

void chakansuzhilei(student* const target)
{
	student_Quality* p = target->fir_q->next;
	//打印背景
	IMAGE BK;
	loadimage(&BK, "./Picture/学生主界面.jpg", 1280, 780);
	putimage(0, 0, &BK);
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(200, 25, "素质类GPA可累加，最高0.5");
	//打印“返回”
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(25, 25, "返回");

	//打印"下一项"
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	outtextxy(1150, 200, "下一项");
	settextcolor(RGB(130, 130, 130));
	
	//画表
    setlinecolor(BLACK);
	rectangle(200, 100, 1000, 700);
	line(700, 100, 700, 200);
	line(200, 200, 1000, 200);
	line(200, 300, 1000, 300);
	line(200, 400, 1000, 400);
	line(200, 500, 1000, 500);
	line(200, 600, 1000, 600);
	line(200, 700, 1000, 700);
	
	settextcolor(RGB(0, 0, 0));
	settextstyle(25, 0, _T("黑体"));
	if (p->next == p)
	{
		settextcolor(RGB(0, 0, 0));
		settextstyle(40, 0, _T("黑体"));
		outtextxy(300, 130, "暂无素质类加分");
	}
	else if(p->Quality->type==0)
	{	
		//论文编号
		char id[100] = "论文编号：";
		strcat_s(id, p->Quality->paper_id);
		//发布日期
		char date[100] = "发布时间：";
		char date1[100];
		char month1[100];
		char year1[100];
		_itoa_s(p->Quality->publish_month, month1, 10);
		_itoa_s(p->Quality->publish_year, year1, 10);
		_itoa_s(p->Quality->publish_date, date1, 10);
		strcat_s(date, year1);
		strcat_s(date, "年");
		strcat_s(date, month1);
		strcat_s(date, "月");
		strcat_s(date, date1);
		strcat_s(date, "日");
		//论文级别
		char level1[100] = "论文级别:";
		strcat_s(level1, p->Quality->paper_level);
		//期刊
		char QK[100] = "期刊：";
		strcat_s(QK, p->Quality->magazine_name);
		//加分
		char markplus[100]="绩点增加：";
		char mark[100];
		float markfloat = (float)p->Quality->mark / 10;
		sprintf_s(mark, "%.1f", markfloat);
		strcat_s(markplus, mark);
		//打印信息
		settextcolor(RGB(0, 0, 0));
		settextstyle(23, 0, _T("黑体"));
		outtextxy(210, 140,p->Quality->paper_name);
		settextstyle(30, 0, _T("黑体"));
		outtextxy(765, 130, "论文");
		outtextxy(300, 230, id);
		outtextxy(300, 330, date);
		outtextxy(300, 430, level1);
		outtextxy(300, 530, QK);
		outtextxy(300, 630, markplus);
	}
	else if (p->Quality->type == 1)
	{
		//项目编号
		char id[100] = "项目编号：";
		strcat_s(id,p->Quality->project_id);
		//立项日期
		char LX[100] = "立项日期：";
		char lxyear[100];
		char lxmonth[100];
		char lxday[100];
		_itoa_s(p->Quality->set_date, lxday, 10);
		_itoa_s(p->Quality->set_month, lxmonth, 10);
		_itoa_s(p->Quality->set_year,lxyear,10);
		strcat_s(LX, lxyear);
		strcat_s(LX, "年");
		strcat_s(LX, lxmonth);
		strcat_s(LX, "月");
		strcat_s(LX, lxday);
		strcat_s(LX, "日");
		//结项日期
		char JX[100] = "结项日期：";
		char jxyear[100];
		char jxmonth[100];
		char jxday[100];
		_itoa_s(p->Quality->end_date, jxday, 10);
		_itoa_s(p->Quality->end_month, jxmonth, 10);
		_itoa_s(p->Quality->end_year, jxyear, 10);
		strcat_s(JX, jxyear);
		strcat_s(JX, "年");
		strcat_s(JX, jxmonth);
		strcat_s(JX, "月");
		strcat_s(JX, jxday);
		strcat_s(JX, "日");
		//指导老师
		char teacher[100] = "指导老师：";
		strcat_s(teacher, p->Quality->teacher->name);
		//加分
		char markplus[100] = "绩点增加：";
		char mark[100];
		float markfloat = (float)p->Quality->mark/10 ;
		sprintf_s(mark, "%.1f", markfloat);
		strcat_s(markplus, mark);
		//打印信息
		settextcolor(RGB(0, 0, 0));
		settextstyle(23, 0, _T("黑体"));
		outtextxy(210, 140, p->Quality->project_name);
		settextstyle(30, 0, _T("黑体"));
		outtextxy(765, 130, "项目");
		outtextxy(300, 230, id);
		outtextxy(300, 330, LX);
		outtextxy(300, 430, JX);
		outtextxy(300, 530, teacher);
		outtextxy(300, 630, markplus);
	}
	
	ExMessage msg;
	while (1)
		while (peekmessage(&msg))
		{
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
			//下一项
			if (mousematch(msg, 1150, 200, 1250, 250))
			{
				//高亮显示
				settextcolor(RGB(255, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一项");
				while (1)
					if (peekmessage(&msg))
					{
						if (!mousematch(msg, 1150, 200, 1250, 250))
							break;
						if (msg.message == WM_LBUTTONDOWN)
						{
							chakansuzhilei2(target, p);
						}
					}
				//还原显示
				settextcolor(RGB(0, 0, 0));
				settextstyle(25, 0, _T("黑体"));
				outtextxy(1150, 200, "下一项");
			}
		}
}
