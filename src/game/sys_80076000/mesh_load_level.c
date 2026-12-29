#include "game/unit_actions.h"
#include "game/world_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"





EffectKind0A *effectSpawnKind0A(f32 *pos, s32 arg)
{
    EffectKind0A *effect;

    if (value80137900Get() != 0) {
        return 0;
    }
    effect = effectAllocate(1, 0xA, 0x20);
    if (effect == 0) {
        return 0;
    }
    effect->completion = 0;
    effect->coordinates[1] = pos[1];
    effect->coordinates[0] = pos[0];
    effect->payload = arg;
    effect->coordinates[2] = D_8007438C;
    return effect;
}

#include "shared/bt_span_1000_code_800dad5c.h"
#include <ultra64.h>

/* effectSpawnKind0A allocates 32 bytes, clears completion, copies two
 * coordinates, supplies the third, and stores its second argument. */




void stateCompleteResult(struct EffectKind0A *state, s32 *result) {
    if (state->completion != 0) {
        *result = 2;
    }
}

              /* size 0x0 */

void noopStub800DDA00(void) {

}

#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_rom_assets.h"

s32 levelHasAlternateStart(s32);
s32 gameModeGet(void);
void meshSetField20(s32);
void noopStub800E5198(void);
void unitHandlerEmptyB(void);
void meshSelectCell(s16);
s32 meshFindNearestCell(f32 *);
void bufferClearBB8(void);

void meshLoadForLevel(u32 size, NavigationMesh *mesh, s32 index) {
    f32 origin[2];
    u32 length, base = (u32)mesh;
    u8 *packed;
    const u8 *start;

    playerGetCount();
    gameModeGet();
    if (!levelHasAlternateStart(index)) {
        D_80135834 = NULL;
        return;
    }
    if (size < 0x24) {
        return;
    }
    start = D_80125A68[index].alternateStart;
    if (!start) {
        return;
    }
    D_80135834 = mesh;
    length = (D_80125A68[index].alternateEnd - start + 8) & ~15;
    meshSetField20(2);
    packed = (u8 *)((base + size - length) & ~15);
    cartDmaRead((s32)start, (s32)packed, length);
    arithDecompressBlock(length, packed, size, (u8 *)mesh);
    D_80135820 = 0;
    mesh->end = (u8 *)mesh + size;
    mesh->section04 += base;
    mesh->vertices = (struct PolygonPoint *)(base + (u32)mesh->vertices);
    mesh->corners = (MeshCorner *)(base + (u32)mesh->corners);
    mesh->triangles = (MeshCorner *)(base + (u32)mesh->triangles);
    mesh->kinds += base;
    mesh->enabled += base;
    noopStub800E5198();
    unitHandlerEmptyB();
    origin[0] = origin[1] = 0;
    meshSelectCell(meshFindNearestCell(origin));
    bufferClearBB8();
    meshSetField20(9);
}
#else
INCLUDE_ASM("span_1000", meshLoadForLevel);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_navigation_mesh.h"
u32 counterNextId(void)
{
    u8 previous = D_80135820;
    u8 current = previous + 1;
    u32 result;
    D_80135820 = current;
    if (current < 241) {
        result = (previous + 16) & 0xFF;
    } else {
        result = 15;
    }
    return result;
}

void meshDisableKinds9To14(void)
{
    if (D_80135834 != 0) {
        D_80135834->enabled[9] = 0;
        D_80135834->enabled[10] = 0;
        D_80135834->enabled[11] = 0;
        D_80135834->enabled[14] = 0;
        D_80135834->enabled[13] = 0;
        D_80135834->enabled[12] = 0;
    }
}

#include "game/sys_80076000.h"


void forwardCallEC644(void) {
    value80137900Get();
}

INCLUDE_DATA("span_1000", D_800DDC5C);
