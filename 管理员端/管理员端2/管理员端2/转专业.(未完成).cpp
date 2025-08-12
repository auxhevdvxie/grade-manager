#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include<graphics.h>
#include<conio.h>
#include <tchar.h>
#include"struct.h"
#include"function.h"

void Interfacedisplay();
void change_majors_s(student* Head_stu);
void change_majors(student* Head_stu);
int Change_Majors(student* Head_stu);


int Change_Majors(student* Head_stu) {
	Interfacedisplay();
	int d;
	scanf_s("%d", &d);
	if (d == 1)
		change_majors_s(Head_stu);
	else if (d == 2)
		change_majors(Head_stu);
	else
		return 0;  //链接上一级函数
}

//操作转专业学生学籍、调整必修课菜单
void Interfacedisplay() {
	printf_s("     请选择您要进行：\n");
	printf_s("1、批量修改     2、单个修改\n");
	printf_s("  （非选项输入判断为退出）\n");
}

void change_majors_s(student* Head_stu) {       //批量修改
	system("cls");
	student* temp_student = Head_stu;              //在学生主链中检索学生
	char new_coll[3] = "";              //该学生要转入的学院

	//读取修改数据
	printf_s("请按照提示输入您要修改的转入学院信息。\n");
	int a = 2000;
	int flag1 = 0;
	temp_student = Head_stu;
	int flag2 = 0;
	getchar();
	while (1) {
		printf_s("请输入转入学院编码(01~05)：\n");
		gets_s(new_coll, 3);
		if (strcmp(new_coll, "00") != 0 && strcmp(new_coll, "01") != 0 && strcmp(new_coll, "02") != 0) {
			printf_s("该学院不存在！请输入正确的学院编号！\n");
		}
		else
			break;
	}

	FILE* file;
	char filename[100];     //读取文件名称
	while (1) {
		printf("请输入您需要批量设置的转专业名单所在的文件名称：\n");
		getchar();
		gets_s(filename, 100);
		if (errno_t err = fopen_s(&file, filename, "r") != 0)
		{
			printf("无法打开文件！请检查文件名是否输入有误\n");

		}
		else {
			break;
		}
	}      //打开文件成功后退出循环

	//打开文件成功，确认是否修改
	while (1) {
		printf_s("请确认是否修改。\n");
		printf_s("按0确认修改，按1取消修改\n");
		int decide0;
		scanf_s("%d", &decide0);
		if (decide0 == 1)
			return; //链接上一级函数
		else if (decide0 == 0)
			break;
		else {
			printf_s("请输入正确选项！\n");

		}
	}
	char record_stuid_once[11];      //记录从文件中读取到的学生学号的中间变量
	while (fgets(record_stuid_once, 11, file) != NULL) {               //文件非空时读取一位学生的学号并对该学生进行操作
		int flag1 = 0;       //用于判断是否检索到该学生
		while (temp_student->next != NULL) {
			if (strcmp(record_stuid_once, temp_student->id) == 0) {    //找到要修改的学生
				flag1 = 1;
				break;
			}
			temp_student = temp_student->next;
		}
		if (flag1 == 0) {
			printf_s("学生%s", record_stuid_once);
			printf_s("不存在！请输入正确的学生学号！\n");
			return;     //链接上一级函数函数
		}      //判断该学生是否存在，不存在则终止继续录入

		//对该学生进行与单个转走学生相同的操作

		//查找转走学生在学生链表中的位置
		student* this_student = Head_stu;                   //记录需转学生在学生链表当中的位置
		while (this_student->next != NULL) {
			if (strcmp(this_student->id, record_stuid_once) == 0)    //找到转走学生
				break;
			this_student = this_student->next;
		}

		//查找该学院学生的必修课有哪些
		char record_required[20][11];
		temp_student = Head_stu;
		while (temp_student->next != NULL) {
			char record_stu_coll[5];
			record_stu_coll[0] = temp_student->name[0];
			record_stu_coll[1] = temp_student->name[1];
			record_stu_coll[2] = '\0';                 //记住学生学号前两位用于与学院号对比
			if (strcmp(record_stu_coll, new_coll) == 0 && strcmp(temp_student->coll_id, record_stu_coll) == 0) {   //找到该学院的学生
				break;
				temp_student = temp_student->next;
			}
			student_lesson* search_required = temp_student->fir_l->next;
			int requiren_count = 0;                                       //记录到第几门必修课
			while (search_required->next != search_required) {
				if (search_required->essential == 1) {                    //找到必修课
					strcpy_s(record_required[requiren_count], search_required->lesson->id);   //把必修课记录在数组中
					requiren_count++;
				}
				search_required = search_required->next;
			}

			//将该转专业学生的所有课程性质清为选修
			student_lesson* clear_les_ess = this_student->fir_l->next;
			while (clear_les_ess != clear_les_ess->next) {
				clear_les_ess->essential = 0;
				clear_les_ess = clear_les_ess->next;
			}

			//将必修课数组中记录的课程在该学生的已选课程链表中将性质设置为必修(不强制选，类似于课程认定）
			student_lesson* change_ess = this_student->fir_l->next;
			while (change_ess != change_ess->next) {
				for (int i = 0; i < requiren_count; i++) {
					if (strcmp(record_required[i], change_ess->lesson->id) == 0)
						change_ess->essential = 1;
				}
				change_ess = change_ess->next;
			}
			printf_s("修改成功！\n");
			return;//连接上一级函数
		}
	}
};

