#include "game/scene_visibility.h"
#include "game/system_calls.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"

#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80071178);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800abfd0.h"
s32 gameRunStateUntilResolved(s32 state) {
    u16 result;
    switch (state) {
    case 15:
        value803276E0Clear();
        break;
    case 16:
        menuValuesReset800B9C80();
        break;
    case 17:
        menuValuesReset800BD1F0();
        break;
    case 18:
        menuValuesReset800C0880();
        break;
    case 19:
        value80327E50Clear();
        break;
    default:
        return;
    }
    D_801B4AE0 = state;
    do {
        result = gameRunScreenStateMachine(0);
        if (result == 2) {
            gameStartStageFromMode(2);
            D_801B4AE0 = D_80327B4C;
        }
    } while (result >= 2);
    soundStopAllSlots();
    return -(result == 0);
}


void cameraResetForPlayer0(void) {
    D_8012578C = 8;
    sceneMarkPlayerModelRefs();
    if (gameModeIsRaceKind() != 0) {
        cameraResetMotion(&playerGetRecord(0)->camera);
    }
}

#include "game/sys_80076000.h"


void flag80125780Set(void) {
    D_80125780 = 1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_8007a470.h"
s32 gameStateModeIs3To6(void) {
    u32 mode = D_801B4ABC->mode;

    if (mode < 7) {
        if (mode >= 3) {
            return 1;
        }
    }
    return 0;
}
#include "span_1000/code_8007a470.h"
#include "span_1000/code_800a51e8.h"
s32 gameStateModeIs3To7(void)
{
    u32 mode = D_801B4ABC->mode;
    if (mode < 8) {
        if (mode >= 3) {
            return 1;
        }
    }
    return 0;
}

#include "span_1000/code_8007a470.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include "game/sys_80076000.h"

s32 gameStateModeIsInGroup(void) {
    switch (D_801B4ABC->mode) {
        case 0:
        case 3:
        case 4:
        case 6:
            return 1;
        default:
            return 0;
    }
}

void gameSettingsMerge(GameSettings *src, GameSettings *dst) {
    s32 i;
    if (src->aggressiveness != 0.0f) dst->aggressiveness = src->aggressiveness;
    if (src->intelligence != 0.0f) dst->intelligence = src->intelligence;
    if (src->offense != 0) dst->offense = src->offense;
    if (src->defense != 0) dst->defense = src->defense;
    if (src->resurrection != 0) dst->resurrection = src->resurrection;
    for (i = 0; i < 4; i++) {
        if (src->gunDamage[i] != 0) dst->gunDamage[i] = src->gunDamage[i];
        if (src->gunFireRate[i] != 0) dst->gunFireRate[i] = src->gunFireRate[i];
    }
    if (src->aiSpeed != 0) dst->aiSpeed = src->aiSpeed;
    if (src->aiFireRate != 0) dst->aiFireRate = src->aiFireRate;
    if (src->railFireRate != 0) dst->railFireRate = src->railFireRate;
    if (src->offRailFireRate != 0) dst->offRailFireRate = src->offRailFireRate;
    if (src->railSpeed != 0) dst->railSpeed = src->railSpeed;
}

#include "game/cart_calls.h"
#include "game/data_records.h"
#include "game/screenshot_data.h"
#include "sdk/format_calls.h"
#include "shared/bt_player.h"

/* Write one line of the settings file. */
#define WRITE_SETTING(...) \
    formatString(text, __VA_ARGS__); \
    cartWriteViaCommand(file, (u32)text, audioStringLength(text))

/* Keep a tuned value where it came from: in the settings of the selected team, or in those of the stage. */
#define KEEP_SETTING(field, value) \
    if (own->field != 0) { \
        own->field = value; \
    } else { \
        settings->field = value; \
    }

/**
 * Write the tuning of every player of the running stage to a text file on the development computer.
 * @param name the name of the file
 * @param append nonzero to write behind what the file holds
 * @return 1, or 0 when the file does not open
 */
s32 debugDumpTeamSettings(u8 *name, s32 append) {
    char text[256];
    StageRecord *stage = D_801B4ABC;
    PlayerRecord *player;
    s32 file;
    s32 i;
    s32 gun;

    if (append) {
        file = cartCommandString303(name, 1, 0);
        cartCommand707(file, 0, 2);
    } else {
        file = cartCommandString202(name, 1);
    }
    if (file <= 0) {
        return 0;
    }
    WRITE_SETTING("Level %s\r\n", levelGetName(stage->id));
    if (D_80134E58 == 1 && D_80134E5C == 0) {
        formatString(text, "Campaign\r\n");
    } else {
        formatString(text, "MultiPlayer\r\n");
    }
    cartWriteViaCommand(file, (u32)text, audioStringLength(text));
    for (i = 0; i < stage->count; i++) {
        player = playerGetRecord(i);
        WRITE_SETTING("\r\nTeam %d\r\n", i + 1);
        WRITE_SETTING("Aggressiveness = %f\r\n", player->aggressivenessTuning);
        WRITE_SETTING("Intelligence = %f\r\n", player->intelligenceTuning);
        WRITE_SETTING("Offense = %f\r\n", player->offense);
        WRITE_SETTING("Defense = %f\r\n", player->defense);
        WRITE_SETTING("ai speed factor = %f\r\n", player->aiSpeed);
        WRITE_SETTING("ai fire rate = %f\r\n", player->aiFireRate);
        WRITE_SETTING("goliath fire rate on rails = %f\r\n", player->railFireRate);
        WRITE_SETTING("goliath fire rate off rails = %f\r\n", player->offRailFireRate);
        WRITE_SETTING("goliath speed factor on rails = %f\r\n", player->railSpeedTuning);
        WRITE_SETTING("Gun Resurrection = %f\r\n", player->resurrection);
        for (gun = 0; gun < 4; gun++) {
            WRITE_SETTING("Gun %d Fire Rate = %d\r\n", gun + 1, player->gunFireRate[gun]);
        }
        for (gun = 0; gun < 4; gun++) {
            WRITE_SETTING("Gun %d Damage = %d\r\n", gun + 1, player->gunDamage[gun]);
        }
    }
    WRITE_SETTING("\r\n\r\n");
    cartCommand404(file);
    return 1;
}

/**
 * Take the tuning of every player, as it was changed while the game ran, back into the settings it came from.
 */
void gameStageUpdatePlayerResults(void) {
    StageRecord *stage = D_801B4ABC;
    u8 group = stage->group;
    PlayerRecord *player;
    GameSettings *settings;
    GameSettings *own;
    u16 i, gun;

    if (D_80134E5C == 0) {
        StageRecord *listed = &D_auto_80142DE8[D_auto_801B4AD0];

        listed->color[0] = stage->color[0];
        listed->color[1] = stage->color[1];
        listed->color[2] = stage->color[2];
    }
    for (i = 0; i < stage->count; i++) {
        player = playerGetRecord(i);
        settings = &stage->layers[group][i];
        own = &((SelectionEntry *)tableEntry72Get(player->id))->settings;
        player->aggressiveness = player->aggressivenessTuning / 100.0f;
        KEEP_SETTING(aggressiveness, player->aggressivenessTuning / 100.0f);
        player->intelligence = player->intelligenceTuning / 100.0f;
        KEEP_SETTING(intelligence, player->intelligenceTuning / 100.0f);
        KEEP_SETTING(offense, player->offense);
        KEEP_SETTING(defense, player->defense);
        KEEP_SETTING(aiSpeed, player->aiSpeed);
        KEEP_SETTING(aiFireRate, player->aiFireRate);
        KEEP_SETTING(railFireRate, player->railFireRate);
        KEEP_SETTING(offRailFireRate, player->offRailFireRate);
        player->railSpeed = player->railSpeedTuning;
        KEEP_SETTING(railSpeed, player->railSpeedTuning);
        KEEP_SETTING(resurrection, player->resurrection);
        for (gun = 0; gun < 4; gun++) {
            KEEP_SETTING(gunDamage[gun], player->gunDamage[gun]);
            KEEP_SETTING(gunFireRate[gun], player->gunFireRate[gun]);
        }
    }
    musicSelectForScreen(D_801B4ABC->id);
}
