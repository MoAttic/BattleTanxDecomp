#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "sdk/os_calls.h"
#include "sdk/system_data.h"

/**
 * Run the device manager thread of a PI, SI or other device.
 *
 * @behavior Receive device messages forever. Serve a transfer message by calling the raw dma or extended dma routine
 * of the manager, hand a timing message to the caller queue and reply on the access queue.
 */
void __osDevMgrMain(void *arg0) {
    void *sp44;
    void *sp40;
    void *sp3C;
    s32 sp38;
    void *sp34;
    s32 sp30;
    void *sp2C;
    void *sp28;
    s32 sp24;
    s32 temp_t1;
    u16 temp_t9_2;
    void *temp_t3;
    void *temp_t4;
    void *temp_t4_2;
    void *temp_t9;

    sp30 = 0;
    sp44 = NULL;
    sp38 = 0;
    sp34 = arg0;
loop_1:
    osRecvMesg((*(s32 *)((u8 *)(sp34) + 8)), &sp44, 1);
    temp_t9 = (*(void **)((u8 *)(sp44) + 0x14));
    if ((temp_t9 != NULL) && ((*(u8 *)((u8 *)(temp_t9) + 4)) == 2) && ((temp_t1 = (*(s32 *)((u8 *)(temp_t9) + 0x14)), (temp_t1 == 0)) || (temp_t1 == 1))) {
        temp_t4 = (*(void **)((u8 *)(sp44) + 0x14)) + 0x14;
        sp28 = temp_t4;
        sp2C = temp_t4 + ((*(u16 *)((u8 *)(temp_t4) + 6)) * 0x24) + 0x18;
        (*(s32 *)((u8 *)(temp_t4) + 8)) = -1;
        if ((*(u16 *)((u8 *)(sp28) + 4)) != 3) {
            (*(s32 *)((u8 *)(sp2C) + 4)) = (s32) ((*(s32 *)((u8 *)(sp2C) + 4)) - (*(s32 *)((u8 *)(sp2C) + 0xC)));
        }
        if (((*(u16 *)((u8 *)(sp28) + 4)) == 2) && ((*(s32 *)((u8 *)((*(void **)((u8 *)(sp44) + 0x14))) + 0x14)) == 0)) {
            sp30 = 1;
        } else {
            sp30 = 0;
        }
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0x10)), &sp3C, 1);
        __osResetGlobalIntMask(0x100401);
        osEPiRawWriteIo((*(void **)((u8 *)(sp44) + 0x14)), 0x05000510, (*(s32 *)((u8 *)(sp28) + 0x10)) | 0x80000000);
loop_12:
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0xC)), &sp40, 1);
        temp_t4_2 = (*(void **)((u8 *)(sp44) + 0x14)) + 0x14;
        sp28 = temp_t4_2;
        temp_t3 = temp_t4_2 + ((*(u16 *)((u8 *)(temp_t4_2) + 6)) * 0x24);
        sp2C = temp_t3 + 0x18;
        if ((*(s32 *)((u8 *)(temp_t3) + 0x18)) == 0x1D) {
            osEPiRawWriteIo((*(void **)((u8 *)(sp44) + 0x14)), 0x05000510, (*(s32 *)((u8 *)(temp_t4_2) + 0x10)) | 0x10000000);
            osEPiRawWriteIo((*(void **)((u8 *)(sp44) + 0x14)), 0x05000510, (*(s32 *)((u8 *)(sp28) + 0x10)));
            osEPiRawReadIo((*(void **)((u8 *)(sp44) + 0x14)), 0x05000508, &sp24);
            if (sp24 & 0x02000000) {
                osEPiRawWriteIo((*(void **)((u8 *)(sp44) + 0x14)), 0x05000510, (*(s32 *)((u8 *)(sp28) + 0x10)) | 0x01000000);
            }
            (*(s32 *)((u8 *)(sp2C) + 0)) = 4;
            D_A4600010 = 2;
            __osSetGlobalIntMask(0x100C01);
        }
        osSendMesg((*(s32 *)((u8 *)(sp44) + 4)), sp44, 0);
        if ((sp30 == 1) && ((*(s32 *)((u8 *)((*(void **)((u8 *)(sp44) + 0x14))) + 0x2C)) == 0)) {
            sp30 = 0;
            goto loop_12;
        }
        osSendMesg((*(s32 *)((u8 *)(sp34) + 0x10)), NULL, 0);
        if ((*(u16 *)((u8 *)((*(void **)((u8 *)(sp44) + 0x14))) + 0x1A)) == 1) {
            osYieldThread();
        }
        goto loop_1;
    }
    temp_t9_2 = (*(u16 *)((u8 *)(sp44) + 0));
    switch (temp_t9_2) {
    case 11:
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0x10)), &sp3C, 1);
        sp38 = ((OSDevMgr *)sp34)->dma(0, (*(s32 *)((u8 *)(sp44) + 0xC)), (*(s32 *)((u8 *)(sp44) + 8)), (*(s32 *)((u8 *)(sp44) + 0x10)));
        break;
    case 12:
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0x10)), &sp3C, 1);
        sp38 = ((OSDevMgr *)sp34)->dma(1, (*(s32 *)((u8 *)(sp44) + 0xC)), (*(s32 *)((u8 *)(sp44) + 8)), (*(s32 *)((u8 *)(sp44) + 0x10)));
        break;
    case 15:
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0x10)), &sp3C, 1);
        sp38 = ((OSDevMgr *)sp34)->edma((*(void **)((u8 *)(sp44) + 0x14)), 0, (*(s32 *)((u8 *)(sp44) + 0xC)), (*(s32 *)((u8 *)(sp44) + 8)), (*(s32 *)((u8 *)(sp44) + 0x10)));
        break;
    case 16:
        osRecvMesg((*(s32 *)((u8 *)(sp34) + 0x10)), &sp3C, 1);
        sp38 = ((OSDevMgr *)sp34)->edma((*(void **)((u8 *)(sp44) + 0x14)), 1, (*(s32 *)((u8 *)(sp44) + 0xC)), (*(s32 *)((u8 *)(sp44) + 8)), (*(s32 *)((u8 *)(sp44) + 0x10)));
        break;
    case 10:
        osSendMesg((*(s32 *)((u8 *)(sp44) + 4)), sp44, 0);
        sp38 = -1;
        break;
    default:
        sp38 = -1;
        break;
    }
    if (sp38 != 0) {
        goto loop_1;
    }
    osRecvMesg((*(s32 *)((u8 *)(sp34) + 0xC)), &sp40, 1);
    osSendMesg((*(s32 *)((u8 *)(sp44) + 4)), sp44, 0);
    osSendMesg((*(s32 *)((u8 *)(sp34) + 0x10)), NULL, 0);
    goto loop_1;
}
#else
INCLUDE_ASM("span_1000", __osDevMgrMain);
#endif
