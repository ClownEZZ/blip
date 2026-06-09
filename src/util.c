/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <ctype.h>

#include "main.h"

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

int parser(FILE *stream, char *name, int nlim, char *val, int vlim)
{
  int i, c, res;

  res = OK;
  i = 0;
  while ((c = getc(stream)) != EOF && c != '=') {
    if (i < nlim - 1)
      name[i++] = c;
    else
      res = ERR;
  }
  name[i] = '\0';
  i = 0;
  while ((c = getc(stream)) != EOF && !isspace(c)) {
    if (i < vlim - 1)
      val[i++] = c;
    else
      res = ERR;
  }
  val[i] = '\0';

  if (c == EOF && res != ERR)
    return EOF;
  return res;
}

void writer(FILE *stream, char *name, char *val)
{
  while (*name)
    putc(*name++, stream);
  putc('=', stream);
  while (*val)
    putc(*val++, stream);
  putc('\n', stream);
}
