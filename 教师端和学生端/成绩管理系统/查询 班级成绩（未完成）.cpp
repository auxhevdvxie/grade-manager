#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include<graphics.h>
#include<conio.h>
#include"struct.h"
#include"function.h"
struct new_stumark {
	char name[21] = "";
	int mark;
	struct new_stumark* next = NULL;
};

int mousematch(ExMessage msg, short x1, short y1, short x2, short y2);
void mytextwin2(lesson* const p_lesson);
void classgrade_print(teacher* p, teacher_lesson* q);

void mytextwin2(lesson* const p_lesson) {
	IMAGE img;
	loadimage(&img, "./Picture/教师主界面.jpg", 1280, 780);
	putimage(0, 0, &img);
	settextcolor(RGB(0, 0, 0));
	setbkmode(TRANSPARENT);
	settextstyle(20, 0, _T("黑体"));
	outtextxy(10, 5, _T("返回"));
	settextstyle(30, 0, _T("黑体"));
	outtextxy(280 + strlen(p_lesson->name) * 30, 10, _T("成绩单"));
	settextcolor(RGB(0, 0, 0));
	setbkmode(TRANSPARENT);
	settextstyle(30, 0, _T("黑体"));
	outtextxy(280, 10, p_lesson->name);
}

void classgrade_print(teacher* const p, teacher_lesson* const q) {
	mytextwin2(q->lesson);
	ExMessage msg;
	lesson* p_lesson = q->lesson;    //该教师要查询的班级
	settextstyle(20, 0, _T("黑体"));
	lesson_student* p_l_stu = p_lesson->fir_s->next;        //找到学生头
	if (p_l_stu->next == p_l_stu) {
		printf("0");
		while (1) {
			peekmessage(&msg);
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
			else if (msg.message == WM_LBUTTONDOWN && (mousematch(msg, 10, 5, 50, 25))) {
				teacher_mainsystem(q);
				return;
			}
		}
	}
//	mytextwin2(q->lesson);
	new_stumark* Head = NULL;

	lesson_student* temp_lestu = p_l_stu;
	new_stumark* head = (new_stumark*)malloc(sizeof(new_stumark));
	strcpy_s(head->name, temp_lestu->student->belong->name);
	head->mark = temp_lestu->student->mark;
	temp_lestu = temp_lestu->next;
	new_stumark* temp = head;
	while (temp_lestu->next != temp_lestu) {
		new_stumark* p = (new_stumark*)malloc(sizeof(new_stumark));
		temp->next = p;                                //将上次记住的p节点指向新建的下一个节点
		strcpy_s(p->name, temp_lestu->student->belong->name);
		p->mark = temp_lestu->student->mark;           //把学生姓名和成绩copy过去
		temp = p;                                       //用temp记住p
		temp_lestu = temp_lestu->next;                 //继续复制课程学生的下一位
	}
	new_stumark* p_ = (new_stumark*)malloc(sizeof(new_stumark));
	temp->next = p_;
	p_->next = p_;            //设置尾结点为空并指向自己
	//复制完成
	//temp = head;

	new_stumark* ss = head;
	while (ss != ss->next) {
		printf("%s ", ss->name);
		printf("%d\n", ss->mark);
		ss = ss->next;
	}
	printf("\n");

	//进行冒泡排序
	new_stumark* P = head;
	new_stumark* P1 = P->next;
	new_stumark* temp_temp=head;
	int flag = 1;
	while (flag == 1) {
		//temp = head;
		flag = 0;
		P = head;
		P1 = P->next;                   //重新赋值使每次循环从头开始遍历
		if (P->mark < P1->mark) {
			flag = 1;
			P->next = P1->next;
			P1->next = P;
			head = P1;
			temp_temp = head;
			P = head->next;
			P1 = P->next;
		}                               //单独对头结点进行判断
		if (flag == 0) {
			temp_temp = head;
			P = P->next;
			P1 = P->next;
		}
		while (P->next != P) {
			if (P->mark < P1->mark) {
				flag = 1;
				temp_temp->next= P1;
				P->next = P1->next;
				P1->next = P;
				P1->next = P;
			}
			temp_temp = P;
			P = P1;
			P1 = P1->next;
		}                               //判断剩余节点
	}

	new_stumark* sss = head;
	while (sss != sss->next) {
		printf("%s ", sss->name);
		printf("%d\n", sss->mark);
		sss = sss->next;
	}
	
	Head = head;
	new_stumark* temp_new = Head;
	int pas_number = 1, flag_s = 0;
	mytextwin2(p_lesson);
	while (1) {
		mytextwin2(q->lesson);
		char Pas_number[5];
		sprintf_s(Pas_number, "%d", pas_number);
		settextcolor(RGB(0, 0, 0));
		setbkmode(TRANSPARENT);
		settextstyle(20, 0, _T("黑体"));
		outtextxy(1200, 750, Pas_number);         //输出页码
		flag_s = 0;
		while (1) {
			if (p_l_stu->next== p_l_stu) {
				break;
			}                                    //用于判断如果没有学生选择该课程则无输出
			new_stumark* t_temp_new = temp_new;         //用于判断是否是尾页的中间变量指针
			for (int i = 0; i < 15; i++) {
				if (t_temp_new->next == t_temp_new) {
					settextcolor(BLACK);
					setbkmode(TRANSPARENT);
					settextstyle(20, 0, _T("黑体"));
					outtextxy(1220, 750, _T("尾页"));
					flag_s = 1;    //最后一页的标志
					break;
				}
				t_temp_new = t_temp_new->next;
			}                                              //判断接下俩的十五个节点是不是最后十五个里的
			if (flag_s == 0)
			{
				settextcolor(BLACK);
				setbkmode(TRANSPARENT);
				settextstyle(20, 0, _T("黑体"));
				outtextxy(1220, 750, _T("下一页"));
				flag_s = 0;        //不是最后一页的标志
			}
			int times = 0;
			while (times <= 14)
			{
				char s_name[21];
				char s_mark[5];
				strcpy_s(s_name, temp_new->name);             //找学生姓名
				sprintf_s(s_mark, "%d", temp_new->mark);      //找学生成绩
				outtextxy(350, 70 + times * 45, s_name);
				outtextxy(650, 70 + times * 45, s_mark);
				temp_new = temp_new->next;
				if (temp_new->next == temp_new)
					break;
				times++;
			}         //输出学生成绩15个
			pas_number++;                           //截至这里是输出上次按键后要显示的界面
			break;
		}
		while (1) {
			peekmessage(&msg);
			//设置高亮字体（下一页）
			if (mousematch(msg, 1220, 750, 1280, 780)&&flag_s==0) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(255, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(1220, 750, _T("下一页"));
				//break;
			}
			//鼠标离开
			if (!mousematch(msg, 1220, 750, 1280, 780) && flag_s == 0) {
				setbkmode(TRANSPARENT);
				settextcolor(RGB(0, 0, 0));
				settextstyle(20, 0, _T("黑体"));
				outtextxy(1220, 750, _T("下一页"));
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
			if (flag_s == 0 && msg.message == WM_LBUTTONDOWN && (mousematch(msg, 1220, 750, 1280, 780))) {
				//pas_number++;
				//cleardevice();
				mytextwin2(p_lesson);
				break;
			}
			else if (msg.message == WM_LBUTTONDOWN && (mousematch(msg, 10, 5, 50, 25))) {
				teacher_mainsystem(q);
				return;
			}
		}
	}
}