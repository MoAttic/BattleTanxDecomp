#ifndef SDK_AUDIO_CALLS_H
#define SDK_AUDIO_CALLS_H

#include <ultra64.h>
#include "sdk/voice_start.h"
#include "sdk/voice_pool.h"

#include "sdk/audio_setup.h"

/* code_8011b4a0 */
f32 floatPowInt(s32 arg0);
void eventListRemoveMatching(void *arg0, s16 arg1);

/* code_8011b8b0 */
void audioPostEventType0B(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* code_8011b8f0 */
void audioPostEventType0F(unsigned char *arg0);

/* code_8011b920 */
void audioPostEventType0E(u8 *arg0, s32 arg1);

/* code_8011b960 */
void audioPostEventType0D(u8 *arg0, s32 arg1);

/* code_8011d6e0 */
void audioVoiceRelease(void *arg0, void *arg1);

/* code_8011e3f0 */
void callbackSetupMixSources(int *arg0, int arg1, int arg2);
void callbackSetupAuxPull(int *arg0, int arg1, int arg2);

/* code_8011e3f0_8011e60c */
void callbackSetupSource4(void *arg0, s32 arg1);

#endif
