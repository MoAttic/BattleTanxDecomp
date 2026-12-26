#ifndef GAME_DATA_RECORDS_H
#define GAME_DATA_RECORDS_H

#include <ultra64.h>
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_8007c700.h"

/* Record types of program data tables, each read from the code that walks the table.
 * versions/us/data_layouts.tsv places them and ci/data_match.py matches them. */

/* One condition or weight of an AI rule. aiSelectRuleAction reads a list until key is 0. */
typedef struct RuleTerm {
    s32 key;
    f32 value;
} RuleTerm;

/* aiSelectRuleAction reads rules until action is 0, at most 5 of them. */
struct Rule {
    s32 action;
    RuleTerm *thresholds;
    RuleTerm *weights;
};

/* aiScorePlayerOptions reads a list of plays until the next action is 0. */
typedef struct AiPlay {
    s32 action;
    f32 (*evaluate)(AiScoreContext *);
} AiPlay;

/* One game stage, 0x220 bytes. gameRunStageRequest copies it into the running state. The per player
 * arrays are indexed by player number, and layers by the color group and the player. */
typedef struct StageRecord {
    s32 mode;
    s32 id;
    s32 value08;
    s32 selections[4];
    GameSettings layers[3][4];
    s32 players;
    s32 count;
    s32 colors[4];
    s32 values1E4[4];
    s32 values1F4[4];
    s32 value204;
    s32 value208;
    u16 values20C[4];
    u8 color[3];
    u8 group;
    s32 value218;
    f32 value21C;
} StageRecord;

/* The stored form of EffectProfile (game/offset_effect.h) that D_80137940 names. The effect code reads
 * timing as u16 duration or u32 period. Nothing reads the first 4 bytes, so they are not counted. */
typedef struct EffectProfileRecord {
    u8 unread00[4];
    u32 timing;
    s16 initialSize;
    s16 finalSize;
    u16 flags;
    u8 envStart;
    u8 envEnd;
    u8 primStart;
    u8 primEnd;
} EffectProfileRecord;

/* One entry of the 72 byte table tableEntry72Get indexes. */
typedef struct SelectionEntry {
    u8 shapeCount;
    s32 shapes[5];
    GameSettings settings;
    u8 value3C;
    u8 value3D;
    s32 value40;
    s32 value44;
} SelectionEntry;

#endif
