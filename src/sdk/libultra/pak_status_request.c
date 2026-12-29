#include "sdk/controller_io.h"

void pakPackStatusRequest(u8 command) {
    u8 *packet;
    StatusPacket request;
    int i;

    D_803C4DC0 = command;
    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C62CC = 1;
    packet = (u8 *)D_auto_803C6290;
    request.skip = 0xFF;
    request.tx = 1;
    request.rx = 3;
    request.command = command;
    request.typeLow = 0xFF;
    request.typeHigh = 0xFF;
    request.status = 0xFF;
    request.end = 0xFF;
    for (i = 0; i < D_auto_803C4DC1; i++) {
        *(StatusPacket *)packet = request;
        packet += sizeof(request);
    }
    *packet = 0xFE;
}
