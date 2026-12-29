#include "include_asm.h"

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"
f32 aiScoreUnitCheck2D40(struct AiUnitContext *context)
{
    if (unitIsWithinStatusRange(context->unit)) {
        return 1.0f;
    }
    return 0.0f;
}

INCLUDE_RODATA("span_1000", D_80074888);
INCLUDE_RODATA("span_1000", D_8007488C);
INCLUDE_DATA("span_1000", D_80074890);
INCLUDE_RODATA("span_1000", D_80074894);
INCLUDE_DATA("span_1000", D_80074898);
INCLUDE_RODATA("span_1000", D_8007489C);
INCLUDE_RODATA("span_1000", D_800748A4);
INCLUDE_DATA("span_1000", D_800748AC);
#include "game/ai_commands.h"

f32 aiScoreUnitCheck2D40Inverted(struct AiUnitContext *context) {
    return unitIsWithinStatusRange(context->unit) ? 0.0f : D_80074888;
}
