#include <stdio.h>
#include <stdlib.h>

int
main(const int argc, const char* args[])
{
  if (argc < 5)
  {
    exit(1);
  }
  int part  = atoi(args[1]);
  int dnom  = atoi(args[2]);
  int maxc  = atoi(args[3]);
  char symb = args[4][0];
  if (dnom <= 0)
  {
    exit(1);
  }

  int bars  = ((maxc * part) + dnom) / dnom;
  for (int i = 0; i < bars; i++)
  {
    putchar(symb);
  }
	return 0;
}
