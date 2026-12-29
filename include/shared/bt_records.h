#ifndef SHARED_BT_RECORDS_H
#define SHARED_BT_RECORDS_H
#include <ultra64.h>
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_800824e4.h"

struct Unknown800786B0;
struct Unknown800786F4Raw0;
struct Unknown800786F4Raw1;
struct Unknown800786F4Raw2;
struct Unknown80078764;
struct Unknown80078CF8;
struct Unknown80078CF8Part1;
struct Unknown8007902C;
struct Unknown8007E41C;
struct Unknown8007E41CPart1;
struct Unknown8007E694;
struct Unknown8007E694Part1;
struct Unknown8007E75C;
struct Unknown8007E75CPart1;
struct Unknown8007E9C8;
struct Unknown8007E9C8Part1;
struct Unknown8007EBDC;
struct Unknown8007ECE8;
struct Unknown8008488C;
struct Unknown8008488CPart1;
struct Unknown80086F3C;
struct Unknown80086F3CPart1;
struct Unknown80086F3CPart2;
struct Unknown800874F4;
struct Unknown800874F4Part1;
struct Unknown80087634;
struct Unknown80087634Part1;
struct Unknown80087798;
struct Unknown80087798Part1;
struct Unknown80087798Part2;
struct Unknown80087798Part3;
struct Unknown80087D30;
struct Unknown80087D30Part1;
struct Unknown80087D30Part2;
struct Unknown80087D30Part3;
struct Unknown80087D30Part4;
struct Unknown80087D30Part5;
struct Unknown80087D30Part6;
struct Unknown80088004;
struct Unknown80088004Part1;
struct Unknown80088004Part2;
struct Unknown8008805C;
struct Unknown8008805CPart1;
struct Unknown8008805CPart2;
struct Unknown80088280;
struct Unknown80088280Part1;
struct Unknown80088280Part2;
struct Unknown80088280Part3;
struct Unknown80088360;
struct EffectKind01;
struct EffectKind02;
struct EffectKind16;
struct EffectMatrix16;
struct EffectKind11;
struct Unknown8008FC9C;
struct EffectKind11;
struct EffectKind12;
struct EffectKind12;
struct EffectKind12;
struct PointZX;
struct FrameVertex;
struct EffectKind13;
struct EffectKind09;
struct SceneObject;
struct SceneModelRange;
struct Scene;
struct SceneObject;
struct SceneModelRange;
struct Scene;
struct EffectKind05;
struct QueryBox;
struct PointZX;
struct Unknown80097B04Raw0;
struct Unknown8009BB5C;
struct EffectKind00;
struct Unknown8009F100;
struct EffectKind00;
struct BlastReport;
struct EffectKind00;
struct EffectKind00;
struct Unknown8009FC0C;
struct Unknown8009FCD0;
struct Unknown800A0134;
struct ShotEffect;
struct PositionReport;
struct ShotEffect;
struct EffectKind1B;
struct PositionReport;
struct Unknown800A4500;
struct Unknown800A4D34;
struct Unknown800A5AA4;
struct Unknown800A5CD0;
struct Unknown800A5CD0Part1;
struct Unknown800A5D5C;
struct Unknown800A75EC;
struct Unknown800A75ECPart1;
struct Unknown800A979C;
struct Unknown800A979CPart1;
struct Unknown800AB0A4;
struct Unknown800AB0A4Part1;
struct Unknown800AB128;
struct Unknown800AB15C;
struct Unknown800AB15CPart1;
struct Unknown800DF58C;
struct Unknown800DF6F4;
struct Unknown800DF6F4Part1;
struct Unknown800E2058;
struct Unknown800E2058Part1;
struct Unknown800E262C;
struct Unknown800E2640;
struct Unknown800E26DC;
struct Unknown800E26DCPart1;
struct Unknown800E26DCPart2;
struct Unknown800E2CFC;
struct Unknown800E3A38;
struct Unknown800E3A64;
struct Unknown800E3A64Part1;
struct Unknown800E3A64Part2;
struct Unknown800E44ECRaw0;
struct Unknown800E44ECRaw1;
struct Unknown800E44ECRaw2;
struct Unknown800E4584;
struct Unknown800E4584Part1;
struct Unknown800E4820;
struct Unknown800E4D2C;
struct Unknown800E4D44;
struct Unknown800E9854;
struct Unknown800E99E0;
struct Unknown800E9A00;
struct EffectKind10;
struct EffectKind10;
struct PositionReport;
struct Vec3f;
struct ScriptedEffect;
struct Kind06Effect;
struct PositionReport;
struct Kind06Effect;
struct SceneObject;
struct Scene;
struct PointZX;
struct SceneObject;
struct Scene;
struct EffectKind21;
struct EffectKind0D;
struct Vec3f;
struct EffectKind24;
struct EffectKind24;
struct EffectKind19;
struct EffectKind20;
struct EffectKind20;
struct Unknown800F46C8;
struct Unknown80105290;
struct Unknown80107F14;
struct Unknown80107F14Part1;
struct Unknown80107F14Part2;
struct Unknown80108E74;
struct Unknown80108E74Part1;
struct Unknown8010B740;
struct Unknown8010B740Part1;
struct EffectKind2B;
struct EffectKind2D;
struct QueryBox;
struct EffectHeader;
struct EffectKind1D;
struct EffectKind1D;
struct PositionReport;
struct EffectKind1E;

