#include "sdk/controller_io.h"
void osContGetReadData(OSContPad *pad) {
    u8 *packet;
    ReadPacket reply;
    int i;

    packet = (u8 *)D_803C4D80;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += sizeof(reply), pad++) {
        reply = *(ReadPacket *)packet;
        pad->errno = (reply.rx & 0xC0) >> 4;
        if (!pad->errno) {
            pad->button = reply.buttons;
            pad->stick_x = reply.x;
            pad->stick_y = reply.y;
        }
    }
}
void __osPackReadData(void) {
    u8 *packet = (u8 *)D_803C4D80;
    ReadPacket request;
    int i;

    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0;
    }
    D_auto_803C4DBC = 1;
    request.skip = 0xFF;
    request.tx = 1;
    request.rx = 4;
    request.command = 1;
    request.buttons = 0xFFFF;
    request.x = -1;
    request.y = -1;
    for (i = 0; i < D_auto_803C4DC1; i++) {
        *(ReadPacket *)packet = request;
        packet += sizeof(request);
    }
    *packet = 0xFE;
}
