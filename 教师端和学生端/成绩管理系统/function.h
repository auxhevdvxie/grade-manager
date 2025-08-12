#ifndef FUNCTION_H
#define FUNCTION_H

//包含本项目所有需要的头文件
#include<stdio.h>
#include<graphics.h>
#include<conio.h>
#include<string.h>
#include<malloc.h>
#include"struct.h"

//鼠标指针位置匹配函数
int mousematch(ExMessage msg, short x1, short y1, short x2, short y2);

//字符串匹配函数
int elstr(char a[], char b[]);

//课程头节点传递函数
lesson* deliver_l(lesson* const head_l);

//课程学生匹配函数
int student_choosed_lesson(student* const target_s, lesson* const target_l);

//课程教师匹配函数
int teacher_had_lesson(teacher* const target_t, lesson* const target_l);

//文件读取总控函数
void readfile(student* const head_s, lesson* const head_l, teacher* const head_t, Quality* const head_q);

//文件存储总控函数
void savefile(student* const head_s, lesson* const head_l, teacher* const head_t);

//学生登录界面
void student_login(student* const head_s, lesson* const head_l, teacher* const head_t);

//教师登录界面
void teacher_login(student* const head_s, lesson* const head_l, teacher* const head_t);



/*学生系统*/

//学生主函数前置函数
void per_student_mainsystem(student* const stu, lesson* const temp_head_l);

//学生主函数函数
void student_mainsystem(student* const stu);

//查询 基本信息
void basicinfo_s(student* const target, lesson* const head_l);

//查询 课程信息
void lesson_print(struct student* const target);

//查询 素质类
void chakansuzhilei(student* p);

//查询 考试信息
void queryExamInfo(student* target_student);

//查询 补考信息
void queryRetestInfo(student* target_student);

//查询 成绩信息
void search_mark(student* p);

//选择 课程
void choose_lesson(student* const stu, lesson* const head_l);

//退选 课程
void dischoose_lesson(student* const stu, lesson* const head_l);

//修改密码
void psdshift_s(student* const target);






/*教师系统*/

//教师主界面前置函数
void per_teacher_mainsystem(teacher_lesson* const target_tl);

//教师主界面函数
void teacher_mainsystem(teacher_lesson* const target_tl);

//查询 学生信息
void classgrade_print(teacher* const p, teacher_lesson* const q);

//修改 考试信息
void Modify_exam_information(lesson* const p, teacher_lesson* target_tl);

//修改 补考信息
void Modify_mu_exam_information(lesson* const p, teacher_lesson* target_tl);

//修改 课程信息
void teacher_revise_lesson(teacher_lesson* const target_tl);

//修改 学生成绩
void revise_student_grade(teacher_lesson* target_tl);

//查询 学生信息
void print_all_student(teacher_lesson* target_tl);

//查询 补考学生信息
void print_bukao_student(teacher_lesson* target_tl);

//修改密码
void psdshift_t(teacher* const target, teacher_lesson* const target_tl);


#endif // !FUNCTION_H
