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

/**
 * Take the first free record of the grid and put it at the front of the used ones.
 * @param index the number of that record
 */
static inline void spatialRecordTake(s32 index) {
    D_803B8234 = D_803B8248[index].next;
    D_803B8248[D_803B8234].prev = -1;
    if (D_803B8240 != -1) {
        D_803B8248[D_803B8240].prev = index;
    }
    D_803B8248[index].prev = -1;
    D_803B8248[index].next = D_803B8240;
    D_803B8240 = index;
}

/**
 * Put a body with a turned box on the grid.
 * @param owner what the body belongs to
 * @param x the place along x
 * @param z the place along z
 * @param minX the lower x of the box
 * @param maxX the upper x
 * @param minZ the lower z
 * @param maxZ the upper z
 * @param mode what the body counts as
 * @param heading the heading
 * @return the number of its record, or -1 when it is off the grid or no record is free
 */
s32 spatialRecordInsert(s32 owner, s32 x, s32 z, s32 minX, s32 maxX, s32 minZ, s32 maxZ, u16 mode, u16 heading) {
    SpatialRecord *record;
    s32 centerX, centerZ;
    s32 index;
    s32 row, col;
    u32 i;

    if (D_803B8234 == -1) {
        return -1;
    }
    if (x < -D_803B8238 || x > D_803B8238 || z < -D_803B823C || z > D_803B823C) {
        return -1;
    }
    D_auto_803C4D68++;
    centerX = x;
    centerZ = z;
    x += D_803B8238;
    z += D_803B823C;
    index = D_803B8234;
    spatialRecordTake(index);
    record = &D_803B8248[index];
    areaBoxInit(&record->body, centerX, centerZ, minX, maxX, minZ, maxZ, heading);
    record->mode = mode;
    record->owner = owner;
    if (minX + maxX < 0x400 && minZ + maxZ < 0x400) {
        for (i = 0; i < 4; i++) {
            row = (x + D_80142B50[i]) >> 11;
            col = (z + D_80142B60[i]) >> 11;
            record->cellLinks[i] = D_803B75B0[i][row][col];
            D_803B75B0[i][row][col] = index;
        }
    } else {
        record->cellLinks[0] = D_803B8230;
        D_803B8230 = index;
    }
    return index;
}

/**
 * Put a round body on the grid.
 * @param owner what the body belongs to
 * @param x the place along x
 * @param z the place along z
 * @param radius the radius
 * @param mode what the body counts as
 * @return the number of its record, or -1 when it is off the grid or no record is free
 */
s32 spatialCellIndexForPoint(s32 owner, s32 x, s32 z, s32 radius, u16 mode) {
    SpatialRecord *record;
    s32 centerX, centerZ;
    s32 index;
    s32 row, col;
    u32 i;

    if (D_803B8234 == -1) {
        return -1;
    }
    if (x < -D_803B8238 || x > D_803B8238 || z < -D_803B823C || z > D_803B823C) {
        return -1;
    }
    D_auto_803C4D68++;
    centerX = x;
    centerZ = z;
    x += D_803B8238;
    z += D_803B823C;
    index = D_803B8234;
    spatialRecordTake(index);
    record = &D_803B8248[index];
    record->body.x = centerX;
    record->body.z = centerZ;
    record->body.heading = 0;
    record->body.flags = 0x10;
    record->body.radius = radius;
    record->mode = mode;
    record->owner = owner;
    for (i = 0; i < 4; i++) {
        row = (x + D_80142B50[i]) >> 11;
        col = (z + D_80142B60[i]) >> 11;
        record->cellLinks[i] = D_803B75B0[i][row][col];
        D_803B75B0[i][row][col] = index;
    }
    return index;
}
#include "shared/bt_span_1000_code_80107168.h"

              /* size 0x0 */

s32 returnMinusOne7168(void) {
    return -1;
}

/**
 * Take a body off the grid and free its record.
 * @param id the number of its record |
 */
