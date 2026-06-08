/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define noreturn _Noreturn void

char *keys[] = {
  "rfctgvbujmyhn",
  "edxik,",
  "wszol.",
  "qap;/[']\\",
  "qawszedxrfctgvbyhnujmik,ol.p;/[']\\",
  "1qa2wsz3edx4rfc5tgv6b7yhnujm8ik,9ol.0p;/-['=]\\",
  "`~1!qaz2@wsx3#edc4$rfv5%tgb6^yhn7&ujm8*ik,9(ol.0)p;/-_['=+]\\|",
  "`~1!qQaAzZ2@wWsSxX3#eEdDcC4$rRfFvV5%tTgGbB6^yYhHnN7&uUjJmM8*iIkK,<9(oOlL.>0)pP;:/?-_[{'\"=+]}\\|"
};

size_t size;
char *line;
char *tar;
int mode;

noreturn term(int num)
{
  free(line);
  free(tar);
  exit(num);
}

int getline(char *line, int lim)
{
  int i, c;

  i = 0;

  printf("# ");
  while ((c = getchar()) != EOF && c != '\n')
    if (i < lim - 1)
      line[i++] = c;
  line[i] = '\0';

  return i;
}

void init(void)
{
#define LIM 100
  char tmp[LIM];

  puts("length of the generated string");
  getline(tmp, LIM);
  putchar('\n');

  size = atoi(tmp);
  if (size < 1 || size > 1000)
    size = 100;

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
#undef LIM
}

void gentar()
{
  int i, lim;

  lim = strlen(keys[mode]);

  for (i = 0; i < size - 1; i++)
    tar[i] = keys[mode][rand() % lim];
  tar[i] = '\0';
}

void processing(void)
{
  char log[size];
  int i, ok;

  ok = 1;

  printf("> ");
  for (i = 0; i < size - 1; i++) {
    if (line[i] == tar[i]) {
      log[i] = ' ';
    }
    else {
      log[i] = '^';
      ok = 0;
    }
  }
  log[i] = '\0';

  if (ok)
    puts("OK");
  else
    puts(log);
}

int main(void)
{
  init();

  gentar();
  printf("> %s\n", tar);
  while (getline(line, size) > 0) {
    processing();

    putchar('\n');
    gentar();
    printf("> %s\n", tar);
  }

  term(0);
}