typedef struct Unknown800786B0 {
    u8 reserved00[0xC];
    s32 value0C;
    s32 value10;
    u8 value14;
    s32 value18;
    s32 value1C;
} Unknown800786B0;

typedef struct Unknown800786F4Raw0 {
    f32 value00;
    f32 value04;
    f32 value08;
} Unknown800786F4Raw0;

typedef struct Unknown800786F4Raw1 {
    f32 value00;
    f32 value04;
    f32 value08;
} Unknown800786F4Raw1;

typedef struct Unknown800786F4Raw2 {
    u8 reserved00[0x48];
    f32 value48;
    f32 value4C;
    u8 reserved50[0x8];
    f32 value58;
    f32 value5C;
    u8 reserved60[0x8];
    f32 value68;
    f32 value6C;
} Unknown800786F4Raw2;

typedef struct Unknown80078764 {
    u8 reserved00[0x24];
    f32 value24;
    f32 value28;
    f32 value2C;
    f32 value30;
    f32 value34;
    f32 value38;
    u8 reserved3C[0xC];
    f32 value48[4][4];
    s32 value88;
} Unknown80078764;

typedef struct Unknown80078CF8 {
    u8 reserved00[0x4];
    struct Unknown800AB128 *value04;
    u8 reserved08[0x4];
    u8 value0C;
    u8 value0D;
    u16 value0E;
    s32 value10;
    s32 value14;
} Unknown80078CF8;

typedef struct Unknown80078CF8Part1 {
    u8 reserved00[0x4];
    s32 value04;
} Unknown80078CF8Part1;

typedef struct Unknown8007902C {
    u8 reserved00[0x1E8];
    s32 value1E8;
    u8 reserved1EC[0x2];
    u16 value1EE;
    u16 value1F0;
    u16 value1F2;
    u16 value1F4;
    s32 value1F8;
    s32 value1FC;
    s32 value200;
    s32 value204;
} Unknown8007902C;

typedef struct Unknown8007E41C {
    u8 reserved00[0x4];
    u32 value04;
    u8 reserved08[0xC];
    u32 value14;
} Unknown8007E41C;

typedef struct Unknown8007E41CPart1 {
    u8 reserved00[0xA0];
    Unknown8007E41C valueA0[1];
    u8 reservedB8[0x18];
    u16 valueD0;
    u8 reservedD2[0x6];
    u32 *valueD8;
    u32 *valueDC;
    u8 reservedE0[0x8];
    u32 valueE8;
} Unknown8007E41CPart1;

typedef struct Unknown8007E694 {
    u8 reserved00[0x90];
    Unknown8007E41C value90[2];
    u8 reservedC0[0x10];
    u16 valueD0;
    u8 reservedD2[0xA];
    u32 *valueDC;
    u8 reservedE0[0x8];
    u32 valueE8;
} Unknown8007E694;

typedef struct Unknown8007E694Part1 {
    f32 value00[4][4];
    u32 value40;
} Unknown8007E694Part1;

typedef struct Unknown8007E75C {
    u8 reserved00[0x90];
    Unknown8007E41C value90[2];
    u8 reservedC0[0x10];
    u16 valueD0;
    u8 reservedD2[0x6];
    u32 *valueD8;
    u8 reservedDC[0xC];
    u32 valueE8;
} Unknown8007E75C;

typedef struct Unknown8007E75CPart1 {
    f32 value00[4][4];
    u32 value40;
} Unknown8007E75CPart1;

