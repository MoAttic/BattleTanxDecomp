#include "sdk/resampler.h"
#include "sdk/audio_data.h"

Acmd *resamplerPull(Resampler *state, s16 *output, s32 count, s32 time, Acmd *cmd) {
    s32 samples;
    Acmd *ptr = cmd;
    s16 input;
    AudioSource *source = state->input;
    s32 increment;
    f32 total;
    s32 unused; /* the original frame holds one word more than the code reads */

    input = 0x140;
    if (!count) {
        return ptr;
    }
    if (state->unity) {
        ptr = source->pull(source, (s32)&input, count, time, cmd);
        aDMEMMove(ptr++, input, *output, count << 1);
    } else {
        if (state->ratio > D_80075E58) {
            state->ratio = D_80075E60;
        }
        state->ratio = (s32)(state->ratio * 32768.0f);
        state->ratio = state->ratio / 32768.0f;
        total = state->phase + (state->ratio * (f32)count);
        samples = (s32)total;
        state->phase = total - (f32)samples;
        ptr = source->pull(source, (s32)&input, samples, time, cmd);
        increment = (s32)(state->ratio * 32768.0f);
        aSetBuffer(ptr++, 0, input, *output, count << 1);
        aResample(ptr++, state->first, increment, osVirtualToPhysical(state->history));
        state->first = 0;
    }
    return ptr;
}
