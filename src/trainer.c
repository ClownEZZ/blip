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

size_t totalc;
size_t errc;
double last_cpm;

size_t t_size;
char *t_line;
char *t_tar;

static void gentar(int m)
{
  size_t i, lim;

  lim = strlen(keys[m]);

  for (i = 0; i < t_size - 1; i++)
    t_tar[i] = keys[m][rand() % lim];
  t_tar[i] = '\0';
}

static void processing(void)
{
  char log[t_size];
  flag_t ok;
  size_t i;

  ok = YES;

  for (i = 0; i < t_size - 1; i++) {
    if (t_line[i] == t_tar[i]) {
      log[i] = ' ';
    }
    else {
      log[i] = '^';
      ok = NO;
      errc++;
    }
  }
  log[i] = '\0';

  if (!ok)
    puts(log);
}

void run(int m)
{
  ULONGLONG beg, end;
  double intime;
  size_t i;

  totalc = 0;
  errc = 0;

  goto end_proc;
  do {
    end = GetTickCount64();
    intime = (double) (end - beg) / 1000.0f;
    totalc += i;
    processing();
    printf("time: %.3f\n", intime);
    printf("cpm:  %.3f\n", last_cpm = i * 60 / intime);
    putchar('\n');
end_proc:

    gentar(m);
    printf("%s\n", t_tar);
    beg = GetTickCount64();
  } while ((i = getline(t_line, t_size)) > 0);

  printf("total entered:    %lld\n"
         "errors were made: %lld\n",
  totalc, errc);
}
