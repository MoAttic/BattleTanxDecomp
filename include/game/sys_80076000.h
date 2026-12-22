#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_800ec380.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"
#include "shared/bt_ai_team.h"
struct ResetState;
struct CombatUnit;
#ifndef GAME_SYS_80076000_H
#define GAME_SYS_80076000_H

#include <ultra64.h>
#include "game/depth_samples.h"
#include "game/drive_command.h"
#include "sdk/voice_lists.h"
#include "shared/bt_span_1000_code_800a8940.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "shared/bt_span_1000_code_800d1ad0.h"
#include "sdk/libultra.h"
#include "span_1000/code_8007a470.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_800dad5c.h"

extern s32 D_801502E0;

extern void audioCreateThread(s32 priority);

extern void musicStartTrack(s32);
extern void gameAudioInit(s32 input);

extern void sequenceSetVolume(void *seqp, s16 volume);

extern s32 sequenceGetDivision(s32);

extern void gameInitSubsystems(void);
extern void gameStateMachineRun(u16 state);

extern f32 D_800710FC;

extern u8 D_80125780;

extern u8 D_801257F0;
extern u8 D_801257F1;
extern u8 D_801257F2;
extern u8 D_801257F3;
extern u8 D_801257F4;

extern u8 D_801257E0[];
extern u8 D_801257E1[];
extern u8 D_801257E2[];
extern u8 D_801257E3[];

extern s32 D_80125D40;
extern s32 D_80125D44;
extern u16 D_80125D48;

typedef struct DmaRegion {
    u32 end;
    u32 flags;
} DmaRegion;
extern DmaRegion D_80125550[];
extern char D_8F147050[];
extern void cartCopyBytes(u32 a, u32 b, unsigned int n);
extern void cartWriteBlock(u32 dest, u8 *source, u32 length);
extern void cartReadBlock(u32 src, u8 *dst, u32 length);
extern void cartFill(u32 address, u8 value, u32 length);

extern u64 D_80145DA0;
extern u64 D_801257A8;
extern s32 D_801257B4;
extern s32 D_80125788;
extern s32 gameStateModeIs3To6(void);
extern void viewDistanceStepUp(void);
extern void viewDistanceStepDown(void);
extern s32 D_8012578C;
extern u64 D_801257A0;
extern f32 D_801257B0;
extern u64 D_801B4AC8;

#include "span_1000/code_800a6864.h"

extern u8 D_802DF344[];

extern void effectNodeRelease(EffectKind15 *node, u16 player);

#include "shared/bt_gfx.h"
#include "span_1000/code_800e9538.h"
extern s32 screenCallbackTablesInit(void);
extern s32 controllerFirstConnectedIndex(void);
extern s32 controllerPakProbe(s32);
extern s32 pakGetFileStateLocked(s32, void *, s32 *);

extern volatile s32 D_802E17D0;

extern s32 D_802DF540[];
extern s32 value80137900Get(void);
extern s32 D_802DF570[];

extern TextureTable D_8013227C[];


extern void soundSetVolume(s32 id, s16 volume);

extern u8 D_80327B50;
extern u8 D_80327C0F;

extern u8 D_80327C30;
extern u8 D_80327D2C;

extern u8 D_80327D40;
extern u8 D_80327E30;

extern u8 D_80327E50;

extern s32 D_80134FD4;
extern s32 D_80134FD8;
extern s32 D_80134FDC;

extern f32 D_800744E4;

extern f32 D_80074500;

extern f32 D_8007471C;

extern s32 aiOpApplyLookupAlt(s32);

extern s32 aiOpSelectObjectiveFromContext(struct ResetState *);
extern s32 aiOpRunUnitRoutine(struct ResetState *);

extern s32 aiOpRunContextRoutine(struct ResetState *);

extern void aiPushParam(Unknown800E9A00 *context, f32 value);
extern s32 aiSetRailSpeed(struct ResetState *);

extern s32 aiOpCopyFlagInverted(struct ResetState *context);

s32 aiSetStatusTicks(struct ResetState *context);
s32 aiOpResetSelectionPath(struct ResetState *context);
extern s32 aiOpClearSelectionFlag(struct ResetState *context);

extern s8 D_8032900F;

s32 aiOpSpawnModeEffect(struct ResetState *context, s32 action);

extern s32 aiOpClearSelection(struct ResetState *);

extern s32 aiOpCopyFlag(struct ResetState *context);

extern s32 D_80137908;

extern s32 soundPlaySlotWithVolume(s32, s32);
extern s32 soundPlayEffectSlot(s32, s32);

extern void cartWaitReady(void);
extern u8 D_80134E75;
extern s32 saveScreenRun(void);

extern s32 D_8033AAC8[];

extern s32 aiOpClearParameter1003(struct ResetState *);
extern s32 aiOpUpdateSelectionOffset18(struct ResetState *);

extern s32 aiOpSelectObjectiveForOwner(struct ResetState *context);

extern s32 aiOpFlagPlayer(struct ResetState *);

extern s32 aiSetObjective(struct ResetState *context);

extern s32 aiClearDeadline(struct ResetState *context);
extern s32 aiOpRunUnitRoutine4494(struct ResetState *);

extern s32 D_80137900;

extern s32 controllerPakFreeBytes(s32, s32 *);
extern s32 D_80327F50;
extern u8 D_80327F5E[];
extern s32 D_80328164;
extern s32 D_80328168;
extern s32 D_8032815C;
extern s32 D_80328160;
extern s32 D_80126710;
extern u8 D_80126718[];
extern s32 D_8032816C;
extern s32 saveSettingsApplyLoaded(void);

extern u8 D_80328158;
extern u8 D_80328159;
extern s32 D_80328150;

extern s32 D_8013790C[];
extern u32 D_80137904;

extern s32 D_8033B608;
extern s32 D_8033B604;

extern s32 D_803283C4;
extern s32 D_803283C0;
extern s32 D_80328400[4];
extern s32 D_80328404;
extern s32 D_801352A4;

extern s32 aiOpApplyLookup(s32);

extern s32 aiOpUnitCall99D90(struct ResetState *);

extern u8 D_80135778[];

extern f32 aiScoreElapsedSince(s32 startTime);

extern s32 D_8033B628;
extern s32 D_8033B62C;
extern s32 D_8033B5F0;

