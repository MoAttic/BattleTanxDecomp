#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"



void spatialGridInit(s32 width, s32 height)
{
    u32 i;
    s16 *cells;

    bzero(D_803B8248, sizeof(SpatialRecord) * 0x514);
    for (i = 0; i < 0x514; i++) {
        D_803B8248[i].cellLinks[0] = -1;
        D_803B8248[i].cellLinks[1] = -1;
        D_803B8248[i].cellLinks[2] = -1;
        D_803B8248[i].cellLinks[3] = -1;
    }
    for (i = 0; i < 0x513; i++) {
        D_803B8248[i].next = i + 1;
        D_803B8248[i].prev = i - 1;
    }
    D_803B8248[0x513].next = -1;
    D_803B8248[0].prev = -1;
    D_803B8240 = -1;
    D_803B8238 = width + 0x1F4;
    D_803B8234 = 0;
    D_803B823C = height + 0x1F4;
    cells = D_803B75B0[0][0];
    for (i = 0; i < 0x640; i++) {
        cells[i] = -1;
    }
    D_803B8230 = -1;
}

#include "game/sys_80076000.h"

void modeFlagsSet(s32 index, u16 flags) {
    D_803B8248[index].mode |= flags;
}
void modeFlagsClear(s32 index, s32 flags) {
    D_803B8248[index].mode &= ~flags;
}
#include "shared/bt_span_1000_code_8010527c.h"
#include <ultra64.h>

/* returnMinusOne6D00 -- returns -1.
 *
 * A constant with no argument read and no state touched. -1 rather than 0xFFFFFFFF because the
 * cartridge builds it with a single `addiu` from zero, which is the sign-extended form.
 */

int returnMinusOne6D00(void) {
    return -1;
}

              /* size 0x0 */

void noopStub80106D08(void) {

}

/* size 0x0 */

s32 returnZero6D10(void) {
    return 0;
}

#ifdef NON_MATCHING
s32 spatialRecordInsert(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7, u16 arg8) {
    SpatialRecord *temp_s0;
    SpatialRecord *var_a3;
    s16 (*var_t0)[0x14][0x14];
    s16 temp_v1;
    s32 *var_a1;
    s32 *var_a2;
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_v0;
    u16 *temp_v1_3;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u32 var_t1;

    if (D_803B8234 != -1) {
        var_v0 = -1;
        if (arg1 >= -D_803B8238) {
            var_v0 = -1;
            if (D_803B8238 >= arg1) {
                var_v0 = -1;
                if (arg2 >= -D_803B823C) {
                    if (D_803B823C < arg2) {
                        goto block_5;
                    }
                    temp_s2 = arg1 + D_803B8238;
                    temp_s1 = D_803B8234;
                    temp_a3 = temp_s1 * 0x28;
                    temp_v1 = *(&D_803B824A + temp_a3);
                    D_803B8234 = (s32) temp_v1;
                    D_auto_803C4D68 += 1;
                    *(&D_auto_803B824C + (temp_v1 * 0x28)) = -1;
                    temp_s3 = arg2 + D_803B823C;
                    if (D_803B8240 != -1) {
                        *(&D_auto_803B824C + (D_803B8240 * 0x28)) = (s16) temp_s1;
                    }
                    temp_v0 = D_803B8240;
                    *(&D_auto_803B824C + temp_a3) = -1;
                    D_803B8240 = temp_s1;
                    *(&D_803B824A + temp_a3) = (s16) temp_v0;
                    temp_s0 = &D_803B8248[temp_s1];
                    areaBoxInit(&temp_s0->body, arg1, arg2, arg3, arg4, arg5, arg6, (u16) (s32) arg8);
                    temp_s0->mode = arg7;
                    temp_s0->owner = arg0;
                    if ((arg3 + arg4) < 0x400) {
                        var_t1 = 0;
                        if ((arg5 + arg6) < 0x400) {
                            var_t0 = D_803B75B0;
                            var_a3 = temp_s0;
                            var_a2 = D_80142B60;
                            var_a1 = D_80142B50;
                            do {
                                temp_a0 = *var_a1;
                                temp_v1_2 = *var_a2;
                                var_a2 += 1;
                                var_a1 += 1;
                                temp_v1_3 = (((s32) (temp_s3 + temp_v1_2) >> 0xB) * 2) + ((((s32) (temp_s2 + temp_a0) >> 0xB) * 0x28) + var_t0);
                                temp_v0_2 = *temp_v1_3;
                                var_t1 += 1;
                                var_t0 += 0x320;
                                var_a3->cellLinks[0] = (s16) temp_v0_2;
                                var_a3 += 2;
                                *temp_v1_3 = (u16) temp_s1;
                            } while (var_t1 < 4U);
                            return temp_s1;
                        }
                    }
                    temp_v0_3 = (u16) D_803B8230;
                    D_803B8230 = (s16) temp_s1;
                    temp_s0->cellLinks[0] = (s16) temp_v0_3;
                    var_v0 = temp_s1;

                    return var_v0;
                }
            }
        }
        return var_v0;
    }
block_5:
    return -1;
}

s32 spatialCellIndexForPoint(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    SpatialRecord *var_t0;
    s16 (*var_t5)[0x14][0x14];
    s16 temp_v1;
    s32 *var_t1;
    s32 *var_t2;
    s32 temp_a0;
    s32 temp_t3;
    s32 temp_t4;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_v0;
    u16 *temp_v1_3;
    u16 temp_v0_2;
    u32 var_t6;

    if (D_803B8234 != -1) {
        var_v0 = -1;
        if (arg1 >= -D_803B8238) {
            var_v0 = -1;
            if (D_803B8238 >= arg1) {
                var_v0 = -1;
                if (arg2 >= -D_803B823C) {
                    if (D_803B823C < arg2) {
                        goto block_5;
                    }
                    temp_t3 = D_803B8234;
                    temp_t4 = temp_t3 * 0x28;
                    temp_v1 = *(&D_803B824A + temp_t4);
                    D_803B8234 = (s32) temp_v1;
                    D_auto_803C4D68 += 1;
                    *(&D_auto_803B824C + (temp_v1 * 0x28)) = -1;
                    if (D_803B8240 != -1) {
                        *(&D_auto_803B824C + (D_803B8240 * 0x28)) = (s16) temp_t3;
                    }
                    var_t6 = 0;
                    var_t5 = D_803B75B0;
                    var_t0 = &D_803B8248[temp_t3];
                    temp_v0 = D_803B8240;
                    var_t2 = D_80142B60;
                    var_t1 = D_80142B50;
                    *(&D_auto_803B824C + temp_t4) = -1;
                    D_803B8240 = temp_t3;
                    *(&D_803B824A + temp_t4) = (s16) temp_v0;
                    var_t0->body.x = arg1;
                    var_t0->body.z = arg2;
                    var_t0->body.heading = 0;
                    var_t0->body.flags = 0x10;
                    var_t0->body.radius = arg3;
                    var_t0->mode = arg4;
                    var_t0->owner = arg0;
                    do {
                        temp_a0 = *var_t1;
                        temp_v1_2 = *var_t2;
                        var_t2 += 1;
                        var_t1 += 1;
                        temp_v1_3 = (((s32) (arg2 + D_803B823C + temp_v1_2) >> 0xB) * 2) + ((((s32) (arg1 + D_803B8238 + temp_a0) >> 0xB) * 0x28) + var_t5);
                        temp_v0_2 = *temp_v1_3;
                        var_t6 += 1;
                        var_t5 += 0x320;
                        var_t0->cellLinks[0] = (s16) temp_v0_2;
                        var_t0 += 2;
                        *temp_v1_3 = (u16) temp_t3;
                    } while (var_t6 < 4U);
                    var_v0 = temp_t3;

                    return var_v0;
                }
            }
        }
        return var_v0;
    }
block_5:
    return -1;
}
#else
INCLUDE_ASM("span_1000", spatialRecordInsert);
INCLUDE_ASM("span_1000", spatialCellIndexForPoint);
#endif
#include "shared/bt_span_1000_code_80107168.h"

              /* size 0x0 */