typedef struct Unknown8007E9C8 {
    u8 reserved00[0x90];
    Unknown8007E41C value90[1];
    u8 reservedA8[0x28];
    u16 valueD0;
    u8 reservedD2[0xA];
    u32 *valueDC;
    u8 reservedE0[0x8];
    u32 valueE8;
} Unknown8007E9C8;

typedef struct Unknown8007E9C8Part1 {
    u8 reserved00[0x40];
    u32 value40;
} Unknown8007E9C8Part1;

typedef struct Unknown8007EBDC {
    u8 reserved00[0xD8];
    u32 *valueD8;
} Unknown8007EBDC;

typedef struct Unknown8007ECE8 {
    u8 reserved00[0x90];
    Unknown8007E41C value90[2];
    u8 reservedC0[0x10];
    u16 valueD0;
    u8 reservedD2[0x6];
    u32 *valueD8;
    u32 *valueDC;
    u8 reservedE0[0x8];
    u32 valueE8;
} Unknown8007ECE8;

typedef struct Unknown8008488C {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
    u8 reserved28[0x4];
} Unknown8008488C;

typedef struct Unknown8008488CPart1 {
    u8 reserved00[0x584];
    Unknown8008488C value584[1];
} Unknown8008488CPart1;

typedef struct Unknown80086F3C {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
} Unknown80086F3C;

typedef struct Unknown80086F3CPart1 {
    u8 reserved00[0x936C];
    s32 value936C;
    Unknown80086F3C value9370[256];
    u8 reservedA370[4];
    s32 valueA374;
    Unknown80086F3C valueA378[1800];
} Unknown80086F3CPart1;

typedef struct Unknown80086F3CPart2 {
    u8 reserved00[0x28];
    struct Unknown80086F3CPart1 *value28;
} Unknown80086F3CPart2;

typedef struct Unknown80087798Part1 {
    s32 value00;
    s32 value04;
} Unknown80087798Part1;

typedef struct Unknown800874F4 {
    u8 reserved00[0x1028];
    Unknown80087798Part1 value1028[600];
} Unknown800874F4;

typedef struct Unknown800874F4Part1 {
    u8 reserved00[0x14];
    struct Unknown80087798 *value14;
    struct ModelSource *models;
    u8 reserved1C[12];
    struct Unknown800874F4 *value28;
} Unknown800874F4Part1;

typedef struct Unknown80087634 {
    u8 reserved00[0xC];
    Unknown80087798Part1 value0C[450];
} Unknown80087634;

typedef struct Unknown80087634Part1 {
    u8 reserved00[0xC];
    struct Unknown80087D30Part3 *value0C;
    u8 reserved10[0x18];
    struct Unknown80087634 *value28;
} Unknown80087634Part1;

typedef struct Unknown80087798 {
    u8 value00;
    u8 value01;
    u16 value02;
} Unknown80087798;

typedef struct Unknown80087798Part2 {
    u8 reserved00[0xE20];
    Unknown80087798Part1 valueE20[64];
} Unknown80087798Part2;

typedef struct Unknown80087798Part3 {
    u8 reserved00[0x10];
    struct Unknown80087798 *value10;
    u8 reserved14[0x14];
    struct Unknown80087798Part2 *value28;
} Unknown80087798Part3;

typedef struct Unknown80087D30 {
    u8 reserved00[0x27C];
    s32 value27C;
    s32 value280;
    u8 reserved284[0x58];
    s32 value2DC;
} Unknown80087D30;

typedef struct Unknown80087D30Part1 {
    u16 value00;
    u16 value02;
    u8 reserved04[0x10];
} Unknown80087D30Part1;

typedef struct Unknown80087D30Part2 {
    u8 reserved00[0x18];
    s16 value18;
    u8 reserved1A[0x2];
} Unknown80087D30Part2;

typedef struct Unknown80087D30Part3 {
    u8 value00;
    u8 value01;
    u16 value02;
    u8 reserved04[0x8];
} Unknown80087D30Part3;

typedef struct Unknown80087D30Part4 {
    u8 value00;
    u8 value01;
    u16 value02;
} Unknown80087D30Part4;

typedef struct Unknown80087D30Part5 {
    u32 value00;
    u8 reserved04[0xC];
} Unknown80087D30Part5;

typedef struct Unknown80087D30Part6 {
    struct Unknown80087D30 *value00;
    struct Unknown80087D30Part1 *value04;
    struct Unknown80087D30Part2 *value08;
    struct Unknown80087D30Part3 *value0C;
    u8 reserved10[0x4];
    struct Unknown80087D30Part4 *value14;
    struct Unknown80087D30Part5 *value18;
} Unknown80087D30Part6;