extern Gfx *D_803276D4;
extern char D_800731C0[];
extern char D_800731CC[];
extern s32 D_80125794;
extern char D_801326C4[];
extern char D_80132704[];
extern char D_8013273C[];
extern char D_80132754[];
extern char D_801329C8[];
extern char D_80132A04[];
extern char D_80132A34[];
extern char D_80132A78[];
extern char D_80132AA8[];
extern u8 D_803276E1;
extern s32 D_803276F0;
extern s32 D_80327708;
extern u8 D_8032770C;
extern s32 D_80327718;
extern s32 D_80327730;
extern s32 D_80327734;
extern s32 D_80327760;
extern s32 D_80327764;
extern s32 D_80327790;
extern u8 D_80327794;
extern u8 D_80327795;
extern u8 D_80327796;
extern u8 D_803277C8;
extern u8 D_803277C9;
extern u8 D_803277CA;
extern u8 D_803277CB;
extern s32 D_803277CC;
extern s32 D_803277DC;
extern u8 D_80327808;
extern u8 D_80327809;
extern u8 D_8032780A;
extern u8 D_8032780B;
extern s32 D_8032780C;
extern s32 D_80327810;
extern s32 D_80327814;
extern s32 D_80327818;
extern u8 D_80327848;
extern u8 D_80327849;
extern u8 D_8032784A;
extern u8 D_8032784B;
extern s32 D_8032784C;
extern s32 D_80327850;
extern s32 D_80327854;
extern s32 D_80327858;
extern s32 D_80327878;
extern s32 D_8032787C;
extern s32 D_80327880;
extern u8 D_803278B8;
extern u8 D_803278B9;
extern u8 D_803278BA;
extern u8 D_803278BB;
extern s32 D_803278BC;
extern s32 D_803278D8;
extern s32 D_803278F0;
extern s32 D_803278F4;
extern s32 D_803278F8;
extern u8 D_80327920;
extern u8 D_80327921;
extern u8 D_80327922;
extern u8 D_80327923;
extern s32 D_80327948;
extern s32 D_8032794C;
extern s32 D_80327950;
extern u8 D_80327970;
extern u8 D_80327971;
extern u8 D_80327972;
extern s32 D_80327974;
extern s32 D_80327978;
extern u8 D_803279D8;
extern u8 D_803279D9;
extern u8 D_803279DA;
extern u8 D_803279DB;
extern u8 D_803279DC;
extern s32 D_803279E0;
extern s32 D_803279E4;
extern u8 D_803279E8;
extern u8 D_803279E9;
extern s32 D_80327A08;
extern s32 D_80327A0C;
extern s32 D_80327A10;
extern u64 D_80327A38;
extern s32 D_80327A50;
extern s32 D_80327A68;
extern s32 D_80327A6C;
extern s32 D_80327A70;
extern u8 D_80327A90;
extern u8 D_80327A91;
extern u8 D_80327A92;
extern u8 D_80327AA0;
extern u8 D_80327AA1;
extern s32 D_80327AB0;
extern u8 D_80327AD8;
extern u8 D_80327AD9;
extern u8 D_80327ADA;
extern s32 D_80327AF8;
extern s32 D_80327AFC;
extern s32 D_80327B00;
extern s32 D_80327B04;
extern s32 D_80327B08;
extern u8 D_80327B22;
extern u8 D_80327B23;
extern u8 D_80327B24;
extern s32 D_80327B30;
extern s32 D_80327B38;
extern u64 D_80327B28;
extern u64 D_80327AE8;
extern u64 D_80327AC0;
extern u64 D_80327B18;
extern u64 D_80327AD0;
extern u64 D_80327AF0;
extern u64 D_80327B10;
extern u64 D_80327AC8;
extern u64 D_803279F0;
extern u64 D_80327A20;
extern u64 D_80327990;
extern u64 D_80327A98;
extern u64 D_80327A28;
extern u64 D_80327AB8;
extern u64 D_80327A00;
extern u64 D_80327700;
extern u64 D_80327AA8;
extern u64 D_803279F8;
extern u64 D_803276E8;
extern u64 D_80327AE0;
extern u64 D_80327988;
extern u64 D_803276F8;
extern u64 D_80327A18;
extern u64 D_803277B8;
extern u64 D_803279B0;
extern u64 D_803278B0;
extern u64 D_80327840;
extern u64 D_80327770;
extern u64 D_803279A8;
extern u64 D_80327958;
extern u64 D_80327930;
extern u64 D_803278A0;
extern u64 D_80327828;
extern u64 D_80327798;
extern u64 D_80327740;
extern u64 D_80327870;
extern u64 D_80327758;
extern u64 D_803279D0;
extern u64 D_803279C8;
extern u64 D_803279B8;
extern u64 D_80327838;
extern u64 D_80327968;
extern u64 D_80327750;
extern u64 D_80327778;
extern u64 D_80327780;
extern u64 D_80327980;
extern u64 D_80327868;
extern u64 D_80327820;
extern u64 D_80327830;
extern u64 D_803278A8;
extern u64 D_803277B0;
extern u64 D_80327998;
extern u64 D_803279A0;
extern u64 D_80327860;
extern u64 D_80327890;
extern u64 D_803277A8;
extern u64 D_80327748;
extern u64 D_80327788;
extern u64 D_80327928;
extern u64 D_80327940;
extern u64 D_803277C0;
extern u64 D_80327888;
extern u64 D_80327898;
extern u64 D_80327938;
extern u64 D_80327768;
extern u64 D_80327960;
extern u64 D_803279C0;
extern u64 D_80327720;
extern u64 D_80327710;
extern u64 D_80327728;
extern u64 D_80327738;
extern u64 D_80327800;
extern u64 D_803277E8;
extern u64 D_803277F0;
extern u64 D_803277F8;
extern u64 D_80327918;
extern u64 D_803278E8;
extern u64 D_80327A60;
extern u64 D_803277E0;
extern u64 D_803278E0;
extern u64 D_80327900;
extern u64 D_80327908;
extern u64 D_80327910;
extern u64 D_80327A58;
extern u64 D_80327A78;
extern u64 D_80327A80;
extern u64 D_80327A88;

void aiResetParamStack(struct ResetState *arg0);

extern s32 effectSpawnProfile39Scatter(s32, s32, s32);

extern u8 D_8033B631;
extern u8 D_8033B630;


extern u32 D_80139610;

extern s32 D_801416F0;

extern s32 D_803AAD88;
extern s32 D_803AAD8C;

extern f32 D_803AAD90;
extern f32 D_803AAD94;

extern s32 D_803B75AC;

extern u8 D_803B75A9;

