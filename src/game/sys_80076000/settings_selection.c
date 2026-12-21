#include "game/settings_selection.h"
#include "game/sys_80076000.h"

static inline s32 resolveDuplicateSelection(S *settings, s32 id) {
    s32 value = id;

    if (id == settings->selections[0]) {
        value = 9;
    }
    return value;
}

s32 settingsGetSelectionValue(S *settings, s32 index) {
    s32 selection, mode;
    const u8 *record;

    mode = settings->unk0;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 9:
        return settings->values1D4[index];
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (index == 0) {
            selection = settings->selections[0];
        } else {
            mode = settings->selections[index];
            mode = resolveDuplicateSelection(settings, mode);
            selection = mode;
        }
        record = tableEntry72Get(selection);
        return record[60];
    case 8:
        return index ? 7 : 5;
    default:
        return 0;
    }
}
