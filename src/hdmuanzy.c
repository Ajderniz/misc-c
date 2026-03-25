
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SLP 10000
#define ROJ "\x1b[31m"

int main(void)
{
	char str[] = "DEHUMANIZE YOURSELF AND FACE TO BLOODSHED";
	const int tam = (sizeof(str)/sizeof(char))-1;
	srand(time(0));
	while (1) {
		printf(ROJ " > ");
		for (int i=0; str[i]!='\0'; i++) {
			printf("%c", str[i]);
			if (str[i]!=' ')
				fflush(stdout);
			usleep(SLP);
		}
		putchar('\n');
		int pos1 = rand() % tam;
		int pos2 = rand() % tam;
		char tmp = str[pos1];
		str[pos1] = str[pos2];
		str[pos2] = tmp;
	}
	return 0;
}