extern u8 D_803B75A4;
extern u8 D_803B75A5;
extern u8 D_803B75A6;
extern u8 D_803B75A7;

extern s32 D_803C4D70;

extern f64 D_80074F10;
extern f32 D_80074F18;

int unitIsState1(struct CombatUnit *unit);

s32 musicStop();

f32 aiScoreUnitPathDistance();
extern f32 D_8007486C;

f32 randomFloatScaled(f32 arg0);
extern f32 D_80074720;

extern AudioTask *D_80125764;
extern u8 D_80152F90;

extern void *D_80152A10;
extern u8 D_801B4A28;

extern f32 historyDistanceThreshold;
extern f32 historyDefaultDistance;
extern f32 historyDistanceScale;
extern s32 viewDistance;

int cartDisableInterrupts(void);
int cartIssueCommand(int arg0, int arg1, int arg2, int arg3);

s32 soundPostPan(s32, s32);

extern s8 D_80327D2D;

extern s8 D_80327C10;

void aiScorePlayerOptions(struct ResetState *context);

extern s32 D_801C9188;
extern u8 *D_801C918C;
extern u8 D_801C9190[0xF8240];

struct Rule;
s32 aiSelectRuleAction(void *, struct Rule *);
extern s32 D_80136774;

s32 aiScoreRuleAgainstPairing();
extern s32 D_80135DDC;

extern s32 D_80135DB4;

void textDrawString(int * arg0, void * arg1);
#include "shared/bt_gfx.h"
extern Gfx *D_8037A174;
extern s32 D_80073DB0;

s32 meshTrianglesForCell(s32);
struct MeshCorner;
struct PolygonPoint;
void meshCellCentroid(const struct MeshCorner *cell, struct PolygonPoint *out);
extern s16 D_80135838;
extern s32 D_8013583C;
extern struct PolygonPoint D_80328450;

extern s32 D_80073D08;

extern s32 D_80073CF8;

extern s32 D_80073CEC;

extern s32 D_80073CDC;

extern s32 D_80073CC8;

extern s32 D_80073CBC;

extern s32 D_80073CA8;

extern s32 D_80073C9C;

extern s32 D_80073C94;

extern s32 D_80073C8C;

extern s32 D_801499F0;

