/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#ifndef UTIL_H
#define UTIL_H

int getline(char *, int);
int parser(FILE *stream, char *name, int, char *val, int);
void writer(FILE *stream, char *name, char *val);

#endif
