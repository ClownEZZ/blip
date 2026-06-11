/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "main.h"
#include "util.h"

static char *keys[] = {
  "rfctgvbujmyhn",
  "edxik,",
  "wszol.",
  "qap;/[']\\",
  "qawszedxrfctgvbyhnujmik,ol.p;/[']\\",
  "1qa2wsz3edx4rfc5tgv6b7yhnujm8ik,9ol.0p;/-['=]\\",
  "`~1!qaz2@wsx3#edc4$rfv5%tgb6^yhn7&ujm8*ik,9(ol.0)p;/-_['=+]\\|",
  "`~1!qQaAzZ2@wWsSxX3#eEdDcC4$rRfFvV5%tTgGbB6^yYhHnN7&uUjJmM8*iIkK,<9(oOlL.>0)pP;:/?-_[{'\"=+]}\\|"
};

size_t total;
size_t errors;
double last_cpm;
size_t exersize;
char  *exerline;
char  *exercise;

static void gentar(size_t m)
{
  size_t i, lim;

  lim = strlen(keys[m]);

  for (i = 0; i < exersize - 1; i++)
    exercise[i] = keys[m][rand() % lim];
  exercise[i] = '\0';
}

static void processing(void)
{
  char log[exersize];
  flag_t ok;
  size_t i;

  ok = YES;

  for (i = 0; i < exersize - 1; i++) {
    if (exerline[i] == exercise[i]) {
      log[i] = ' ';
    }
    else {
      log[i] = '^';
      ok = NO;
      errors++;
    }
  }
  log[i] = '\0';

  if (!ok)
    puts(log);
}

void run(size_t m)
{
  ULONGLONG beg, end;
  double it;  /* input time */
  size_t i;

  total = 0;
  errors = 0;

  goto end_proc;
  do {
    end = GetTickCount64();
    it = (double) (end - beg) / 1000.0f;
    total += i;
    processing();
    printf("time: %.3f\n", it);
    printf("cpm:  %.3f\n", last_cpm = i * 60 / it);
    putchar('\n');
end_proc:

    gentar(m);
    printf("%s\n", exercise);
    beg = GetTickCount64();
  } while ((i = getline(exerline, exersize)) > 0);

  printf("total entered:    %lld\n"
         "errors were made: %lld\n",
  total, errors);
  putchar('\n');
}