void change_majors(student* Head_stu) {       //单个修改
	system("cls");
	char target_stuid[11] = "";           //记录要修改学生的学号
	student* temp_student = Head_stu;              //在学生主链中检索学生
	char new_coll[3] = "";              //该学生要转入的学院

	//读取修改数据
	printf_s("请按照提示分别输入您要修改转入学生学号、转入学院编码信息。\n");
	int flag1 = 0;
	while (1) {
		printf_s("请输入您要修改的转专业学生学号：\n");
//		gets_s(target_stuid, 10);
//		printf("%s\n", target_stuid);/*测试*/
//		getchar();
		scanf_s("%s", target_stuid,11);
		while (temp_student->next != temp_student) {
			if (strcmp(target_stuid, temp_student->id) == 0) {    //找到要修改的学生
				flag1 = 1;
				break;
			}
			temp_student = temp_student->next;
		}
		if (flag1 == 0) {
			printf_s("该学生不存在！请输入正确的学生学号！\n");
			change_majors(Head_stu);         //如果输入有误，重新调用输入（问）
		}
		else if (flag1 == 1) {
			printf_s("已检索到您要修改的学生为：\n");
			printf_s("%s ", temp_student->name);
			if (temp_student->sex == 1)
				printf_s("男 ");
			else if (temp_student->sex == 0)
				printf_s("女 ");
			printf_s("%s\n", target_stuid);
			printf_s("%s\n", temp_student->coll_id);
			break;
		}
	}
	system("cls");
	temp_student = Head_stu;
	int flag2 = 0;
	getchar();
	while (1) {
		printf_s("请输入转入学院编码：\n");
		gets_s(new_coll);
		if (strcmp(new_coll, "01") != 0 && strcmp(new_coll, "02") != 0 && strcmp(new_coll, "03") != 0 && strcmp(new_coll, "04") != 0 && strcmp(new_coll, "04") != 0) {
			printf_s("该学院不存在！请输入正确的学院编号！\n");
		}
		else
			break;
	}

	//读取信息完毕，确认是否修改
	while (1) {
		printf_s("请确认是否修改。\n");
		printf_s("按0确认修改，按1取消修改\n");
		int decide0;
		scanf_s("%d", &decide0);
		if (decide0 == 1)
			return; //连接上一级函数
		else if (decide0 == 0)
			break;
		else {
			printf_s("请输入正确选项！\n");
			int a = 2000;
			Sleep(a);
		}
	}

	//查找转走学生在学生链表中的位置
	student* this_student = Head_stu;                   //记录需转学生在学生链表当中的位置
	while (this_student->next != this_student) {
		if (strcmp(this_student->id, target_stuid) == 0)    //找到转走学生
			break;
		this_student = this_student->next;
	}

	//查找该学院学生的必修课有哪些
	char record_required[20][11];
	temp_student = Head_stu;
	while (temp_student->next != temp_student) {
		char record_stu_coll[5];
		record_stu_coll[0] = temp_student->name[0];
		record_stu_coll[1] = temp_student->name[1];
		record_stu_coll[2] = '\0';                 //记住学生学号前两位用于与学院号对比
		if (strcmp(record_stu_coll, new_coll) == 0 && strcmp(temp_student->coll_id, record_stu_coll) == 0)   //找到该学院的学生
			break;
		temp_student = temp_student->next;
	}
	student_lesson* search_required = temp_student->fir_l->next;
	int requiren_count = 0;                                       //记录到第几门必修课
	while (search_required->next != search_required) {
		if (search_required->essential) {                    //找到必修课
			requiren_count++;
			strcpy(record_required[requiren_count], search_required->lesson->id);   //把必修课记录在数组中
			
		}
		search_required = search_required->next;
	}

	//将该转专业学生的所有课程性质清为选修
	student_lesson* clear_les_ess = this_student->fir_l->next;
	while (clear_les_ess != clear_les_ess->next) {
		clear_les_ess->essential = 0;
		clear_les_ess = clear_les_ess->next;
	}

	//将必修课数组中记录的课程在该学生的已选课程链表中将性质设置为必修(不强制选，类似于课程认定）
	student_lesson* change_ess = this_student->fir_l->next;
	while (change_ess != change_ess->next) {
		for (int i = 0; i < requiren_count; i++) {
			if (strcmp(record_required[i], change_ess->lesson->id) == 0)
				change_ess->essential = 1;
		}
		change_ess = change_ess->next;
	}
	printf_s("修改成功！\n");
	return;//连接上一级函数
}