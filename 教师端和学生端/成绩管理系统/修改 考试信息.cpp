#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include<graphics.h>
#include<conio.h>
#include<windows.h>
#include<stdlib.h>
#include<algorithm>
#include"struct.h"
#include"function.h"
void mytextwin7(lesson* const p) {
	setbkcolor(WHITE);
	cleardevice();
	IMAGE bk;
	loadimage(&bk, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &bk);
	settextcolor(WHITE);
	settextstyle(20, 0, _T("黑体"));
	outtextxy(10, 5, _T("返回"));
	settextstyle(30, 0, _T("黑体"));
	outtextxy(600, 10, _T("考试信息修改"));
	settextstyle(20, 0, _T("黑体"));
	settextstyle(20, 0, _T("黑体"));
	outtextxy(300, 230, _T("考试月份："));
	outtextxy(300, 460, _T("考试日期："));
	outtextxy(300, 690, _T("考试地点："));
	char exam_m[5], exam_d[5];
	sprintf_s(exam_m, "%d", p->ex_month);
	sprintf_s(exam_d, "%d", p->ex_date);
	outtextxy(450, 230, exam_m);
	outtextxy(650, 230, _T("修改"));
	outtextxy(450, 460, exam_d);
	outtextxy(650, 460, _T("修改"));
	outtextxy(450, 690, p->ex_location);
	outtextxy(650, 690, _T("修改"));
}
void Modify_exam_information(lesson* const p, teacher_lesson* target_tl) {
	mytextwin7(p);
	ExMessage msg;
	while (1) {
		while (peekmessage(&msg)) {
			//设置高亮字体（修改月份）
			if (mousematch(msg, 650, 230, 710, 290)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 230, _T("修改"));
				//break;
			}
			//鼠标离开
			if (!mousematch(msg, 650, 230, 710, 290)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 230, _T("修改"));
				//break;
			}
			//设置高亮字体（修改日期）
			if (mousematch(msg, 650, 460, 710, 520)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 460, _T("修改"));
				//break;
			}
			//鼠标离开
			if (!mousematch(msg, 650, 460, 710, 520)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 460, _T("修改"));
				//break;
			}
			//设置高亮字体（修改地点）
			if (mousematch(msg, 650, 690, 710, 750)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 690, _T("修改"));
				//break;
			}
			//鼠标离开
			if (!mousematch(msg, 650, 690, 710, 750)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(650, 690, _T("修改"));
				//break;
			}
			//设置高亮字体（返回）
			if (mousematch(msg, 10, 5, 45, 25)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(10, 5, _T("返回"));
				//break;
			}
			//鼠标离开
			if (!mousematch(msg, 10, 5, 45, 25)) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(10, 5, _T("返回"));
				//break;
			}

			//			printf_s("2\n");
						//修改补考月份
			if (msg.message == WM_LBUTTONDOWN && mousematch(msg, 650, 230, 710, 290))
			{
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(820, 240, _T("1 2 3 4 5 6 7 8 9 10 11 12"));
				outtextxy(720, 320, _T("请选择您要修正的月份并输入"));         //结束修改按钮设置
				char read[10];
				for (int j = 0; j < 10; j++)
					read[j] = '\0';
				while (1)
				{
					peekmessage(&msg);
					if (!(msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 260, 920, 290))) {
						InputBox(read, 4);
						if (read[0] == '\0')
							break;
						if ((read[0] > '0' && read[0] <= '9' && read[1] == '\0') || (read[0] == '1' && read[1] >= '0' && read[1] <= '2' && read[2] == '\0'));
						else
						{
							outtextxy(720, 290, _T("请输入正确月份信息！"));
							int a = 100;
							Sleep(3000);
							mytextwin7(p);
							break;
						}
						int i = 0;
						p->ex_month = 0;
						while (read[i] != '\0') {
							p->ex_month = p->ex_month * 10 + read[i] - '0';
							i++;
						}
						mytextwin7(p);
						int a = 100;
						Sleep(1000);           //修改成功后显示3s后消失
						break;
					}
					if (msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 260, 920, 290)) {
						mytextwin7(p);
						outtextxy(710, 230, _T("修改成功！"));
						int a = 100;
						Sleep(1000);           //修改成功后显示3s后消失
						mytextwin7(p);
						break;
					}
				}
			}

			//修改补考日期
			if ((msg.message == WM_LBUTTONDOWN && (mousematch(msg, 650, 460, 710, 520)))) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(820, 470, _T("1 2 3 4 5 ... ... 30 31"));
				outtextxy(720, 560, _T("请选择您要修正的日期并输入"));         //结束修改按钮设置
				char read[10];
				for (int k = 0; k < 10; k++)
					read[k] = '\0';
				if (!mousematch(msg, 650, 460, 710, 520)) {
					mytextwin7(p);
					break;
				}
				while (1) {
					peekmessage(&msg);
					if (!(msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 510, 920, 550))) {
						InputBox(read, 4);
						if (read[0] == '\0')
							break;
						//int READ = _atoi_l(read, );
						if ((read[0] == '1' && read[1] <= '9' && read[2] == '\0') || (read[0] == '2' && read[1] <= '9' && read[2] == '\0') || (read[0] == '3' && read[1] <= '1' && read[2] == '\0') || read[1] == '\0');
						else
						{
							outtextxy(720, 520, _T("请输入正确日期信息！"));
							int a = 100;
							Sleep(1000);
							mytextwin7(p);
							break;
						}
						int i = 0;
						p->ex_date = 0;
						while (read[i] != '\0') {
							p->ex_date = p->ex_date * 10 + read[i] - '0';
							i++;
						}
						mytextwin7(p);
						int a = 100;
						Sleep(1000);           //修改成功后显示3s后消失
						break;
					}
					if (msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 280, 920, 310)) {
						mytextwin7(p);
						outtextxy(710, 460, _T("修改成功！"));
						int a = 100;
						Sleep(1000);           //修改成功后显示3s后消失
						mytextwin7(p);
						break;
					}
				}
			}

			//修改补考地点
			if ((msg.message == WM_LBUTTONDOWN && (mousematch(msg, 650, 690, 710, 750)))) {
				//setlinestyle(PS_SOLID | PS_ENDCAP_FLAT, 5);
				//line(720, 700, 780, 700);          //输入修改内容
				//setfillcolor(YELLOW);
				//solidroundrect(820, 680, 920, 750, 7, 7);
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				//outtextxy(845, 690, _T("结束修改"));
				outtextxy(750, 710, _T("第三教学楼 萃文楼 逸夫教学楼 李四光教学楼 敬信教学楼"));
				outtextxy(930, 740, _T("请选择您要修正的教学楼并输入"));         //结束修改按钮设置
				char read[50];
				for (int i = 0; i < 50; i++) {
					read[i] = '\0';
				}
				char sanjiao[50] = "第三教学楼", cuiwen[50] = "萃文楼", yifu[50] = "逸夫教学楼", lisiguang[50] = "李四光教学楼", jingxin[50] = "敬信教学楼";
				if (!mousematch(msg, 650, 690, 710, 750)) {
					mytextwin7(p);
					break;
				}
				while (1) {
					peekmessage(&msg);
					if (!(msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 680, 920, 750))) {
						InputBox(read, 50);
						if (read[0] == '\0')
							break;
						int a = strcmp(read, sanjiao), b = strcmp(read, cuiwen), c = strcmp(read, yifu), d = strcmp(read, lisiguang), e = strcmp(read, jingxin);
						if (a == 0 || b == 0 || c == 0 || d == 0 || e == 0);
						else
						{
							outtextxy(720, 690, _T("请输入正确的教学楼信息！"));
							int a = 100;
							Sleep(3000);
							mytextwin7(p);
							break;
						}
					}
					if (msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 680, 920, 750)) {
						mytextwin7(p);
						outtextxy(710, 690, _T("修改成功！"));
						int a = 100;
						Sleep(3000);           //修改成功后显示3s后消失
						mytextwin7(p);
						break;
					}
					while (1) {
						mytextwin7(p);
						setbkmode(TRANSPARENT);
						settextcolor(RGB(0, 0, 0));
						settextstyle(20, 0, _T("黑体"));
						outtextxy(930, 730, _T("请输入您要修正的教室号"));         //结束修改按钮设置
						int i = 0;
						while (read[i] != '\0')
							i++;
						char read_s[50];
						for (int i = 0; i < 50; i++)
							read_s[i] = '\0';
						peekmessage(&msg);
						if (!(msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 680, 920, 750))) {
							InputBox(read_s, 50);
							int j = 0;
							while (read_s[j] != '\0') {
								read[i] = read_s[j];
								i++;
								j++;
							}
							strcpy_s(p->ex_location, read);
							mytextwin7(p);
							int a = 100;
							Sleep(1000);
							mytextwin7(p);
							break;
						}

						if (msg.message == WM_LBUTTONDOWN && mousematch(msg, 820, 680, 920, 750)) {
							strcpy_s(p->ex_location, read);
							mytextwin7(p);
							outtextxy(710, 690, _T("修改成功！"));
							int a = 100;
							Sleep(1000);
							mytextwin7(p);
							break;
						}
					}
					break;
				}
			}
			if (msg.message == WM_LBUTTONDOWN && (mousematch(msg, 10, 5, 50, 25))) {
				//连接主菜单
				teacher_mainsystem(target_tl);
				return;
			}
		}

	}
}