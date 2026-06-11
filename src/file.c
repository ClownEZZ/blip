/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "util.h"
#include "trainer.h"

void log_write(void)
{
  FILE *flog = fopen("blip.log", "w");
  char val[LINELEN];

  if (flog == NULL) {
    puts("[err] failed to open 'blip.log'");
    return;
  }

  sprintf(val, "%.3f", last_cpm);
  writer(flog, "cpm", val);
  sprintf(val, "%lld", total);
  writer(flog, "total", val);
  sprintf(val, "%lld", errors);
  writer(flog, "error", val);

  fclose(flog);
}

flag_t log_read(void)
{
  FILE *flog = fopen("blip.log", "r");
  char name[LINELEN];
  char val[LINELEN];
  flag_t rp;  /* result parser */

  if (flog == NULL) {
    puts("[err] file 'blip.log' not found");
    return ERR;
  }

  last_cpm = 0;
  total = 0;
  errors = 0;

  while ((rp = parser(flog, name, val, LINELEN)) != EOF) {
    if (!rp) {
      if (!strcmp(name, "cpm"))
        last_cpm = atof(val);
      else if (!strcmp(name, "total"))
        total = atoi(val);
      else if (!strcmp(name, "error"))
        errors = atoi(val);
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

void conf_write(void)
{
  FILE *fconf = fopen("blip.conf", "w");
  char val[LINELEN];

  if (fconf == NULL) {
    puts("[err] failed to open 'blip.conf'");
    return;
  }

  sprintf(val, "%lld", exersize);
  writer(fconf, "line_len", val);
  sprintf(val, "%d", flogo);
  writer(fconf, "print_logo", val);
  sprintf(val, "%d", flog);
  writer(fconf, "write_log", val);

  fclose(fconf);
}

flag_t conf_read(void)
{
  FILE *fconf = fopen("blip.conf", "r");
  char name[LINELEN];
  char val[LINELEN];
  flag_t rp;  /* result parser */

  exersize = 16;
  flogo = 1;
  flog = 0;

  if (fconf == NULL)
    return ERR;

  while ((rp = parser(fconf, name, val, LINELEN)) != EOF) {
    if (!rp) {
      if (!strcmp(name, "line_len"))
        exersize = atoi(val);
      else if (!strcmp(name, "print_logo"))
        flogo = atoi(val);
      else if (!strcmp(name, "write_log"))
        flog = atoi(val);
      else
        printf("[err] '%s=%s' what is this?\n", name, val);
    }
    else {
      printf("[err] incorrect recording format\n"
             "%s=%s\n",
      name, val);
    }
  }

  fclose(fconf);
  return OK;
}
