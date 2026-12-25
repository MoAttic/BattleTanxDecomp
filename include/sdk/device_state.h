#ifndef SDK_DEVICE_STATE_H
#define SDK_DEVICE_STATE_H

#include <ultra64.h>
#include <PR/rcp.h>

typedef struct VideoContext {
    u16 state;
    u16 retraceCount;
    void *framebuffer;
    OSViMode *mode;
    u32 control;
    OSMesgQueue *queue;
    OSMesg message;
    u8 reserved18[8];
    u32 xScale;
    f32 yFactor;
    u16 yOffset;
    u16 reserved2A;
    u32 yScale;
} VideoContext;

typedef struct EventBinding {
    OSMesgQueue *queue;
    OSMesg message;
} EventBinding;

extern EventBinding D_auto_803C7540[];
extern u32 D_80000308;
extern OsTimer *D_80146110;
extern OSTime D_auto_803C7640;
extern u32 D_auto_803C7648;
extern u32 D_auto_803C764C;
extern u32 D_auto_803C7650;
extern OSTask D_auto_803C75E0;
extern u8 D_80145D60;
s32 __osAiDeviceBusy(void);
s32 __osSpSetPc(u32 address);
s32 __osSpRawStartDma(s32 direction, u32 address, void *buffer, u32 size);
void __osSetCompare(u32 count);
void __osSetTimerIntr(OSTime delay);
OSThread *__osPopThread(OSThread **queue);
void __osDispatchThread(void);
void __osEnqueueThread(OSThread **queue, OSThread *thread);
void __osDequeueThread(OSThread **queue, OSThread *thread);

extern VideoContext *D_auto_80146180;
extern VideoContext D_auto_80146120[2];
extern OSViMode D_801461B0;
extern OSViMode D_auto_80146200;
extern OSViMode D_auto_80146250;
void __osViSwapContext(void);
VideoContext *__osViGetCurrentContext(void);
void __osTimerServicesInit(void);
extern OSDevMgr D_auto_80146190;
extern OSThread D_auto_803C7660;
extern u8 D_auto_803C7810[OS_VIM_STACKSIZE];
extern OSMesgQueue D_auto_803C8810;
extern OSMesg D_auto_803C8828[5];
extern OSIoMesg D_auto_803C8840;
extern OSIoMesg D_auto_803C8858;
extern u16 D_auto_803C8870;
extern VideoContext *D_auto_80146184;
extern OSThread *D_801460F8;
extern OSThread *D_auto_801460FC;
void __osCleanupThread(void);
OSMesgQueue *osPiGetCmdQueue(void);
s32 osPiRawReadIo(u32 offset, u32 *value);
extern OSPiHandle D_auto_803C74A0;
extern OSPiHandle *D_auto_80145DDC;
extern u32 D_80145DB0;
extern s32 D_80145DF0;
extern s32 D_auto_80145E00;
extern OSMesgQueue D_803C7528;
extern OSMesgQueue D_803C75C8;
extern OSMesg D_auto_803C7520;
extern OSMesg D_auto_803C75C0;
extern OSThread *D_80146100;
extern OSThread D_auto_801460F0;
extern OSDevMgr D_auto_80145DC0;
extern OSPiHandle *piDomainHandles[2];
extern OSThread D_auto_803C62D0;
extern u8 D_auto_803C6480[OS_PIM_STACKSIZE];
extern OSMesgQueue D_auto_803C7480;
extern OSMesg D_auto_803C7498;
void __osPiCreateAccessQueue(void);
void __osDevMgrMain(void *argument);
s32 osPiRawStartDma(s32 direction, u32 offset, void *buffer, u32 size);

u32 __osDisableInt(void);
void __osRestoreInt(u32 mask);
void __osContGetInitData(u8 *pattern, OSContStatus *status);
s32 __osSpDeviceBusy(void);
s32 __osSiDeviceBusy(void);
void __osEnqueueAndYield(OSThread **queue);
#include "shared/bt_span_1000_code_8011d0d0.h"
u8 *byteCopyForward(u8 *destination, const u8 *source, u32 size);

extern OSPiHandle *D_803C6044;

s32 osEPiRawStartDma(OSPiHandle *handle, s32 direction, u32 offset, void *buffer, u32 size);

OSTime __osInsertTimer(OsTimer *timer);

void __osTimerInterrupt(void);

void __osViInit(void);

void viMgrMain(void *argument);

#endif
