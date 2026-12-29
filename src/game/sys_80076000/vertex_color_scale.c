#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>

/**
 * Scale three colour bytes by a factor and clamp each to 255.
 *
 * @behavior Multiply the bytes at offsets 0xC, 0xD and 0xE by the scale, cap each product at 255 and store the
 * results back in place.
 */
void colorScaleClamped(u8 *arg0, f32 arg1) {
    f32 redScaled;
    f32 greenScaled;
    f32 blueScaled;
    u32 red;
    u32 green;
    u32 blue;

    redScaled = arg0[0xC] * arg1;
    if (redScaled > 255.0f) {
        red = 255;
    } else {
        red = redScaled;
    }
    greenScaled = arg0[0xD] * arg1;
    arg0[0xC] = red;
    if (greenScaled > 255.0f) {
        green = 255;
    } else {
        green = greenScaled;
    }
    blueScaled = arg0[0xE] * arg1;
    arg0[0xD] = green;
    if (blueScaled > 255.0f) {
        blue = 255;
    } else {
        blue = blueScaled;
    }
    arg0[0xE] = blue;
}

INCLUDE_RODATA("span_1000", D_800716F8);
INCLUDE_DATA("span_1000", D_800716FC);
INCLUDE_RODATA("span_1000", D_80071700);
#include "game/mapped_data.h"

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/view_transform.h"

void vertexColorsScale(s32 arg0, FrameVertex *arg1, f32 arg2) {
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    s32 var_a2;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    FrameVertex *var_a1;

    var_a1 = arg1;
    var_a2 = 0;
    if (arg0 > 0) {
        do {
            temp_fv1 = (f32) var_a1->cn[0] * arg2;
            var_v1 = 0xFF;
            if (!(D_800716F8 < temp_fv1)) {
                if (D_800716FC <= temp_fv1) {
                    var_v1 = (s32) (temp_fv1 - D_800716FC) | 0x80000000;
                } else {
                    var_v1 = (s32) temp_fv1;
                }
            }
            temp_fv1_2 = (f32) var_a1->cn[1] * arg2;
            var_a1->cn[0] = (u8) var_v1;
            if (D_800716F8 < temp_fv1_2) {
                var_v1_2 = 0xFF;
            } else if (D_800716FC <= temp_fv1_2) {
                var_v1_2 = (s32) (temp_fv1_2 - D_800716FC) | 0x80000000;
            } else {
                var_v1_2 = (s32) temp_fv1_2;
            }
            temp_fv1_3 = (f32) var_a1->cn[2] * arg2;
            var_a1->cn[1] = (u8) var_v1_2;
            if (D_800716F8 < temp_fv1_3) {
                var_v0 = 0xFF;
            } else if (D_800716FC <= temp_fv1_3) {
                var_v0 = (s32) (temp_fv1_3 - D_800716FC) | 0x80000000;
            } else {
                var_v0 = (s32) temp_fv1_3;
            }
            var_a1->cn[2] = (u8) var_v0;
            var_a2 += 1;
            var_a1++;
        } while (var_a2 < arg0);
    }
}