void spatialRecordRemove(s32 id) {
    s32 baseX, baseZ;
    s32 row, col;
    s16 current, next;
    s16 previous, last;
    u32 i;
    s32 removed;

    if (id == -1) {
        return;
    }
    removed = 0;
    if (D_803B8248[id].prev != -1) {
        D_803B8248[D_803B8248[id].prev].next = D_803B8248[id].next;
        if (D_803B8248[id].next != -1) {
            D_803B8248[D_803B8248[id].next].prev = D_803B8248[id].prev;
        }
    } else {
        D_803B8240 = D_803B8248[id].next;
        if (D_803B8240 != -1) {
            D_803B8248[D_803B8240].prev = -1;
        }
    }
    D_803B8248[id].prev = -1;
    D_803B8248[id].next = D_803B8234;
    if (D_803B8234 != -1) {
        D_803B8248[D_803B8234].prev = id;
    }
    D_803B8234 = id;
    baseX = D_803B8248[id].body.x + D_803B8238;
    baseZ = D_803B8248[id].body.z + D_803B823C;
    for (i = 0; i < 4; i++) {
        row = (baseX + D_80142B50[i]) >> 11;
        col = (baseZ + D_80142B60[i]) >> 11;
        current = D_803B75B0[i][row][col];
        if (current == id) {
            D_803B75B0[i][row][col] = D_803B8248[id].cellLinks[i];
            removed = 1;
        } else {
            while (current != -1) {
                next = D_803B8248[current].cellLinks[i];
                if (next == id) {
                    D_803B8248[current].cellLinks[i] = D_803B8248[id].cellLinks[i];
                    removed = 1;
                    break;
                }
                current = next;
            }
        }
        if (removed) {
            D_803B8248[id].cellLinks[i] = -1;
        }
    }
    previous = -1;
    for (last = D_803B8230; last != -1; last = D_803B8248[last].cellLinks[0]) {
        if (id == last) {
            if (last == D_803B8230) {
                D_803B8230 = D_803B8248[last].cellLinks[0];
                D_803B8248[last].cellLinks[0] = -1;
                return;
            }
            if (previous != -1) {
                D_803B8248[previous].cellLinks[0] = D_803B8248[id].cellLinks[0];
            }
            D_803B8248[id].cellLinks[0] = -1;
            return;
        }
        previous = last;
    }
}

/**
 * Move a body to a new place and list it in the cells that it now is in.
 * @param id the number of its record
 * @param x the place along x
 * @param z the place along z
 * @param heading the heading |
 */
void spatialSampleMotionAt(s32 id, s32 x, s32 z, u16 heading) {
    SpatialRecord *record;
    s32 centerX, centerZ, oldX, oldZ;
    s32 row, col, oldRow, oldCol;
    s16 current, next;
    u32 i;
    s32 removed;

    if (id == -1) {
        return;
    }
    if (x < -D_803B8238 || x > D_803B8238 || z < -D_803B823C || z > D_803B823C) {
        return;
    }
    removed = 0;
    centerX = x;
    centerZ = z;
    x += D_803B8238;
    z += D_803B823C;
    record = &D_803B8248[id];
    oldX = record->body.x + D_803B8238;
    oldZ = record->body.z + D_803B823C;
    for (i = 0; i < 4; i++) {
        oldRow = (oldX + D_80142B50[i]) >> 11;
        oldCol = (oldZ + D_80142B60[i]) >> 11;
        row = (x + D_80142B50[i]) >> 11;
        col = (z + D_80142B60[i]) >> 11;
        if ((oldRow == row) & (oldCol == col)) {
            continue;
        }
        current = D_803B75B0[i][oldRow][oldCol];
        if (current == id) {
            D_803B75B0[i][oldRow][oldCol] = D_803B8248[id].cellLinks[i];
            removed = 1;
        } else {
            while (current != -1) {
                next = D_803B8248[current].cellLinks[i];
                if (next == id) {
                    D_803B8248[current].cellLinks[i] = D_803B8248[id].cellLinks[i];
                    removed = 1;
                    break;
                }
                current = next;
            }
        }
        record->cellLinks[i] = -1;
        if (!removed) {
            return;
        }
        record->cellLinks[i] = D_803B75B0[i][row][col];
        D_803B75B0[i][row][col] = id;
    }
    recordSetThree(&record->body, centerX, centerZ, heading);
}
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
/**
 * List the bodies that a body touches, at most 16.
 * @param id the number of its record
 * @param results where the hits go
 * @param count where their number goes
 * @return 1 when it touches one, else 0
 */
