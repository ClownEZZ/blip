/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#ifndef TRAINER_H
#define TRAINER_H

extern size_t total;
extern size_t errors;
extern double last_cpm;
extern size_t exersize;
extern char  *exerline;
extern char  *exercise;

void run(size_t mode);

#endif
