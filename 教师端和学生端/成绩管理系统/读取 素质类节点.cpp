#include"function.h"
#include"struct.h"

//文件名称		Quality.txt
//文件内容		类型 分数 论文名称 论文编号 期刊名称 发布年份 发布月份 发布日期 论文级别
//					      项目名称 项目编号 立项年份 立项月份 立项日期 结项年份 结项月份 结项日期 指导老师编号


void readQuality(Quality* head_q, teacher* head_t)
{
	FILE* fp;

	//创建尾节点
	if (1)
	{
		Quality* tail = (Quality*)malloc(sizeof(Quality));
		tail->next = tail;
		head_q->next = tail;
	}

	//文件打开失败
	if (errno_t err = fopen_s(&fp, "./Document/Quality.txt", "r") != 0)
	{
		printf("student.txt打开失败\n");
		return;
	}

	//读取文件内容
	int type = 0, mark = 0;
	char paper_name[101] = "", paper_id[31] = "", magazine_name[101] = "";
	int publish_year = 0, publish_month = 0, publish_date = 0;
	char paper_level[11] = "";
	char project_name[101] = "", project_id[31] = "";
	int set_year = 0, set_month = 0, set_date = 0, end_year = 0, end_month = 0, end_date = 0;
	int cnt_t = 0;
	while (fscanf_s(fp, "%d%d", &type, &mark) != EOF)
	{
		//论文信息
		if (!type)
		{
			//读取论文信息
			fscanf_s(fp, "%s%s%s%d%d%d%s", paper_name, 101, paper_id, 31, magazine_name, 101, &publish_year, &publish_month, &publish_date, paper_level, 11);
			
			//新建节点，将内容赋值给节点
			Quality* qul = (Quality*)malloc(sizeof(Quality));
			qul->type = type;
			qul->mark = mark;
			strcpy_s(qul->paper_name, paper_name);
			strcpy_s(qul->paper_id, paper_id);
			strcpy_s(qul->magazine_name, magazine_name);
			qul->publish_year = publish_year;
			qul->publish_month = publish_month;
			qul->publish_date = publish_date;
			strcpy_s(qul->paper_level, paper_level);

			//初始化 素质类->学生 指针
			Quality_student* tail_s = (Quality_student*)malloc(sizeof(Quality_student));
			tail_s->next = tail_s;
			qul->fir_s = (Quality_student*)malloc(sizeof(Quality));
			qul->fir_s->next = tail_s;

			//找到链表尾节点
			Quality* tail = head_q;
			while (tail->next->next != tail->next)
			{
				tail = tail->next;
			}

			//加入链表
			qul->next = tail->next;
			tail->next = qul;
		}

		//项目信息
		//					      项目名称 项目编号 立项年份 立项月份 立项日期 结项年份 结项月份 结项日期 指导老师编号
		else
		{
			//读取项目信息
			fscanf_s(fp, "%s%s%d%d%d%d%d%d%d", project_name, 101, project_id, 31, &set_year, &set_month, &set_date, &end_year, &end_month, &end_date, &cnt_t);

			//存在错误数据——指导老师头节点
			if (cnt_t == 0)
			{
				printf("存在错误数据——指导老师头节点\n");
				return;
			}

			//新建节点，将内容赋值给节点
			Quality* qul = (Quality*)malloc(sizeof(Quality));
			qul->type = type;
			qul->mark = mark;
			strcpy_s(qul->project_name, project_name);
			strcpy_s(qul->project_id, project_id);
			qul->set_year = set_year;
			qul->set_month = set_month;
			qul->set_date = set_date;
			qul->end_year = end_year;
			qul->end_month = end_month;
			qul->end_date = end_date;
			teacher* target_t = head_t;
			for (int i = 0; i < cnt_t; i++)
			{
				//找到目标指导老师
				target_t = target_t->next;

				//存在错误数据——指导老师尾节点
				if (target_t == target_t->next)
				{
					printf("存在错误数据——指导老师尾节点\n");
					return;
				}
			}
			qul->teacher = target_t;

			//初始化 素质类->学生 指针
			Quality_student* tail_s = (Quality_student*)malloc(sizeof(Quality_student));
			tail_s->next = tail_s;
			qul->fir_s = (Quality_student*)malloc(sizeof(Quality));
			qul->fir_s->next = tail_s;

			//找到链表尾节点
			Quality* tail = head_q;
			while (tail->next->next != tail->next)
			{
				tail = tail->next;
			}

			//加入链表
			qul->next = tail->next;
			tail->next = qul;
		}

	}

	//关闭文件
	fclose(fp);
}