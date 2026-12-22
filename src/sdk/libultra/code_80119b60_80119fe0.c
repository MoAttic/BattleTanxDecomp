#include "sdk/audio_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_80119530.h"
#include "game/sys_8011c210.h"
#include <ultra64.h>

typedef struct Record8011A0BCA {
    u8 reserved00[0x8];
    u8 value08;
    u8 value09;
    u8 reserved0A;
    u8 tempoHigh;
    u8 tempoMiddle;
    u8 tempoLow;
} Record8011A0BCA;

typedef struct Record8011A0BCB {
    u8 reserved00[0x18];
    void *value18;
    u8 reserved1C[0x8];
    s32 value24;
} Record8011A0BCB;

typedef struct Record8011A0BCD {
    u8 reserved00[0x14];
    f32 value14;
} Record8011A0BCD;

/**
 * Apply a tempo meta event to a sequence player.
 *
 * @behavior When the event is a tempo meta event (0xFF 0x51), read its three tempo bytes and set the microseconds per
 * tick from them and the tick scale of the player. Without a scale, set the default of 0x1E8.
 */
void sequenceHandleTempoEvent(void *arg0, void *arg1) {
    Record8011A0BCA *arg0Record = arg0;
    Record8011A0BCB *arg1Record = arg1;
    Record8011A0BCD *temp_a2;

    if ((arg0Record->value08 == 0xFF) && (arg0Record->value09 == 0x51)) {
        temp_a2 = arg1Record->value18;
        if (temp_a2 != NULL) {
            arg1Record->value24 = (s32) ((f32) ((arg0Record->tempoHigh << 0x10) | (arg0Record->tempoMiddle << 8) | arg0Record->tempoLow) * temp_a2->value14);
            return;
        }
        arg1Record->value24 = 0x1E8;
    }
}
#else
INCLUDE_ASM("span_1000", sequenceHandleTempoEvent);
#endif
