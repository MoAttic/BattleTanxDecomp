#include "sdk/device_state.h"

s32 osEPiRawStartDma(OSPiHandle *handle, s32 direction, u32 offset, void *buffer, u32 size) {
    u32 status;
    u32 domain;
    OSPiHandle *previous;

    status = IO_READ(PI_STATUS_REG);
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    domain = handle->domain;
    if (piDomainHandles[domain] != handle) {
        previous = piDomainHandles[domain];
        if (domain == 0) {
            if (previous->latency != handle->latency) {
                IO_WRITE(PI_BSD_DOM1_LAT_REG, handle->latency);
            }
            if (previous->pageSize != handle->pageSize) {
                IO_WRITE(PI_BSD_DOM1_PGS_REG, handle->pageSize);
            }
            if (previous->relDuration != handle->relDuration) {
                IO_WRITE(PI_BSD_DOM1_RLS_REG, handle->relDuration);
            }
            if (previous->pulse != handle->pulse) {
                IO_WRITE(PI_BSD_DOM1_PWD_REG, handle->pulse);
            }
        } else {
            if (previous->latency != handle->latency) {
                IO_WRITE(PI_BSD_DOM2_LAT_REG, handle->latency);
            }
            if (previous->pageSize != handle->pageSize) {
                IO_WRITE(PI_BSD_DOM2_PGS_REG, handle->pageSize);
            }
            if (previous->relDuration != handle->relDuration) {
                IO_WRITE(PI_BSD_DOM2_RLS_REG, handle->relDuration);
            }
            if (previous->pulse != handle->pulse) {
                IO_WRITE(PI_BSD_DOM2_PWD_REG, handle->pulse);
            }
        }
        piDomainHandles[domain] = handle;
    }

    IO_WRITE(PI_DRAM_ADDR_REG, osVirtualToPhysical(buffer));
    IO_WRITE(PI_CART_ADDR_REG, (handle->baseAddress | offset) & 0x1FFFFFFF);
    switch (direction) {
    case OS_READ:
        IO_WRITE(PI_WR_LEN_REG, size - 1);
        break;
    case OS_WRITE:
        IO_WRITE(PI_RD_LEN_REG, size - 1);
        break;
    default:
        return -1;
    }
    return 0;
}