u8 spatialBodyCollidesAny(s32 id, SegmentHit *results, s32 *count) {
    SpatialCells cells;
    f32 normal[2];
    s32 baseX;
    s32 baseZ;
    SpatialRecord *self;
    SpatialRecord *other;
    s32 cellCount;
    s32 found;
    s32 i;
    s32 j;
    s32 row;
    s32 col;
    s32 layer;
    s16 index;
    f32 dx;
    f32 dz;
    f32 dist;
    u8 hit;
    u8 known;
    u8 overlap;
    SegmentHit *seen;
    SegmentHit *first;

    if (id == -1) {
        return 0;
    }
    found = 0;
    overlap = 0;
    baseX = D_803B8248[id].body.x;
    baseZ = D_803B8248[id].body.z;
    self = &D_803B8248[id];
    cellCount = 0;
    baseX += D_803B8238;
    baseZ += D_803B823C;
    first = results;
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
            index = D_803B75B0[layer][row][col];
        } else {
            index = D_803B8230;
            layer = 0;
        }
        while (index != -1) {
            other = &D_803B8248[index];
            if (!(other->mode & 0x20) && index != id) {
                dx = self->body.x - other->body.x;
                dz = self->body.z - other->body.z;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < (f32)(self->body.radius + other->body.radius)) {
                    if ((u16)other->body.flags & 0x10) {
                        hit = spatialBoxToLocal(other->body.x, other->body.z, &self->body);
                    } else {
                        hit = spatialBoxesCollide(&self->body, &other->body, normal);
                    }
                    if (hit) {
                        overlap = 1;
                        known = 0;
                        seen = first;
                        if (other->owner) {
                            for (j = 0; j < found; j++, seen++) {
                                if ((s32)seen->object == other->owner) {
                                    known = 1;
                                    break;
                                }
                            }
                        }
                        if (!known) {
                            results->object = (struct QueryObject *)other->owner;
                            results->x = 0.0f;
                            results->z = 0.0f;
                            results++;
                            found++;
                        }
                        if (found >= 16) {
                            break;
                        }
                    }
                }
            }
            index = other->cellLinks[layer & 3];
        }
    }
    *count = found;
    return overlap;
}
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
/**
 * List the owners of the bodies that reach into a circle, at most 32.
 * @param x the middle along x
 * @param z the middle along z
 * @param radius the radius
 * @param mask the kinds of body that count
 * @param results where the owners go
 * @param count where their number goes
 * @return 1 when there is one, else 0
 */
s32 spatialCollectInRadius(s32 x, s32 z, s32 radius, u16 mask, NearbyBody *results, s32 *count) {
    s32 baseX, baseZ;
    NearbyBody *first, *seen;
    s32 layer, row, col, j;
    s32 found = 0;
    u8 any = 0;
    s16 id;
    f32 dx, dz;
    u8 known;

    first = results;
    baseX = x + D_803B8238;
    baseZ = z + D_803B823C;
    for (layer = 0; layer < 5; layer++) {
        if (layer < 4) {
            row = (baseX + D_80142B50[layer]) >> 11;
            col = (baseZ + D_80142B60[layer]) >> 11;
            if ((row >= 20) | (col >= 20)) {
                continue;
            }
            if ((row < 0) | (col < 0)) {
                continue;
            }
            id = D_803B75B0[layer][row][col];
        } else {
            id = D_803B8230;
        }
        while (id != -1) {
            dx = x - D_803B8248[id].body.x;
            dz = z - D_803B8248[id].body.z;
            if (mask & D_803B8248[id].mode) {
                if (sqrtf(dx * dx + dz * dz) < (f32)(radius + D_803B8248[id].body.radius)) {
                    any = 1;
                    known = 0;
                    seen = first;
                    if (D_803B8248[id].owner) {
                        for (j = 0; j < found; j++, seen++) {
                            if (seen->owner == D_803B8248[id].owner) {
                                known = 1;
                                break;
                            }
                        }
                    }
                    if (!known) {
                        results->owner = D_803B8248[id].owner;
                        results++;
                        found++;
                    }
                    if (found >= 32) {
                        break;
                    }
                }
            }
            id = D_803B8248[id].cellLinks[layer & 3];
        }
    }
    *count = found;
    return any;
}

typedef struct SpatialHit {
    s32 owner;
    f32 x, y, z;
    f32 normal[2];
} SpatialHit;

/**
 * A number times itself.
 * @param value the number
 * @return its square
 */
static inline s32 squareInt(s32 value) {
    return value * value;
}

/**
 * Find the body nearest to the start of a line that the line meets, among all bodies.
 * @param start where the line starts
 * @param end where it ends
 * @param mask the kinds of body that count
 * @param hit where the hit goes
 * @param ignore the owner to leave out
 * @return 1 when it meets one, else 0
 */
