#ifndef GAME_VEHICLE_DATA_H
#define GAME_VEHICLE_DATA_H

#include <ultra64.h>

extern f64 D_80072150;
extern f64 D_80072190;
extern f32 D_80125EF0;
extern f32 D_80125F18;
extern s32 D_80125FA0;
extern s32 D_80135834;
extern s32 D_801B4AA8;
extern f64 D_auto_80072158;
extern f64 D_auto_80072160;
extern f32 D_auto_80072168;
extern f32 D_auto_8007216C;
extern f32 D_auto_80072170;
extern f32 D_auto_80072174;
extern f32 D_auto_80072178;
extern f32 D_auto_8007217C;
extern f32 D_auto_80072180;
extern f32 D_auto_80072184;
extern f32 D_auto_80072188;
extern f32 D_auto_800721A0;
extern f32 D_auto_80125EF4;
extern f32 D_auto_80125EF8;
extern f32 D_auto_80125EFC;
extern f32 D_auto_80125F00;
extern f32 D_auto_80125F04;
extern f32 D_auto_80125F08;
extern f32 D_auto_80125F0C;
extern f32 D_auto_80125F10;
extern f32 D_auto_80125F1C;
extern f32 D_auto_80125F20;
extern f32 D_auto_80125F24;
extern f32 D_auto_80125F28;
extern f32 D_auto_80125F2C;
extern f64 D_800728B0;
extern f64 D_80072908;
extern f64 D_auto_800728B8;
extern f64 D_auto_800728C0;
extern f64 D_auto_800728C8;
extern f32 D_auto_800728D0;
extern f32 D_auto_800728D4;
extern f64 D_auto_800728D8;
extern f64 D_auto_800728E0;
extern f64 D_auto_800728E8;
extern f64 D_auto_800728F0;
extern f32 D_auto_800728F8;
extern f32 D_auto_800728FC;
extern f32 D_auto_80072900;
extern f64 D_auto_80072910;
extern f64 D_auto_80072918;
extern f64 D_auto_80072920;
extern f32 D_auto_80072928;
extern f32 D_auto_8007292C;
extern f64 D_auto_80072930;
extern f64 D_auto_80072938;
extern f64 D_auto_80072940;
extern f64 D_auto_80072948;
extern f32 D_auto_80072950;
extern f32 D_auto_80072954;
extern f64 D_auto_80072958;
extern f64 D_auto_80072960;
extern f64 D_auto_80072968;
extern f64 D_auto_80072970;
extern f32 D_auto_80072978;
extern f32 D_auto_8007297C;
extern f32 D_80072DD0;
extern f32 D_auto_80072DD4;
extern f32 D_auto_80072DD8;
extern s32 D_auto_801B4AD4;
extern f32 D_80072AD0;
extern f32 D_800755B0;
extern f32 D_80125F94[];
extern f32 D_802D8150;
extern f32 D_802D8154;

s32 unitUpdateDriveControl(void *unit, f32 *input, u8 mode);
s32 unitUpdateDriveAuto(void *unit, f32 *input);
typedef struct Kinematics {
    u8 reserved00[0xC];
    f32 posX;
    f32 posZ;
    f32 velX;
    f32 velZ;
    f32 heading;
    f32 value20;
    u8 reserved24[0x18];
} Kinematics;

struct CombatUnit;
u16 unitHeadingFromMotionVector(struct CombatUnit *unit, Kinematics *motion);
void unitHandleContactWithEffect(struct CombatUnit *unit, void *object, s32 kind, f32 *point);

#endif
