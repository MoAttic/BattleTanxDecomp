#ifndef SDK_CONTROLLER_IO_H
#define SDK_CONTROLLER_IO_H

#include <ultra64.h>
#include "shared/bt_span_1000_code_8011bd50.h"

extern s32 D_auto_803C6050[][16];
extern s32 D_auto_803C6150[][16];
extern u8 D_auto_803C6250[];
extern u8 D_auto_803C6270[];
extern u8 D_803C4DC0;
extern u8 D_auto_803C4DC1;
extern s32 D_803C4D80[];
extern s32 D_auto_803C4DBC;
extern s32 D_auto_803C62CC;

typedef struct {
    u8 skip, tx, rx, command;
    u16 buttons;
    s8 x, y;
} ReadPacket;

typedef struct {
    u8 skip, tx, rx, command;
    u8 typeLow, typeHigh, status, end;
} StatusPacket;

typedef struct {
    u8 skip, tx, rx, command;
    u16 address;
    u8 data[32], crc;
} PakPacket;

extern s32 D_auto_803C6290[];
extern s32 D_auto_80145D70;
extern OSMesgQueue D_auto_803C4DE8;
extern OSMesg D_auto_803C4E00;

void __osSiCreateAccessQueue(void);
void __osPackRequestData(u8 command);
void __osPackReadData(void);
u8 __osContAddressCrc(u16 address);
void pakPackStatusRequest(u8 command);
void pakDecodeStatus(u8 *pattern, OSContStatus *status);
s32 pakCheckStatus(OSMesgQueue *queue, s32 channel);
s32 pakRepairDirectory(OSPfs *pak);
s32 pakVerifyId(OSPfs *pak);
s32 pakTransferInode(OSPfs *pak, u16 *inode, u8 direction, u8 bank);
s32 pakSumBytes(const u8 *bytes, s32 count);
s32 pakReadPage(OSMesgQueue *queue, s32 channel, u16 page, void *buffer);
s32 pakWritePage(OSMesgQueue *queue, s32 channel, u16 page, void *buffer, s32 force);
void pakPackWrite(s32 channel, u16 page, const u8 *source);
void pakPackRead(s32 channel, u16 page);

#endif