typedef struct Unknown80088004 {
    s32 value00;
    u8 reserved04[0xC];
} Unknown80088004;

typedef struct Unknown80088004Part1 {
    u8 reserved00[0x936C];
    s32 value936C;
    Unknown80088004 value9370[1];
} Unknown80088004Part1;

typedef struct Unknown80088004Part2 {
    u8 reserved00[0x28];
    struct Unknown80088004Part1 *value28;
} Unknown80088004Part2;

typedef struct Unknown8008805C {
    s32 value00;
    u8 reserved04[0xC];
} Unknown8008805C;

typedef struct Unknown8008805CPart1 {
    u8 reserved00[0xA374];
    s32 valueA374;
    Unknown8008805C valueA378[1];
} Unknown8008805CPart1;

typedef struct Unknown8008805CPart2 {
    u8 reserved00[0x28];
    struct Unknown8008805CPart1 *value28;
} Unknown8008805CPart2;

typedef struct Unknown80088280 {
    u8 value00;
    u8 value01;
    u16 value02;
} Unknown80088280;

typedef struct Unknown80088280Part1 {
    u8 reserved00[0x11400];
    s32 value11400;
    s32 value11404;
} Unknown80088280Part1;

typedef struct Unknown80088280Part2 {
    u8 reserved00[0xC];
    struct Unknown80088360 *value0C;
    u8 reserved10[0x4];
    struct Unknown80088280 *value14;
    struct ModelSource *models;
    u8 reserved1C[12];
    struct Unknown80088280Part1 *value28;
} Unknown80088280Part2;

typedef struct Unknown80088280Part3 {
    u8 reserved00[0x570];
    struct Unknown80088360 *value570;
    struct Unknown80088280 *value574;
    struct ModelList *lists;
    u32 reserved57C;
    Gfx *commands;
} Unknown80088280Part3;

typedef struct Unknown80088360 {
    u8 value00;
    u8 value01;
    u16 value02;
    u16 value04;
    u16 value06;
    u16 value08;
    u16 value0A;
} Unknown80088360;

typedef struct Unknown8008FC9C {
    s32 value00[17];
} Unknown8008FC9C;

typedef struct Unknown80097B04Raw0 {
    u8 reserved00[0x458];
    s32 value458;
    s32 value45C;
    u8 reserved460[0x90];
    s32 value4F0;
} Unknown80097B04Raw0;

typedef struct Unknown8009BB5C {
    u8 reserved00[0x4];
    u8 value04;
    u8 reserved05[0x457];
    s32 value45C;
} Unknown8009BB5C;

typedef struct Unknown8009F100 {
    u8 reserved00[0x3E0];
    f32 value3E0;
    f32 value3E4;
} Unknown8009F100;

typedef struct Unknown8009FC0C {
    u8 reserved00[0x38C];
    f32 value38C;
    f32 value390;
} Unknown8009FC0C;

typedef struct Unknown8009FCD0 {
    u8 reserved00[0x14];
    f32 value14;
    f32 value18;
} Unknown8009FCD0;

typedef struct Unknown800A0134 {
    u8 reserved00[0x280];
    s32 value280;
    s32 value284;
    u16 value288;
} Unknown800A0134;

typedef struct Unknown800A4500 {
    s16 value00[16];
    s16 value20;
    u8 reserved22[0x184];
    u8 value1A6;
} Unknown800A4500;

typedef struct Unknown800A4D34 {
    u8 reserved00[0x48];
    u8 value48[32];
    u8 reserved68[0x88];
    u8 valueF0;
} Unknown800A4D34;

typedef struct Unknown800A5AA4 {
    u8 reserved00[0x210];
    s32 value210;
} Unknown800A5AA4;

typedef struct Unknown800A5CD0 {
    u8 value00;
    u8 value01;
    u8 reserved02[0x12];
    s32 value14;
    u8 reserved18[0x80];
    s32 value98;
    u8 reserved9C[0x30];
    s32 valueCC;
    u8 reservedD0[0x4];
    s32 valueD4;
} Unknown800A5CD0;

typedef struct Unknown800A5CD0Part1 {
    s16 value00[5];
    u8 reserved0A[0x30];
    u16 value3A;
} Unknown800A5CD0Part1;

