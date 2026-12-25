#include "sdk/device_state.h"

void osCreateThread(OSThread *thread, OSId id, void (*entry)(void *),
                    void *argument, void *stack, OSPri priority) {
    register u32 mask;
    u32 interrupts;

    thread->id = id;
    thread->priority = priority;
    thread->next = NULL;
    thread->queue = NULL;
    thread->context.pc = (u32)entry;
    thread->context.argument0 = (s32)argument;
    thread->context.stackPointer = (s64)(s32)stack - 16;
    thread->context.returnAddress = (s32)__osCleanupThread;
    interrupts = OS_IM_ALL;
    thread->context.sr = 0xFF03;
    thread->context.rcp = (interrupts & 0x3F0000) >> 16;
    thread->context.fpcsr = 0x01000800;
    thread->fp = 0;
    thread->state = OS_STATE_STOPPED;
    thread->flags = 0;

    mask = __osDisableInt();
    thread->tlnext = D_auto_801460FC;
    D_auto_801460FC = thread;
    __osRestoreInt(mask);
}
