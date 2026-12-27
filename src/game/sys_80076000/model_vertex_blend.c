#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008f248.h"
#include <ultra64.h>
#include "span_1000/code_8008f4ec.h"

struct Unknown800917C4;

/**
 * Weigh a moment of a span on a parabola.
 *
 * @behavior Return 256 times one minus the square of the distance from the end over the square of the duration, so
 * the weight is 0 at elapsed 0 and 256 when elapsed equals the duration.
 *
 * @param elapsed time passed since the start of the span
 * @param duration length of the span, not zero
 * @return weight in 1/256 steps
 */
s32 fadeParabolaWeight(s32 elapsed, s32 duration) {
    s32 remaining = duration - elapsed;

    return ((duration * duration - remaining * remaining) << 8) / (duration * duration);
}


/*
 * Copies the two 16-bit fields at offsets 8 and 0xA from one structure to
 * another.  Both loads are `lhu` and both stores are `sh`, which fixes the
 * fields as unsigned 16-bit halfwords, and the single register reused for both
 * copies is what a named temporary variable produces.
 */



void recordCopyUnk8UnkA(Unknown800917C4 *src, Unknown800917C4 *dst) {
    unsigned short value;

    value = src->unk8;
    dst->unk8 = value;
    value = src->unkA;
    dst->unkA = value;
}

struct E;




/* pairArrayCopy -- copies the pair of halfwords at 0x8 and 0xA from each of n 16-byte records to another array. */


