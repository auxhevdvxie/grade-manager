#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include"struct.h"
#include"function.h"
#include<stdio.h>
#include<malloc.h>
#include<string.h>
#include"struct.h"
#include<windows.h>
#include"function.h"
int Change_Majors(student* Head_stu);
void add_lesson(lesson* head, teacher* teacher_head);
void add_exam(lesson* head);
void add_student(student* head);
void add_teacher(teacher* head);
void print_student(student* head);
void print_lesson(lesson* head);
void print_teacher(teacher* head, Quality* head_q);
void readfile(student* const head_s, lesson* const head_l, teacher* const head_t, Quality* const head_q);
void Quality_Give(student* head_s, Quality* head_q);
void deledt_teacher(teacher* Head_tea, lesson* Head_les);
void savestudent_Quality(student* const head_s, Quality* const head_q);
int Change_Majors(student* Head_stu);

