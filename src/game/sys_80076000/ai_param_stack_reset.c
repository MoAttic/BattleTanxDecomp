#include "shared/bt_ai_team.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800e9200.h"
#include <ultra64.h>
#include "span_1000/code_800e9538.h"

struct AiUnitContext;





void aiResetParamStack(struct AiUnitContext *arg0) {
    arg0->paramCount = 0;
    arg0->intParamCount = 0;
}

