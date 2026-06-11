/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "main.h"
#include "util.h"
#include "file.h"
#include "trainer.h"

flag_t flogo;
flag_t flog;

static noreturn term(int n)
{
  free(exerline);
  free(exercise);
  exit(n);
}

static void init(void)
{
  char *tmpline, *tmpcise;

  conf_read();

  if (exersize == 0 || exersize > 1000)
    exersize = 16;

  tmpline = (char*) realloc(exerline, exersize);
  tmpcise = (char*) realloc(exercise, exersize);
  if (tmpline == NULL || tmpcise == NULL) {
    puts("[fatal] failed to allocate memory");
    term(ERR);
  }
  exerline = tmpline;
  exercise = tmpcise;
}

static void train(void)
{
  char c[CLEN];
  size_t m;

  puts("\nenter mode number:");
  puts(" 0 - index fingers");
  puts(" 1 - middle fingers");
  puts(" 2 - ring fingers");
  puts(" 3 - mezintsy");
  puts(" 4 - all fingers");
  puts(" 5 - all fingers + numbers");
  puts(" 6 - all fingers + numbers + special characters");
  puts(" 7 - all characters");

  printf("train# ");
  getline(c, CLEN);
  m = atoi(c);
  if (m > 7)
    m = 7;

  puts("\npress 'enter' to end the workout\n");

  run(m);
  if (flog)
    log_write();
}

static void settings(void)
{
  char line[LINELEN];

  puts("\npress 'q' to exit");
  puts("enter the variable name to change its value");
  printf("line_len=%lld\n", exersize);
  printf("print_logo=%d\n", flogo);
  printf("write_log=%d\n", flog);

  for (;;) {
    printf("settings# ");
    getline(line, LINELEN);

    if (*line == 'q') {
      break;
    }
    else if (!strcmp(line, "line_len")) {
      printf("enter value: ");
      getline(line, LINELEN);
      exersize = atoi(line);
    }
    else if (!strcmp(line, "print_logo")) {
      printf("enter value: ");
      getline(line, LINELEN);
      flogo = atoi(line);
    }
    else if (!strcmp(line, "write_log")) {
      printf("enter value: ");
      getline(line, LINELEN);
      flog = atoi(line);
    }
    else
      puts("[err] unknown variable");
  }
  putchar('\n');

  conf_write();
  init();
}

static void putlog(void)
{
  if (!log_read()) {
    puts("last training session:");
    printf("total entered %lld\n", total);
    printf("errors        %lld\n", errors);
    printf("cpm           %.3f\n", last_cpm);
  }
}

static void menu(void)
{
  puts("(l)ast session");
  puts("(m)enu");
  puts("(q)uit");
  puts("(s)ettings");
  puts("(t)rain");
}

int main(void)
{
  char c[CLEN];

  srand(time(NULL));
  init();

  if (flogo) {
    puts("______ _     ___________ ");
    puts("| ___ \\ |   |_   _| ___ \\");
    puts("| |_/ / |     | | | |_/ /");
    puts("| ___ \\ |     | | |  __/ ");
    puts("| |_/ / |_____| |_| |    ");
    puts("\\____/\\_____/\\___/\\_|    ");
    puts("by ClownEZZ\n");
  }

  menu();

  for (;;) {
    printf("menu# ");
    getline(c, CLEN);

    switch (*c) {
      case 'q': goto exit;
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
