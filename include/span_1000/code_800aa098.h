#include <PR/abi.h>
#pragma once

typedef struct M M;
struct M {
    int mode;
    int cur;
    int offsetX; /* how far the screen is shifted while two screens change places */
    int tbl[5];
};
extern M D_803275F0;

