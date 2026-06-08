#include <stdio.h>

int getline(char *line, int lim)
{
  int i, c;

  i = 0;
  while ((c = getchar()) != EOF && c != '\n')
    if (i < lim - 1)
      line[i++] = c;
  line[i] = '\0';

  return i;
}