typedef struct Unknown800A5D5C {
    u8 reserved00[0x22];
    u8 value22;
    u8 reserved23[0x189];
    u16 value1AC;
    u8 reserved1AE[0x5A];
    s32 value208;
} Unknown800A5D5C;

typedef struct Unknown800A75EC {
    u8 reserved00[0x4];
    u8 value04;
} Unknown800A75EC;

typedef struct Unknown800A75ECPart1 {
    u8 reserved00[0x8];
    s32 value08;
    struct Unknown800A75EC *value0C;
} Unknown800A75ECPart1;

typedef struct Unknown800A979C {
    u32 value00;
    u32 value04;
    u16 value08;
    u8 value0A[4];
    u8 value0E[16];
} Unknown800A979C;

typedef struct Unknown800A979CPart1 {
    u8 value00[104];
} Unknown800A979CPart1;

typedef struct Unknown800AB0A4 {
    u8 reserved00[0x4];
    u16 value04;
    u16 value06;
} Unknown800AB0A4;

typedef struct Unknown800AB0A4Part1 {
    u8 reserved00[0x1A];
    s16 value1A;
    s16 value1C;
    u8 reserved1E[0xA];
    struct Unknown800AB0A4 *value28;
} Unknown800AB0A4Part1;

typedef struct Unknown800AB128 {
    u32 value00;
    u32 value04;
} Unknown800AB128;

typedef struct Unknown800AB15C {
    u32 value00[2];
} Unknown800AB15C;

typedef struct Unknown800AB15CPart1 {
    u8 reserved00[0x4];
    struct Unknown800AB15C *value04;
    u8 reserved08[0x1C];
    struct Unknown800AB15C *value24;
} Unknown800AB15CPart1;

typedef struct Unknown800DF58C {
    u8 value00;
    u8 value01;
    u8 reserved02[0x2];
    u16 value04;
    u16 value06;
    u8 reserved08[0x10];
} Unknown800DF58C;

typedef struct Unknown800DF6F4 {
    u8 value00;
    u8 value01;
    u8 reserved02[0x2];
    u16 value04;
    u16 value06;
    u8 reserved08[0x10];
} Unknown800DF6F4;

typedef struct Unknown800DF6F4Part1 {
    Unknown800DF6F4 value00[1];
    u8 reserved18[0x11940];
    u16 value11958;
} Unknown800DF6F4Part1;

typedef struct Unknown800E2058 {
    f32 value00;
    f32 value04;
    u8 reserved08[0x8];
    s16 value10;
    u8 reserved12[0x2];
    s8 value14;
    s8 value15;
} Unknown800E2058;

typedef struct Unknown800E2058Part1 {
    u8 reserved00[0x24];
    f32 value24;
    u8 reserved28[0x4];
    f32 value2C;
    u8 reserved30[0x74];
    f32 valueA4[2];
    u8 reservedAC[0x288];
    Unknown800E2058 value334;
} Unknown800E2058Part1;

typedef struct Unknown800E262C {
    u8 reserved00[0x14];
    u16 value14;
} Unknown800E262C;

typedef struct Unknown800E2640 {
    u8 reserved00[0x4];
    u8 value04;
} Unknown800E2640;

typedef struct Unknown800E26DC {
    s32 value00;
    s32 value04;
} Unknown800E26DC;

typedef struct Unknown800E26DCPart1 {
    u32 value00;
    u8 reserved04[0x4];
    Unknown800E26DC value08[1];
} Unknown800E26DCPart1;

typedef struct Unknown800E26DCPart2 {
    void *value00;
    void *value04;
    void *value08;
    s32 *value0C;
    struct Unknown800E26DCPart1 *value10;
    s32 value14;
    u16 value18;
    u16 value1A;
    u8 value1C;
    f32 value20[8];
    s32 value40;
    s32 value44;
} Unknown800E26DCPart2;

typedef struct Unknown800E2CFC {
    u8 reserved00[0xB4];
    u32 valueB4;
    s32 valueB8;
} Unknown800E2CFC;

typedef struct Unknown800E3A38 {
    s32 value00;
    u8 reserved04[0x4];
    f32 value08;
    f32 value0C;
    f32 value10;
    f32 value14;
} Unknown800E3A38;

typedef struct Unknown800E3A64 {
    u8 reserved00[0x4];
    s32 value04;
    s32 value08;
    u8 reserved0C[0x10];
    f32 value1C;
    f32 value20;
} Unknown800E3A64;

