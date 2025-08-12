#include<graphics.h>

//鼠标指针位置匹配函数
int mousematch(ExMessage msg, short x1, short y1, short x2, short y2)
{
	if (x1 <= msg.x && msg.x < x2 && y1 <= msg.y && msg.y < y2)
		return 1;
	else return 0;
}