s32 spatialRayCastInt(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore) {
    f32 point[2], normal[2];
    f32 best, distance;
    s16 id;
    s32 found;
    s32 wanted = mask;

    if (!integerSqrt(squareInt(end[1] - start[1]) + squareInt(end[0] - start[0]))) {
        return 0;
    }
    best = 3.4e+38f;
    found = 0;
    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        if ((D_803B8248[id].mode & wanted) && D_803B8248[id].owner != ignore) {
            if ((u8)spatialRayCastBoxSweep(start, end, &D_803B8248[id].body, point, normal)) {
                distance = squareInt(start[1] - point[1]) + squareInt(start[0] - point[0]);
                found = 1;
                if (distance < best) {
                    best = distance;
                    hit->owner = D_803B8248[id].owner;
                    hit->x = point[1];
                    hit->z = point[0];
                    hit->normal[1] = normal[1];
                    hit->normal[0] = normal[0];
                }
            }
        }
    }
    return found;
}

/**
 * How many half cells a distance goes across.
 * @param distance the distance, of either sign
 * @return the number, not rounded
 */
static inline f32 cellsAcross(f32 distance) {
    return distance < 0 ? -distance / 1024.0f : distance / 1024.0f;
}

#ifdef NON_MATCHING
s32 spatialRayCast(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore) {
    f32 point[2], normal[2];
    f32 best = 3.4e+38f;
    f32 dz, dx;
    f32 startX, startZ;
    f32 across, down, stepX, stepZ, sx, sz, distance;
    s32 x, z, row, col, i, layer, steps;
    s32 found = 0;
    s32 wanted = mask;
    s16 id;
    SpatialRecord *other;

    dx = end[1] - start[1];
    dz = end[0] - start[0];
    startX = start[1];
    startZ = start[0];
    across = dx < 0 ? -dx / 1024.0f : dx / 1024.0f;
    down = dz < 0 ? -dz / 1024.0f : dz / 1024.0f;
    across = across < 1.0f ? 1.0f : across;
    down = down < 1.0f ? 1.0f : down;
    stepX = 0.0f;
    stepZ = 0.0f;
    if (across >= down) {
        steps = across;
        if (across != 0.0f) {
            stepX = dx / across;
            stepZ = dz / across;
            dx = stepX;
            dz = stepZ;
        }
    } else {
        steps = down;
        if (down != 0.0f) {
            stepX = dx / down;
            stepZ = dz / down;
            dx = stepX;
            dz = stepZ;
        }
    }
    sx = dx / 2.0f;
    sz = dz / 2.0f;
    x = (s32)(start[1] + sx) + D_803B8238;
    z = (s32)(start[0] + sz) + D_803B823C;
    for (i = 0; i <= steps; i++) {
        for (layer = 0; layer < 5; layer++) {
            if (layer < 4) {
                row = (x + D_80142B50[layer]) >> 11;
                col = (z + D_80142B60[layer]) >> 11;
                if ((row >= 20) | (col >= 20)) {
                    continue;
                }
                if ((row < 0) | (col < 0)) {
                    continue;
                }
                id = D_803B75B0[layer][row][col];
            } else {
                id = D_803B8230;
            }
            while (id != -1) {
                other = &D_803B8248[id];
                if ((wanted & other->mode) && other->owner != ignore) {
                    if ((u8)spatialRayCastBoxSweep(start, end, &other->body, point, normal)) {
                        sx = startX - point[1];
                        sz = startZ - point[0];
                        distance = sx * sx + sz * sz;
                        found = 1;
                        if (distance < best) {
                            best = distance;
                            hit->owner = other->owner;
                            hit->x = point[1];
                            hit->z = point[0];
                            hit->normal[1] = normal[1];
                            hit->normal[0] = normal[0];
                        }
                    }
                }
                id = other->cellLinks[layer & 3];
            }
        }
        x = (s32)(x + stepX);
        z = (s32)(z + stepZ);
    }
    return found;
}
#else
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
    f32 local[2];
    f32 dx, dz, sine, cosine, minus, turnedX, turnedZ;

    dx = x - box->x;
    dz = z - box->z;
    if (box->flags & 1) {
        local[1] = dx;
        local[0] = dz;
    } else {
        sine = angleSin((u16)box->heading);
        cosine = angleCos((u16)box->heading);
        local[1] = cosine * dx - sine * dz;
        local[0] = sine * dx + cosine * dz;
    }
    if (local[1] < box->minX || box->maxX < local[1] || local[0] < box->minZ || box->maxZ < local[0]) {
        return 0;
    }
    return 1;
}

