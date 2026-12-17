#ifndef MAGIC_H
#define MAGIC_H

// S2409280 – Renan Mendes 

typedef struct magic *MAGIC;

enum MAGICDirection {
    STREAM_IN_OUT = 0,
    STREAM_OUT_IN = 1
};

MAGIC MAGICinit(void);

void MAGICremove(MAGIC m, int pos, int length);

void MAGICadd(MAGIC m, int pos, int length);

int MAGICmap(MAGIC m, enum MAGICDirection direction, int pos);

void MAGICdestroy(MAGIC m);

#endif
