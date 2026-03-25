
#include <stdio.h>
#include <unistd.h>

#define STR " > DEHUMANIZE YOURSELF AND FACE TO BLOODSHED\n"
#define SLP 10000
#define ROJ "\x1b[31m"

int main(void)
{
	while (1) {
		for (int i=0; STR[i]!='\0'; i++) {
			printf(ROJ "%c", STR[i]);
			if (STR[i]!=' ')
				fflush(stdout);
			usleep(SLP);
		}
	}
	return 0;
}