#include "game/navigation_data.h"

/* Test the line of the box sweep against one side of the box, and leave the sweep with 1 when they meet. `across` is the
 * place of the axis the side is on (0 is z and 1 is x), `along` that of the other axis, on which the side goes from low to high. */
#define CROSS_SIDE(across, along, edge, low, high, normalX, normalZ) \
    part = (box->edge - from[across]) / step[across]; \
    place = from[along] + part * step[along]; \
    if (place >= box->low && place <= box->high) { \
        point[1] = start[1] + part * delta[1]; \
        point[0] = start[0] + part * delta[0]; \
        normal[1] = normalX((u16)box->heading); \
        normal[0] = normalZ((u16)box->heading); \
        return 1; \
    }
#define CROSS_MIN_X CROSS_SIDE(1, 0, minX, minZ, maxZ, -angleCos, angleSin)
#define CROSS_MAX_X CROSS_SIDE(1, 0, maxX, minZ, maxZ, angleCos, -angleSin)
#define CROSS_MIN_Z CROSS_SIDE(0, 1, minZ, minX, maxX, -angleSin, -angleCos)
#define CROSS_MAX_Z CROSS_SIDE(0, 1, maxZ, minX, maxX, angleSin, angleCos)

s32 spatialRayCastBoxSweep(f32 *start, f32 *end, struct QueryBox *box, f32 *point, f32 *normal) {
    f32 from[2];
    f32 to[2];
    f32 step[2];
    f32 delta[2];
    f32 sine, cosine, part, place;

    delta[1] = end[1] - start[1];
    delta[0] = end[0] - start[0];
    if (delta[1] == 0.0f && delta[0] == 0.0f) {
        return 0;
    }
    if (box->flags & 1) {
        from[1] = start[1] - box->x;
        from[0] = start[0] - box->z;
        step[1] = delta[1];
        step[0] = delta[0];
        to[1] = end[1] - box->x;
        to[0] = end[0] - box->z;
    } else {
        sine = angleSin((u16)box->heading);
        cosine = angleCos((u16)box->heading);
        from[1] = cosine * (start[1] - box->x) + -sine * (start[0] - box->z);
        from[0] = sine * (start[1] - box->x) + cosine * (start[0] - box->z);
        step[1] = cosine * delta[1] + -sine * delta[0];
        step[0] = sine * delta[1] + cosine * delta[0];
        to[1] = from[1] + step[1];
        to[0] = from[0] + step[0];
    }
    if (from[1] < box->minX) {
        if (!(to[1] >= box->minX)) {
            return 0;
        }
        if (from[0] < box->minZ) {
            if (to[0] >= box->minZ) {
                CROSS_MIN_Z
            }
            CROSS_MIN_X
        } else if (from[0] > box->maxZ) {
            if (to[0] <= box->maxZ) {
                CROSS_MAX_Z
            }
            CROSS_MIN_X
            return 0;
        } else {
            CROSS_MIN_X
        }
        return 0;
    } else if (from[1] > box->maxX) {
        if (!(to[1] <= box->maxX)) {
            return 0;
        }
        if (from[0] < box->minZ) {
            if (to[0] >= box->minZ) {
                CROSS_MIN_Z
            }
            CROSS_MAX_X
        } else if (from[0] > box->maxZ) {
            if (to[0] <= box->maxZ) {
                CROSS_MAX_Z
            }
            CROSS_MAX_X
            return 0;
        } else {
            CROSS_MAX_X
        }
        return 0;
    } else if (from[0] < box->minZ) {
        if (!(to[0] >= box->minZ)) {
            return 0;
        }
        if (from[1] < box->minX) {
            CROSS_MIN_X
            CROSS_MIN_Z
        } else if (from[1] > box->maxX) {
            CROSS_MAX_X
            CROSS_MIN_Z
            return 0;
        } else {
            CROSS_MIN_Z
        }
        return 0;
    } else if (from[0] > box->maxZ) {
        if (!(to[0] <= box->maxZ)) {
            return 0;
        }
        if (from[1] < box->minX) {
            CROSS_MIN_X
            CROSS_MAX_Z
        } else if (from[1] > box->maxX) {
            CROSS_MAX_X
            CROSS_MAX_Z
            return 0;
        } else {
            CROSS_MAX_Z
        }
        return 0;
    }
    point[1] = start[1];
    point[0] = start[0];
    normal[1] = 0.0f;
    normal[0] = 1.0f;
    return 1;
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
