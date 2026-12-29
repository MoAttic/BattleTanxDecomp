#ifndef GAME_DATA_RECORDS_H
#define GAME_DATA_RECORDS_H

#include <ultra64.h>
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_8007c700.h"

/* Record types of program data tables, each read from the code that walks the table.
 * versions/us/data_layouts.tsv places them and ci/data_match.py matches them. */

/** @behavior One condition or weight of an AI rule. aiSelectRuleAction reads a list until key is 0. */
typedef struct RuleTerm {
    s32 key;
    f32 value;
} RuleTerm;

/** @behavior An AI rule. aiSelectRuleAction reads rules until action is 0, at most 5 of them. */
struct Rule {
    s32 action;
    RuleTerm *thresholds;
    RuleTerm *weights;
};

/** @behavior An AI play. aiScorePlayerOptions reads a list of plays until the next action is 0. */
typedef struct AiPlay {
    s32 action;
    f32 (*evaluate)(AiScoreContext *);
} AiPlay;

/**
 * @behavior One game stage of 0x220 bytes. gameRunStageRequest copies it into the running state. The per
 * player arrays are indexed by player number, and layers by the color group and the player.
 */
typedef struct StageRecord {
    u32 mode;
    s32 id;
    s32 stage;
    s32 selections[4];
    GameSettings layers[3][4];
    s32 players;
    s32 count;
    s32 colors[4];
    s32 startScores[4]; /* by player */
    s32 unitsToSpawn[4]; /* by player */
    s32 uncalledGetterWord; /* only gameStateValue204Get reads it, and nothing calls that */
    s32 level;
    u16 reserves; /* of every player */
    s16 roleReserves[3];
    u8 color[3];
    u8 group;
    s32 timeBonusSeconds;
    f32 obstacleRampTime; /* aiProbeObstacleRays divides the tick by it */
} StageRecord;

/**
 * @behavior The stored form of EffectProfile (game/offset_effect.h). D_80137940 names the profile, and nothing
 * reads the first 4 bytes. The effect code reads timing as u16 duration or u32 period.
 */
typedef struct EffectProfileRecord {
    u8 unreadHead[4];
    u32 timing;
    s16 initialSize;
    s16 finalSize;
    u16 flags;
    u8 envStart;
    u8 envEnd;
    u8 primStart;
    u8 primEnd;
} EffectProfileRecord;

/**
 * @behavior The request playerInitCameraView fills for each unit and passes to unitSpawnDeathEffectSlot, which
 * takes the place from x, y, z and heading unless fromPointTable names the table entry at pointIndex.
 */
typedef struct SpawnRequest {
    u8 selected;
    u16 player;
    f32 x;
    f32 y;
    f32 z;
    u16 heading;
    u8 fromPointTable;
    u16 pointIndex;
    u8 chosen;
    s32 unitKind;
} SpawnRequest;

/** @behavior A spawn request with the flags the unit starts with and its role. */
typedef struct SpawnOrder {
    SpawnRequest request;
    u16 flags;
    u8 role;
} SpawnOrder;

s32 unitSpawnDeathEffectSlot(s16 id, SpawnOrder *order);

/** @behavior Where a recorded demo holds one unit in the running frame. */
typedef struct DemoPose {
    f32 x;
    f32 z;
    u16 heading;
    u16 turretHeading;
} DemoPose;

/** @behavior One place unitUpdateDriveControl tries to move a unit to. It tries 5 of them in order. */
typedef struct PlacementSpot {
    f32 x;
    f32 z;
    u16 heading;
} PlacementSpot;

/** @behavior One entry of the 72 byte table tableEntry72Get indexes. */
typedef struct SelectionEntry {
    u8 shapeCount;
    s32 shapes[5];
    GameSettings settings;
    u8 colorIndex;
    u8 extraModel; /* 0xFF for none */
    s32 firstDropReward;
    s32 secondDropReward;
} SelectionEntry;

/**
 * @behavior One HUD map of 40 bytes. The HUD code loads the image from the ROM range, centers it by width and
 * height, scales world positions by the spans and draws the marker at the position of the split screen layout.
 */
typedef struct HudIcon {
    u32 start;
    u32 end;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    f32 spanX;
    f32 spanZ;
    u8 markers[4][2];
} HudIcon;

/** @behavior A stage image. gameLoadStageAssets loads the ROM range and hudDrawAll draws it at this size. */
typedef struct StageImage {
    u32 start;
    u32 end;
    s32 width;
    s32 height;
} StageImage;

/** @behavior One text block. textDrawLinesLeft gets the line list and its count. */
typedef struct TextBlock {
    s32 count;
    char **lines;
} TextBlock;

/** @behavior One credits line. creditsDrawScroll selects the font, sets the color and centers the text. */
typedef struct CreditLine {
    s32 font;
    u8 color[4];
    char *text;
} CreditLine;

#endif
