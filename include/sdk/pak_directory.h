#ifndef SDK_PAK_DIRECTORY_H
#define SDK_PAK_DIRECTORY_H
#include <ultra64.h>

#include "sdk/controller_io.h"

typedef union {
    u16 value;
    struct {
        u8 bank, index;
    } parts;
} PakPage;

/** The inode table of one bank: the page that follows each page of a file. */
typedef struct PakInode {
    PakPage page[128];
} PakInode;

typedef struct PakEntry {
    u32 game;
    u16 company;
    PakPage first;
    u8 status;
    u8 reserved;
    u16 checksum;
    u8 extension[4];
    u8 name[16];
} PakEntry;

typedef struct PakReferenceMap {
    u16 inode[128];
    u8 bank;
    u8 sources[256];
} PakReferenceMap;

s32 pakCheckIdPageA(OSPfs *);
s32 pakFollowPage(OSPfs *, u8 *, u16 *, u16 *);
s32 pakMapInodeReferences(OSPfs *, PakReferenceMap *);
s32 pakCountInodeReferences(OSPfs *, PakPage, PakReferenceMap *);
s32 pakFindEntry(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
s32 pakReleaseInodeChain(OSPfs *, u16 *, u8, u16 *, u8, u16 *, s32);
s32 pakSumPage(OSPfs *, u8, u16 *, u8);
s32 pakFillPage(OSPfs *, s32, void *, u8);
s32 pakFindFreePages(OSPfs *, u16 *, s32, s32 *, u8, s32 *, s32 *);

s32 pakGetFileState(OSPfs *pak, s32 index, OsPfsState *state);

s32 pakSelectBank(OSPfs *pak);

#endif
