#include <ultra64.h>
#include <PR/rcp.h>
#include "sdk/os_calls.h"
#include "sdk/system_data.h"

/**
 * Run the device manager thread of a PI, SI or other device.
 *
 * @behavior Receive device messages forever. Serve a transfer message by calling the raw dma or extended dma routine
 * of the manager, run the disk block protocol for the drive and reply on the access queue.
 */
void __osDevMgrMain(void *argument) {
    OSIoMesg *request;
    OSMesg event;
    OSMesg token;
    s32 result;
    OSDevMgr *manager;
    s32 again = 0;

    request = NULL;
    result = 0;
    manager = (OSDevMgr *)argument;
    while (1) {
        osRecvMesg(manager->cmdQueue, (OSMesg *)&request, OS_MESG_BLOCK);
        if (request->piHandle != NULL && request->piHandle->type == 2 &&
            (request->piHandle->transferInfo.cmdType == 0 || request->piHandle->transferInfo.cmdType == 1)) {
            OsBlockInfo *block;
            __OSTranxInfo *info;
            u32 status;

            info = &request->piHandle->transferInfo;
            block = &info->block[info->blockNum];
            info->sectorNum = -1;
            if (info->transferMode != 3) {
                block->dramAddr = (void *)((u32)block->dramAddr - block->sectorSize);
            }
            if (info->transferMode == 2 && request->piHandle->transferInfo.cmdType == 0) {
                again = 1;
            } else {
                again = 0;
            }
            osRecvMesg(manager->acsQueue, &token, OS_MESG_BLOCK);
            __osResetGlobalIntMask(0x00100401);
            osEPiRawWriteIo(request->piHandle, 0x05000510, info->bmCtlShadow | 0x80000000);
        transfer:
            osRecvMesg(manager->evtQueue, &event, OS_MESG_BLOCK);
            info = &request->piHandle->transferInfo;
            block = &info->block[info->blockNum];
            if (block->errStatus == 29) {
                osEPiRawWriteIo(request->piHandle, 0x05000510, info->bmCtlShadow | 0x10000000);
                osEPiRawWriteIo(request->piHandle, 0x05000510, info->bmCtlShadow);
                osEPiRawReadIo(request->piHandle, 0x05000508, &status);
                if (status & 0x02000000) {
                    osEPiRawWriteIo(request->piHandle, 0x05000510, info->bmCtlShadow | 0x01000000);
                }
                block->errStatus = 4;
                *(volatile u32 *)PHYS_TO_K1(PI_STATUS_REG) = 2;
                __osSetGlobalIntMask(0x00100C01);
            }
            osSendMesg(request->hdr.retQueue, (OSMesg)request, OS_MESG_NOBLOCK);
            if (again == 1 && request->piHandle->transferInfo.block[0].errStatus == 0) {
                again = 0;
                goto transfer;
            }
            osSendMesg(manager->acsQueue, NULL, OS_MESG_NOBLOCK);
            if (request->piHandle->transferInfo.blockNum == 1) {
                osYieldThread();
            }
        } else {
            switch (request->hdr.type) {
                case 11:
                    osRecvMesg(manager->acsQueue, &token, OS_MESG_BLOCK);
                    result = manager->dma(OS_READ, request->devAddr, request->dramAddr, request->size);
                    break;
                case 12:
                    osRecvMesg(manager->acsQueue, &token, OS_MESG_BLOCK);
                    result = manager->dma(OS_WRITE, request->devAddr, request->dramAddr, request->size);
                    break;
                case 15:
                    osRecvMesg(manager->acsQueue, &token, OS_MESG_BLOCK);
                    result = manager->edma(request->piHandle, OS_READ, request->devAddr, request->dramAddr,
                                           request->size);
                    break;
                case 16:
                    osRecvMesg(manager->acsQueue, &token, OS_MESG_BLOCK);
                    result = manager->edma(request->piHandle, OS_WRITE, request->devAddr, request->dramAddr,
                                           request->size);
                    break;
                case 10:
                    osSendMesg(request->hdr.retQueue, (OSMesg)request, OS_MESG_NOBLOCK);
                    result = -1;
                    break;
                default:
                    result = -1;
                    break;
            }
            if (result == 0) {
                osRecvMesg(manager->evtQueue, &event, OS_MESG_BLOCK);
                osSendMesg(request->hdr.retQueue, (OSMesg)request, OS_MESG_NOBLOCK);
                osSendMesg(manager->acsQueue, NULL, OS_MESG_NOBLOCK);
            }
        }
    }
}