s32 returnMinusOne7168(void) {
    return -1;
}

#ifdef NON_MATCHING
void spatialRecordRemove(s32 index) {
    s16 id = index;
    SpatialRecord *record;
    s16 *link;
    s32 x, z;
    u32 i;
    s32 removed = 0;

    if (id == -1) {
        return;
    }
    record = &D_803B8248[id];
    if (record->prev != -1) {
        D_803B8248[record->prev].next = record->next;
    } else {
        D_803B8240 = record->next;
    }
    if (record->next != -1) {
        D_803B8248[record->next].prev = record->prev;
    }
    record->prev = -1;
    record->next = D_803B8234;
    if (D_803B8234 != -1) {
        D_803B8248[D_803B8234].prev = id;
    }
    D_803B8234 = id;
    for (i = 0; i < 4; i++) {
        x = record->body.x + D_803B8238 + D_80142B50[i];
        z = record->body.z + D_803B823C + D_80142B60[i];
        link = &D_803B75B0[i][(u32)x >> 11][(u32)z >> 11];
        while (*link != -1 && *link != id) {
            link = &D_803B8248[*link].cellLinks[i];
        }
        if (*link == id) {
            *link = record->cellLinks[i];
            removed = 1;
        }
        if (removed) {
            record->cellLinks[i] = -1;
        }
    }
    link = &D_803B8230;
    while (*link != -1 && *link != id) {
        link = &D_803B8248[*link].cellLinks[0];
    }
    if (*link == id) {
        *link = record->cellLinks[0];
        record->cellLinks[0] = -1;
    }
}

