#include "game/unit_actions.h"
#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800a8940.h"
#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_menu_render.h"
#include "span_1000/code_80077930.h"
#include "span_1000/code_80094704.h"




s32 controllerSystemInit(void) {
    u8 pattern;
    s32 i;
    s32 result;

    osCreateMesgQueue(D_802DF5B0, D_802DF5C8, 1);
    osCreateMesgQueue(D_802DF5D0, D_802DF5E8, 2);
    osCreateThread(D_802DF5F0, 5, controllerPollReadData, 0, &D_802E17A0, 0x10);
    osStartThread(D_802DF5F0);
    osCreateMesgQueue(D_802DF360, D_802DF380, 4);
    osSetEventMesg(5, D_802DF360, 1);
    if (D_8000030C != 0) {
        while (osGetTime() < 0x2000000) {
        }
    }
    osContInit(D_802DF360, &pattern, D_802DF390);
    bzero(D_802E17B8, 0x18);
    bzero(D_802E17D8, 0x18);
    for (i = 0; i < 4; i++) {
        D_802DF540[i] = -1;
        D_802DF560[i] = 1;
        D_802DF570[i] = 0;
        D_802DF550[i] = -1;
        D_802E17A8[i] = -1;
    }
    D_80126714 = 0;
    for (i = 0; i < 4; i++) {
        if (((pattern >> i) & 1) && !(D_802DF390[i].errno & 8) && (D_802DF390[i].type & 4)
            && (D_802DF390[i].type & 1)) {
            D_802E17A8[D_80126714] = i;
            if (D_802DF390[i].status & 1) {
                result = pakInitSystem(D_802DF360, &D_802DF3A0[i], i);
                if (result == 10) {
                    if (pakInitRumble(D_802DF360, &D_802DF3A0[i], i) == 0) {
                        D_802DF540[D_80126714] = i;
                    } else {
                        D_802DF550[D_80126714] = i;
                    }
                } else if (result != 11) {
                    D_802DF550[D_80126714] = i;
                }
            }
            D_80126714++;
        }
    }
    while (osRecvMesg(D_802DF360, 0, 0) == 0) {
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return D_80126714;
}

#ifdef NON_MATCHING
s32 pakReadReplyStatusB(OSPfs *);

void controllerPollReadData(void *arg) {
    OSPfs *var_s1;
    s32 *var_s0;
    s32 *var_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_s4;

loop_1:
    osRecvMesg((OSMesgQueue *) D_802DF5D0, &D_802E17A0, 1);
    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    var_s4 = 0;
    if (D_802E17D0 != 0) {
        osContStartReadData((OSMesgQueue *) D_802DF360);
        osRecvMesg((OSMesgQueue *) D_802DF360, NULL, 1);
        bcopy(D_802E17D8, D_802E17B8, 24);
        osContGetReadData((OSContPad *) D_802E17D8);
        D_802E17D0 = 0;
        var_s4 = 0;
    }
    var_s1 = D_802DF3A0;
    var_s0 = D_802DF5A0;
    var_s3 = D_802DF570;
    do {
        temp_v0 = *var_s3;
        if (temp_v0 != 0) {
            temp_v0_2 = temp_v0 - 1;
            *var_s3 = temp_v0_2;
            if (temp_v0_2 != 0) {
                temp_v0_3 = *var_s0;
                if (temp_v0_3 <= 0) {
                    temp_v0_4 = temp_v0_3 + 1;
                    *var_s0 = temp_v0_4;
                    if (temp_v0_4 == 0) {
                        pakReadReplyStatusB(var_s1);
                        *var_s0 = D_802DF580[var_s4];
                    }
                } else {
                    temp_v0_5 = temp_v0_3 - 1;
                    *var_s0 = temp_v0_5;
                    if (temp_v0_5 == 0) {
                        pakReadReplyStatusA(var_s1);
                        *var_s0 = D_802DF590[var_s4];
                    }
                }
            } else {
                pakReadReplyStatusA(var_s1);
            }
        }
        var_s1++;
        var_s0++;
        var_s4 += 1;
        var_s3++;
    } while (var_s4 < 4);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    goto loop_1;
}
#else
INCLUDE_ASM("span_1000", controllerPollReadData);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
void controllerSendWakeMessage(void)
{
    s32 message = 0;
    osSendMesg(D_802DF5D0, &message, 0);
}

#include "game/sys_80076000.h"


void flag802E17D0Set(void) {
    D_802E17D0 = 1;
}


void flag802E17D0WaitClear(void) {
    while (D_802E17D0) {
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a8940.h"
void rumbleStart(s32 slot, s32 value, s32 param, s32 period)
{
    s32 mappedSlot;
    mappedSlot = D_802DF540[slot];
    if (mappedSlot >= 0 && value80137900Get() == 0) {
        D_802DF580[mappedSlot] = (param = (param != 0) ? param : 1);
        D_802DF590[mappedSlot] = -((period > 0) ? period : 1);
        D_802DF5A0[mappedSlot] = -1;
        D_802DF570[mappedSlot] = value;
    }
}

#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"


void controllerMarkSlotConnected(s32 arg0) {
    s32 temp_s0;

    temp_s0 = D_802DF540[arg0];
    if ((temp_s0 >= 0) && (value80137900Get() == 0)) {
        D_802DF570[temp_s0] = 1;
    }
}

void controllerPakRefreshAll(void) {
    s32 i;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    for (i = 0; i < 4; i++) {
        if (D_802DF540[i] != -1) {
            D_802DF570[i] = 0;
            pakInitRumble(D_802DF360, &D_802DF3A0[i], i);
            pakReadReplyStatusA(&D_802DF3A0[i]);
        }
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
}

#include "shared/bt_span_1000_code_800a8940.h"
#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"
#include "span_1000/code_80094704.h"




s32 controllerSystemRescan(void)
{
    s32 i;
    s32 result;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    while (osRecvMesg(D_802DF360, 0, 0) == 0) {
    }
    osContStartQuery(D_802DF360);
    osRecvMesg(D_802DF360, 0, 1);
    osContGetQuery(D_802DF390);
    for (i = 0; i < 4; i++) {
        D_802DF540[i] = -1;
        D_802DF550[i] = -1;
        D_802E17A8[i] = -1;
    }
    D_80126714 = 0;
    for (i = 0; i < 4; i++) {
        if (!(D_802DF390[i].errno & 8) && (D_802DF390[i].type & 4) && (D_802DF390[i].type & 1)) {
            D_802E17A8[D_80126714] = i;
            if (D_802DF390[i].status & 1) {
                result = pakInitSystem(D_802DF360, &D_802DF3A0[i], i);
                if (result == 2) {
                    D_80126710 = result;
                }
                if (result == 10) {
                    if (pakInitRumble(D_802DF360, &D_802DF3A0[i], i) == 0) {
                        D_802DF540[D_80126714] = i;
                    } else {
                        D_802DF550[D_80126714] = i;
                    }
                } else if (result != 11) {
                    D_802DF550[D_80126714] = i;
                }
            }
            D_80126714++;
        }
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return D_80126714;
}

#include "game/sys_80076000.h"
s32 controllerCheckAllStillPresent(void)
{
    s32 stillPresent;
    s32 i;
    controllerSystemRescan();
    stillPresent = 1;
    for (i = 0; i < D_80134E58; i++) {
        if (D_802DF560[i] != 0 && D_802DF540[i] == -1) {
            stillPresent = 0;
            break;
        }
        D_802DF560[i] = D_802DF540[i] != -1;
    }
    return stillPresent;
}
void controllerRefreshPresence(void)
{
    s32 i;
    controllerSystemRescan();
    for (i = 0; i < D_80134E58; i++) {
        D_802DF560[i] = D_802DF540[i] != -1;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 controllerFirstConnectedIndex(void)
{
    s32 found;
    s32 i;

    found = 0;
    for (i = 0; i < D_80126714; i++) {
        if (D_802DF550[i] != -1) {
            found = D_802DF550[i] + 1;
            break;
        }
    }
    return found;
}
#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"

s32 controllerPakProbe(s32 channel)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = pakInitSystem(D_802DF360, &D_802DF3A0[channel], channel);
    if (status == 10 && pakInitRumble(D_802DF360, &D_802DF3A0[channel], channel) == 0) {
        status = 1;
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    if (status == 2) {
        D_80126710 = status;
    }
    return status;
}

void entryNameDecode(u8 *name, u8 *entry) {
    u8 ch;
    u8 out;

    while ((ch = *entry) != 0) {
        entry++;
        out = ' ';
        if (ch >= 0x42 && ch < 0x95) {
            out = '*';
        } else if (ch >= 0x10 && ch <= 0x42) {
            out = D_auto_80126724[ch];
        }
        *name++ = out;
    }
    *name = 0;
}
/**
 * Read the file states of one controller pak while holding the pak lock.
 *
 * @behavior Wait for the pak message queue, then read the state of each of the 16 directory slots into consecutive
 * 0x20 byte records, count the files found and blank the record of an empty slot. Stop at the first error and return
 * its code.
 */
s32 pakGetFileStateLocked(s32 arg0, void *arg1, s32 *arg2) {
    s32 var_s0;
    s32 var_s2;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    arg0 -= 1;
    var_s2 = 0;
    *arg2 = 0;
    for (; var_s2 < 0x10; var_s2++, arg1 += 0x20) {
        var_s0 = pakGetFileState(&D_802DF3A0[arg0], var_s2, arg1);
        if (var_s0 == 0) {
            *arg2 += 1;
        } else if (var_s0 == 5) {
            var_s0 = 0;
            *(s32 *)arg1 = 0;
            ((OsPfsState *)arg1)->game_name[0] = 0;
        } else {
            break;
        }
    }
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return var_s0;
}
s32 controllerPakFindFile(s32 channel, s32 *fileNumber) {
    s32 status;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    status = pakCreateFile(&D_802DF3A0[--channel], D_8012672C, D_80126730, D_80126718, &D_auto_80126728, 0x100, fileNumber);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return status;
}
s32 controllerPakFileOpA(s32 channel, Unknown800A979C *state)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = pakDeleteFile(&D_802DF3A0[channel], state->value08, state->value04, state->value0E,
                             state->value0A);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}
s32 controllerPakReadPageChecked(s32 channel, s32 fileNumber, s32 *page) {
    s32 status;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    status = pakTransferFileRange(&D_802DF3A0[--channel], fileNumber, 0, 0, 0x100, page);
    if ((status == 0) && (pagePayloadChecksum(page) != *page)) {
        status = -0x45;
    }
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return status;
}
s32 controllerPakWritePageVerified(s32 arg0, s32 arg1, s32 *arg2) {
    s32 checksum;
    s32 status;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    checksum = pagePayloadChecksum(arg2);
    *arg2 = checksum;
    status = pakTransferFileRange((arg0 * 0x68) + &D_auto_802DF338, arg1, 1, 0, 0x100, arg2);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    if (status == 0) {
        osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
        status = pakTransferFileRange(((arg0 - 1) * 0x68) + (&D_auto_802DF338 + 0x68), arg1, 0, 0, 0x100, arg2);
        if ((status == 0) && (pagePayloadChecksum(arg2) != *arg2)) {
            status = -0x45;
        }
        osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
        if (status == 0) {
            if (pagePayloadChecksum(arg2) != checksum) {
                status = -0x63;
            }
        }
    }
    return status;
}
#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"

s32 controllerStatusLocked(s32 channel)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = pakCheckIdPageB(&D_802DF3A0[channel]);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}

#include "game/ai_commands.h"

s32 pagePayloadChecksum(const u8 *page) {
    s32 sum = 0;
    s32 i;

    for (i = 4; i < 256; i++) {
        sum += page[i];
    }
    return sum;
}
s32 controllerPakFreeBytes(s32 channel, s32 *freeBytes)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = pakCountFreePages(&D_802DF3A0[channel], freeBytes);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}
INCLUDE_DATA("span_1000", D_800A9C14);