void displayListScaleVertexColors(s32 *arg0, f32 arg1) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    s32 *var_a0;
    s32 var_a2;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_a3;
    void *var_a1;

    var_a0 = arg0;
    if (*var_a0 != 0xB8000000) {
        do {
            if (((VertexCommand *)var_a0)->op == 4) {
                temp_a3 = (u16) ((VertexCommand *)var_a0)->count >> 0xA;
                var_a2 = 0;
                if (temp_a3 != 0) {
                    var_a1 = ((VertexCommand *)var_a0)->vertices;
                    do {
                        temp_f2 = (f32) ((FrameVertex *)var_a1)->cn[0] * arg1;
                        var_v1 = 0xFF;
                        if (!(D_80071700 < temp_f2)) {
                            if (2.1474836e+09f <= temp_f2) {
                                var_v1 = (s32) (temp_f2 - 2.1474836e+09f) | 0x80000000;
                            } else {
                                var_v1 = (s32) temp_f2;
                            }
                        }
                        temp_f2_2 = (f32) ((FrameVertex *)var_a1)->cn[1] * arg1;
                        ((FrameVertex *)var_a1)->cn[0] = (u8) var_v1;
                        if (D_80071700 < temp_f2_2) {
                            var_v1_2 = 0xFF;
                        } else if (2.1474836e+09f <= temp_f2_2) {
                            var_v1_2 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
                        } else {
                            var_v1_2 = (s32) temp_f2_2;
                        }
                        temp_f2_3 = (f32) ((FrameVertex *)var_a1)->cn[2] * arg1;
                        ((FrameVertex *)var_a1)->cn[1] = (u8) var_v1_2;
                        if (D_80071700 < temp_f2_3) {
                            var_v0 = 0xFF;
                        } else if (2.1474836e+09f <= temp_f2_3) {
                            var_v0 = (s32) (temp_f2_3 - 2.1474836e+09f) | 0x80000000;
                        } else {
                            var_v0 = (s32) temp_f2_3;
                        }
                        ((FrameVertex *)var_a1)->cn[2] = (u8) var_v0;
                        var_a2 += 1;
                        var_a1 += 0x10;
                    } while (var_a2 < (s32) temp_a3);
                }
            }
            var_a0 += 2;
        } while (*var_a0 != 0xB8000000);
    }
}
#else
INCLUDE_ASM("span_1000", vertexColorsScale);
INCLUDE_ASM("span_1000", displayListScaleVertexColors);
#endif

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 sceneRegisterKeyA(ResourceBank *owner, s32 key, s32 value, s32 addRef) {
    ResourceLayout *table = owner->layout;
    s32 i;

    for (i = 0; i < table->sharedCount; i++) {
        if (table->shared[i].id == key) {
            if (addRef != 0) {
                table->shared[i].copies++;
            }
            return 0;
        }
    }
    if (table->sharedCount == 256) {
        return -1;
    }
    table->shared[table->sharedCount].copies = addRef ? 2 : 1;
    table->shared[table->sharedCount].id = key;
    table->shared[table->sharedCount++].size = value;
    return 0;
}
s32 sceneRegisterKeyB(ResourceBank *owner, s32 key, s32 value, s32 addRef) {
    ResourceLayout *table = owner->layout;
    s32 i;

    for (i = 0; i < table->instanceCount; i++) {
        if (table->instances[i].id == key) {
            if (addRef != 0) {
                table->instances[i].copies++;
            }
            return 0;
        }
    }
    if (table->instanceCount == 1800) {
        return -1;
    }
    table->instances[table->instanceCount].copies = addRef ? 2 : 1;
    table->instances[table->instanceCount].id = key;
    table->instances[table->instanceCount++].size = value;
    return 0;
}
#ifdef NON_MATCHING
static s32 modelAddRange(ResourceBlock *ranges, s32 *count, s32 limit,
                         s32 key, s32 size, s32 hold) {
    s32 i;

    for (i = 0; i < *count; i++) {
        if (ranges[i].id == key) {
            if (hold) {
                ranges[i].copies++;
            }
            return 0;
        }
    }
    if (*count == limit) {
        return -1;
    }
    ranges[i].copies = hold ? 2 : 1;
    ranges[i].id = key;
    ranges[i].size = size;
    (*count)++;
    return 0;
}

