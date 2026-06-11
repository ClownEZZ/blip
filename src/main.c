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
#include "trainer.h"

#define CLEN 2  /* character + '\0' */
#define LINELEN 100

static void log_write(void)
{
  FILE *flog = fopen("blip.log", "w");
  char val[LINELEN];

  if (flog == NULL) {
    puts("[err] failed to open file 'blip.log'");
    return;
  }

  sprintf(val, "%.3f", last_cpm);
  writer(flog, "cpm", val);
  sprintf(val, "%lld", totalc);
  writer(flog, "total", val);
  sprintf(val, "%lld", errc);
  writer(flog, "error", val);

  fclose(flog);
}

static flag_t log_read(void)
{
  FILE *flog = fopen("blip.log", "r");
  char name[LINELEN];
  char val[LINELEN];
  flag_t f;

  if (flog == NULL) {
    puts("[err] file 'blip.log' not found");
    return ERR;
  }

  last_cpm = 0;
  totalc = 0;
  errc = 0;

  while ((f = parser(flog, name, val, LINELEN)) != EOF) {
    if (!f) {
      if (!strcmp(name, "cpm"))
        last_cpm = atof(val);
      else if (!strcmp(name, "total"))
        totalc = atoi(val);
      else if (!strcmp(name, "error"))
        errc = atoi(val);
      else
        printf("[err] '%s=%s' what is this?\n", name, val);
    }
    else {
      printf("[err] incorrect recording format\n"
             "%s=%s\n",
      name, val);
    }
  }

  fclose(flog);
  return OK;
}

static void help(void) {}

static void train(void)
{
  char c[CLEN];
  int mode;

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
  mode = atoi(c);
  if (mode < 0 || mode > 7)
    mode = 7;

  puts("\npress 'enter' to end the workout\n");

  run(mode);
  log_write();
}

static void settings(void) {}

static void putlog(void)
{
  if (!log_read()) {
    puts("last training session:");
    printf("total entered %lld\n", totalc);
    printf("error         %lld\n", errc);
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

static noreturn term(int num)
{
  free(t_line);
  free(t_tar);
  exit(num);
}

int main(void)
{
  char c[CLEN];

  t_size = 15;
  if (t_size < 1 || t_size > 1000)
    t_size = 100;
  t_size++; /* for '\0' */

  t_line = (char*) malloc(t_size);
  t_tar = (char*) malloc(t_size);
  if (t_line == NULL || t_tar == NULL) {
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
