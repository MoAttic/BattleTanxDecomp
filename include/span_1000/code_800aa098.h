#include <PR/abi.h>
#pragma once

typedef struct M M;
struct M {
    int mode;
    int cur;
    int drawn; /* only screenCallbackTablesInit writes it, as 0 */
    int tbl[5];
};
extern M D_803275F0;

