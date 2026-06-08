/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "main.h"
#include "util.h"
#include "trainer.h"

static noreturn term(int num)
{
  free(t_line);
  free(t_tar);
  exit(num);
}

int main(void)
{
#define MAXLINE 100
  char line[MAXLINE];
  int mode;

  srand(time(NULL));

  puts("length of the generated string");
  getline(line, MAXLINE);
  putchar('\n');

  t_size = atoi(line);
  if (t_size < 1 || t_size > 1000)
    t_size = 100;
  t_size++; /* for '\0' */

  t_line = (char*) malloc(t_size);
  t_tar = (char*) malloc(t_size);
  if (t_line == NULL || t_tar == NULL) {
    puts("err: failed to allocate memory");
    term(1);
  }

  puts("enter mode number:");
  puts(" 0 - index fingers");
  puts(" 1 - middle fingers");
  puts(" 2 - ring fingers");
  puts(" 3 - mezintsy");
  puts(" 4 - all fingers");
  puts(" 5 - all fingers + numbers");
  puts(" 6 - all fingers + numbers + special characters");
  puts(" 7 - all characters");

  getline(line, MAXLINE);
  puts("\npress 'enter' to exit\n");

  mode = atoi(line);
  if (mode < 0 || mode > 7)
    mode = 7;

  run(mode);

  term(0);
}