void spatialSampleMotionAt(s32 motion, s32 x, s32 z, u16 value) {
    u16 sp16;
    s32 sp1C;
    s32 sp34;
    SpatialRecord *temp_a3;
    SpatialRecord *var_t5;
    s16 (*var_t6)[0x14][0x14];
    s16 *var_t0;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s32 *var_t8;
    s32 *var_t9;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a2;
    s32 var_t4;
    u16 *temp_v1_2;
    u16 *var_v0;
    u16 var_v1;
    u32 var_a1;

    sp16 = value;
    if ((motion != -1) && (x >= -D_803B8238) && (D_803B8238 >= x) && (z >= -D_803B823C)) {
        var_a2 = 0;
        if (D_803B823C >= z) {
            sp1C = x;
            var_a1 = 0;
            temp_v0 = motion * 0x28;
            var_t6 = D_803B75B0;
            temp_a3 = &D_803B8248[motion];
            var_t5 = temp_a3;
            var_t4 = 0;
            var_t9 = D_80142B60;
            var_t8 = D_80142B50;
            sp34 = temp_a3->body.z + D_803B823C;
loop_6:
            temp_v1 = *var_t8;
            temp_a0 = *var_t9;
            temp_t0 = (s32) (temp_a3->body.x + D_803B8238 + temp_v1) >> 0xB;
            temp_t1 = (s32) (sp34 + temp_a0) >> 0xB;
            temp_t2 = (s32) (x + D_803B8238 + temp_v1) >> 0xB;
            temp_a0_2 = (s32) (z + D_803B823C + temp_a0) >> 0xB;
            if (!((temp_t0 == temp_t2) & (temp_t1 == temp_a0_2))) {
                var_t0 = (temp_t1 * 2) + ((temp_t0 * 0x28) + var_t6);
                temp_v0_2 = *var_t0;
                var_v1 = (u16) *var_t0;
                if (temp_v0_2 == motion) {
                    var_v0 = var_t4 + (temp_v0 + D_803B8248->cellLinks);
                    goto block_10;
                }
                if (temp_v0_2 != -1) {
loop_13:
                    var_t0 = var_t4 + (((s16) var_v1 * 0x28) + D_803B8248->cellLinks);
                    temp_v0_3 = *var_t0;
                    var_v1 = (u16) temp_v0_3;
                    if (temp_v0_3 != motion) {
                        if (temp_v0_3 != -1) {
                            goto loop_13;
                        }
                    } else {
                        var_v0 = var_t4 + (temp_v0 + D_803B8248->cellLinks);
block_10:
                        var_a2 = 1;
                        *var_t0 = *var_v0;
                    }
                }
                var_t5->cellLinks[0] = -1;
                if (var_a2 != 0) {
                    temp_v1_2 = (temp_a0_2 * 2) + ((temp_t2 * 0x28) + var_t6);
                    var_t5->cellLinks[0] = (s16) *temp_v1_2;
                    *temp_v1_2 = (u16) motion;
                    goto block_17;
                }
            } else {
block_17:
                var_t6 += 0x320;
                var_t5 += 2;
                var_t4 += 2;
                var_t9 += 1;
                var_a1 += 1;
                var_t8 += 1;
                if (var_a1 >= 4U) {
                    recordSetThree(&temp_a3->body, sp1C, z, sp16);
                } else {
                    goto loop_6;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", spatialRecordRemove);
INCLUDE_ASM("span_1000", spatialSampleMotionAt);
#endif
#include "shared/bt_span_1000_code_80107168.h"

              /* size 0x0 */

void noopStub80107704(void) {

}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void recordCallIfValid(s32 index, s32 a, s32 b, s32 c, s32 d) {
    if (index != -1) {
        spatialRecordSetBounds(&D_803B8254[index], a, b, c, d);
    }
}
void spatialRecordGetCorners(s32 arg0, void *arg1) {
    SpatialRecord *temp_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    u16 temp_a0;

    if (arg0 != -1) {
        temp_s0 = &D_803B8248[arg0];
        temp_a0 = (u16) temp_s0->body.flags;
        temp_f22 = (f32) temp_s0->body.x;
        temp_f24 = (f32) temp_s0->body.z;
        if (temp_a0 & 1) {
            goto bounds;
        }
        if (temp_a0 & 2) {
            goto bounds;
        }
        if (temp_a0 & 4) {
            goto bounds;
        }
        if (temp_a0 & 8) {
        bounds:
            (*(f32 *)((u8 *)(arg1) + 4)) = (f32) ((f32) temp_s0->body.minX + temp_f22);
            (*(f32 *)((u8 *)(arg1) + 0)) = (f32) ((f32) temp_s0->body.minZ + temp_f24);
            (*(f32 *)((u8 *)(arg1) + 0xC)) = (f32) ((f32) temp_s0->body.minX + temp_f22);
            (*(f32 *)((u8 *)(arg1) + 8)) = (f32) ((f32) temp_s0->body.maxZ + temp_f24);
            (*(f32 *)((u8 *)(arg1) + 0x14)) = (f32) ((f32) temp_s0->body.maxX + temp_f22);
            (*(f32 *)((u8 *)(arg1) + 0x10)) = (f32) ((f32) temp_s0->body.maxZ + temp_f24);
            (*(f32 *)((u8 *)(arg1) + 0x1C)) = (f32) ((f32) temp_s0->body.maxX + temp_f22);
            (*(f32 *)((u8 *)(arg1) + 0x18)) = (f32) ((f32) temp_s0->body.minZ + temp_f24);
            return;
        }
        temp_f20 = -angleSin((u16) temp_s0->body.heading);
        temp_f0 = angleCos((u16) temp_s0->body.heading);
        (*(f32 *)((u8 *)(arg1) + 4)) = (f32) (((temp_f0 * (f32) temp_s0->body.minX) - (temp_f20 * (f32) temp_s0->body.minZ)) + temp_f22);
        (*(f32 *)((u8 *)(arg1) + 0)) = (f32) ((temp_f20 * (f32) temp_s0->body.minX) + (temp_f0 * (f32) temp_s0->body.minZ) + temp_f24);
        (*(f32 *)((u8 *)(arg1) + 0xC)) = (f32) (((temp_f0 * (f32) temp_s0->body.minX) - (temp_f20 * (f32) temp_s0->body.maxZ)) + temp_f22);
        (*(f32 *)((u8 *)(arg1) + 8)) = (f32) ((temp_f20 * (f32) temp_s0->body.minX) + (temp_f0 * (f32) temp_s0->body.maxZ) + temp_f24);
        (*(f32 *)((u8 *)(arg1) + 0x14)) = (f32) (((temp_f0 * (f32) temp_s0->body.maxX) - (temp_f20 * (f32) temp_s0->body.maxZ)) + temp_f22);
        (*(f32 *)((u8 *)(arg1) + 0x10)) = (f32) ((temp_f20 * (f32) temp_s0->body.maxX) + (temp_f0 * (f32) temp_s0->body.maxZ) + temp_f24);
        (*(f32 *)((u8 *)(arg1) + 0x1C)) = (f32) (((temp_f0 * (f32) temp_s0->body.maxX) - (temp_f20 * (f32) temp_s0->body.minZ)) + temp_f22);
        (*(f32 *)((u8 *)(arg1) + 0x18)) = (f32) ((temp_f20 * (f32) temp_s0->body.maxX) + (temp_f0 * (f32) temp_s0->body.minZ) + temp_f24);
    }
}
u8 spatialQueryBox(QueryBox *box, s32 mask, struct QueryResult **results, s32 *count) {
    f32 normal[2];
    s16 id;
    s32 found = 0;
    s32 m = mask;

    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        if ((D_803B8248[id].mode & m) && (u8)spatialBoxesCollide(box, &D_803B8248[id].body, normal)) {
            *results++ = (struct QueryResult *)D_803B8248[id].owner;
            found++;
            if (found >= 32) {
                break;
            }
        }
    }
    *count = found;
    return found;
}
#ifdef NON_MATCHING

u8 spatialBodyCollidesAny(s32 id, SegmentHit *results, s32 *count) {
    SpatialRecord *self, *other;
    s32 layer, slot, x, z, i, found = 0;
    s16 index;
    f32 dx, dz, normal[2];
    u8 overlap = 0;

    if (id == -1) {
        return 0;
    }
    self = &D_803B8248[id];
    for (layer = 0; layer <= 4; layer++) {
        slot = layer & 3;
        if (layer == 4) {
            index = D_803B8230;
        } else {
            x = (self->body.x + D_803B8238 + D_80142B50[layer]) >> 11;
            z = (self->body.z + D_803B823C + D_80142B60[layer]) >> 11;
            if ((u32)x >= 20 || (u32)z >= 20) {
                continue;
            }
            index = D_803B75B0[layer][x][z];
        }
        for (; index != -1; index = other->cellLinks[slot]) {
            other = &D_803B8248[index];
            if ((other->mode & 0x20) || index == id) {
                continue;
            }
            dx = self->body.x - other->body.x;
            dz = self->body.z - other->body.z;
            if (sqrtf(dx * dx + dz * dz) >= self->body.radius + other->body.radius) {
                continue;
            }
            if (other->body.flags & 16) {
                if (!(u8)spatialBoxToLocal(other->body.x, other->body.z, &self->body)) {
                    continue;
                }
            } else if (!(u8)spatialBoxesCollide(&self->body, &other->body, normal)) {
                continue;
            }
            overlap = 1;
            if (other->owner) {
                for (i = 0; i < found && results[i].object != other->owner; i++) {
                }
                if (i < found) {
                    continue;
                }
            }
            results[found].object = other->owner;
            results[found].x = results[found].z = 0;
            if (++found == 16) {
                break;
            }
        }
    }
    *count = found;
    return overlap;
}
#else
INCLUDE_ASM("span_1000", spatialBodyCollidesAny);
#endif
s32 spatialQueryBodyHit(s32 self, QueryBox *body, u16 mask, s32 *scratch, s32 *owner)
{
    SpatialCells cells;
    s32 baseX;
    s32 baseZ;
    SpatialRecord *other;
    s32 cellCount;
    s32 i;
    s32 j;
    s32 row;
    s32 col;
    s32 layer;
    s16 id;
    f32 dx;
    f32 dz;
    f32 dist;
    u8 hit;

    if (self == -1) {
        return 0;
    found:
        *owner = other->owner;
        return 1;
    }
    baseX = body->x;
    baseZ = body->z;
    cellCount = 0;
    baseX += D_803B8238;
    baseZ += D_803B823C;
    for (i = 0; i < 4; i++) {
        row = (baseX + D_80142B50[i]) >> 11;
        col = (baseZ + D_80142B60[i]) >> 11;
        if (((row >= 20) | (col >= 20)) == 0 && ((row < 0) | (col < 0)) == 0) {
            for (j = 0; j < i; j++) {
                if (row == cells.rows[j] && col == cells.columns[j]) {
                    break;
                }
            }
            cells.layers[cellCount] = i;
            cells.rows[cellCount] = row;
            cells.columns[cellCount] = col;
            cellCount++;
        }
    }
    for (i = 0; i < cellCount + 1; i++) {
        if (i < cellCount) {
            layer = cells.layers[i];
            row = cells.rows[i];
            col = cells.columns[i];
            id = D_803B75B0[layer][row][col];
        } else {
            id = D_803B8230;
            layer = 0;
        }
        while (id != -1) {
            other = &D_803B8248[id];
            if ((other->mode & mask) && id != self) {
                dx = body->x - other->body.x;
                dz = body->z - other->body.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < (f32)(body->radius + other->body.radius)) {
                    if ((u16)other->body.flags & 0x10) {
                        hit = spatialBoxToLocal(other->body.x, other->body.z, body);
                    } else {
                        hit = spatialBoxesCollide(body, &other->body, scratch);
                    }
                    if (hit) {
                        goto found;
                    }
                }
            }
            id = other->cellLinks[layer & 3];
        }
    }
    return 0;
}
#ifdef NON_MATCHING
s32 spatialCollectInRadius(s32 x, s32 z, s32 radius, s32 mask, u32 *results, s32 *count) {
    SpatialRecord *other;
    s32 layer, row, col, i, n = 0;
    s16 id;
    f32 dx, dz;

    for (layer = 0; layer < 5; layer++) {
        if (layer == 4) {
            id = D_803B8230;
        } else {
            row = ((u32)x + D_803B8238 + D_80142B50[layer]) >> 11;
            col = ((u32)z + D_803B823C + D_80142B60[layer]) >> 11;
            if ((u32)row >= 20 || (u32)col >= 20) {
                continue;
            }
            id = D_803B75B0[layer][row][col];
        }
        for (; id != -1; id = other->cellLinks[layer & 3]) {
            other = &D_803B8248[id];
            dx = x - other->body.x;
            dz = z - other->body.z;
            if ((other->mode & mask) && sqrtf(dx * dx + dz * dz) < radius + other->body.radius) {
                if (other->owner) {
                    for (i = 0; i < n; i++) {
                        if (results[2 * i] == (u32)other->owner) {
                            break;
                        }
                    }
                    if (i < n) {
                        continue;
                    }
                }
                results[2 * n++] = other->owner;
                if (n == 32) {
                    *count = n;
                    return 1;
                }
            }
        }
    }
    *count = n;
    return n != 0;
}

typedef struct SpatialHit {
    s32 owner;
    f32 x, y, z;
    f32 normal[2];
} SpatialHit;


s32 spatialRayCastInt(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore) {
    s32 dx = end[1] - start[1];
    s32 dz = end[0] - start[0];
    f32 point[2], normal[2];
    f32 best, distance;
    s16 id;
    SpatialRecord *record;
    s32 found = 0;

    if (!integerSqrt(dx * dx + dz * dz)) {
        return 0;
    }
    best = D_80075490;
    for (id = D_803B8240; id != -1; id = record->next) {
        record = &D_803B8248[id];
        if ((record->mode & mask) && record->owner != ignore &&
            (u8)spatialRayCastBoxSweep(start, end, &record->body, point, normal)) {
            dx = start[1] - point[1];
            dz = start[0] - point[0];
            distance = dx * dx + dz * dz;
            found = 1;
            if (distance < best) {
                hit->owner = record->owner;
                hit->x = point[1];
                hit->z = point[0];
                hit->normal[1] = normal[1];
                hit->normal[0] = normal[0];
                best = distance;
            }
        }
    }
    return found;
}

s32 spatialRayCast(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore) {
    f32 best = D_80075494;
    f32 dx = end[1] - start[1];
    f32 dz = end[0] - start[0];
    f32 across = dx < 0 ? -dx / D_auto_80075498 : dx / D_auto_8007549C;
    f32 down = dz < 0 ? -dz / D_auto_800754A0 : dz / D_auto_800754A4;
    f32 steps, point[2], normal[2], sx, sz, distance;
    s32 x, z, row, col, i, layer, found = 0;
    s16 id;
    SpatialRecord *other;

    if (across < D_auto_800754A8) {
        across = D_auto_800754A8;
    }
    if (down < D_auto_800754A8) {
        down = D_auto_800754A8;
    }
    steps = across >= down ? across : down;
    if (steps != 0.0f) {
        dx /= steps;
        dz /= steps;
    }
    x = (s32)(start[1] + dx / D_auto_800754AC) + D_803B8238;
    z = (s32)(start[0] + dz / D_auto_800754AC) + D_803B823C;
    for (i = 0; i <= (s32)steps; i++) {
        for (layer = 0; layer < 5; layer++) {
            if (layer == 4) {
                id = D_803B8230;
            } else {
                row = ((u32)x + D_80142B50[layer]) >> 11;
                col = ((u32)z + D_80142B60[layer]) >> 11;
                if ((u32)row >= 20 || (u32)col >= 20) {
                    continue;
                }
                id = D_803B75B0[layer][row][col];
            }
            for (; id != -1; id = other->cellLinks[layer & 3]) {
                other = &D_803B8248[id];
                if ((other->mode & mask) && other->owner != ignore &&
                    (u8)spatialRayCastBoxSweep(start, end, &other->body, point, normal)) {
                    sx = start[1] - point[1];
                    sz = start[0] - point[0];
                    distance = sx * sx + sz * sz;
                    found = 1;
                    if (distance < best) {
                        hit->owner = other->owner;
                        hit->x = point[1];
                        hit->z = point[0];
                        hit->normal[1] = normal[1];
                        hit->normal[0] = normal[0];
                        best = distance;
                    }
                }
            }
        }
        x = (s32)(x + dx);
        z = (s32)(z + dz);
    }
    return found;
}
#else
INCLUDE_ASM("span_1000", spatialCollectInRadius);
INCLUDE_ASM("span_1000", spatialRayCastInt);
INCLUDE_ASM("span_1000", spatialRayCast);
#endif
#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"



u8 spatialQuerySweep(QueryBox *body, s32 self, u16 mask, f32 *delta, f32 *out, s32 arg5, s32 arg6,
                     s32 *owner)
{
    s32 rows[4];
    s32 columns[4];
    s32 layers[4];
    s32 baseX;
    s32 baseZ;
    SpatialRecord *other;
    s32 cellCount;
    s32 i;
    s32 j;
    s32 row;
    s32 col;
    s32 layer;
    s16 id;
    u8 hit;

    hit = 0;
    cellCount = 0;
    *owner = 0;
    baseX = body->x + D_803B8238;
    baseZ = body->z + D_803B823C;
    for (i = 0; i < 4; i++) {
        row = (baseX + D_80142B50[i]) >> 11;
        col = (baseZ + D_80142B60[i]) >> 11;
        if (((row >= 20) | (col >= 20)) == 0 && ((row < 0) | (col < 0)) == 0) {
            for (j = 0; j < i; j++) {
                if (row == rows[j] && col == columns[j]) {
                    break;
                }
            }
            layers[cellCount] = i;
            rows[cellCount] = row;
            columns[cellCount] = col;
            cellCount++;
        }
    }
    for (i = 0; i < cellCount + 1; i++) {
        if (i < cellCount) {
            layer = layers[i];
            row = rows[i];
            col = columns[i];
            id = D_803B75B0[layer][row][col];
        } else {
            id = D_803B8230;
            layer = 0;
        }
        while (id != -1) {
            other = &D_803B8248[id];
            if ((other->mode & mask) && id != self) {
                if (spatialRayCastRectSweep(body, delta, &other->body, arg5, arg6)) {
                    *owner = other->owner;
                    hit = 1;
                }
            }
            id = other->cellLinks[layer & 3];
        }
    }
    if (hit) {
        out[1] = body->x;
        out[0] = body->z;
    } else {
        out[1] = body->x + delta[1];
        out[0] = body->z + delta[0];
    }
    return hit;
}

#include "shared/bt_span_1000_code_800f29f0.h"

void spatialIndexGetCorners(s32 index, PointZX *out) {
    QueryBox *area = &D_803B8254[index];
    f32 s = -angleSin((u16)area->heading);
    f32 c = angleCos((u16)area->heading);

    out[0].x = ((c * (f32)area->minX) - (s * (f32)area->minZ)) + (f32)area->x;
    out[0].z = (s * (f32)area->minX) + (c * (f32)area->minZ) + (f32)area->z;
    out[1].x = ((c * (f32)area->maxX) - (s * (f32)area->minZ)) + (f32)area->x;
    out[1].z = (s * (f32)area->maxX) + (c * (f32)area->minZ) + (f32)area->z;
    out[2].x = ((c * (f32)area->maxX) - (s * (f32)area->maxZ)) + (f32)area->x;
    out[2].z = (s * (f32)area->maxX) + (c * (f32)area->maxZ) + (f32)area->z;
    out[3].x = ((c * (f32)area->minX) - (s * (f32)area->maxZ)) + (f32)area->x;
    out[3].z = (s * (f32)area->minX) + (c * (f32)area->maxZ) + (f32)area->z;
}

s32 integerSqrt(u32 arg0) {
    u32 rest = arg0;
    u32 root = 0;
    u32 trial;

    trial = (root << 16) + 0x40000000;
    if (rest >= trial) {
        root += 0x8000;
        rest -= trial;
    }
    trial = (root << 15) + 0x10000000;
    if (rest >= trial) {
        root += 0x4000;
        rest -= trial;
    }
    trial = (root << 14) + 0x4000000;
    if (rest >= trial) {
        root += 0x2000;
        rest -= trial;
    }
    trial = (root << 13) + 0x1000000;
    if (rest >= trial) {
        root += 0x1000;
        rest -= trial;
    }
    trial = (root << 12) + 0x400000;
    if (rest >= trial) {
        root += 0x800;
        rest -= trial;
    }
    trial = (root << 11) + 0x100000;
    if (rest >= trial) {
        root += 0x400;
        rest -= trial;
    }
    trial = (root << 10) + 0x40000;
    if (rest >= trial) {
        root += 0x200;
        rest -= trial;
    }
    trial = (root << 9) + 0x10000;
    if (rest >= trial) {
        root += 0x100;
        rest -= trial;
    }
    trial = (root << 8) + 0x4000;
    if (rest >= trial) {
        root += 0x80;
        rest -= trial;
    }
    trial = (root << 7) + 0x1000;
    if (rest >= trial) {
        root += 0x40;
        rest -= trial;
    }
    trial = (root << 6) + 0x400;
    if (rest >= trial) {
        root += 0x20;
        rest -= trial;
    }
    trial = (root << 5) + 0x100;
    if (rest >= trial) {
        root += 0x10;
        rest -= trial;
    }
    trial = (root << 4) + 0x40;
    if (rest >= trial) {
        root += 0x8;
        rest -= trial;
    }
    trial = (root << 3) + 0x10;
    if (rest >= trial) {
        root += 0x4;
        rest -= trial;
    }
    trial = (root << 2) + 0x4;
    if (rest >= trial) {
        root += 0x2;
        rest -= trial;
    }
    trial = root * 2 + 1;
    return root + (rest >= trial);
}

void areaBoxInit(AreaBox *box, s32 x, s32 y, s32 minA, s32 maxA, s32 minB, s32 maxB, u16 flags) {
    s32 a, b;

    box->x = (s16) x;
    box->z = (s16) y;
    box->minX = (s16) minA;
    box->maxX = (s16) maxA;
    box->minZ = (s16) minB;
    box->maxZ = (s16) maxB;
    box->heading = (s16) flags;
    a = (minA < 0 ? -minA : minA) > (maxA < 0 ? -maxA : maxA) ? (minA < 0 ? -minA : minA) : (maxA < 0 ? -maxA : maxA);
    b = (minB < 0 ? -minB : minB) > (maxB < 0 ? -maxB : maxB) ? (minB < 0 ? -minB : minB) : (maxB < 0 ? -maxB : maxB);
    box->radius = integerSqrt(a * a + b * b);
    box->flags &= 0xFFF0;
}
#include "shared/bt_span_1000_code_80107168.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"

struct QueryBox;




/* Stores three halfwords into the record at offsets 2, 4 and 0x10. All three
   stores are sh with no narrowing of the incoming registers, which fixed the
   fields as shorts and the arguments as plain words. */


void recordSetThree(QueryBox *record, int a, int b, int c) {
    record->x = a;
    record->z = b;
    record->heading = c;
}

void spatialRecordSetBounds(QueryRecord *record, s32 minZ, s32 maxZ, s32 minX, s32 maxX)
{
    s32 a, b;
    a = ((minZ < 0 ? -minZ : minZ) > (maxZ < 0 ? -maxZ : maxZ)) ? (minZ < 0 ? -minZ : minZ) : (maxZ < 0 ? -maxZ : maxZ);
    b = ((minX < 0 ? -minX : minX) > (maxX < 0 ? -maxX : maxX)) ? (minX < 0 ? -minX : minX) : (maxX < 0 ? -maxX : maxX);
    record->box.radius = integerSqrt(a * a + b * b);
    record->box.minX = minZ;
    record->box.maxX = maxZ;
    record->box.minZ = minX;
    record->box.maxZ = maxX;
    record->box.flags &= 0xFFF0;
}

#ifdef NON_MATCHING
/**
 * Turn an offset by the heading of a box, unless the box is not turned.
 * @param box the box
 * @param dx the offset along x
 * @param dz the offset along z
 * @param localZ where the turned z goes
 * @param localX where the turned x goes
 */
static inline void spatialRotateToBox(QueryBox *box, f32 dx, f32 dz, f32 *localZ, f32 *localX) {
    f32 sine, cosine, rotatedX, rotatedZ;

    if (box->flags & 1) {
        *localX = dx;
        *localZ = dz;
    } else {
        sine = angleSin((u16)box->heading);
        cosine = angleCos((u16)box->heading);
        rotatedX = cosine * dx + -sine * dz;
        rotatedZ = sine * dx + cosine * dz;
        *localZ = rotatedZ;
        *localX = rotatedX;
    }
}

s32 spatialBoxToLocal(s32 x, s32 z, QueryBox *box) {
    f32 localZ, localX;

    spatialRotateToBox(box, x - box->x, z - box->z, &localZ, &localX);
    if (localX < box->minX || box->maxX < localX || localZ < box->minZ || box->maxZ < localZ) {
        return 0;
    }
    return 1;
}

#include "game/navigation_data.h"

s32 spatialRayCastBoxSweep(f32 *arg0, f32 *arg1, struct QueryBox *arg2, f32 *arg3, f32 *arg4) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f16;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_13;
    f32 temp_f2_14;
    f32 temp_f2_15;
    f32 temp_f2_16;
    f32 temp_f2_17;
    f32 temp_f2_18;
    f32 temp_f2_19;
    f32 temp_f2_20;
    f32 temp_f2_21;
    f32 temp_f2_22;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f4;
    f32 temp_f4_10;
    f32 temp_f4_11;
    f32 temp_f4_12;
    f32 temp_f4_13;
    f32 temp_f4_14;
    f32 temp_f4_15;
    f32 temp_f4_16;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f4_9;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    s16 temp_v0;
    s32 var_v0;

    temp_f2 = (*(f32 *)((u8 *)(arg1) + 4)) - (*(f32 *)((u8 *)(arg0) + 4));
    sp2C = temp_f2;
    temp_f4 = (*(f32 *)((u8 *)(arg1) + 0)) - (*(f32 *)((u8 *)(arg0) + 0));
    sp28 = temp_f4;
    if ((temp_f2 != 0.0f) || (var_v0 = 0, (temp_f4 != 0.0f))) {
        if ((*(u16 *)((u8 *)(arg2) + 0)) & 1) {
            sp14 = (*(f32 *)((u8 *)(arg0) + 4)) - (f32) (*(s16 *)((u8 *)(arg2) + 2));
            sp24 = sp2C;
            sp20 = sp28;
            sp10 = (*(f32 *)((u8 *)(arg0) + 0)) - (f32) (*(s16 *)((u8 *)(arg2) + 4));
            sp1C = (*(f32 *)((u8 *)(arg1) + 4)) - (f32) (*(s16 *)((u8 *)(arg2) + 2));
            var_f0 = (*(f32 *)((u8 *)(arg1) + 0)) - (f32) (*(s16 *)((u8 *)(arg2) + 4));
        } else {
            temp_f20 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
            temp_f0 = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
            temp_f14 = -temp_f20;
            temp_f8 = (temp_f0 * ((*(f32 *)((u8 *)(arg0) + 4)) - (f32) (*(s16 *)((u8 *)(arg2) + 2)))) + (temp_f14 * ((*(f32 *)((u8 *)(arg0) + 0)) - (f32) (*(s16 *)((u8 *)(arg2) + 4))));
            sp14 = temp_f8;
            temp_f2_2 = (temp_f0 * sp2C) + (temp_f14 * sp28);
            temp_f6 = (temp_f20 * ((*(f32 *)((u8 *)(arg0) + 4)) - (f32) (*(s16 *)((u8 *)(arg2) + 2)))) + (temp_f0 * ((*(f32 *)((u8 *)(arg0) + 0)) - (f32) (*(s16 *)((u8 *)(arg2) + 4))));
            temp_f20_2 = (temp_f20 * sp2C) + (temp_f0 * sp28);
            sp24 = temp_f2_2;
            var_f0 = temp_f6 + temp_f20_2;
            sp20 = temp_f20_2;
            sp1C = temp_f8 + temp_f2_2;
            sp10 = temp_f6;
        }
        sp18 = var_f0;
        temp_f16 = (f32) (*(s16 *)((u8 *)(arg2) + 6));
        if (sp14 < temp_f16) {
            var_v0 = 0;
            if (temp_f16 <= sp1C) {
                temp_f10 = (f32) (*(s16 *)((u8 *)(arg2) + 0xA));
                if (sp10 < temp_f10) {
                    if (temp_f10 <= sp18) {
                        temp_f4_2 = (temp_f10 - sp10) / sp20;
                        temp_f2_3 = sp14 + (temp_f4_2 * sp24);
                        if ((temp_f16 <= temp_f2_3) && (temp_f2_3 <= (f32) (*(s16 *)((u8 *)(arg2) + 8)))) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_2 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_2 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_98;
                        }
                    }
                    temp_f4_3 = ((f32) (*(s16 *)((u8 *)(arg2) + 6)) - sp14) / sp24;
                    temp_f2_4 = sp10 + (temp_f4_3 * sp20);
                    var_v0 = 0;
                    if ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) <= temp_f2_4) {
                        var_v0 = 0;
                        if (temp_f2_4 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC))) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_3 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_3 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_99;
                        }
                    }

                    return var_v0;
                }
                temp_f8_2 = (f32) (*(s16 *)((u8 *)(arg2) + 0xC));
                if (!(temp_f8_2 < sp10)) {
                    temp_f4_4 = (temp_f16 - sp14) / sp24;
                    temp_f2_5 = sp10 + (temp_f4_4 * sp20);
                    var_v0 = 0;
                    if ((temp_f10 <= temp_f2_5) && (temp_f2_5 <= temp_f8_2)) {
                        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_4 * sp2C));
                        (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_4 * sp28));
                        (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        var_f0_2 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        goto block_99;
                    }

                    return var_v0;
                }
                if (!(sp18 <= temp_f8_2) || (var_f4 = (temp_f8_2 - sp10) / sp20, temp_f2_6 = sp14 + (var_f4 * sp24), !(temp_f16 <= temp_f2_6)) || !(temp_f2_6 <= (f32) (*(s16 *)((u8 *)(arg2) + 8)))) {
                    temp_f4_5 = ((f32) (*(s16 *)((u8 *)(arg2) + 6)) - sp14) / sp24;
                    temp_f2_7 = sp10 + (temp_f4_5 * sp20);
                    var_v0 = 0;
                    if ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) <= temp_f2_7) {
                        var_v0 = 0;
                        if (temp_f2_7 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC))) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_5 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_5 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_99;
                        }
                    }

                    return var_v0;
                }
                goto block_97;
            }

            return var_v0;
        }
        temp_f14_2 = (f32) (*(s16 *)((u8 *)(arg2) + 8));
        if (temp_f14_2 < sp14) {
            var_v0 = 0;
            if (sp1C <= temp_f14_2) {
                temp_f10_2 = (f32) (*(s16 *)((u8 *)(arg2) + 0xA));
                if (sp10 < temp_f10_2) {
                    if (temp_f10_2 <= sp18) {
                        temp_f4_6 = (temp_f10_2 - sp10) / sp20;
                        temp_f2_8 = sp14 + (temp_f4_6 * sp24);
                        if ((temp_f16 <= temp_f2_8) && (temp_f2_8 <= temp_f14_2)) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_6 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_6 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_98;
                        }
                    }
                    temp_f4_7 = ((f32) (*(s16 *)((u8 *)(arg2) + 8)) - sp14) / sp24;
                    temp_f2_9 = sp10 + (temp_f4_7 * sp20);
                    var_v0 = 0;
                    if ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) <= temp_f2_9) {
                        var_v0 = 0;
                        if (temp_f2_9 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC))) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_7 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_7 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_98;
                        }
                    }

                    return var_v0;
                }
                temp_f8_3 = (f32) (*(s16 *)((u8 *)(arg2) + 0xC));
                if (!(temp_f8_3 < sp10)) {
                    temp_f4_8 = (temp_f14_2 - sp14) / sp24;
                    temp_f2_10 = sp10 + (temp_f4_8 * sp20);
                    var_v0 = 0;
                    if ((temp_f10_2 <= temp_f2_10) && (temp_f2_10 <= temp_f8_3)) {
                        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_8 * sp2C));
                        (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_8 * sp28));
                        (*(f32 *)((u8 *)(arg4) + 4)) = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        var_f0_2 = -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        goto block_98;
                    }

                    return var_v0;
                }
                if (!(sp18 <= temp_f8_3) || (var_f4 = (temp_f8_3 - sp10) / sp20, temp_f2_11 = sp14 + (var_f4 * sp24), !(temp_f16 <= temp_f2_11)) || !(temp_f2_11 <= temp_f14_2)) {
                    temp_f4_9 = ((f32) (*(s16 *)((u8 *)(arg2) + 8)) - sp14) / sp24;
                    temp_f2_12 = sp10 + (temp_f4_9 * sp20);
                    var_v0 = 0;
                    if ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) <= temp_f2_12) {
                        var_v0 = 0;
                        if (temp_f2_12 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC))) {
                            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_9 * sp2C));
                            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_9 * sp28));
                            (*(f32 *)((u8 *)(arg4) + 4)) = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            var_f0_2 = -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                            goto block_98;
                        }
                    }

                    return var_v0;
                }
                goto block_97;
            }

            return var_v0;
        }
        temp_f10_3 = (f32) (*(s16 *)((u8 *)(arg2) + 0xA));
        if (sp10 < temp_f10_3) {
            if (!(temp_f10_3 <= sp18)) {
                return 0;
            }
            if (sp14 < temp_f16) {
                temp_f4_10 = (temp_f16 - sp14) / sp24;
                temp_f2_13 = sp10 + (temp_f4_10 * sp20);
                if (temp_f10_3 <= temp_f2_13) {
                    if (temp_f2_13 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC))) {
                        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_10 * sp2C));
                        (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_10 * sp28));
                        (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        var_f0_2 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        goto block_99;
                    }
                    goto block_58;
                }
