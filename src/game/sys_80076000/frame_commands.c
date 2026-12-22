#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

#ifdef NON_MATCHING
s32 value80125854Get(void);

/**
 * Build the display commands that clear and fill the frame.
 *
 * @behavior Write the depth image, colour image and rectangle commands into the command list, with the image and
 * frame addresses moved to the kernel segment, fill the frame with the 16 bit fade colour and return the cursor
 * after the last command.
 */
void *frameBuildFillCommands(s32 frame, u32 *cmd) {
    u32 color;

    *cmd++ = 0xBC000006;
    *cmd++ = 0;
    *cmd++ = 0xBC000406;
    *cmd++ = (u32)D_auto_801257C0 + K0BASE;
    *cmd++ = 0xBC000806;
    *cmd++ = frame + K0BASE;
    *cmd++ = 0xED000000;
    *cmd++ = 0x5003C0;
    *cmd++ = 0xB900031D;
    *cmd++ = 0;
    *cmd++ = 0xFE000000;
    *cmd++ = 0x3DA800;
    *cmd++ = 0xE7000000;
    *cmd++ = 0;
    *cmd++ = 0xBA001402;
    *cmd++ = 0x300000;
    *cmd++ = 0xFF10013F;
    *cmd++ = 0x3DA800;
    *cmd++ = 0xF7000000;
    *cmd++ = 0xFFFCFFFC;
    if (D_auto_801B4BF9) {
        *cmd++ = 0xF64FC3BC;
        *cmd++ = 0;
    }
    *cmd++ = 0xE7000000;
    *cmd++ = 0;
    *cmd++ = 0xFF10013F;
    *cmd++ = (u32)frameBufferPixels(((FrameLists *)D_801257C8)->available) + 0x80000000;
    *cmd++ = 0xF7000000;
    color = ((D_801257C4 << 8) & 0xF800) | ((D_801257C5 << 3) & 0x7C0) |
            ((D_801257C6 >> 2) & 0x3E) | 1;
    *cmd++ = (color << 16) | color;
    if (!D_auto_801B4BF8) {
        *cmd++ = 0xF64FC3BC;
        *cmd++ = 0;
        *cmd++ = 0xE7000000;
        *cmd++ = 0;
    }
    if ((u8)value80125854Get() && !D_auto_801B4BF8) {
        *cmd++ = 0xB7000000;
        *cmd++ = 0x10000;
        *cmd++ = 0xF8000000;
        *cmd++ = ((u32)D_801257C4 << 24) | (D_801257C5 << 16) | (D_801257C6 << 8) | D_auto_801257C7;
        *cmd++ = 0xBC000008;
        *cmd++ = 0x64009D00;
    }
    *cmd++ = 0xBA001402;
    *cmd++ = 0;
    *cmd++ = 0x06000000;
    *cmd++ = 0x01000080;
    return cmd;
}
#else
INCLUDE_ASM("span_1000", frameBuildFillCommands);
#endif
INCLUDE_DATA("span_1000", D_8007E138);
