#ifndef SHARED_BT_SPAN_1000_CODE_80076068_H
#define SHARED_BT_SPAN_1000_CODE_80076068_H
#include <ultra64.h>
void cartTransferRanges(u32 mode);
extern volatile s32 D_80147040;


extern void cartReadBlockAsWords(unsigned int src, unsigned int dst, unsigned int n);


extern u8 cartReadByte(u32 address);


extern int cartReadStatus(void);


extern void cartWriteStatus(int arg0);


extern int cartReadWord(u32 address);


extern void cartStoreByteInWord(unsigned int a, unsigned char b);












#endif
