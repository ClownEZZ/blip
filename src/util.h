/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#ifndef UTIL_H
#define UTIL_H

int getline(char *s, int lim);
int parser(FILE *stream, char *name, char *val, int lim);
void writer(FILE *stream, char *name, char *val);

#endif
