#include "shared/bt_span_1000_code_80091a60.h"
#pragma once

typedef struct InlineBuffer InlineBuffer;
struct InlineBuffer {
    void *entries;
    short readIndex;
    short oldestIndex;
    short count;
    short historyCount;
    short capacity;
    char blocked;
    char spare;
    char data[1];
};

