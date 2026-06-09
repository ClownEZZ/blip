/*
 * Copyright (c) 2026 ClownEZZ
 * Licensed under the zlib License (see the LICENSE file)
 */

#ifndef TRAINER_H
#define TRAINER_H

extern size_t totalc;
extern size_t errc;
extern double last_cpm;

extern size_t t_size;
extern char *t_line;
extern char *t_tar;

void run(int mode);

#endif /* TRAINER_H */
