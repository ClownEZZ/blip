/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "main.h"
#include "util.h"
#include "file.h"
#include "trainer.h"

static void help(void) {}

static void train(void)
{
  char c[CLEN];
  size_t m;

  puts("enter mode number:");
  puts(" 0 - index fingers");
  puts(" 1 - middle fingers");
  puts(" 2 - ring fingers");
  puts(" 3 - mezintsy");
  puts(" 4 - all fingers");
  puts(" 5 - all fingers + numbers");
  puts(" 6 - all fingers + numbers + special characters");
  puts(" 7 - all characters");

  getline(c, CLEN);
  m = atoi(c);
  if (m > 7)
    m = 7;

  puts("\npress 'enter' to end the workout\n");

  run(m);
  log_write();
}

static void settings(void) {}

static void putlog(void)
{
  if (!log_read()) {
    puts("last training session:");
    printf("total entered %lld\n", total);
    printf("error         %lld\n", errors);
    printf("cpm           %.3f\n", last_cpm);
  }
}

static void menu(void)
{
  puts("(h)elp");
  puts("(l)ast session");
  puts("(m)enu");
  puts("(q)uit");
  puts("(s)ettings");
  puts("(t)rain");
}

static noreturn term(int n)
{
  free(exerline);
  free(exercise);
  exit(n);
}

int main(void)
{
  char c[CLEN];

  exersize = 15;
  if (exersize < 1 || exersize > 1000)
    exersize = 100;
  exersize++; /* for '\0' */

  exerline = (char*) malloc(exersize);
  exercise = (char*) malloc(exersize);
  if (exerline == NULL || exercise == NULL) {
    puts("[err] failed to allocate memory");
    term(ERR);
  }
  srand(time(NULL));

  menu();

  for (;;) {
    printf("# ");
    getline(c, CLEN);

    switch (*c) {
      case 'q': goto exit;
      case 'h': help();     break;
      case 'l': putlog();   break;
      case 'm': menu();     break;
      case 's': settings(); break;
      case 't': train();    break;
      default: puts("[err] denied");
    }
  }
exit:

  term(OK);
}