s32 modelCacheAddModel(ResourceBank *bank, s32 index, s32 hold) {
    ResourceLayout *cache = (ResourceLayout *)bank->layout;
    ModelSource *source;

    if (index >= 3600) {
        return -1;
    }
    source = &bank->parts[index];
    if (!cache->parts[index].uses) {
        cache->parts[index].uses = hold ? 2 : 1;
        if (modelAddRange(cache->shared, &cache->sharedCount, 256,
                          source->vertexKey, source->vertexSize, 0) < 0) {
            return -1;
        }
    } else if (hold) {
        cache->parts[index].uses++;
    } else {
        return 0;
    }
    return modelAddRange(cache->instances, &cache->instanceCount, 1800,
                         source->listKey, source->listSize, hold);
}
#else
INCLUDE_ASM("span_1000", modelCacheAddModel);
#endif
s32 sceneLoadGroupRefCounted(ResourceBank *bank, s32 group, s32 hold)
{
    ResourceLayout *state = bank->layout;
    s32 refs;
    s32 i;

    if (group >= 600) {
        return -1;
    }
    refs = state->groups[group].uses;
    if (refs == 0) {
        state->groups[group].uses = (hold != 0) ? 2 : 1;
        for (i = 0; i < bank->groups[group].count; i++) {
            if (modelCacheAddModel(bank, bank->groups[group].first + i, hold) < 0) {
                return -1;
            }
        }
        return 0;
    }
    if (hold != 0) {
        state->groups[group].uses = refs + 1;
        for (i = 0; i < bank->groups[group].count; i++) {
            if (modelCacheAddModel(bank, bank->groups[group].first + i, hold) < 0) {
                return -1;
            }
        }
    }
    return 0;
}
s32 sceneLoadGroupSetRefCounted(ResourceBank *bank, s32 set, s32 hold)
{
    ResourceLayout *state = bank->layout;
    s32 refs;
    s32 i;

    if (set >= 450) {
        return -1;
    }
    refs = state->models[set].uses;
    if (refs == 0) {
        state->models[set].uses = (hold != 0) ? 2 : 1;
        for (i = 0; i < bank->models[set].count; i++) {
            if (sceneLoadGroupRefCounted(bank, bank->models[set].first + i, hold) < 0) {
                return -1;
            }
        }
        return 0;
    }
    if (hold != 0) {
        state->models[set].uses = refs + 1;
        for (i = 0; i < bank->models[set].count; i++) {
            if (sceneLoadGroupRefCounted(bank, bank->models[set].first + i, hold) < 0) {
                return -1;
            }
        }
    }
    return 0;
}
s32 sceneLoadGroup(ResourceBank *bank, s32 group) {
    ResourceLayout *state = bank->layout;
    s32 i;

    if (group >= 64) {
        return -1;
    }
    if (state->sets[group].uses != 0) {
        return 0;
    }
    state->sets[group].uses = 1;
    for (i = 0; i < bank->sets[group].count; i++) {
        if (sceneLoadGroupSetRefCounted(bank, bank->sets[group].first + i, 0) < 0) {
            return -1;
        }
    }
    return 0;
}
#ifdef NON_MATCHING
s32 sceneLoadResourceLayout(ResourceBank *arg0, s32 arg1) {
    ResourceLayout *layout;
    s32 i, size;
    s32 sp14;
    s32 sp1C;
    s32 sp54;
    s32 sp5C;
    s32 sp60;
    ResourceLayout *temp_s3;
    s16 *var_s1;
    s16 temp_a0;
    s16 temp_a1;
    s32 temp_s2;
    s32 temp_t0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_fp;
    void *temp_s6;
    void *temp_v1_2;
    void *var_s7;
    void *var_v0_3;

    sp1C = 0;
    temp_fp = (*(s32 *)((u8 *)(arg0) + 0)) + (arg1 * 0x2E0);
    sp14 = 0;
    temp_s3 = arg0->layout;
    var_s0 = 0;
    if ((*(s32 *)((u8 *)(temp_fp) + 0x27C)) > 0) {
        var_a3 = -1;
        sp54 = 0;
        sp5C = 0x14;
loop_2:
        temp_v1 = (*(s32 *)((u8 *)(arg0) + 4));
        if ((*(s32 *)((u8 *)(temp_fp) + 0x280)) != var_a3) {
            var_s7 = temp_v1 + sp5C;
        } else {
            var_s7 = temp_v1 + sp54;
        }
        var_s4 = 0;
        if ((s32) (*(u16 *)((u8 *)(var_s7) + 0)) > 0) {
loop_6:
            temp_s6 = (*(s32 *)((u8 *)(arg0) + 8)) + (((*(u16 *)((u8 *)(var_s7) + 2)) + var_s4) * 0x1C);
            temp_a0 = (*(s16 *)((u8 *)(temp_s6) + 0x16));
            sp14 += 1;
            if (temp_a0 != var_a3) {
                if (temp_a0 >= 0x40) {
                    goto block_8;
                }
                temp_v1_2 = (u8 *)arg0->layout + (temp_a0 * 8);
                var_v0_2 = 0;
                if ((*(s32 *)((u8 *)(temp_v1_2) + 0xE20)) == 0) {
                    (*(s32 *)((u8 *)(temp_v1_2) + 0xE20)) = 1;
                    temp_v1_3 = (*(s32 *)((u8 *)(arg0) + 0x10));
                    temp_s2 = temp_a0 * 4;
                    var_s0_2 = 0;
                    if ((s32) *(s32 *)(temp_s2 + temp_v1_3) > 0) {
                        var_v0_3 = temp_s2 + temp_v1_3;
loop_12:
                        sp60 = var_a3;
                        var_s0_2 += 1;
                        if (sceneLoadGroupSetRefCounted(arg0, (*(u16 *)((u8 *)(var_v0_3) + 2)) + var_s0_2, 0) >= 0) {
                            temp_v1_4 = (*(s32 *)((u8 *)(arg0) + 0x10));
                            var_v0_3 = temp_s2 + temp_v1_4;
                            if (var_s0_2 >= (s32) *(s32 *)(temp_s2 + temp_v1_4)) {
                                goto block_14;
                            }
                            goto loop_12;
                        }
block_8:
                        var_v0_2 = -1;
                    } else {
block_14:
                        var_v0_2 = 0;
                    }
                }
                var_v0 = -1;
                if (var_v0_2 >= 0) {
                    goto block_16;
                }
            } else {
block_16:
                temp_a1 = (*(s16 *)((u8 *)(temp_s6) + 0x18));
                if ((temp_a1 == var_a3) || (sp60 = var_a3, var_v0 = -1, (sceneLoadGroupSetRefCounted(arg0, (s32) temp_a1, (*(u8 *)((u8 *)(temp_s6) + 0)) & 1) >= 0))) {
                    var_s4 += 1;
                    if (var_s4 >= (s32) (*(u16 *)((u8 *)(var_s7) + 0))) {
                        goto block_19;
                    }
                    goto loop_6;
                }
            }
        } else {
block_19:
            sp54 += 0x14;
            sp5C += 0x14;
            temp_t0 = sp1C + 1;
            sp1C = temp_t0;
            if (temp_t0 >= (*(s32 *)((u8 *)(temp_fp) + 0x27C))) {
                var_s0 = 0;
                goto block_21;
            }
            goto loop_2;
        }
    } else {
block_21:
        var_s1 = D_auto_802D5A30;
        do {
            if (*var_s1 != -1) {
                sceneLoadGroupSetRefCounted(arg0, var_s0 + (*(s32 *)((u8 *)(temp_fp) + 0x2DC)), 0);
            }
            var_s0 += 1;
            var_s1++;
        } while (var_s0 < 0xB6);
        layout = (struct ResourceLayout *)temp_s3;
        for (i = 0; i < 450; i++) {
            if (layout->models[i].uses) {
                layout->models[i].index = layout->modelCount++;
                layout->modelUses += layout->models[i].uses;
            }
        }
        for (i = 0; i < 64; i++) {
            if (layout->sets[i].uses) layout->sets[i].index = layout->setCount++;
        }
        for (i = 0; i < 600; i++) {
            if (layout->groups[i].uses) {
                layout->groups[i].index = layout->groupCount++;
                layout->groupUses += layout->groups[i].uses;
            }
        }
        for (i = 0; i < 3600; i++) {
            if (layout->parts[i].uses) {
                layout->parts[i].index = layout->partCount++;
                layout->partUses += layout->parts[i].uses;
            }
        }

        size = 0;
        for (i = 0; i < layout->sharedCount; i++) {
            layout->shared[i].offset = size;
            size = (size + layout->shared[i].size + 7) & ~7;
        }
        layout->sharedSize = size;
        size = 0;
        for (i = 0; i < layout->instanceCount; i++) {
            layout->instances[i].offset = size;
            size = (size + layout->instances[i].size + 7) & ~7;
        }
        layout->instanceSize = size;
        for (i = 0; i < layout->instanceCount; i++) {
            if (layout->instances[i].copies >= 2) {
                size += ((layout->instances[i].size + 7) & ~7) * (layout->instances[i].copies - 1);
            }
        }
        layout->totalSize = size;
        layout->savedModels = layout->modelCount;
        layout->savedGroups = layout->groupCount;
        layout->savedParts = layout->partCount;
        layout->savedSize = layout->instanceSize;
        var_v0 = sp14;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", sceneLoadResourceLayout);
#endif
#include "shared/bt_span_1000_code_8007a470.h"

void sceneSwapPlayerTextures(ResourceBank *ctx, s32 player, u32 *slots) {
    u32 swap[2][4];
    SceneLevel *rec;
    ObjectGroup *group;
    ObjectGroup *groups;
    ObjectPlacement *node;
    SceneModelRef *material;
    SceneModelRange *entry;
    ModelSource *texture;
    s32 n = 0;
    s32 i = 0;
    s32 g;
    s32 idx;
    s32 a;
    s32 b;
    s32 c;

    for (; i < gameModeGet(); i++) {
        if (slots[i] >= 9) {
            continue;
        }
        idx = slots[i] + 0x30;
        material = &ctx->models[ctx->levels[player].firstModel + idx];
        entry = &ctx->groups[material->first];
        texture = &ctx->parts[entry->first];
        swap[1][n] = texture->vertexKey;
        material = &ctx->models[ctx->levels[player].firstModel + 0x3C];
        entry = &ctx->groups[material->first];
        if (entry->count != 4) {
            return;
        }
        texture = &ctx->parts[entry->first + D_801260A0[i]];
        swap[0][n++] = texture->vertexKey;
    }
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
    }
    rec = &ctx->levels[player];
    for (g = 0; g < rec->objectGroupCount; g++) {
        groups = ctx->objectGroups;
        group = (rec->alternateGroup != -1) ? &groups[g + 1] : &groups[g];
        for (a = 0; a < group->count; a++) {
            node = &ctx->placements[a + group->first];
            material = &ctx->models[node->model];
            for (b = 0; b < material->count; b++) {
                entry = &ctx->groups[material->first + b];
                for (c = 0; c < entry->count; c++) {
                    texture = &ctx->parts[entry->first + c];
                    for (i = 0; i < n; i++) {
                        if (texture->vertexKey == swap[0][i]) {
                            texture->vertexKey = swap[1][i];
                        }
                    }
                }
            }
        }
    }
}
s32 tableFindIndexById9370(ResourceBank *owner, s32 id) {
    ResourceLayout *table = owner->layout;
    s32 i;

    for (i = 0; i < table->sharedCount; i++) {
        if (table->shared[i].id == id) {
            return i;
        }
    }
    return 0;
}
s32 tableFindIndexByKeyA378(ResourceBank *handle, s32 key) {
    ResourceLayout *owner = handle->layout;
    s32 i;

    for (i = 0; i < owner->instanceCount; i++) {
        if (owner->instances[i].id == key) {
            return i;
        }
    }
    return 0;
}
#include "game/cart_boot.h"

void displayListScaleVertexColors(s32 *arg0, f32 arg1);

/**
 * The place of a shared vertex block in the resource layout by its key, or 0.
 * @param src the resource bank
 * @param key the key of the vertex block
 * @return its index, or 0
 */
static inline s32 resourceFindShared(ResourceBank *src, s32 key) {
    ResourceLayout *layout = src->layout;
    s32 i;

    for (i = 0; i < layout->sharedCount; i++) {
        if (layout->shared[i].id == key) {
            return i;
        }
    }
    return 0;
}

/**
 * Load the display list of a model part from the cartridge, point it at its shared vertices and scale its colors.
 * @param src the resource bank
 * @param dst the scene that takes the part
 * @param index the part in the bank
 * @return the slot of the part in the scene
 */
s32 modelLoadFromCart(ResourceBank *src, Scene *dst, s32 index) {
    ResourceLayout *cache = src->layout;
    s32 slot = cache->savedParts++;
    SceneModelPart *part = &dst->modelParts[slot];
    ModelSource *source = &src->parts[index];
    Gfx *commands;

    if (source->flags) {
        part->animation = ((source->flags & 0x7FF) >> 3) | (source->flags & 0xF800);
    } else {
        part->animation = 0;
    }
    part->frame = cache->shared[resourceFindShared(src, source->vertexKey)].offset / 8;
    part->part = cache->savedSize / 8;
    cache->savedSize += (source->listSize + 7) & ~7;
    cartDmaRead(source->listKey + (s32)&D_auto_B03EA970, (s32)&((Gfx *)dst->parts)[part->part], source->listSize);
    commands = &((Gfx *)dst->parts)[part->part];
    gfxRelocateVertexCommands(commands, source->listSize / 8, (s32)commands);
    displayListScaleVertexColors((s32 *)&((Gfx *)dst->parts)[part->part], D_auto_80125C30);
    return slot;
}
s32 sceneCopyEntryChain(ResourceBank *src, Scene *dst, s32 index)
{
    s32 slot;
    SceneModelRange *in;
    SceneModelRange *out;
    s32 i;

    slot = src->layout->savedGroups++;
    out = &dst->modelGroups[slot];
    in = &src->groups[index];
    out->count = in->count;
    out->first = modelLoadFromCart(src, dst, in->first);
    for (i = 1; i < out->count; i++) {
        modelLoadFromCart(src, dst, in->first + i);
    }
    return slot;
}
static inline s32 copyGroup(ResourceBank *src, Scene *dst, s32 index)
{
    s32 slot;
    SceneModelRange *in;
    SceneModelRange *out;
    s32 i;

    slot = src->layout->savedGroups++;
    out = &dst->modelGroups[slot];
    in = &src->groups[index];
    out->count = in->count;
    out->first = modelLoadFromCart(src, dst, in->first);
    for (i = 1; i < out->count; i++) {
        modelLoadFromCart(src, dst, in->first + i);
    }
    return slot;
}

s32 sceneCopyGroupSet(ResourceBank *src, Scene *dst, s32 index)
{
    s32 slot;
    SceneModelRef *in;
    SceneModelRef *out;
    s32 i;

    slot = src->layout->savedModels++;
    out = &dst->modelRefs[slot];
    in = &src->models[index];
    out->minX = in->minX;
    out->maxX = in->maxX;
    out->minZ = in->minZ;
    out->maxZ = in->maxZ;
    out->count = in->count;
    out->first = copyGroup(src, dst, in->first);
    for (i = 1; i < out->count; i++) {
        copyGroup(src, dst, in->first + i);
    }
    return slot;
}
