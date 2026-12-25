#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>
#include "span_1000/code_800e9538.h"



s32 aiOpSelectRuleStatusTicks(struct ResetState *context)
{
    aiPushParam(context, 0.0f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    return aiSelectRuleAction(context, &D_80135D80);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 aiOpSetRailSpeed02(Unknown800E26DCPart2 *context)
{
    aiOpClearSelection(context);
    aiPushParam(context, 0.2f);
    aiSetRailSpeed(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"

void aiOpSelectRule135DB4(s32 arg0) {
    aiScoreRuleAgainstPairing();
    aiSelectRuleAction(arg0, &D_80135DB4);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiOpSetRailSpeedDefault(s32 arg0) {
    aiOpApplyLookupAlt(arg0);
    aiSetRailSpeed(arg0);
    return -1;
}

void aiOpSelectRule135DDC(s32 arg0) {
    aiScoreRuleAgainstPairing();
    aiSelectRuleAction(arg0, &D_80135DDC);
}

s32 aiOpPushParam4(struct ResetState *context)
{
    aiPushParam(context, 4.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiRuleRunContextRoutineA(struct ResetState *context) {
    aiOpRunContextRoutine(context);
    return -1;
}

void aiSelectRule80135E64(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80135E64);
}

void aiSelectRule80135F84(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80135F84);
}

s32 aiRuleHealthThresholdWeights(struct ResetState *context)
{
    f32 weight0;
    f32 weight1;

    weight0 = D_800749A0;
    weight1 = D_800749A4;
    aiPushParam(context, weight0);
    aiPushParam(context, weight1);
    aiSetHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, weight0);
    aiPushParam(context, weight1);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}

s32 aiRuleMaxHealthThreshold(Unknown800E26DCPart2 *context)
{
    f32 weight0;

    weight0 = D_800749A8;
    aiPushParam(context, weight0);
    aiSetMaxHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, weight0);
    aiPushParam(context, 0.5f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
s32 aiRuleMaxHealthThresholdZero(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 0.0f);
    aiSetMaxHealthThreshold(context);
    aiResetParamStack(context);
    aiPushParam(context, 0.1f);
    aiPushParam(context, 0.25f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
#include "span_1000/code_800e9538.h"
#include "game/sys_80076000.h"



s32 aiRuleThresholdHealth05(struct ResetState *context)
{
    aiSetThresholdBelowHealth(context);
    aiPushParam(context, 0.5f);
    aiPushParam(context, 0.9f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}

s32 aiRuleThresholdHealth075(Unknown800E26DCPart2 *context)
{
    aiSetThresholdBelowHealth(context);
    aiPushParam(context, 0.75f);
    aiPushParam(context, 0.9f);
    aiSetStatusTicksByScore(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"


s32 aiRuleCall69D4(s32 arg0) {
    aiOpApplyLookup(arg0);
    return -1;
}

void aiSelectRule80136078(s32 context) {
    aiSelectRuleAction(context, &D_80136078);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiRuleCall6B3CA(s32 arg0) {
    aiOpApplyLookupAlt(arg0);
    return -1;
}

void aiSelectRule801360E8(s32 context) {
    aiSelectRuleAction(context, &D_801360E8);
}

void aiSelectRule80136164(s32 context) {
    aiSelectRuleAction(context, &D_80136164);
}

s32 aiRuleResetSelectionPath(struct ResetState *context)
{
    aiPushParam(context, 0.5f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    aiPushParam(context, 1.0f);
    aiOpResetSelectionPath(context);
    aiResetParamStack(context);
    aiOpSetSegmentToOrigin(context);
    aiOpRunUnitRoutine(context);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule801361CC(s32 context) {
    aiSelectRuleAction(context, &D_801361CC);
}

#include "game/sys_80076000.h"


s32 aiRuleUnitCall99D90(s32 arg0) {
    aiOpUnitCall99D90(arg0);
    return -1;
}

void aiSelectRule8013624C(s32 context) {
    aiSelectRuleAction(context, &D_8013624C);
}

#include "game/sys_80076000.h"


s32 aiRuleClearSelection(s32 arg0) {
    aiOpClearSelection(arg0);
    return -1;
}

void aiSelectRule80136280(s32 context) {
    aiSelectRuleAction(context, &D_80136280);
}

#include "game/sys_80076000.h"


s32 aiRuleCall6B3CB(s32 arg0) {
    aiOpApplyLookupAlt(arg0);
    return -1;
}

void aiSelectRule801362A8(s32 context) {
    aiSelectRuleAction(context, &D_801362A8);
}

s32 aiRuleCopyValueToPlayer(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"


s32 aiRuleRunContextRoutineB(struct ResetState *context) {
    aiOpRunContextRoutine(context);
    return -1;
}

void aiRuleSelectObjective(struct ResetState *arg0) {
    aiOpClearSelection(arg0);
    aiOpSelectObjectiveForOwner(arg0);
    aiPushParam((Unknown800E9A00 *) arg0, 0.0f);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    aiSelectRuleAction(arg0, &D_auto_80136390);
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void aiSelectRule801363E0(s32 context) {
    aiSelectRuleAction(context, &D_801363E0);
}

s32 aiRuleSetModes832(struct ResetState *arg0) {
    aiOpSetMode8(arg0);
    aiOpSetMode3(arg0);
    aiOpSetMode2(arg0);
    aiOpSetSelectionFlag(arg0);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule80136424(s32 context) {
    aiSelectRuleAction(context, &D_80136424);
}

void aiSelectRule80136458(s32 context) {
    aiSelectRuleAction(context, &D_80136458);
}

#include "game/sys_80076000.h"


s32 aiOpSelectObjectiveAndRun(s32 arg0) {
    aiOpSelectObjectiveFromContext(arg0);
    aiOpRunUnitRoutine(arg0);
    return -1;
}

void aiSelectRule80136480(s32 context) {
    aiSelectRuleAction(context, &D_80136480);
}

#include "game/sys_80076000.h"


s32 aiOpResetPathFlagPlayerB3BC(s32 arg0) {
    aiOpResetSelectionPath(arg0);
    aiOpFlagPlayer(arg0);
    return -1;
}

void aiSelectRule801364E8(s32 context) {
    aiSelectRuleAction(context, &D_801364E8);
}

void aiSelectRule8013652C(s32 context) {
    aiSelectRuleAction(context, &D_8013652C);
}

#include "game/sys_80076000.h"


s32 aiOpClearParam1003ResetPathUpdate(s32 arg0) {
    aiOpClearParameter1003(arg0);
    aiOpResetSelectionPath(arg0);
    aiOpUpdateSelectionOffset18(arg0);
    return -1;
}

void aiSelectRule80136560(s32 context) {
    aiSelectRuleAction(context, &D_80136560);
}

s32 aiOpPushParam5(void *context)
{
    aiPushParam(context, 5.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "span_1000/code_800e9538.h"


s32 aiOpRunContextRoutineB4E4(struct ResetState *context) {
    aiOpRunContextRoutine(context);
    return -1;
}

s32 aiOpClearStatusTicksAndSelection(struct ResetState *arg0) {
    aiPushParam(arg0, 0);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    aiOpResetSelectionPath(arg0);
    aiOpClearSelectionFlag(arg0);
    return -1;
}

#include "game/mapped_data.h"

void aiOpSetUnitStatus100(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 100.0f);
    aiOpSetUnitStatus(arg0);
    aiResetParamStack(arg0);
    aiSelectRuleAction(arg0, &D_auto_80136658);
}

#include "game/sys_80076000.h"


s32 aiOpSelectObjectiveForOwnerB5A0(s32 arg0) {
    aiOpSelectObjectiveForOwner(arg0);
    return -1;
}

void aiSelectRule801366A8(s32 context) {
    aiSelectRuleAction(context, &D_801366A8);
}

s32 aiRuleSelectObjectiveFromCommand(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 0.5f);
    aiOpSetMode8(context);
    aiResetParamStack(context);
    aiOpSetMode2(context);
    aiOpSetSelectionFlag(context);
    aiOpSelectObjectiveFromCommand(context);
    return -1;
}
#include "game/sys_80076000.h"

void aiSelectRule801366DC(s32 context) {
    aiSelectRuleAction(context, &D_801366DC);
}

#include "game/sys_80076000.h"


s32 aiOpResetPathFlagPlayerB668(s32 arg0) {
    aiOpResetSelectionPath(arg0);
    aiOpFlagPlayer(arg0);
    return -1;
}

void aiOpFlagPlayerSelectRule136774(s32 arg0) {
    aiOpFlagPlayer(arg0);
    aiSelectRuleAction(arg0, &D_80136774);
}

s32 aiOpPushParam2AndRun(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 2.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}
s32 aiOpPushParam3AndRunB71C(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}
s32 aiOpPushParam1AndRunB764(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}
s32 aiRuleSetObjective255(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 255.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    aiOpFlagPlayer(context);
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void aiSelectRule80136930(s32 context) {
    aiSelectRuleAction(context, &D_80136930);
}

s32 aiOpPushParam1AndRunB840(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule80136A90(s32 context) {
    aiSelectRuleAction(context, &D_80136A90);
}

s32 aiOpPushParam3AndRunB8B0(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}
#include "game/sys_80076000.h"

void aiSelectRule80136B00(s32 context) {
    aiSelectRuleAction(context, &D_80136B00);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiOpSetObjective0(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetObjective(arg0);
    aiResetParamStack(arg0);
    aiOpFlagPlayer(arg0);
    return -1;
}

void aiSelectRule80136C18(s32 context) {
    aiSelectRuleAction(context, &D_80136C18);
}

s32 aiOpSetObjective1(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    aiOpFlagPlayer(context);
    return -1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void aiSelectRule80136D78(s32 context) {
    aiSelectRuleAction(context, &D_80136D78);
}

s32 aiOpSetObjective2(struct ResetState *context)
{
    aiPushParam(context, 2.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    aiOpFlagPlayer(context);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule80136ED8(s32 context) {
    aiSelectRuleAction(context, &D_80136ED8);
}

s32 aiOpSetObjective3(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 3.0f);
    aiSetObjective(context);
    aiResetParamStack(context);
    aiOpFlagPlayer(context);
    return -1;
}
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

void aiSelectRule80137038(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137038);
}

s32 aiRuleSelectObjectiveDeadline(struct ResetState *context)
{
    aiOpClearUnitChildValue18(context);
    aiPushParam(context, 0.0f);
    aiSetStatusTicks(context);
    aiResetParamStack(context);
    aiOpSelectObjectiveFromContext(context);
    aiOpRunUnitRoutine(context);
    aiPushParam(context, 0.39996f);
    aiOpSetDeadline(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule801370E8(s32 context) {
    aiSelectRuleAction(context, &D_801370E8);
}

#include "game/sys_80076000.h"
#include "game/ai_commands.h"
#include "span_1000/code_800e9538.h"

s32 aiOpClearDeadlineAndRun(s32 arg0) {
    aiClearDeadline(arg0);
    aiOpRunUnitRoutine4494(arg0);
    return -1;
}

              /* size 0x0 */

s32 aiOpDoNothingBBB4(void) {
    return -1;
}

s32 aiOpPushParam6(struct ResetState *context)
{
    aiPushParam(context, 6.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"


s32 aiOpRunContextRoutineBBFC(struct ResetState *context) {
    aiOpRunContextRoutine(context);
    return -1;
}

void aiSelectRule801371D0(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_801371D0);
}

void aiSelectRule80137210(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137210);
}

void aiSelectRule80137248(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137248);
}

void aiSelectRule8013728C(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_8013728C);
}

void aiSelectRule80137310(struct ResetState *arg0) {
    aiSelectRuleAction(arg0, &D_80137310);
}

#include "game/sys_80076000.h"


s32 aiOpCopyFlagInvertedBCE4(s32 arg0) {
    aiOpCopyFlagInverted(arg0);
    return -1;
}

void aiSelectRule80137354(s32 context) {
    aiSelectRuleAction(context, &D_80137354);
}

#include "game/sys_80076000.h"


s32 aiOpCopyFlagBD2C(s32 arg0) {
    aiOpCopyFlag(arg0);
    return -1;
}

void aiSelectRule80137398(s32 context) {
    aiSelectRuleAction(context, &D_80137398);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiOpSetRailSpeedZeroBD74(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetRailSpeed(arg0);
    aiResetParamStack(arg0);
    return -1;
}

void aiSelectRule8013741C(s32 context) {
    aiSelectRuleAction(context, &D_8013741C);
}

#include "game/sys_80076000.h"


s32 aiOpCopyFlagInvertedBDDC(s32 arg0) {
    aiOpCopyFlagInverted(arg0);
    return -1;
}

void aiSelectRule80137460(s32 context) {
    aiSelectRuleAction(context, &D_80137460);
}

#include "game/sys_80076000.h"


s32 aiOpCopyFlagBE24(s32 arg0) {
    aiOpCopyFlag(arg0);
    return -1;
}

void aiSelectRule801374A4(s32 context) {
    aiSelectRuleAction(context, &D_801374A4);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiOpSetRailSpeedZeroBE6C(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetRailSpeed(arg0);
    aiResetParamStack(arg0);
    return -1;
}

void aiSelectRule80137518(s32 context) {
    aiSelectRuleAction(context, &D_80137518);
}

s32 aiRuleFlagInvertedTimer(struct ResetState *context)
{
    aiOpCopyFlagInverted(context);
    aiPushParam(context, 2.0f);
    aiPushParam(context, 10.0f);
    aiOpSetTimerRange(context);
    aiResetParamStack(context);
    return -1;
}

#include "game/sys_80076000.h"

void aiSelectRule8013755C(s32 context) {
    aiSelectRuleAction(context, &D_8013755C);
}

s32 aiRuleFlagTimer(Unknown800E26DCPart2 *context)
{
    aiOpCopyFlag(context);
    aiPushParam(context, 2.0f);
    aiPushParam(context, 10.0f);
    aiOpSetTimerRange(context);
    aiResetParamStack(context);
    return -1;
}
#include "game/sys_80076000.h"

void aiSelectRule801375A0(s32 context) {
    aiSelectRuleAction(context, &D_801375A0);
}

void aiSelectRule80137614(s32 context) {
    aiSelectRuleAction(context, &D_80137614);
}

#include "game/sys_80076000.h"


s32 aiOpClearSelectionBFF4(s32 arg0) {
    aiOpClearSelection(arg0);
    return -1;
}

void aiSelectRule80137648(s32 context) {
    aiSelectRuleAction(context, &D_80137648);
}

#include "game/sys_80076000.h"


s32 aiOpRunRoutine6B3C(s32 arg0) {
    aiOpApplyLookupAlt(arg0);
    return -1;
}

void aiSelectRule80137670(s32 context) {
    aiSelectRuleAction(context, &D_80137670);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"


s32 aiOpClearStatusTicksAndSelectionC084(s32 arg0) {
    aiPushParam(arg0, 0);
    aiSetStatusTicks(arg0);
    aiResetParamStack(arg0);
    aiOpResetSelectionPath(arg0);
    aiOpClearSelectionFlag(arg0);
    return -1;
}

void aiRuleRoutine8A(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 8.0f);
    aiOpCopyValue20ToPlayer(arg0);
    aiResetParamStack(arg0);
    aiOpRunContextRoutine(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137708);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"



s32 aiRuleRoutine9A(struct ResetState *context)
{
    aiPushParam(context, 9.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return aiSelectRuleAction(context, &D_80137730);
}

void aiRuleRoutine10A(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 10.0f);
    aiOpCopyValue20ToPlayer(arg0);
    aiResetParamStack(arg0);
    aiOpRunContextRoutine(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137758);
}

s32 aiOpPushParam1AndRunC1D0(Unknown800E26DCPart2 *context)
{
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}

void aiRuleRoutine8B(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 8.0f);
    aiOpCopyValue20ToPlayer(arg0);
    aiResetParamStack(arg0);
    aiOpRunContextRoutine(arg0);
    aiSelectRuleAction(arg0, &D_auto_801377D0);
}

#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"



s32 aiRuleRoutine9B(struct ResetState *context)
{
    aiPushParam(context, 9.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return aiSelectRuleAction(context, &D_801377F8);
}

void aiRuleRoutine10B(s32 arg0) {
    aiPushParam((Unknown800E9A00 *)arg0, 10.0f);
    aiOpCopyValue20ToPlayer(arg0);
    aiResetParamStack(arg0);
    aiOpRunContextRoutine(arg0);
    aiSelectRuleAction(arg0, &D_auto_80137820);
}

#include "span_1000/code_800e9538.h"
#include "game/sys_80076000.h"



s32 aiOpPushParam1AndRunC314(struct ResetState *context)
{
    aiPushParam(context, 1.0f);
    aiOpCopyValue20ToPlayer(context);
    aiResetParamStack(context);
    aiOpRunContextRoutine(context);
    return -1;
}

#include "game/sys_80076000.h"


s32 aiOpSelectObjectiveFromContextC35C(s32 arg0) {
    aiOpSelectObjectiveFromContext(arg0);
    return -1;
}

INCLUDE_ASM("span_1000", func_800EC37C);
#include "game/sys_80076000.h"


void gameModeSet80137904(s32 arg0) {
    D_80137904 = arg0;
}

s32 gameModeIsRaceKind(void) {
    s32 mode = D_80137904;
    if ((u32)(mode - 2) < 2 || (mode == 7 | mode == 11)) {
        return 1;
    }
    return 0;
}

#include "game/sys_80076000.h"
int gameModeIsActive(void) {
    u32 mode = D_80137904;

    if (mode < 11) {
        if (mode != 0) {
            return 1;
        }
    }
    return 0;
}