extern s8 D_800731B0;
typedef struct Obj80137A3C {
    u8 unk_0[0x12];
    u16 unk12;
    u8 unk_14[0x4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Obj80137A3C;

void unitAwardKill(struct CombatUnit *unit);

void unitAwardKillPoints();

void aiUnitRunPathStep(struct CombatUnit *unit);

void aiFlagPlayer(s32 arg0);

void aiSetParameter(void *store, u32 key, f32 value);

struct TargetSelection;
void selectionSetNearestShot(struct TargetSelection *selection, s16 id);

void frameCallList0(Gfx *displayList);

s32 unitSelectionInit(void *, s16, u16, s32);

void spatialRecordRemove(s32);

f32 rangeFraction(s32 *r, s32 value);

extern void unitCancelValue1C(Unknown8009F34C *record, s32 enabled);

void sceneDrawModelIfSphereVisible(Scene *, s32, void *, void *, s32, s32, f32 *, f32);
extern f32 D_80071E90;

extern s32 D_80135E64;

extern s32 D_80135F84;

extern s32 D_80136078;

extern s32 D_801360E8;

extern s32 D_80136164;

extern s32 D_801361CC;

extern s32 D_8013624C;

extern s32 D_80136280;

extern s32 D_801362A8;

extern s32 D_801363E0;

extern s32 D_80136424;

extern s32 D_80136458;

extern s32 D_80136480;

extern s32 D_801364E8;

extern s32 D_8013652C;

extern s32 D_80136560;

extern s32 D_801366A8;

extern s32 D_801366DC;

extern s32 D_80136930;

extern s32 D_80136A90;

extern s32 D_80136B00;

extern s32 D_80136C18;

extern s32 D_80136D78;

extern s32 D_80136ED8;

extern s32 D_80137038;

extern s32 D_801370E8;

extern s32 D_801371D0;

extern s32 D_80137210;

extern s32 D_80137248;

extern s32 D_8013728C;

extern s32 D_80137310;

extern s32 D_80137354;

extern s32 D_80137398;

extern s32 D_8013741C;

extern s32 D_80137460;

extern s32 D_801374A4;

extern s32 D_80137518;

extern s32 D_8013755C;

extern s32 D_801375A0;

extern s32 D_80137614;

extern s32 D_80137648;

extern s32 D_80137670;

int effectKind15Update(EffectKind15 *node);

int audioLoadBanksAndSequenceBuffer();
void audioAllocateFrames(void);
void audioDrainQueues(void);
void audioInitDriver(s32 input);
void audioInitSoundPlayer(void);
s32 audioInitBlockPool();
extern s32 D_80125768;
extern s32 D_8012576C;
extern s32 D_80125770;
extern s32 D_80152A38;

extern void menuLoadBundleForDigit(void);
extern s32 D_80134010[];
extern u8 D_80135773;
extern s32 D_80327EE8;
extern s32 D_80327EF0;

extern void soundPlaySlot26(void);
extern void soundSlot26Volume4AAA(void);
extern void soundSlot26Volume6200(void);
extern void passwordApplyProgress(void);
extern u8 D_80135680[];
extern u8 D_8013568C[];
extern s32 D_80327614;
extern s32 D_80328420;
extern s32 D_80328424;
extern s32 D_80328428;
extern u8 D_8032842F[];
extern u8 D_80328430[];
extern u8 D_80328439;
extern u8 D_8032843A;
extern s32 D_80328440;
s32 menuHandleCodeEntryInput(void);

extern s32 D_80125790;
extern s32 D_80134E60;
extern u8 D_80134E64;
extern u8 D_80134E65;
extern u8 D_80134E66;
extern u8 D_80134E67;
extern u8 D_80134E69;
s32 menuHandleSettingsInput(void);

const char *levelGetName(u32 level);

extern void textDrawGlyph(void *context, s32 ch);
extern u8 *D_803AAD98;
extern s32 D_803B75A0;
void textDrawLinesCentered(void *context, u8 *text, s32 lineCount, s32 lineHeight, s32 left, s32 right);

void fontInitTable(u8 font);
extern s32 arithDecompressBlock(u32 sourceSize, u8 *source, u32 destinationSize, u8 *destination);
extern s8 D_80132EF0;
extern u8 *D_803275F4;
extern u64 D_80327E58;
extern s32 D_80327E60;
extern u8 D_80327EB1;
extern u8 D_80327EB2;
extern u8 D_803DA800[];
extern u8 D_B0596EA0[];
extern u8 D_B05A1110[];
void creditsScreenLoadImage(void);

extern f32 sinf(f32);
extern f32 cosf(f32);
extern f32 D_80126700;
void matrixFromEulerRadians(f32 m[4][4], f32 *angles);

extern f32 D_800730BC;
extern f32 D_80126704;
void matrixSetAxisAngle(f32 m[4][4], f32 x, f32 y, f32 z, f32 degrees);

extern u8 D_803B75A8;
void textDrawLinesLeft(void *context, u8 *text, s32 lineCount, s32 lineHeight, s32 maxChars);

extern f32 D_800749E0;
extern f32 D_800749E4;
extern s32 D_8033B5F4;
extern DemoHeader D_8033B600;
extern u8 *D_8033B618;
extern f32 (*D_8033B61C)[3];
void modeAnimFrameMatrix(f32 out[4][4], s32 offset);

extern u8 D_801260A0[4];
extern u8 D_801260A4[4];
void playerOrderShuffle(void);

extern u8 D_801352B0[];
extern s32 D_8013566C;
extern s32 D_80135674;
extern s32 D_80328410;
s32 menuHandleIndexInput(void);

extern u16 D_80132298;
extern void *D_8013229C[];
extern u16 D_801322BC;
extern void *D_801322C0[];
extern u16 D_801322CC;
extern void *D_801322D0[];
extern u16 D_801322F0;
extern void *D_801322F4[];

extern void effectKind23Spawn(f32 *origin, f32 *position, s32 arg2, s32 arg3, u8 byte0, u8 byte1, u8 byte2);
extern f32 D_80074DE0;
extern f32 D_80074DE4;
void effectSpawnSparkBurst(f32 *origin, u8 byte0, u8 byte1, u8 byte2);

extern u8 D_80134E68;
s32 effectKindRandomize(s32 kind);

extern s32 formatString(char *out, const char *format, ...);
extern void textDrawDigitAware(void **displayList, char *text);
extern char D_80073D14[];
extern char D_80073D18[];
void menuDrawTimeLineA(s32 ticks);

void menuDrawTimeLineB(s32 ticks);

extern void cartInstallExceptionVector(void);
extern void cartWriteWord(u32 addr, s32 value);
extern u32 D_80000318;
extern u32 D_80125558;
extern u32 D_80125568;
extern u8 D_80147370;
extern u8 D_80147372;
void cartProbeMemorySize(void);

s32 cartWriteViaCommand(s32 port, u32 source, u32 length);

extern void sceneAddModelPartDrawItem(Scene *level, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 index);
void sceneSpawnForMaskedPlayers(Scene *level, s32 arg1, void *arg2, s32 arg3, s32 arg4, u8 mask);

extern s32 D_802DF580[];
extern s32 D_802DF590[];
extern s32 D_802DF5A0[];

extern void depthSamplesWriteRect(s32 value0, s32 value1, s32 value2, s32 value3, s32 arg4, s32 arg5, s32 key);
void keyLookupThenStore(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 key);

extern void soundPostType01(void *sound);
extern s16 D_801B4A58[];

extern s32 depthSamplesTestSpan(s32 value0, s32 value1, s32 value2, s32 value3, s32 arg4, s32 key);
s32 lookupAndResolveEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 key);

void cartWriteByte(u32 address, u8 value);

void soundStopAllSlots(void);

extern s16 D_802D5A36;
s32 sceneTableEntryResolve(void);

void matrixScaleRotationPart(f32 src[4][4], f32 dst[4][4], f32 scale);

void aiFlagAllPlayers(void);

extern f32 D_800710F0;
void gameTimersInit(void);

extern s32 D_80134FC0[];
s32 rangeTableFind(s32 value, s32 arg1, s32 arg2, s32 *exact, s32 *offset);

u16 meshPreviousCorner(u16 index);

void soundPlayForKind(u32 kind);

extern char D_80073D9C[];
void menuDrawNumber(s32 value);
void menuDrawLabel800D3CD4(void);

u8 *scratchPoolAlloc(s32 size);

extern f32 D_80074478;
extern f32 D_8007447C;
void rangeSeparate(f32 *source, f32 *target);

extern s32 D_80150398;
extern u8 D_80152F80;
extern AudioDmaLists D_80152F84;
extern u8 *D_80152F88;
extern u32 audioDmaGetBuffer(u32 address, u32 length);
void *audioDriverStateInit(u8 **state);

s32 angleSignedDelta(s32 from, s32 to);

s32 gameModeIsRaceKind(void);

s32 soundPlayerSelectAndCheck(s16 value);

s32 angleIsBefore(u16 angle, u16 reference);

extern u8 D_80135820;
u32 counterNextId(void);

f32 *tableEntryOrNull8033B61C(s32 index);

void counterSlotUpdate(u8 *workspace, u16 index, s32 arg2, u16 increment);

extern u8 D_802DF5D0[];
void controllerSendWakeMessage(void);

extern void *D_8033B610[];
void *tableEntryOrNull8033B610(s32 index);

extern s16 D_801B4A96[];
void audioSlotsEnableAll(void);

extern u8 D_80125D50[];
void *controllerGetPreset(s32 index);

extern u8 D_801262D8[];
void *tableEntry72Get(s32 index);

extern s32 D_80126714;
extern s32 D_80134E54;
extern s32 D_80134E58;
extern u8 D_80134E74;
s32 menuHandleOptionsInput(void);

extern void cartCopyCartImage(void);
extern u32 D_801471C8;
void cartCommandServerLoop(void);

extern void menuValuesReset800B9C80(void);
extern void menuValuesReset800BD1F0(void);
extern void menuValuesReset800C0880(void);
extern void value80327E50Clear(void);
extern s32 gameStartStageFromMode(s32 mode);
extern s8 D_801B4AE0;
extern s32 D_80327B4C;
s32 gameRunStateUntilResolved(s32 state);

void musicSelectForScreen(u32 id);

extern void schedulerHandleRetrace(void *scheduler);
extern void schedulerHandleTaskDone(void *scheduler);
extern void schedulerRequestGraphics(void *scheduler);
struct Scheduler;
void schedulerMessageLoop(struct Scheduler *scheduler);

s32 controllerSystemRescan(void);
void audioSlotsEnableAll(void);
u16 *frameSubmitFramebuffer(void);
void flag802E17D0WaitClear(void);
void cartDelay(s32 count);
extern void recordResetState1E8(Unknown8007902C *record);
void cartWriteByte(u32 address, u8 value);
void soundStopAllSlots(void);
s32 gameRunScreenStateMachine(s32 mode);
struct AiUnitContext;
int aiOpCopyValue20ToPlayer(struct AiUnitContext *context);

extern s8 D_8012579D;

extern void soundPostVolume(void *sound, s16 volume);

extern s32 D_801C9174;

extern s16 viewDistanceLimit(void);

u16 headingFromTo(f32 *from, f32 *to);

extern f32 D_8007488C;
extern f32 D_80074890;

s32 aiOpPushParam5(void *context);

void modeSelectDefaultValue(void);

f32 randomFloatAveraged(void);

extern f32 D_80074F50;
extern f32 D_80139620[];

extern f32 D_80074F54;

extern u8 D_80327C12;
extern u64 D_80327BC8;
extern u64 D_80327BD0;
extern u64 D_80327BD8;
extern u8 D_80327BE0;
extern s32 D_80327BE4;
extern u8 D_80327C11;
extern u8 D_80132F00[];
extern u8 D_80132F4C[];
extern u8 D_80132F80[];
extern u8 D_801330C4[];
extern u8 D_801330E4[];
extern u8 D_80133100[];
extern u8 D_80133220[];
extern u8 D_801332FC[];
extern u8 D_80133360[];
void legalScreenOverlayDraw(Gfx **list);

extern u8 D_80327D41;
extern u8 D_80327D42;
extern u64 D_80327D48;
extern u64 D_80327D50;
extern u64 D_80327D58;
extern u8 D_80327D60;
extern s32 D_80327D64;
extern u8 D_80133C38[];
extern u8 D_80133CAC[];
void creditsScreenOverlayDraw(Gfx **list);

extern u64 D_803277A0;
extern s32 D_803277D0;
extern s32 D_803277D4;
extern s32 D_803277D8;
extern u64 D_803278C0;
extern s32 D_803278C8;
extern s32 D_803278CC;
extern s32 D_803278D0;
extern s32 D_803278D4;
extern u64 D_80327A30;
extern u64 D_80327A40;
extern u64 D_80327A48;
extern u8 D_80327A54;
extern u8 D_80327B44;
extern u8 D_801324CC[];
extern u8 D_8013250C[];
extern u8 D_8013259C[];
extern u8 D_801327EC[];
extern u8 D_8013281C[];
extern u8 D_8013285C[];
extern u8 D_801328D8[];
extern u8 D_8013297C[];
extern u8 D_80132AC8[];
extern u8 D_80132B04[];
extern u8 D_80132BB0[];
extern u8 D_80132C30[];
void introScreenOverlayDraw(Gfx **list);

extern u8 D_80327C34;
extern u8 D_80327C35;
extern u64 D_80327C38;
extern u64 D_80327C40;
extern u64 D_80327C48;
extern u8 D_80327C50;
extern s32 D_80327C54;
extern u8 D_801334C0[];
extern u8 D_80133538[];
extern u8 D_80133594[];
extern u8 D_801335E8[];
void warningScreenOverlayDraw(Gfx **list);

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_800e5328.h"
#include "shared/bt_span_1000_code_800e21e4.h"
extern void areaBoxInit(AreaBox *box, s32 x, s32 y, s32 minA, s32 maxA, s32 minB, s32 maxB, u16 flags);
extern f32 D_80072120;
extern f32 D_80072124;
extern f32 D_80072128;
extern f32 D_8007212C;
extern f32 D_80072130;
extern f32 D_80072134;
extern f32 D_80072138;
extern f32 D_8007213C;
extern f32 D_80072140;
extern f32 D_80072144;
extern f32 D_80072148;
void areaBoxInitForShape(f32 x, f32 y, u16 flags, u32 shape, AreaBox *box, f32 scale);

extern f32 D_8007443C;
extern f32 D_80074440;
extern f32 D_80074444;
extern f32 D_80074448;
f32 pointDistanceApprox(f32 *a, f32 *b);

void matrixRotateVector(EffectMatrix16 *matrix, Vec3f *v, Vec3f *out);

extern s32 D_802DF560[];
s32 controllerCheckAllStillPresent(void);
void controllerRefreshPresence(void);

void matrixScaleRows(f32 matrix[4][4], f32 x, f32 y, f32 z);

void meshDisableKinds9To14(void);

extern f64 D_80074D20;
void effectTickSoundTimer(EffectKind0C *effect, s32 *state);

void frameOverlaySetPrimColor(u8 color[4]);

void frameSetOverlayEnvColor(u8 color[4]);

extern void textDrawNumberDigits(void **displayList, s64 value);
void menuDrawValueWhite46(s32 value);

void effectKind04ReleaseByOwner(void *);
void sequenceEffectAdvanceStepFlagged(SequenceEffect *effect);

extern f32 D_800730B0;
void matrixIdentity(f32 matrix[4][4]);

extern s8 D_80327E31;
s32 menuReadConfirmButtons(void);

void frameSetTextureShift(s32 arg0, s32 arg1);

extern f32 D_800730CC;
void matrixRotateYByAngle(f32 src[4][4], f32 dst[4][4], u16 angle);

extern s32 D_801C9178;
extern int playerBuildPerspectiveMatrices(s32);
extern void playerDepthTablesReset(void);
extern s32 sceneCollectUniqueIds(s32 *, s32);
extern void depthSamplesClipRectWrite(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 depthSamplesClipRectTestFlipped(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sceneAddBillboardPartDrawItem(Scene *, s32, void *, void *, s32, s32, s32, s32);

extern f32 D_800730D0;

s32 sceneViewQuadIsCulled(f32 (*points)[2], s32 count, SceneView *view);

extern BitStrideEntry D_8013578C[];
u32 bitsXorStrideTable(u32 value);

extern f64 D_80072020;
extern f64 D_80072028;
s32 sceneViewSphereIsCulled(f32 x, f32 y, f32 r, SceneView *c);

void listNodeUnlink(ListNode *node);

s32 aiOpSetObjective1(struct ResetState *context);

extern f32 D_80126038[];
extern f32 D_80072C80;
s32 areaIsClearAt(f32 x, f32 y, s32 sizeIndex);

void gfxRelocateVertexCommands(Gfx *list, s32 count, s32 offset);

extern s16 D_80125800;
extern u8 D_80125802;
extern Gfx D_801C2F40[2][0x400];
Gfx *gfxCopyListWithBranch(Gfx *src, s32 count, Gfx *next);

void gfxRelocateTextureCommands(Gfx *commands, s32 count, s32 offset);

extern void textDrawGlyphDigit(void **displayList, u8 ch);

extern s32 D_8032843C;
void textEntryReset(void);

extern f32 D_8007442C;
extern f32 D_80074430;
extern f32 D_80074434;
extern f32 D_80074438;

extern void sceneDrawRectEdgesForView(s32 x0, s32 z0, s32 x1, s32 z1, s32 arg4, s32 arg5, s32 key);
extern s32 depthSamplesClipRectTest(s32 x0, s32 z0, s32 x1, s32 z1, s32 mode, s32 view);

extern s32 D_80125710;

extern S *gameGetCurrentState(void);
extern s16 D_80125A30[];

extern u32 D_803282A8[][17];
extern u8 D_803282A0[];
extern u8 D_803283B8[];
extern s32 D_80135034[];
void menuAssignSlotValueSwap(s32 player, s32 n, u32 value);

s32 rowSectionForIndex(s32 row, s32 count1, s32 count2, s32 count3, s32 count4, s32 *isFirst, s32 *offset);

extern f32 D_800730C4;
void matrixViewFromModel(f32 src[4][4], f32 view[4][4], f32 eye[3], f32 at[3]);

extern s32 D_80141050;
extern f32 D_80074F78;
extern f32 D_80074F7C;
extern f32 D_80074F80;
extern f32 D_80074F84;
extern f32 D_8035BC68;
extern f32 D_8035BC6C;
extern u8 D_8035BC70;
extern u8 D_8035BC71;
extern s16 D_8035BC72;
extern u8 D_8035BC74;
extern u8 D_8035BC75;
extern s16 D_8035BC76;
extern s16 D_8035BC78;
extern s32 D_8035BC80[4][4];
extern u16 D_8035BCC4;
extern void perspectiveBuildMatrix(void *m, u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far,
                          f32 scale);
void demoCameraInit(void);

s32 segmentIntersectDelta(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *delta, struct PolygonPoint *hit);

void frameBeginVertexBatch(void);

typedef struct FrameVertexSource {
    u16 s;
    u16 t;
    f32 x;
    f32 y;
    f32 z;
} FrameVertexSource;
void frameAddVertexArray(u16 count, FrameVertexSource *source);

extern f32 D_800714A0;
extern f32 D_800714A4;
extern f32 D_800714A8;
s32 polygonPointDistanceClass(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode);

s32 segmentIntersectPoint(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *hit);

s32 polygonCrossIsNegative(struct PolygonPoint *a, struct PolygonPoint *origin, struct PolygonPoint *c);

extern void frameEmitVertexLoadOverlay(void);
extern void frameAddVertexXYZ(f32 x, f32 y, f32 z);
extern void frameSetViewportScale(f32 scaleX, f32 scaleY);
extern f32 D_8007558C;
extern u16 D_80142CC0;
void frameEmitQuad(s32 unused, f32 (*v)[3]);

/**
 * Queue the parts of a model for the views its mask selects.
 *
 * @behavior Walk the scene views chosen by the mask and queue the model parts of each one for drawing.
 */
extern void sceneQueueModelPartsForViews(void *table, s32 model, s32 view, s32 fixed, s32 layer, s32 frame,
                                         s32 source, s32 count, s32 mask);
/**
 * Queue model parts for every view with the default view mask.
 *
 * @behavior Forward the arguments to sceneQueueModelPartsForViews with the mask 0xF.
 */
void tableInsertDefaultLimit(void *table, s32 model, s32 view, s32 fixed, s32 layer, s32 frame, s32 source,
                             s32 count);

extern Quad2f D_80071E64;
void quadOffsetFromOrigin(struct PolygonPoint *origin, struct PolygonPoint *out);


u32 bitsXorStrideTableInverse(u32 value);

s32 passwordDecodeFields(unsigned char *code, s32 *level, s32 *stage, s32 *score, s32 *lives, s32 *mode);

extern char D_80071560[];
extern char D_80071564[];
char *formatZeroPadded(s32 value, s32 digits, char *out);

extern u8 D_802DF360[];
extern void *D_802DF380[];
extern OSContStatus D_802DF390[4];
extern OSPfs D_802DF3A0[4];
extern s32 D_802DF550[4];
extern u8 D_802DF5B0[];
extern void *D_802DF5C8[];
extern void *D_802DF5E8[];
extern u8 D_802DF5F0[];
extern void *D_802E17A0;
extern s32 D_8000030C;
extern s32 pakInitRumble(void *queue, OSPfs *pfs, s32 channel);
extern s32 pakInitSystem(void *queue, OSPfs *pfs, s32 channel);
extern void controllerPollReadData(void *arg);
s32 controllerSystemInit(void);


extern f32 D_80071100;

void gameSettingsMerge(GameSettings *src, GameSettings *dst);

extern u8 D_B049DCD0[];
extern u8 D_B04AC150[];
void screenLoadImage1(void);

extern u8 D_B049C740[];
extern s32 D_80327F40;
extern u8 D_80327F44;
void screenLoadImage2(void);

extern u8 D_B04AD7E0[];
void screenLoadImage6(void);

extern void effectSpawnKind26(Unknown800ED8C0 *position, s32 variant);
extern void effectSpawnSpinBurst(f32 *position, s32 arg1);
extern void effectBroadcastRadius(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner);
void soundPlayEffectByNearestPlayerDistance(s32, f32, f32, f32);
s32 pickupEffectSpawn(struct PolygonPoint *, s32, s32, s32);
s32 effectSpawnShot(u32, f32 *, u16, s8, s32, u8);
struct PlayerRecord;
void playerSetTwoLineMessage(struct PlayerRecord *, char *, char *, f32);
void playerAddScoreById(u16, s32);
void playerAdjustTeamCounter(u16, s32);
s32 playerSumValues22And208(void);
void effectNodeCancel(EffectKind15 *, f32, f32, s32);
struct CombatUnit;
void unitStopAndIdle(struct CombatUnit *);
extern s32 soundSetVolumeByNearestPlayer(s32 soundId, f32 x, f32 z);
void effectUpdateGrenade(GrenadeEffect *e, s32 *status);

s32 aiOpSetMode8(struct ResetState *context);
s32 aiOpSetMode3(struct ResetState *context);
s32 aiOpSetMode2(struct ResetState *context);
s32 aiOpSetSelectionFlag(struct ResetState *context);

s32 aiRuleSetModes832(struct ResetState *arg0);

extern EffectMatrix16 D_80071B6C;
extern f32 D_80071BAC;
extern f32 D_80071BB0;
extern void matrixRotateZByAngle(EffectMatrix16 *target, EffectMatrix16 *matrix, u16 angle);
EffectKind16 *effectSpawnKind16(Vec3f *pos, f32 speed, u16 angle, s8 arg3, u8 arg4, u16 arg5, u8 useLocalPoints,
                                   Vec3f *start, Vec3f *end, s32 arg9, s16 arg10);

extern f32 D_80075510;
extern f32 D_80075518;
extern u16 D_80142B70[];
EffectKind2B *effectSpawnKind2B(EffectKind2BParams *params);

extern u32 D_80142CD0;
s32 effectSpawnKind2D(EffectKind2DParams *params);

s32 effectSpawnKind0D(f32 *pos, s16 value18, s8 value1A, s16 value1C, s32 value20, s32 value24,
                         s32 value28, s32 value2C);

extern f32 D_8007438C;
EffectKind0A *effectSpawnKind0A(f32 *pos, s32 arg);

void effectKind2BTick(EffectKind2B *effect, s32 *result);

s32 aiOpSetObjective2(struct ResetState *context);

s32 aiOpPushParam4(struct ResetState *context);

s32 aiOpPushParam6(struct ResetState *context);

extern s32 tableSelectMode(u32 mode);
extern s16 D_80133FE0;
extern u32 D_80134058[];
extern u32 D_80134080[];
extern s32 D_80327EE4;

s32 aiOpSetSegmentToOrigin(struct ResetState *);
s32 aiOpSelectObjectiveFromCommand(struct ResetState *);
s32 aiOpSetTimerRange(struct ResetState *);
s32 aiOpClearUnitChildValue18(struct ResetState *);
s32 aiOpSetDeadline(struct ResetState *);
s32 aiSetThresholdBelowHealth(struct ResetState *);
s32 aiSetHealthThreshold(struct ResetState *);
s32 aiSetMaxHealthThreshold(struct ResetState *);
s32 aiSetStatusTicksByScore(struct ResetState *);
s32 aiOpSetUnitStatus(struct ResetState *);
extern s32 aiOpPushParam3AndRunB71C(Unknown800E26DCPart2 *context);
extern s32 aiOpPushParam1AndRunB764(Unknown800E26DCPart2 *context);
extern s32 aiRuleSetObjective255(Unknown800E26DCPart2 *context);

extern f32 D_800749A0;
extern f32 D_800749A4;
s32 aiRuleHealthThresholdWeights(struct ResetState *context);

extern s32 D_80142B50[4];
extern s32 D_80142B60[4];
extern s16 D_803B75B0[4][20][20];
extern s16 D_803B8230;
extern s32 D_803B8238;
extern s32 D_803B823C;
extern SpatialRecord D_803B8248[];
u8 spatialQuerySweep(QueryBox *body, s32 self, u16 mask, f32 *delta, f32 *out, s32 arg5, s32 arg6,
                     s32 *owner);

extern s32 D_803AAD80;
extern s32 D_803AAD84;
extern FontTable *D_803AAD9C;
extern u8 D_803AADA0[];
extern f32 D_80075420;
extern u8 D_B02C3E50[];
extern u8 D_B02CB230[];
extern u8 D_B02D2790[];

void textureLoadTileFromTable(u32 table, u16 index, s32 tile);

s32 aiRuleSelectObjectiveDeadline(struct ResetState *context);

s32 aiRuleResetSelectionPath(struct ResetState *context);

s32 aiRuleThresholdHealth05(struct ResetState *context);

s32 aiRuleFlagInvertedTimer(struct ResetState *context);

extern s32 D_803B8234;
extern s32 D_803B8240;
void spatialGridInit(s32 width, s32 height);

s32 aiOpPushParam1AndRunB840(struct ResetState *context);

s32 aiOpPushParam1AndRunC314(struct ResetState *context);

void unitPairingInit(UnitPairing *pair, u8 first, u8 second, u8 connected);


void menuDrawValueYellow3A(s32 value);

extern struct Rule D_80137730;
s32 aiRuleRoutine9A(struct ResetState *context);

extern struct Rule D_801377F8;
s32 aiRuleRoutine9B(struct ResetState *context);

extern struct Rule D_80135D80;
s32 aiOpSelectRuleStatusTicks(struct ResetState *context);

extern void frameInitTarget(void);
extern void flag802E17D0Set(void);
extern void legalScreenUpdateState(void);
extern void legalScreenDrawFrame(f32);
extern u8 inputReadHoldFlagsA(void);
extern void gameModeSet80137904(s32);
extern f32 D_80073440;
extern u8 D_80135770;
extern s32 D_803276D8;
extern s32 D_80327C20;
s32 legalScreenRun(void);

extern void screenLoad03Assets(void);
extern void screenDraw03Menu(f32);
extern u8 menuSelectionHandleInput(void);
extern f32 D_80073700;
extern f32 D_80073704;
extern s32 D_80134020[4];
extern s32 D_80134A80[];
s32 menuRunSelectionScreen(void);

extern void creditsScreenUpdateState(void);
extern void creditsScreenDrawFrame(f32);
extern f32 D_80073570;
extern s32 D_80327E40;
s32 creditsScreenRun(void);

extern void screenDraw09Menu(s32 index);
s32 screenRunLoop(void);

extern u8 D_801529D8;
void audioDmaBuffersReclaim(void);

extern u8 D_B03D16D0[];
extern u8 D_B03D6940[];
extern s32 D_801262C0[4];
extern s32 D_803283C8[4];
extern s32 D_803283D8[4];
extern s32 D_803283E8;
extern s32 D_803283F0[4];
extern s32 menuCountDistinctSlots(void);
void menuSetupPlayerSlotsA(void);

extern EffectScriptStep *D_80138F3C[];
void effectRunScript(ScriptedEffect *effect, s32 *status);

extern DemoEvent *D_8033B620;
s32 demoPlaybackTick(void);
extern s32 D_8033B624;
extern u8 D_B0319B30[];
extern u8 D_B0334630[];
extern u8 D_B0348DB0[];
extern u8 D_B0364100[];
extern u8 D_B03747F0[];
extern u8 D_B0380670[];
extern u8 D_B0383CC0[];
extern u8 D_B038BBE0[];
extern u8 D_B03A0820[];
extern u8 D_B03B9630[];
extern u8 D_B03C1550[];
s32 modeDataLoadFromRom(void);

extern void effectSpawnKind11(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 angleX, s32 angleY, s32 angleZ,
                              s32 arg7, s32 arg8, s32 arg9, f32 arg10, void *part, s32 arg12,
                              s32 arg13);
extern f32 D_80071CE8;

extern s16 D_802C13E2;
extern s16 D_802C13F4;
extern s16 D_802C13F6;
extern s16 D_802C3A28;
extern EffectKind D_802C3800[];
extern EffectSlot D_802C3A30[];
void effectDrawAllLists(void);

void effectListsRecycle(void);

extern s16 D_802C13E0;
void effectFreeListPush(EffectSlot *node);

extern s32 unitIsWithinStatusRange(void *member);

extern f32 aiEvaluateScore(struct ResetState *context, s32 key);

extern s32 D_80125C40;


extern s32 D_80125778;
void audioCheckFrameLength(AudioFrameInfo *frame);

extern s32 pakCheckIdPageB(OSPfs *pfs);

extern DrawGroup *D_801C0840[][32];
extern void frameLoadProjectionMain(void *view, u16 perspNorm);
extern void gfxAppendMatrixAddressList0(u32 address, s32 params);
extern void frameCopyCommands(u32 count, const Gfx *commands);
void drawLayerRenderGroups(s32 layer, ViewMatrix *views, u16 *perspNorms);

void effectSpawnDebrisBurst(Vec3f *position, s32 count, f32 scale, s32 arg3);

extern u64 *synthDriverBuildFrame(u64 *commandList, s32 *commandCount, u32 outputBuffer, s16 samples);
extern u64 D_8010E160[];
extern u64 D_8010E230[];
extern u8 D_8010F660[];
extern u8 D_80145AA0[];
extern s32 D_80152EE8;
extern u64 *D_80152EF0[2];
extern s32 D_801B4A40;
s32 audioBuildFrameTask(AudioFrameInfo *frame, AudioFrameInfo *previous);

extern f32 D_800746E8;
extern f32 D_800746EC;

extern f32 D_80074894;
extern f32 D_80074898;

extern void unitComputeHeadingErrors(struct CombatUnit *unit, f32 *point, s32 *bodyDelta, s32 *headDelta, s32 arg4);

void meshCornerEdgeVertices(u16 corner, struct PolygonPoint **start, struct PolygonPoint **end);

s32 meshCellCostClass(u16 id);

struct PolygonPoint *meshVertexById(u32 id);

void meshLoadQuadVertices(u16 *indices, struct PolygonPoint *out);

extern void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target);

extern void aiPairingEvaluate(void *pairing);
extern UnitPairing D_8033AAE8[];
extern u16 D_8033B448;
void aiResetUnitPairings(s32 arg0, s32 arg1);

void aiClearVisibleSlots(u8 *slots, CombatUnit *skip, AiGroup *group);

extern const char D_80072DE8[];
extern const char D_80072E08[];
extern const char D_80072E14[];

void unitSpawnDebrisByType(void *unit);
void viewConeSet(ViewCone *, f32, f32, f32, f32, f32, s32);
extern s32 unitTakeDamage(CombatUnit *unit, s32 amount, s32 entityId, s32 arg3);

extern int cameraRebuildViewMatrix(void *camera);

extern s16 D_802D5A5A;
extern s16 D_802D5A76;
extern s16 D_802D5A8E;
extern s16 D_802D5AC0;

extern void effectSpawnModelDebrisAt(s32 sound, f32 *position, s32, s32, s32, s32, s32);
extern void effectDetonateByKind(ShotEffect *, s32, s32, PositionReport *);
extern void effectDetonateSpawnDebris(ShotEffect *, s32, s32, s32);

extern char D_80072DFC[];

extern u8 D_8013589D;
extern u8 D_8013589E;
extern u8 D_8013589F;

extern void effectGateHandleEvent(EffectKind21 *effect, void *sender, void *input, void *output);
extern void effectGateHandleHitA(EffectKind21 *effect, void *sender, void *input, void *output);
extern void effectGateHandleHitB(EffectKind21 *effect, void *sender, void *input);

extern void modeFlagsClear(s32 index, s32 flags);

extern void aiUnitSelectGoal(CombatUnit *unit, void *command, f32 *point, s32 *flags, f32 *a, f32 *b);

extern f32 D_80074848;
extern f32 D_8007484C;

extern s32 integerSqrt(u32 value);

extern void spatialSampleMotionAt(s32 motion, s32 x, s32 z, u16 value);
extern void spatialRecordSetBounds(QueryRecord *record, s32 minZ, s32 maxZ, s32 minX, s32 maxX);
extern f32 D_80074E00;

extern f32 D_80074E04;
struct EffectKind17;
struct WallHit;
extern int effectWallHandleHit(struct EffectKind17 *wall, void *sender, struct WallHit *hit, void *output);

extern s16 D_8033AAE0;
extern s8 D_8033B44A;
extern s16 D_8033B44C;

extern AudioFrameInfo *D_801B4A48[3];
extern u8 D_801502F0[];

extern s32 pakReadReplyStatusA(OSPfs *pfs);

extern u32 D_801B4AA0;

extern void billboardGroupsRender(s32 bucket, void *matrices, u16 *indices);
extern void *memcpy(void *dest, const void *source, unsigned int size);
extern ViewMatrix D_auto_801C8F40[];
extern ViewMatrix D_801C9058[];
extern u16 D_801C9050[];

extern s32 effectSpawnKind1B(s32 arg0, s32 arg1, s32 arg2, u16 arg3, PointZX *from, PointZX *to, s32 arg6,
                          s32 arg7, s32 arg8);
extern s32 effectSpawnKind1DMarker(Unknown80090A0CPart1 *pos, s32 tag);

extern f32 D_800745D0;
extern f32 positionDistanceApprox(void *from, void *to);

extern void matrixMultiply4x4(f32 first[4][4], f32 second[4][4], f32 output[4][4]);
extern f32 matrixTransformPointProjected(void *matrix, void *in, void *out);
s32 playerProjectPointToScreen(f32 *point, f32 *screen, s32 index);

void viewportFillColor(u8 red, u8 green, u8 blue, u8 alpha, s32 viewport);

extern EffectMatrix16 D_80074B70;
extern EffectMatrix16 D_80074D28, D_auto_80074D68;
#endif

extern Gfx *D_803276D0;

u64 value801257A0Get(void);
