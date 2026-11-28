#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <windows.h>

int main()
{
	setlocale(LC_CTYPE, ".UTF-8");

	char str[500];
	int i = 0;
	int word = 0;
	int position = 0;
	int found = 0;

	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	printf("Введите предложение:");
	fgets(str, sizeof(str), stdin);

	while (str[i] != '\0' && str[i] != '\n')
	{
		if (str[i] != ' ' && (i == 0 || str[i - 1] == ' '))
		{
			word++;
			
			if (word == 2)
			{
				position = 0;
			}
		}
		if (word == 2)
		{
			if (str[i] == ' ')
				break;
			if ((unsigned char)str[i] == 0xD0 && ((unsigned char)str[i + 1] == 0xB0 || (unsigned char)str[i + 1] == 0x90))
			{
				found = 1;
				break;
			}
			if ((unsigned char)str[i] < 0x80)
				position++;
			else if (((unsigned char)str[i] & 0xC0) != 0x80)
				position++;
		}
		i++;
	}
	if (found)
		printf("Позиция первой буквы 'a': %d\n", position + 1);
	else
		printf("Во втором слове не было буквы 'a'\n");

	return 0;
}