block_58:
                temp_f4_11 = ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) - sp10) / sp20;
                temp_f2_14 = sp14 + (temp_f4_11 * sp24);
                var_v0 = 0;
                if ((f32) (*(s16 *)((u8 *)(arg2) + 6)) <= temp_f2_14) {
                    var_v0 = 0;
                    if (temp_f2_14 <= (f32) (*(s16 *)((u8 *)(arg2) + 8))) {
                        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_11 * sp2C));
                        (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_11 * sp28));
                        (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        var_f0_2 = -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                        goto block_98;
                    }
                }

                return var_v0;
            }
            if (!(temp_f14_2 < sp14)) {
                temp_f4_12 = (temp_f10_3 - sp10) / sp20;
                temp_f2_15 = sp14 + (temp_f4_12 * sp24);
                var_v0 = 0;
                if ((temp_f16 <= temp_f2_15) && (temp_f2_15 <= temp_f14_2)) {
                    (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_12 * sp2C));
                    (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_12 * sp28));
                    (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                    var_f0_2 = -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                    goto block_98;
                }

                return var_v0;
            }
            temp_f4_13 = (temp_f14_2 - sp14) / sp24;
            temp_f2_16 = sp10 + (temp_f4_13 * sp20);
            if ((temp_f10_3 <= temp_f2_16) && (temp_f2_16 <= (f32) (*(s16 *)((u8 *)(arg2) + 0xC)))) {
                (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_13 * sp2C));
                (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_13 * sp28));
                (*(f32 *)((u8 *)(arg4) + 4)) = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                var_f0_2 = -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                goto block_98;
            }
            temp_f4_14 = ((f32) (*(s16 *)((u8 *)(arg2) + 0xA)) - sp10) / sp20;
            temp_f2_17 = sp14 + (temp_f4_14 * sp24);
            var_v0 = 0;
            if ((f32) (*(s16 *)((u8 *)(arg2) + 6)) <= temp_f2_17) {
                var_v0 = 0;
                if (temp_f2_17 <= (f32) (*(s16 *)((u8 *)(arg2) + 8))) {
                    (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_14 * sp2C));
                    (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_14 * sp28));
                    (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                    var_f0_2 = -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                    goto block_98;
                }
            }

            return var_v0;
        }
        temp_v0 = (*(s16 *)((u8 *)(arg2) + 0xC));
        temp_f12 = (f32) temp_v0;
        if (!(temp_f12 < sp10)) {
            var_v0 = 1;
            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 4));
            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) (*(f32 *)((u8 *)(arg0) + 0));
            (*(f32 *)((u8 *)(arg4) + 4)) = 0.0f;
            (*(f32 *)((u8 *)(arg4) + 0)) = (f32) D_800754B0;

            return var_v0;
        }
        if (!(sp18 <= temp_f12)) {
            return 0;
        }
        if (sp14 < temp_f16) {
            temp_f4_15 = (temp_f16 - sp14) / sp24;
            temp_f2_18 = sp10 + (temp_f4_15 * sp20);
            if ((temp_f10_3 <= temp_f2_18) && (temp_f2_18 <= temp_f12)) {
                (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_15 * sp2C));
                (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_15 * sp28));
                (*(f32 *)((u8 *)(arg4) + 4)) = (f32) -angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                var_f0_2 = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
                goto block_99;
            }
            var_f4 = ((f32) temp_v0 - sp10) / sp20;
            temp_f2_19 = sp14 + (var_f4 * sp24);
            var_v0 = 0;
            if ((f32) (*(s16 *)((u8 *)(arg2) + 6)) <= temp_f2_19) {
                if (!(temp_f2_19 <= (f32) (*(s16 *)((u8 *)(arg2) + 8)))) {
                    return 0;
                }
                goto block_97;
            }

            return var_v0;
        }
        if (!(temp_f14_2 < sp14)) {
            var_f4 = (temp_f12 - sp10) / sp20;
            temp_f2_20 = sp14 + (var_f4 * sp24);
            var_v0 = 0;
            if ((temp_f16 <= temp_f2_20) && (temp_f2_20 <= temp_f14_2)) {
                goto block_97;
            }

            return var_v0;
        }
        temp_f4_16 = (temp_f14_2 - sp14) / sp24;
        temp_f2_21 = sp10 + (temp_f4_16 * sp20);
        if ((temp_f10_3 <= temp_f2_21) && (temp_f2_21 <= temp_f12)) {
            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (temp_f4_16 * sp2C));
            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (temp_f4_16 * sp28));
            (*(f32 *)((u8 *)(arg4) + 4)) = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
            var_f0_2 = -angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
            goto block_98;
        }
        var_f4 = ((f32) (*(s16 *)((u8 *)(arg2) + 0xC)) - sp10) / sp20;
        temp_f2_22 = sp14 + (var_f4 * sp24);
        var_v0 = 0;
        if ((f32) (*(s16 *)((u8 *)(arg2) + 6)) <= temp_f2_22) {
            if (!(temp_f2_22 <= (f32) (*(s16 *)((u8 *)(arg2) + 8)))) {
                return 0;
            }
block_97:
            (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 4)) + (var_f4 * sp2C));
            (*(f32 *)((u8 *)(arg3) + 0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0)) + (var_f4 * sp28));
            (*(f32 *)((u8 *)(arg4) + 4)) = angleSin((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
            var_f0_2 = angleCos((u32) (*(u16 *)((u8 *)(arg2) + 0x10)));
block_98:
block_99:
            (*(f32 *)((u8 *)(arg4) + 0)) = var_f0_2;
            return 1;
        }

        return var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", spatialBoxToLocal);
INCLUDE_ASM("span_1000", spatialRayCastBoxSweep);
#endif
void spatialBoxGetCorners(void *source, void *output) {
    QueryBox *area = source;
    PointZX *out = output;
    f32 s = -angleSin((u16)area->heading);
    f32 c = angleCos((u16)area->heading);

    out[0].x = ((c * (f32)area->minX) - (s * (f32)area->minZ)) + (f32)area->x;
    out[0].z = (s * (f32)area->minX) + (c * (f32)area->minZ) + (f32)area->z;
    out[1].x = ((c * (f32)area->maxX) - (s * (f32)area->minZ)) + (f32)area->x;
    out[1].z = (s * (f32)area->maxX) + (c * (f32)area->minZ) + (f32)area->z;
    out[2].x = ((c * (f32)area->maxX) - (s * (f32)area->maxZ)) + (f32)area->x;
    out[2].z = (s * (f32)area->maxX) + (c * (f32)area->maxZ) + (f32)area->z;
    out[3].x = ((c * (f32)area->minX) - (s * (f32)area->maxZ)) + (f32)area->x;
    out[3].z = (s * (f32)area->minX) + (c * (f32)area->maxZ) + (f32)area->z;
}

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_80107168.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_80091a60.h"

/* Both callees end in add.s to f0 and jr ra. Each takes the low 16 bits
 * of a0, interpolates a single precision table, and returns f32. */

s32 spatialBoxesSeparated(struct QueryBox *dst, struct QueryBox *base,
                     struct QueryBox *other)
{
    f32 points[4][2];
    f32 bounds[4];
    f32 dx;
    f32 dy;
    f32 cosine;
    f32 sine;
    s32 i;
    f32 rotated_x;
    f32 rotated_y;
    s16 x;
    s16 y;

    dx = other->x - base->x;
    dy = other->z - base->z;
    cosine = angleCos((u16)base->heading);
    sine = angleSin((u16)base->heading);
    rotated_x = cosine * dx - sine * dy;
    rotated_y = sine * dx + cosine * dy;
    x = (s16)(s32)rotated_x;
    y = (s16)(s32)rotated_y;
    dst->x = x;
    dst->z = y;
    dst->heading = (u16)other->heading - (u16)base->heading;
    dst->minX = other->minX;
    dst->maxX = other->maxX;
    dst->minZ = other->minZ;
    dst->maxZ = other->maxZ;
    spatialBoxGetCorners(dst, points);
    bounds[1] = bounds[0] = points[0][1];
    bounds[3] = bounds[2] = points[0][0];
    for (i = 1; i < 4; i++) {
        if (points[i][1] < bounds[0]) bounds[0] = points[i][1];
        if (points[i][1] > bounds[1]) bounds[1] = points[i][1];
        if (points[i][0] < bounds[2]) bounds[2] = points[i][0];
        if (points[i][0] > bounds[3]) bounds[3] = points[i][0];
    }
    if ((f32)base->maxX < bounds[0]) return 1;
    if (bounds[1] < (f32)base->minX) return 1;
    if ((f32)base->maxZ < bounds[2]) return 1;
    if (bounds[3] < (f32)base->minZ) return 1;
    return 0;
}

s32 spatialBoxesCollide(QueryBox *a, QueryBox *b, f32 *normal) {
    QueryBox localA;
    QueryBox localB;
    f32 dx;
    f32 dz;
    f32 cosine;
    f32 sine;
    f32 negSine;
    f32 normalSine;
    f32 normalCosine;

    if (spatialBoxesSeparated(&localA, a, b)) {
        return 0;
    }
    if (spatialBoxesSeparated(&localB, b, a)) {
        return 0;
    }
    dx = a->x - b->x;
    dz = a->z - b->z;
    cosine = angleCos((u16)b->heading);
    sine = angleSin((u16)b->heading);
    localA.x = cosine * dx - sine * dz;
    localA.z = sine * dx + cosine * dz;
    localA.heading = a->heading - b->heading;
    localA.minX = a->minX;
    localA.maxX = a->maxX;
    localA.minZ = a->minZ;
    localA.maxZ = a->maxZ;
    normalSine = angleSin((u16)b->heading);
    negSine = -normalSine;
    normalCosine = angleCos((u16)b->heading);
    normal[1] = 0.0f;
    normal[0] = 0.0f;
    if (localA.x < 0) {
        normal[0] = normalSine;
        normal[1] = -normalCosine;
    } else if (localA.x > 0) {
        normal[1] = normalCosine;
        normal[0] = negSine;
    }
    if (localA.z < 0) {
        normal[1] = normal[1] + negSine;
        normal[0] = normal[0] - normalCosine;
    } else if (localA.z > 0) {
        normal[1] = normal[1] - negSine;
        normal[0] = normal[0] + normalCosine;
    }
    return 1;
}
