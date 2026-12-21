#include "sdk/device_state.h"
#include "sdk/system_data.h"
#include "sdk/os_calls.h"

#define DISK_C2_BUFFER 0x05000000
#define DISK_SECTOR_BUFFER 0x05000400
#define DISK_STATUS 0x05000508
#define DISK_BM_CONTROL 0x05000510
#define DISK_DATA_REQUEST 0x40000000
#define DISK_C2_TRANSFER 0x10000000
#define DISK_MECHANICAL_ERROR 0x08000000
#define DISK_MECHANICAL_INTERRUPT 0x02000000
#define DISK_SECTORS_PER_BLOCK 85

void __osLeoAbnormalResume(void);

s32 __osLeoInterrupt(void) {
    u32 status = 0;
    volatile u32 pi;
    u32 control;
    __OSTranxInfo *transfer = &D_803C6044->transferInfo;
    OsBlockInfo *block = &transfer->block[transfer->blockNum];
    u32 errorIndex;
    OsBlockInfo *first;

    pi = IO_READ(PI_STATUS_REG);
    if (pi & PI_STATUS_DMA_BUSY) {
        D_80145DB0 &= ~0x800;
        block->errStatus = 0x1D;
        __osLeoResume();
        return 1;
    }
    pi = IO_READ(PI_STATUS_REG);
    while (pi & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        pi = IO_READ(PI_STATUS_REG);
    }
    status = IO_READ(DISK_STATUS);
    if (status & DISK_MECHANICAL_INTERRUPT) {
        pi = IO_READ(PI_STATUS_REG);
        while (pi & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
            pi = IO_READ(PI_STATUS_REG);
        }
        IO_WRITE(DISK_BM_CONTROL, transfer->bmCtlShadow | 0x01000000);
        block->errStatus = 0;
        return 0;
    }
    if (transfer->cmdType == 2) {
        return 1;
    }
    if (status & DISK_MECHANICAL_ERROR) {
        pi = IO_READ(PI_STATUS_REG);
        while (pi & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
            pi = IO_READ(PI_STATUS_REG);
        }
        status = IO_READ(DISK_STATUS);
        block->errStatus = 0x16;
        __osLeoResume();
        IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
        D_80145DB0 |= OS_IM_PI;
        return 1;
    }
    if (transfer->cmdType == OS_WRITE) {
        if (!(status & DISK_DATA_REQUEST)) {
            if (transfer->sectorNum + 1 != transfer->transferMode * DISK_SECTORS_PER_BLOCK) {
                block->errStatus = 0x18;
                __osLeoAbnormalResume();
                return 1;
            } else {
                IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
                D_80145DB0 |= OS_IM_PI;
                block->errStatus = 0;
                __osLeoResume();
                return 1;
            }
        } else {
            block->dramAddr = (u8 *)block->dramAddr + block->sectorSize;
            transfer->sectorNum++;
            osEPiRawStartDma(D_803C6044, OS_WRITE, DISK_SECTOR_BUFFER, block->dramAddr, block->sectorSize);
        }
        return 1;
    }
    if (transfer->cmdType == OS_READ) {
        if (transfer->transferMode == LEO_SECTOR_MODE) {
            if ((s32)block->C1ErrNum + 17 < transfer->sectorNum) {
                block->errStatus = 0;
                __osLeoAbnormalResume();
                return 1;
            }
            if (!(status & DISK_DATA_REQUEST)) {
                block->errStatus = 0x17;
                __osLeoAbnormalResume();
                return 1;
            }
        } else {
            block->dramAddr = (u8 *)block->dramAddr + block->sectorSize;
        }
        control = IO_READ(DISK_BM_CONTROL);
        if (((control & 0x200000) && (control & 0x400000)) || (control & 0x02000000)) {
            if (block->C1ErrNum >= 4) {
                if (transfer->transferMode != LEO_SECTOR_MODE || transfer->sectorNum >= 83) {
                    block->errStatus = 0x17;
                    __osLeoAbnormalResume();
                    return 1;
                }
            } else {
                errorIndex = block->C1ErrNum;
                block->C1ErrSector[errorIndex] = transfer->sectorNum + 1;
            }
            block->C1ErrNum++;
        }
        if (status & DISK_C2_TRANSFER) {
            if (transfer->sectorNum != 87) {
                block->errStatus = 0x18;
                __osLeoAbnormalResume();
            }
            if (transfer->transferMode == LEO_TRACK_MODE && transfer->blockNum == 0) {
                transfer->blockNum = 1;
                transfer->sectorNum = -1;
                transfer->block[1].dramAddr = (u8 *)transfer->block[1].dramAddr - transfer->block[1].sectorSize;
                block->errStatus = 0x16;
            } else {
                IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
                D_80145DB0 |= OS_IM_PI;
                transfer->cmdType = 2;
                block->errStatus = 0;
            }
            osEPiRawStartDma(D_803C6044, OS_READ, DISK_C2_BUFFER, block->C2Addr, block->sectorSize * 4);
            return 1;
        }
        if (transfer->sectorNum == -1 && transfer->transferMode == LEO_TRACK_MODE && transfer->blockNum == 1) {
            first = &transfer->block[0];
            if (first->C1ErrNum == 0) {
                if (((u32 *)first->C2Addr)[0] | ((u32 *)first->C2Addr)[1] |
                    ((u32 *)first->C2Addr)[2] | ((u32 *)first->C2Addr)[3]) {
                    first->errStatus = 0x18;
                    __osLeoAbnormalResume();
                    return 1;
                }
            }
            first->errStatus = 0;
            __osLeoResume();
        }
        transfer->sectorNum++;
        if (status & DISK_DATA_REQUEST) {
            if (transfer->sectorNum >= DISK_SECTORS_PER_BLOCK) {
                block->errStatus = 0x18;
                __osLeoAbnormalResume();
                return 1;
            }
            osEPiRawStartDma(D_803C6044, OS_READ, DISK_SECTOR_BUFFER, block->dramAddr, block->sectorSize);
            block->errStatus = 0;
            return 1;
        }
        if (transfer->sectorNum < DISK_SECTORS_PER_BLOCK) {
            block->errStatus = 0x18;
            __osLeoAbnormalResume();
            return 1;
        }
        return 1;
    }
    block->errStatus = 4;
    __osLeoAbnormalResume();
    return 1;
}


void __osLeoAbnormalResume(void) {
    __OSTranxInfo *transfer = &D_803C6044->transferInfo;
    volatile u32 status;

    status = IO_READ(PI_STATUS_REG);
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    IO_WRITE(DISK_BM_CONTROL, transfer->bmCtlShadow | 0x10000000);
    status = IO_READ(PI_STATUS_REG);
    while (status & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
        status = IO_READ(PI_STATUS_REG);
    }
    IO_WRITE(DISK_BM_CONTROL, transfer->bmCtlShadow);
    __osLeoResume();
    IO_WRITE(PI_STATUS_REG, PI_STATUS_CLR_INTR);
    D_80145DB0 |= OS_IM_PI;
}
