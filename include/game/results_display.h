#ifndef GAME_RESULTS_DISPLAY_H
#define GAME_RESULTS_DISPLAY_H

#include <ultra64.h>


/* The levels on the map screen, by level. */
extern s32 D_801354EC[];        /* the name */
extern u8 D_auto_801352CC[][2]; /* x and y of the dot on the big map */
extern u8 D_auto_801355E4[][2]; /* x and y of the dot on the small map */
extern s32 D_auto_80135570[];   /* the small map it is on, -1 for none */
extern s32 D_auto_8013555C[];   /* by small map: its picture */
extern s32 D_auto_801355F4[];   /* the kind of the level: 0, 1 or 2 */

#endif