void pairArrayCopy(int n, E *src, E *dst) {
    int i;
    for (i = 0; i < n; i++) {
        dst[i].a = src[i].a;
        dst[i].b = src[i].b;
    }
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"

typedef struct Record80091814A {
    u8 value00;
    u8 reserved01[0x1];
    u16 value02;
    void *value04;
} Record80091814A;

typedef struct Record80091814B {
    u8 reserved00[0x8];
    u16 value08;
    u16 value0A;
} Record80091814B;

void displayListCopyVertexTexCoords(s32 *arg0, s32 arg1) {
    s32 *var_t1;
    s32 var_t0;
    u16 temp_v0;
    u32 temp_v1;
    void *var_a2;
    void *var_a3;

    if (*arg0 != 0xB8000000) {
        var_t1 = arg0;
        do {
            if (((Record80091814A *)var_t1)->value00 == 4) {
                var_a2 = ((Record80091814A *)var_t1)->value04;
                var_t0 = 0;
                temp_v1 = (u16) ((Record80091814A *)var_t1)->value02 >> 0xA;
                if (temp_v1 != 0) {
                    var_a3 = arg1 + ((u8 *)var_a2 - (u8 *)arg0);
                    do {
                        ((Record80091814B *)var_a3)->value08 = (u16) ((Record80091814B *)var_a2)->value08;
                        temp_v0 = ((Record80091814B *)var_a2)->value0A;
                        var_t0 += 1;
                        var_a2 += 0x10;
                        ((Record80091814B *)var_a3)->value0A = temp_v0;
                        var_a3 += 0x10;
                    } while (var_t0 < (s32) temp_v1);
                }
            }
            var_t1 += 2;
        } while (*var_t1 != 0xB8000000);
    }
}
#else
INCLUDE_ASM("span_1000", displayListCopyVertexTexCoords);
#endif

#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void colorPointLerp(s32 t, Unknown8009189C *start, Unknown8009189C *end, Unknown8009189C *out)
{
    out->value00 = start->value00 + (((end->value00 - start->value00) * t) >> 8);
    out->value02 = start->value02 + (((end->value02 - start->value02) * t) >> 8);
    out->value04 = start->value04 + (((end->value04 - start->value04) * t) >> 8);
    out->value0C = start->value0C + (((s32)(end->value0C - start->value0C) * t) >> 8);
    out->value0D = start->value0D + (((s32)(end->value0D - start->value0D) * t) >> 8);
    out->value0E = start->value0E + (((s32)(end->value0E - start->value0E) * t) >> 8);
}

void colorPointLerpArray(s32 t, s32 count, Unknown8009189C *start, Unknown8009189C *end, Unknown8009189C *out)
{
    s32 i;

    for (i = 0; i < count; i++) {
        out[i].value00 = start[i].value00 + (((end[i].value00 - start[i].value00) * t) >> 8);
        out[i].value02 = start[i].value02 + (((end[i].value02 - start[i].value02) * t) >> 8);
        out[i].value04 = start[i].value04 + (((end[i].value04 - start[i].value04) * t) >> 8);
        out[i].value0C = start[i].value0C + (((s32)(end[i].value0C - start[i].value0C) * t) >> 8);
        out[i].value0D = start[i].value0D + (((s32)(end[i].value0D - start[i].value0D) * t) >> 8);
        out[i].value0E = start[i].value0E + (((s32)(end[i].value0E - start[i].value0E) * t) >> 8);
    }
}

#ifdef NON_MATCHING
/* Intermediate frames keep the destination texture coordinates and alpha.
 * The low half of the shifted product also handles descending components. */
static s16 sceneBlendComponent(s32 from, s32 to, s32 weight) {
    return from + (((u32)(to - from) * weight) >> 8);
}

void modelBlendVertices(s32 weight, Gfx *start, Gfx *end, Gfx *output) {
    Gfx *source = weight == 256 ? end : start;
    Vtx *from, *to, *dst;
    u32 command, offset, count;
    s32 i, axis;

    for (i = 0; start[i].words.w0 != ((u32)G_ENDDL << 24); i++) {
        command = source[i].words.w0;
        if ((command >> 24) != G_VTX) {
            continue;
        }
        from = (Vtx *)source[i].words.w1;
        offset = (u8 *)from - (u8 *)source;
        dst = (Vtx *)((u8 *)output + offset);
        count = (command >> 10) & 63;
        if (weight == 0 || weight == 256) {
            bcopy(from, dst, count * sizeof(Vtx));
            continue;
        }
        to = (Vtx *)((u8 *)end + offset);
        for (; count != 0; count--, from++, to++, dst++) {
            for (axis = 0; axis < 3; axis++) {
                dst->v.ob[axis] = sceneBlendComponent(from->v.ob[axis], to->v.ob[axis], weight);
                dst->v.cn[axis] = sceneBlendComponent(from->v.cn[axis], to->v.cn[axis], weight);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", modelBlendVertices);
#endif
Unknown80091CA4 *effectKind13Create(s32 value0C, s32 value10, s32 value14)
{
    Unknown80091CA4 *effect;

    effect = effectAllocate(0, 0x13, sizeof(Unknown80091CA4));
    if (effect == 0) {
        return 0;
    }
    effect->value0C = value0C;
    effect->value10 = value10;
    effect->value14 = value14;
    return effect;
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_800e0b00.h"
#include "game/sys_80076000.h"
/* effectFinishReturn2 -- stores 2 through its second argument and returns 2. */

int effectFinishReturn2(void *unused, int *out) {
    *out = 2;
    return 2;
}

void sceneStartEffectFromRecord(Data80135834Ptr *arg0) {
    sceneDrawModelIfSphereVisible(sceneGet(), arg0->unkC, 0, arg0->unk10, 6, 0, arg0->unk14, D_80071E90);
}

Unknown80091D6C *effectSpawnKind09(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 flags, u8 value0C)
{
    Unknown80091D6C *effect;
    Unknown80091D6CPart3 *context;
    Unknown80091D6CPart2 *slot;
    Unknown80091D6CPart1 *entry;

    effect = effectAllocate(0, 9, 0x20);
    if (effect == 0) {
        return 0;
    }
    effect->value0C = value0C;
    effect->value12 = index;
    context = sceneGet();
    entry = &context->value568[effect->value12];
    slot = &context->value56C[entry->value52];
    effect->value14 = spatialRecordInsert(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0x56, flags);
    {
        Unknown80091D6C *e = effect;
        u8 v = slot->value00;
        e->value0E = 0;
        e->value10 = 0;
        e->value1C = 0xA;
        e->value18 = 0;
        e->value0D = v;
        return e;
    }
}
Unknown80091E98Part3 *effectSpawnKind05Sprite(s32 group, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7,
                                 s32 flags, u8 arg9) {
    Unknown80091E98Part3 *effect;
    Unknown80091E98Part2 *tables;
    Unknown80091E98 *groupInfo;
    Unknown80091E98Part1 *set;
    s16 attr;
    u8 mode;

    effect = effectAllocate(0, 5, 0x28);
    mode = flags;
    if (effect == 0) {
        return 0;
    }
    effect->value14 = group;
    tables = sceneGet();
    groupInfo = &tables->value568[effect->value14];
    set = &tables->value56C[groupInfo->value52];
    effect->value18 = spatialRecordInsert(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0xF85F, arg7);
    if (flags & 8) {
        effect->value0D = set->value00 - 2;
    } else if (flags & 4) {
        effect->value0D = set->value00 - 1;
    } else {
        effect->value0D = set->value00;
    }
    attr = (-((mode & 0x20) == 0) & 0x11) | 1;
    effect->value0E = 0;
    effect->value10 = 0;
    effect->value0C = mode;
    effect->value12 = attr;
    effect->value24 = 0;
    effect->value1C = 0;
    effect->value16 = arg9;
    return effect;
}
#ifdef NON_MATCHING
typedef struct SceneModelRef {
    u16 reserved00, group;
    u8 reserved04[8];
} SceneModelRef;

void effectKind09Update(Unknown80091D6C *effect, s32 *result) {
    Scene *scene;
    SceneObject *object;
    SceneModelRef *refs;
    SceneModelRange *models, *groups, *current, *start, *end;
    SceneModelPart *parts;
    Gfx *lists;
    f32 position[3];
    u16 model;
    s32 i, left;
    s16 weight;

    if (effect->value0C & 2) {
        scene = sceneGet();
        object = &scene->objects[effect->value12];
        models = (SceneModelRange *)scene->reserved56C + object->alternateModel;
        position[0] = object->x;
        position[1] = 0;
        position[2] = object->z;
        model = models->first + (models->count >= 3 ? 2 : 0);
        if (effect->value0C & 8) {
            effectSpawnModelDebris(model, position, 0, object->heading, 0, effect->value1E, object->flags & 15);
        } else {
            effectSpawnModelDebrisAt(model, position, 0, object->heading, 0, object->flags & 15, 0);
        }
        object->flags &= 15;
        spatialRecordRemove(effect->value14);
        *result = 2;
        return;
    }

    left = 15 - ++effect->value10;
    weight = (225 - left * left) * 256 / 225;
    scene = sceneGet();
    object = &scene->objects[effect->value12];
    models = (SceneModelRange *)scene->reserved56C + object->alternateModel;
    refs = scene->modelRefs;
    groups = scene->modelGroups;
    model = models->first + (u8)effect->value0E;
    current = &groups[refs[object->model].group];
    start = &groups[refs[model].group];
    end = &groups[refs[model + 1].group];
    if (current->count != start->count || current->count != end->count) {
        return;
    }
    if (effect->value10 == 1) {
        soundSetVolumeByNearestPlayer(2, object->x, object->z);
        position[0] = object->x;
        position[1] = 0;
        position[2] = object->z;
        effectSpawnKind26((Unknown800ED8C0 *)position, 7);
        parts = scene->modelParts;
        for (i = 0; i < current->count; i++) {
            parts[current->first + i].frame = parts[end->first + i].frame;
            parts[current->first + i].animation = parts[end->first + i].animation;
        }
    }
    lists = scene->parts;
    parts = scene->modelParts;
    for (i = 0; i < current->count; i++) {
        modelBlendVertices(weight, &lists[parts[start->first + i].part],
                      &lists[parts[end->first + i].part], &lists[parts[current->first + i].part]);
    }
    if (effect->value10 == 15) {
        effect->value10 = 0;
        effect->value0E++;
        modeFlagsClear(effect->value14, 0x44);
        *result = 1;
        object->kind = 0x1C;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind09Update);
#endif

#include <ultra64.h>
#include "shared/bt_player.h"

void quadScaleAboutCenter(PlayerPoint *point) {
    f32 x, z;
    s32 i;

    x = (point[0].x + point[1].x + point[2].x + point[3].x) / 4.0f;
    z = (point[0].z + point[1].z + point[2].z + point[3].z) / 4.0f;
    for (i = 0; i < 4; i++) {
        point[i].x = x + (point[i].x - x) * 1.1f;
        point[i].z = z + (point[i].z - z) * 1.1f;
    }
}

void effectScaleExtents(Unknown8009249C *effect)
{
    f32 scale;

    scale = D_80071E9C;
    effect->value06 = (s32)(effect->value06 * scale);
    effect->value08 = (s32)(effect->value08 * scale);
    effect->value0A = (s32)(effect->value0A * scale);
    effect->value0C = (s32)(effect->value0C * scale);
    effect->value0E = (s32)(effect->value0E * scale);
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_80107168.h"
/**
 * Run the callbacks of every result near a query object.
 *
 * @behavior Scale the query box, collect nearby results and dispatch their callbacks.
 */
void objectQueryRunCallbacks(QueryObject *object) {
    QueryWork work;
    int i;
    float scaledBox3, scaledBox4, scaledBox5, scaledBox6, scaledBox7;
    work.box = D_803B8254[object->index].box;
    scaledBox3 = work.box.values[3] * D_80071EA0;
    scaledBox4 = work.box.values[4] * D_80071EA0;
    scaledBox5 = work.box.values[5] * D_80071EA0;
    scaledBox6 = work.box.values[6] * D_80071EA0;
    scaledBox7 = work.box.values[7] * D_80071EA0;
    work.box.values[3] = (int)scaledBox3;
    work.box.values[4] = (int)scaledBox4;
    work.box.values[5] = (int)scaledBox5;
    work.box.values[6] = (int)scaledBox6;
    work.box.values[7] = (int)scaledBox7;
    spatialQueryBox(&work.box, 0x20, work.results, &work.count);
    for (i = 0; i < work.count; i++) {
        if ((u32)work.results[i] >= 4 && D_802C3804[work.results[i]->kind].callback != 0) {
            D_802C3804[work.results[i]->kind].callback(work.results[i], object, 0, work.callbackData, work.callbackOutput);
        }
    }
}

#ifdef NON_MATCHING
s32 objectComputeBoundingCorners(Scene *, void *, s32);
s32 effectSpawnKind10(s16, s32, s32, s16, s32, s32, s32, s32, s32);
s32 meshDisableKind(u8);
#include "game/contact_data.h"

void effectKind05Update(QueryObject *arg0, s32 *arg1) {
    struct {
        s32 sp28;
        f32 sp2C;
        s32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        void *sp40;
        s32 sp44;
        s16 sp48;
        s16 sp4A;
        s16 sp4C;
        s16 sp4E;
        s16 sp50;
        u8 reserved52[10];
        s32 *sp5C;
        u8 reserved60[4];
        void *sp64;
        u8 reserved68[6];
        u16 sp6E;
        u8 tail[32];
    } local;
    Scene *temp_v0_12;
    Scene *temp_v0_13;
    Scene *temp_v0_14;
    Scene *temp_v0_5;
    SceneModelPart *temp_a1_3;
    SceneModelPart *temp_a2_2;
    SceneModelPart *temp_a3;
    SceneModelPart *temp_a3_2;
    SceneModelPart *temp_t0;
    SceneModelPart *temp_t0_3;
    SpatialRecord *temp_v0_8;
    Unknown8009F34C *temp_a0_3;
    Unknown8009F34C *temp_v0_10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f64 temp_f20;
    f64 temp_f22;
    s16 temp_a0;
    s16 temp_a0_2;
    s32 *temp_t0_2;
    s32 *var_a3;
    s32 temp_s0;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_v0_2;
    s8 temp_v0_11;
    u16 temp_v0_7;
    u32 temp_a1_4;
    u32 temp_v1;
    u32 temp_v1_3;
    u8 *temp_fp;
    u8 temp_a0_5;
    u8 temp_a2;
    u8 temp_s6;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 var_a0;
    void *temp_a0_4;
    void *temp_a0_6;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s2;
    void *temp_s2_2;
    void *temp_s2_3;
    void *temp_s2_4;
    void *temp_s4_2;
    void *temp_s7;
    void *temp_v0_3;
    void *temp_v0_9;
    void *temp_v1_2;
    void *var_a0_2;
    void *var_a1;
    void *var_v0;

    local.sp5C = arg1;
    if (arg0->prefix[0xC] & 1) {
        temp_v0 = arg0->index * 0x28;
        var_s0 = 0;
        temp_s4 = *(&D_803B8254->box.values[1] + temp_v0) - D_803B8238;
        temp_s3 = *(&D_auto_803B8258 + temp_v0) - D_803B823C;
        temp_v0_2 = gameModeGet();
        if (temp_v0_2 > 0) {
            temp_f22 = D_80071EA8;
            temp_f20 = D_auto_80071EB0;
            temp_f26 = D_auto_80071EB8;
            temp_f24 = D_auto_80071EBC;
            do {
                temp_a0 = playerGetRecord(var_s0 & 0xFFFF)->selectedUnit;
                if (temp_a0 != 0xFF) {
                    temp_v0_3 = unitGetRecord(temp_a0);
                    temp_f2 = (f32) temp_s4 - (*(f32 *)((u8 *)(temp_v0_3) + 0x24));
                    temp_f0 = (f32) temp_s3 - (*(f32 *)((u8 *)(temp_v0_3) + 0x2C));
                    temp_f2_2 = (f32) ((f64) ((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) / temp_f22);
                    if ((f64) temp_f2_2 < temp_f20) {
                        temp_f2_3 = (temp_f26 - temp_f2_2) * temp_f24;
                        unitClampValues3E0And3E4(temp_v0_3, temp_f2_3, temp_f2_3);
                    }
                }
                var_s0 += 1;
            } while ((var_s0 & 0xFFFF) < temp_v0_2);
        }
        temp_a0_2 = (*(u16 *)((u8 *)(arg0) + 0x10)) + 1;
        temp_v0_4 = 0x3C - temp_a0_2;
        (*(u16 *)((u8 *)(arg0) + 0x10)) = (u16) temp_a0_2;
        local.sp6E = (u16) ((s32) ((0xE10 - (temp_v0_4 * temp_v0_4)) << 8) / 3600);
        temp_v0_5 = sceneGet();
        temp_a1 = temp_v0_5->modelRefs;
        temp_a2 = arg0->prefix[0xE];
        temp_s2 = temp_v0_5->objects + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
        temp_s4_2 = temp_v0_5->reserved56C + ((*(s16 *)((u8 *)(temp_s2) + 0x52)) * 4);
        temp_v0_6 = ((*(u16 *)((u8 *)(temp_s4_2) + 2)) + temp_a2) * 0xC;
        temp_a1_2 = temp_v0_5->modelGroups;
        temp_fp = temp_a1_2 + ((*(u16 *)((u8 *)((temp_a1 + ((*(u16 *)((u8 *)(temp_s2) + 0x54)) * 0xC))) + 2)) * 4);
        temp_s7 = temp_a1_2 + ((*(u16 *)((u8 *)((temp_v0_6 + temp_a1)) + 0xE)) * 4);
        local.sp64 = temp_a1_2 + ((*(u16 *)((u8 *)((temp_a1 + temp_v0_6)) + 2)) * 4);
        temp_s6 = (*(u8 *)((u8 *)(temp_fp) + 0));
        if ((s16) (*(u16 *)((u8 *)(arg0) + 0x10)) == 1) {
            if (temp_a2 == 0) {
                objectQueryRunCallbacks(arg0);
            }
            temp_v1 = (*(u32 *)((u8 *)(temp_s2) + 4));
            switch (temp_v1) {
            case 11:
                var_a0 = *D_801260A4;
block_21:
                temp_v1_2 = playerGetRecord((u16) var_a0)->pointId;
                if (temp_v1_2 != NULL) {
                    (*(s32 *)((u8 *)(temp_v1_2) + 0x18)) = (s32) ((*(s32 *)((u8 *)(temp_v1_2) + 0x18)) + 1);
                }
                break;
            case 12:
                var_a0 = D_auto_801260A5;
                goto block_21;
            case 13:
                var_a0 = D_auto_801260A6;
                goto block_21;
            case 14:
                var_a0 = D_auto_801260A7;
                goto block_21;
            }
            (*(s8 *)((u8 *)(temp_s2) + 1)) = 1;
            temp_a0_3 = (*(Unknown8009F34C **)((u8 *)(arg0) + 0x1C));
            if (temp_a0_3 != NULL) {
                if ((*(s32 *)((u8 *)(temp_a0_3) + 4)) == (*(s32 *)((u8 *)(arg0) + 0x20))) {
                    unitCancelValue1C(temp_a0_3, 0);
                }
                (*(Unknown8009F34C **)((u8 *)(arg0) + 0x1C)) = NULL;
            }
            if (((u8) arg0->prefix[0xE] == ((u8) arg0->prefix[0xD] - 2)) && ((s32) (*(u8 *)((u8 *)(arg0) + 0xC)) & 0x0C000000)) {
                temp_s0 = ((*(u16 *)((u8 *)(temp_s4_2) + 2)) + (*(u8 *)((u8 *)(temp_s4_2) + 0))) - 1;
                var_v0 = effectAllocate(0U, 0x13, 0x18);
                if (var_v0 == NULL) {
                    var_v0 = NULL;
                } else {
                    (*(s32 *)((u8 *)(var_v0) + 0xC)) = temp_s0;
                    (*(void **)((u8 *)(var_v0) + 0x10)) = (void *) (temp_s2 + 8);
                    (*(void **)((u8 *)(var_v0) + 0x14)) = (void *) (temp_s2 + 0x48);
                }
                (*(void **)((u8 *)(arg0) + 0x24)) = var_v0;
            }
            var_s0_2 = 0;
            if (temp_s6 != 0) {
                do {
                    temp_a1_3 = temp_v0_5->modelParts;
                    temp_a3 = &temp_a1_3[(*(u16 *)((u8 *)(temp_s7) + 2)) + var_s0_2];
                    temp_t0 = &temp_a1_3[(*(u16 *)((u8 *)(temp_fp) + 2)) + var_s0_2];
                    temp_t0->frame = temp_a3->frame;
                    temp_t0->animation = temp_a3->animation;
                    temp_a0_4 = temp_v0_5->parts;
                    temp_t0_2 = (temp_a3->part * 8) + temp_a0_4;
                    if (*temp_t0_2 != 0xB8000000) {
                        var_a3 = temp_t0_2;
                        do {
                            if ((*(u8 *)((u8 *)(var_a3) + 0)) == 4) {
                                var_a0_2 = (*(void **)((u8 *)(var_a3) + 4));
                                var_a2 = 0;
                                temp_v1_3 = (u16) (*(u16 *)((u8 *)(var_a3) + 2)) >> 0xA;
                                if (temp_v1_3 != 0) {
                                    var_a1 = (temp_t0->part * 8) + temp_a0_4 + ((u8 *)var_a0_2 - (u8 *)temp_t0_2);
                                    do {
                                        (*(u16 *)((u8 *)(var_a1) + 8)) = (u16) (*(u16 *)((u8 *)(var_a0_2) + 8));
                                        temp_v0_7 = (*(u16 *)((u8 *)(var_a0_2) + 0xA));
                                        var_a2 += 1;
                                        var_a0_2 += 0x10;
                                        (*(u16 *)((u8 *)(var_a1) + 0xA)) = temp_v0_7;
                                        var_a1 += 0x10;
                                    } while (var_a2 < (s32) temp_v1_3);
                                }
                            }
                            var_a3 += 8;
                        } while (*var_a3 != 0xB8000000);
                    }
                    var_s0_2 += 1;
                } while (var_s0_2 < (s32) temp_s6);
            }
            if (!((u8) arg0->prefix[0xC] & 0x10)) {
                temp_v0_8 = &D_803B8248[arg0->index];
                pointInitLoop(*temp_v0_8);
                soundSetVolumeByNearestPlayer(0, (*(f32 *)((u8 *)(temp_s2) + 0x4C)), (*(f32 *)((u8 *)(temp_s2) + 0x48)));
            }
        }
        var_s0_3 = 0;
        if (temp_s6 != 0) {
            do {
                temp_a2_2 = temp_v0_5->modelParts;
                temp_t0_3 = &temp_a2_2[(*(u16 *)((u8 *)(temp_fp) + 2)) + var_s0_3];
                temp_a3_2 = &temp_a2_2[(*(u16 *)((u8 *)(temp_s7) + 2)) + var_s0_3];
                temp_a1_4 = temp_a2_2[(*(u16 *)((u8 *)(local.sp64) + 2)) + var_s0_3].part;
                var_s0_3 += 1;
                temp_v0_9 = temp_v0_5->parts;
                modelBlendVertices((s16) local.sp6E, temp_v0_9 + (temp_a1_4 * 8), temp_v0_9 + (temp_a3_2->part * 8), temp_v0_9 + (temp_t0_3->part * 8));
            } while (var_s0_3 < (s32) temp_s6);
        }
        if ((s16) (*(u16 *)((u8 *)(arg0) + 0x10)) == 0xF) {
            temp_a0_5 = (*(u8 *)((u8 *)(temp_s7) + 0));
            if (((s32) temp_s6 < (s32) temp_a0_5) && ((u8) arg0->prefix[0xC] & 0x40) && ((*(s16 *)((u8 *)(arg0) + 0x12)) > 0)) {
                local.sp28 = 1;
                local.sp34 = (*(f32 *)((u8 *)(temp_s2) + 0x48));
                local.sp30 = 0;
                local.sp2C = (*(f32 *)((u8 *)(temp_s2) + 0x4C));
                local.sp34 = (*(f32 *)((u8 *)(temp_s2) + 0x48));
                temp_s0_2 = temp_v0_5->parts + ((*(s32 *)((u8 *)(&temp_v0_5->modelParts[(*(u16 *)((u8 *)(temp_s7) + 2)) + temp_a0_5]) + -8)) * 8);
                local.sp38 = angleSin((u32) (*(u16 *)((u8 *)(temp_s2) + 0x50)));
                temp_f0_2 = angleCos((u32) (*(u16 *)((u8 *)(temp_s2) + 0x50)));
                local.sp44 = -1;
                local.sp4A = 0x64;
                local.sp48 = 0x64;
                local.sp4C = 0x1E;
                local.sp4E = 0x3E80;
                local.sp3C = temp_f0_2;
                local.sp40 = temp_s0_2;
                local.sp50 = 0x3C;
                temp_v0_10 = effectSpawnKind2B((EffectKind2BParams *) &local.sp28);
                (*(Unknown8009F34C **)((u8 *)(arg0) + 0x1C)) = temp_v0_10;
                if (temp_v0_10 != NULL) {
                    (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (*(s32 *)((u8 *)(temp_v0_10) + 4));
                }
            }
        }
        if ((s16) (*(u16 *)((u8 *)(arg0) + 0x10)) == 0x3C) {
            (*(u16 *)((u8 *)(arg0) + 0x10)) = 0U;
            temp_v0_11 = (u8) arg0->prefix[0xE] + 1;
            arg0->prefix[0xE] = temp_v0_11;
            if ((temp_v0_11 & 0xFF) == ((u8) arg0->prefix[0xD] - 1)) {
                meshDisableKind((u8) arg0->prefix[0xF]);
                temp_a0_6 = (*(void **)((u8 *)(arg0) + 0x24));
                if (temp_a0_6 != NULL) {
                    effectMoveToFreeList(temp_a0_6);
                    (*(void **)((u8 *)(arg0) + 0x24)) = NULL;
                }
                temp_v1_4 = (u8) arg0->prefix[0xC];
                if (!(temp_v1_4 & 8)) {
                    if (temp_v1_4 & 4) {
                        temp_v0_12 = sceneGet();
                        temp_s2_2 = temp_v0_12->objects + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
                        (*(s32 *)((u8 *)(temp_s2_2) + 4)) = 0x1C;
                        (*(s16 *)((u8 *)(temp_s2_2) + 0x54)) = (s16) ((*(u16 *)((u8 *)((temp_v0_12->reserved56C + ((*(s16 *)((u8 *)(temp_s2_2) + 0x52)) * 4))) + 2)) + (u8) arg0->prefix[0xE] + 1);
                    }
                    spatialRecordRemove(arg0->index);
                    *local.sp5C = 2;
                    goto block_66;
                }
                temp_v0_13 = sceneGet();
                temp_s2_3 = temp_v0_13->objects + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
                (*(u16 *)((u8 *)(temp_s2_3) + 0x54)) = (u16) ((*(u16 *)((u8 *)((temp_v0_13->reserved56C + ((*(s16 *)((u8 *)(temp_s2_3) + 0x52)) * 4))) + 2)) + (u8) arg0->prefix[0xE] + 1);
                (*(s32 *)((u8 *)(temp_s2_3) + 4)) = 0x1D;
                temp_s0_3 = temp_v0_13->modelRefs + ((*(u16 *)((u8 *)(temp_s2_3) + 0x54)) * 0xC);
                spatialRecordRemove(arg0->index);
                effectSpawnKind10((*(s16 *)((u8 *)(arg0) + 0x14)), (s32) (*(f32 *)((u8 *)(temp_s2_3) + 0x4C)), (s32) (*(f32 *)((u8 *)(temp_s2_3) + 0x48)), (*(s16 *)((u8 *)(temp_s0_3) + 4)), (s32) (*(s16 *)((u8 *)(temp_s0_3) + 8)), (s32) (*(s16 *)((u8 *)(temp_s0_3) + 6)), (s32) (*(s16 *)((u8 *)(temp_s0_3) + 0xA)), (s32) (*(u16 *)((u8 *)(temp_s2_3) + 0x50)), (s32) (u8) arg0->prefix[0x16]);
                var_v0_2 = 2;
                goto block_72;
            }
block_66:
            if ((*(s16 *)((u8 *)(arg0) + 0x12)) > 0) {
                arg0->prefix[0xC] = (u8) arg0->prefix[0xC] & 0x6F;
                goto block_71;
            }
        }
    } else {
        temp_v1_5 = (u8) arg0->prefix[0xE];
        if ((s32) temp_v1_5 < ((u8) arg0->prefix[0xD] - 1)) {
            arg0->prefix[0xE] = temp_v1_5 + 1;
            temp_v0_14 = sceneGet();
            temp_s2_4 = temp_v0_14->objects + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
            (*(s16 *)((u8 *)(temp_s2_4) + 0x54)) = (s16) ((*(u16 *)((u8 *)((temp_v0_14->reserved56C + ((*(s16 *)((u8 *)(temp_s2_4) + 0x52)) * 4))) + 2)) + (u8) arg0->prefix[0xE]);
            if ((u8) arg0->prefix[0xC] & 2) {
                objectComputeBoundingCorners(temp_v0_14, temp_s2_4, arg0->index);
            }
        }
block_71:
        var_v0_2 = 1;
block_72:
        *local.sp5C = var_v0_2;
    }
}

#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800824e4.h"

typedef struct SequenceDamage {
    SequenceEffect sequence;
    u16 reserved10;
    s16 remaining;
    s16 object;
} SequenceDamage;

typedef struct SequenceHit {
    u8 reserved00[16];
    s32 damage;
    u16 reserved14;
    u16 player;
    u8 value18;
} SequenceHit;

void sequenceDamageHandleEvent(void *target, EffectContact *sender, void *data, s32 *result) {
    SequenceDamage *effect = target;
    SequenceHit *hit = data;
    SceneObject *object;
    PlayerRecord *owner, *attacker;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        object = &sceneGet()->objects[effect->object];
        if (object->kind == 20 && !hit->value18) {
            hit->damage = 0;
        }
        effect->remaining -= hit->damage;
        if (effect->remaining < 0) {
            effect->remaining = 0;
        }
        if (effect->sequence.flags & 0x80) {
            *result = 0;
            return;
        }
        if (object->kind >= 11 && object->kind <= 14) {
            playerShowTimedMessage(playerGetRecord(D_801260A4[object->kind - 11]), 1, 3.0f);
        }
        if (effect->remaining) {
            *result = 2;
            return;
        }
        effectMoveToFreeList(effect);
        effect->sequence.flags |= 0x80;
        *result = 0;
        effectKind04ReleaseByOwner(effect);
        effect->remaining = (effect->sequence.flags & 0x20) ? 1 : 17;
        if (effect->sequence.step == effect->sequence.stepCount - 2 &&
            object->kind >= 11 && object->kind <= 14) {
            owner = playerGetRecord(D_801260A4[object->kind - 11]);
            attacker = playerGetRecord(hit->player);
            if (owner->team != attacker->team) {
                playerRecordAddScore(attacker, 1000);
            }
        }
        return;
    case 0:
        unitPlayHitSound(sender->unit, 0x11);
        break;
    }
    *result = 0;
}
#else
INCLUDE_ASM("span_1000", effectKind05Update);
INCLUDE_ASM("span_1000", sequenceDamageHandleEvent);
#endif
void effectReportNodePosition(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
void sequenceEffectAdvanceStepFlagged(SequenceEffect *effect)
{
    if (effect->step < effect->stepCount - 1) {
        effectMoveToFreeList(effect);
        effectKind04ReleaseByOwner(effect);
        effect->flags |= 0x10;
    }
}

void sequenceEffectAdvanceStep(SequenceEffect *effect)
{
    if (effect->step < effect->stepCount - 1) {
        effectMoveToFreeList(effect);
        effectKind04ReleaseByOwner(effect);
    }
}
/**
 * Answer a contact or position report for a sequence effect.
 *
 * @behavior Forward event 0 to the damage handler. For event 2, while steps remain, set the report flag and write
 * the position of the followed scene object into the report. Other events and finished sequences fall through to
 * the remaining cases.
 */
void effectSequenceReport(void *arg0, EffectContact *sender, u32 event, void *arg3, void *arg4) {
    SequenceEffect *effect = arg0;
    SceneObject *entry;

    switch (event) {
    case 0:
        sequenceDamageHandleEvent(arg0, sender, arg3, arg4);
        return;
    case 2:
        if (effect->step < effect->stepCount - 1) {
            *(s8 *)arg4 = 1;
            entry = &sceneGet()->objects[effect->objectIndex];
            ((f32 *)arg4)[2] = entry->x;
            ((f32 *)arg4)[1] = entry->z;
            return;
        }
        return;
    case 3:
        if (effect->step < effect->stepCount - 1) {
            effectMoveToFreeList(arg0);
            effectKind04ReleaseByOwner(arg0);
            effect->flags |= 0x10;
            return;
        }
        break;
    case 7:
        if (effect->step < effect->stepCount - 1) {
            effectMoveToFreeList(arg0);
            effectKind04ReleaseByOwner(arg0);
        }
        break;
    }
}
#ifdef NON_MATCHING
#include "shared/bt_unit.h"

typedef struct SequenceContact {
    SequenceEffect sequence;
    s32 value10, motion;
    s32 tick;
    s16 cycles;
} SequenceContact;


void sequenceContactHandleEvent(SequenceContact *contact, EffectContact *sender, void *unused, s32 *result) {
    SequenceEffect *effect = &contact->sequence;
    CombatUnit *unit;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if (effect->step != effect->stepCount - ((effect->flags & 1) ? 2 : 1)) {
            if (effect->flags & 1) {
                if (!(effect->flags & 4)) {
                    effect->flags |= 2;
                }
            } else {
                effect->flags |= 4;
            }
            effectMoveToFreeList(effect);
            *result = 0;
            return;
        }
        break;
    case 0:
        if (contact->cycles) {
            unit = sender->unit;
            unit->value3D0 -= D_80072008;
            if (contact->cycles & 1) {
                unit->value3D4 -= D_auto_80072010;
            } else {
                unit->value3D4 += D_auto_80072014;
            }
            if (--contact->cycles == 0) {
                modeFlagsClear(contact->motion, 0x10);
            }
            *result = 0;
            return;
        }
        if (effect->step == 0) {
            effectMoveToFreeList(effect);
            effect->flags |= 4;
        }
        if (contact->tick + 10 < (s32)D_801B4AA0) {
            *result = effect->step == 0 ? 5 : 4;
            contact->tick = D_801B4AA0;
            return;
        }
        break;
    }
    *result = 1;
}
#else
INCLUDE_ASM("span_1000", sequenceContactHandleEvent);
#endif

void effectReportNodePositionUnlessFlag(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
void sequenceContactMarkNearA(void *arg0, s32 unused1, void *arg2) {
    f32 temp_f12;
    f32 temp_f4;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((u8 *)(arg0) + 0xC));
    if (!(temp_v1 & 4)) {
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) (temp_v1 | 3);
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 8);
            if (-temp_f4 < 0.0f) {
                var_v0_2 = -angleFromRadiansLookup(-temp_f12 / sqrtf((temp_f4 * temp_f4) + (temp_f12 * temp_f12)));
            } else {
                var_v0_2 = angleFromRadiansLookup(-temp_f12 / sqrtf((temp_f4 * temp_f4) + (temp_f12 * temp_f12)));
            }
            (*(s16 *)((u8 *)(arg0) + 0x1E)) = var_v0_2;
        }
        effectMoveToFreeList(arg0);
    }
}

void sequenceContactMarkNearB(void *arg0, s32 unused1, void *arg2) {
    f32 temp_f12;
    f32 temp_f4;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((u8 *)(arg0) + 0xC));
    if (!(temp_v1 & 4)) {
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) (temp_v1 | 3);
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 8);
            if (-temp_f4 < 0.0f) {
                var_v0_2 = -angleFromRadiansLookup(-temp_f12 / sqrtf((temp_f4 * temp_f4) + (temp_f12 * temp_f12)));
            } else {
                var_v0_2 = angleFromRadiansLookup(-temp_f12 / sqrtf((temp_f4 * temp_f4) + (temp_f12 * temp_f12)));
            }
            (*(s16 *)((u8 *)(arg0) + 0x1E)) = var_v0_2;
        }
        effectMoveToFreeList(arg0);
    }
}
#ifdef NON_MATCHING

void sequenceContactDispatch(SequenceContact *contact, EffectContact *sender, u32 event, void *data, void *result) {
    switch (event) {
    case 0:
        sequenceContactHandleEvent(contact, sender, data, result);
        break;
    case 2:
        effectReportNodePositionUnlessFlag(contact, 0, 0, result);
        break;
    case 3:
        sequenceContactMarkNearA(contact, 0, data);
        break;
    case 7:
        sequenceContactMarkNearB(contact, 0, data);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", sequenceContactDispatch);
#endif
INCLUDE_DATA("span_1000", D_80093D2C);
