#ifndef SDK_OS_CALLS_H
#define SDK_OS_CALLS_H

#include <ultra64.h>

/* code_801121e0 */
void osInitialize(void);

/* code_801137f0 */
s32 pakReadReplyStatusB(OSPfs *pak);

void matrixUnpackFixed(f32 *values, u32 *packed);

/* code_80119380 */
void __osResetGlobalIntMask(u32 bits);

/* code_8011ba90 */
void __osSetGlobalIntMask(u32 mask);

/* code_8011cce0 */
OSTask *_VirtualToPhysicalTask(OSTask *source);

/* leo_resume */
void __osLeoResume(void);

/* pi_raw_io */
s32 osEPiRawReadIo(OSPiHandle *handle, u32 address, u32 *value);
s32 osEPiRawWriteIo(OSPiHandle *handle, u32 address, u32 value);

extern void slotClearD6D0(int *arg0);

#endif
