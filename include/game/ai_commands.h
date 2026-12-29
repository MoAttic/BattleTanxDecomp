#ifndef GAME_AI_COMMANDS_H
#define GAME_AI_COMMANDS_H
#include "shared/bt_common_types_d507c48987bb.h"
#include <ultra64.h>
#include "shared/bt_callback_queue.h"

#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_800d1ad0.h"


typedef struct ScoreLink {
    u8 reserved[44];
    struct ScoreLink *next;
} ScoreLink;

typedef struct PlayerLinks {
    u8 reserved[0x10];
    ScoreLink *first;
} PlayerLinks;

/* The AI part of a CombatUnit, from its selection on. */
typedef struct SelectionPath {
    TargetSelection selection;
    TargetSelection secondary;
    CallbackStack routines;
    f32 aiParams[10];
    U16HistoryQueue history;
} SelectionPath;

typedef struct SearchResult {
    PlayerPoint point;
    f32 distance;
    s32 value;
    s16 first;
    s16 second;
    u8 flags;
    u8 kind;
    u8 active;
} SearchResult;

typedef struct UnitReference {
    u8 reserved[12];
    CombatUnit *unit;
} UnitReference;

extern PlayerRecord D_auto_802DE620[];
extern const f32 D_800744E8;
extern const f32 D_80074778;
extern const f32 D_80074808;
extern const f32 D_8007480C;
extern const f32 D_80074888;
extern const f32 D_800748E4;
extern const f32 D_80074948;
extern const f32 D_8007494C;
extern const f32 D_80074838;
extern const f32 D_8007483C;
extern const f32 D_80074850;
extern const f32 D_80074854;
extern const f32 D_80074858;
extern const f32 D_auto_8007485C;

struct AiUnitContext;
typedef f32 (*AiScoreFunction)(struct AiUnitContext *context);
extern AiScoreFunction D_801358C0[];
extern AiScoreFunction D_auto_80135920[];
extern AiScoreFunction D_auto_80135980[];
extern u8 D_auto_8033B450[20][20];

extern void slotClear(int *slot);

extern s32 aiOpDoNothingBBB4(void);

extern struct CallbackDescriptor *D_80137888[0x1E];

#endif
