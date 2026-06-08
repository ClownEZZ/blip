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
  free(line);
  free(tar);
  exit(num);
}

int main(void)
{
#define LIM 100
  char tmp[LIM];
  int mode;

  srand(time(NULL));

  puts("length of the generated string");
  getline(tmp, LIM);
  putchar('\n');

  size = atoi(tmp);
  if (size < 1 || size > 1000)
    size = 100;
  size++; /* for '\0' */

  line = (char*) malloc(size);
  tar = (char*) malloc(size);
  if (line == NULL || tar == NULL) {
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

  getline(tmp, LIM);
  puts("\npress 'enter' to exit\n");

  mode = atoi(tmp);
  if (mode < 0 || mode > 7)
    mode = 7;

  run(mode);

  term(0);
}
