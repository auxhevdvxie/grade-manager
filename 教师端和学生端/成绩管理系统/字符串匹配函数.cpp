#include<string.h>

//×Ö·û´®Æ¥Åäº¯Êı
int elstr(char a[], char b[])
{
	int len = strlen(a);
	if (len != strlen(b)) return 0;
	for (int i = 0; i < len; i++)
		if (a[i] != b[i]) return 0;
	return 1;
}