typedef struct Unknown800E3A64Part1 {
    u8 reserved00[0x34C];
    struct Unknown800E3A64 *value34C;
} Unknown800E3A64Part1;

typedef struct Unknown800E3A64Part2 {
    s32 value00;
    f32 *value04;
    f32 value08[2];
    struct Unknown800E3A64 *value10;
    s32 value14;
} Unknown800E3A64Part2;

typedef struct Unknown800E44ECRaw0 {
    u8 reserved00[0x4];
    u8 value04;
    u8 reserved05[0x93];
    s32 value98;
} Unknown800E44ECRaw0;

typedef struct Unknown800E44ECRaw1 {
    u8 reserved00[0x4];
    u8 value04;
    u8 reserved05[0x93];
    s32 value98;
} Unknown800E44ECRaw1;

typedef struct Unknown800E44ECRaw2 {
    u8 reserved00[0x1AC];
    u16 value1AC;
    u8 reserved1AE[0x2];
} Unknown800E44ECRaw2;

typedef struct Unknown800E4584 {
    s32 value00;
    u8 reserved04[0xD];
    s8 value11;
    struct Unknown800E4584Part1 *value14;
} Unknown800E4584;

typedef struct Unknown800E4584Part1 {
    u8 reserved00[0x4];
    u8 value04;
    u8 reserved05[0x93];
    s32 value98;
    Unknown800E4584 value9C;
} Unknown800E4584Part1;

typedef struct Unknown800E4820 {
    u8 reserved00[0x10];
    s32 value10;
    u8 reserved14[0x34];
} Unknown800E4820;

typedef struct Unknown800E4D2C {
    u8 reserved00[0x6];
    s16 value06;
    u8 reserved08[0x1E];
    s16 value26;
    u8 reserved28[0x6];
    s16 value2E;
    u8 reserved30[0x1E];
    s16 value4E;
    s8 value50;
} Unknown800E4D2C;

typedef struct Unknown800E4D44 {
    s16 value00[3];
    u16 value06;
    s16 value08[15];
    u16 value26;
} Unknown800E4D44;

typedef struct Unknown800E9854 {
    u8 reserved00[0x10C];
    f32 value10C[256];
} Unknown800E9854;

typedef struct Unknown800E99E0 {
    u8 reserved00[0x30];
    s32 value30[4];
    s32 value40;
    s32 value44;
} Unknown800E99E0;

typedef struct Unknown800E9A00 {
    u8 reserved00[0x4];
    struct Unknown800E262C *value04;
    u8 reserved08[0x8];
    s32 value10;
    s32 value14;
    u8 reserved18[0x8];
    f32 value20[8];
    s32 value40;
} Unknown800E9A00;

typedef struct Unknown800F46C8 {
    u8 reserved00[0x28];
    f32 value28;
    f32 value2C;
} Unknown800F46C8;

typedef struct Unknown80105290 {
    s32 value00;
    u8 value04[4];
    char *value08;
} Unknown80105290;

typedef struct Unknown80107F14 {
    u16 value00;
    s16 value02;
    s16 value04;
    u8 reserved06[0x8];
    s16 value0E;
} Unknown80107F14;

typedef struct Unknown80107F14Part1 {
    u16 value00;
    s16 value02;
    s16 value04;
    s32 value08;
    Unknown80107F14 value0C;
    u8 reserved1C[0x2];
    s16 value1E[4];
} Unknown80107F14Part1;

typedef struct Unknown80107F14Part2 {
    s32 value00[4];
    s32 value10[4];
    s32 value20[4];
} Unknown80107F14Part2;

typedef struct Unknown80108E74 {
    s16 value00;
    s16 value02;
    s16 value04;
    s16 value06;
    s16 value08;
    s16 value0A;
    s16 value0C;
    s16 value0E;
    u16 value10;
    u8 reserved12[0x16];
} Unknown80108E74;

typedef struct Unknown80108E74Part1 {
    f32 value00;
    f32 value04;
} Unknown80108E74Part1;

typedef struct Unknown8010B740 {
    f32 value00;
    f32 value04;
} Unknown8010B740;

typedef struct Unknown8010B740Part1 {
    u8 reserved00[0x2];
    s16 value02;
    s16 value04;
    s16 value06;
    s16 value08;
    s16 value0A;
    s16 value0C;
    u8 reserved0E[0x2];
    u16 value10;
} Unknown8010B740Part1;

extern Unknown800DF6F4Part1 *D_80135830;

#endif
