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
#ifdef NON_MATCHING
#include "game/mapped_data.h"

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

typedef struct Record80086DC0A {
    u8 value00;
    u8 reserved01[0x1];
    u16 value02;
    void *value04;
} Record80086DC0A;

typedef struct Record80086DC0B {
    u8 reserved00[0xC];
    u8 value0C;
    u8 value0D;
    u8 value0E;
} Record80086DC0B;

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
            if (((Record80086DC0A *)var_a0)->value00 == 4) {
                temp_a3 = (u16) ((Record80086DC0A *)var_a0)->value02 >> 0xA;
                var_a2 = 0;
                if (temp_a3 != 0) {
                    var_a1 = ((Record80086DC0A *)var_a0)->value04;
                    do {
                        temp_f2 = (f32) ((Record80086DC0B *)var_a1)->value0C * arg1;
                        var_v1 = 0xFF;
                        if (!(D_80071700 < temp_f2)) {
                            if (2.1474836e+09f <= temp_f2) {
                                var_v1 = (s32) (temp_f2 - 2.1474836e+09f) | 0x80000000;
                            } else {
                                var_v1 = (s32) temp_f2;
                            }
                        }
                        temp_f2_2 = (f32) ((Record80086DC0B *)var_a1)->value0D * arg1;
                        ((Record80086DC0B *)var_a1)->value0C = (u8) var_v1;
                        if (D_80071700 < temp_f2_2) {
                            var_v1_2 = 0xFF;
                        } else if (2.1474836e+09f <= temp_f2_2) {
                            var_v1_2 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
                        } else {
                            var_v1_2 = (s32) temp_f2_2;
                        }
                        temp_f2_3 = (f32) ((Record80086DC0B *)var_a1)->value0E * arg1;
                        ((Record80086DC0B *)var_a1)->value0D = (u8) var_v1_2;
                        if (D_80071700 < temp_f2_3) {
                            var_v0 = 0xFF;
                        } else if (2.1474836e+09f <= temp_f2_3) {
                            var_v0 = (s32) (temp_f2_3 - 2.1474836e+09f) | 0x80000000;
                        } else {
                            var_v0 = (s32) temp_f2_3;
                        }
                        ((Record80086DC0B *)var_a1)->value0E = (u8) var_v0;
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

s32 sceneRegisterKeyA(Unknown80086F3CPart2 *owner, s32 key, s32 value, s32 addRef) {
    Unknown80086F3CPart1 *table = owner->value28;
    s32 i;

    for (i = 0; i < table->value936C; i++) {
        if (table->value9370[i].value00 == key) {
            if (addRef != 0) {
                table->value9370[i].value0C++;
            }
            return 0;
        }
    }
    if (table->value936C == 256) {
        return -1;
    }
    table->value9370[table->value936C].value0C = addRef ? 2 : 1;
    table->value9370[table->value936C].value00 = key;
    table->value9370[table->value936C++].value04 = value;
    return 0;
}
s32 sceneRegisterKeyB(Unknown80086F3CPart2 *owner, s32 key, s32 value, s32 addRef) {
    Unknown80086F3CPart1 *table = owner->value28;
    s32 i;

    for (i = 0; i < table->valueA374; i++) {
        if (table->valueA378[i].value00 == key) {
            if (addRef != 0) {
                table->valueA378[i].value0C++;
            }
            return 0;
        }
    }
    if (table->valueA374 == 1800) {
        return -1;
    }
    table->valueA378[table->valueA374].value0C = addRef ? 2 : 1;
    table->valueA378[table->valueA374].value00 = key;
    table->valueA378[table->valueA374++].value04 = value;
    return 0;
}
#ifdef NON_MATCHING
typedef struct ModelSource {
    s32 vertexKey;
    u16 flags, vertexSize;
    s32 listKey, listSize;
} ModelSource;

typedef struct ModelRange {
    s32 key, size, offset, references;
} ModelRange;

typedef struct ModelCache {
    u8 reserved00[0x22F0];
    s32 slots[7199];
    s32 vertexCount;
    ModelRange vertices[256];
    s32 reservedA370;
    s32 listCount;
    ModelRange lists[1800];
    u8 reserved113F8[0x10];
    s32 loaded, bytes;
} ModelCache;

static s32 modelAddRange(ModelRange *ranges, s32 *count, s32 limit,
                         s32 key, s32 size, s32 hold) {
    s32 i;

    for (i = 0; i < *count; i++) {
        if (ranges[i].key == key) {
            if (hold) {
                ranges[i].references++;
            }
            return 0;
        }
    }
    if (*count == limit) {
        return -1;
    }
    ranges[i].references = hold ? 2 : 1;
    ranges[i].key = key;
    ranges[i].size = size;
    (*count)++;
    return 0;
}

s32 modelCacheAddModel(Unknown800874F4Part1 *bank, s32 index, s32 hold) {
    ModelCache *cache = (ModelCache *)bank->value28;
    ModelSource *source;

    if (index >= 3600) {
        return -1;
    }
    source = &bank->models[index];
    if (!cache->slots[index * 2]) {
        cache->slots[index * 2] = hold ? 2 : 1;
        if (modelAddRange(cache->vertices, &cache->vertexCount, 256,
                          source->vertexKey, source->vertexSize, 0) < 0) {
            return -1;
        }
    } else if (hold) {
        cache->slots[index * 2]++;
    } else {
        return 0;
    }
    return modelAddRange(cache->lists, &cache->listCount, 1800,
                         source->listKey, source->listSize, hold);
}
#else
INCLUDE_ASM("span_1000", modelCacheAddModel);
#endif
s32 sceneLoadGroupRefCounted(Unknown800874F4Part1 *bank, s32 group, s32 hold)
{
    Unknown800874F4 *state = bank->value28;
    s32 refs;
    s32 i;

    if (group >= 600) {
        return -1;
    }
    refs = state->value1028[group].value00;
    if (refs == 0) {
        state->value1028[group].value00 = (hold != 0) ? 2 : 1;
        for (i = 0; i < bank->value14[group].value00; i++) {
            if (modelCacheAddModel(bank, bank->value14[group].value02 + i, hold) < 0) {
                return -1;
            }
        }
        return 0;
    }
    if (hold != 0) {
        state->value1028[group].value00 = refs + 1;
        for (i = 0; i < bank->value14[group].value00; i++) {
            if (modelCacheAddModel(bank, bank->value14[group].value02 + i, hold) < 0) {
                return -1;
            }
        }
    }
    return 0;
}
s32 sceneLoadGroupSetRefCounted(Unknown80087634Part1 *bank, s32 set, s32 hold)
{
    Unknown80087634 *state = bank->value28;
    s32 refs;
    s32 i;

    if (set >= 450) {
        return -1;
    }
    refs = state->value0C[set].value00;
    if (refs == 0) {
        state->value0C[set].value00 = (hold != 0) ? 2 : 1;
        for (i = 0; i < bank->value0C[set].value00; i++) {
            if (sceneLoadGroupRefCounted(bank, bank->value0C[set].value02 + i, hold) < 0) {
                return -1;
            }
        }
        return 0;
    }
    if (hold != 0) {
        state->value0C[set].value00 = refs + 1;
        for (i = 0; i < bank->value0C[set].value00; i++) {
            if (sceneLoadGroupRefCounted(bank, bank->value0C[set].value02 + i, hold) < 0) {
                return -1;
            }
        }
    }
    return 0;
}
s32 sceneLoadGroup(Unknown80087798Part3 *bank, s32 group) {
    Unknown80087798Part2 *state = bank->value28;
    s32 i;

    if (group >= 64) {
        return -1;
    }
    if (state->valueE20[group].value00 != 0) {
        return 0;
    }
    state->valueE20[group].value00 = 1;
    for (i = 0; i < bank->value10[group].value00; i++) {
        if (sceneLoadGroupSetRefCounted(bank, bank->value10[group].value02 + i, 0) < 0) {
            return -1;
        }
    }
    return 0;
}
#ifdef NON_MATCHING
s32 sceneLoadResourceLayout(Unknown80087634Part1 *arg0, s32 arg1) {
    struct ResourceIndex {
        s32 index, uses;
    };
    struct ResourceBlock {
        s32 id, size, offset, copies;
    };
    struct ResourceLayout {
        s32 modelCount, modelUses;
        struct ResourceIndex models[450];
        s32 groupCount;
        struct ResourceIndex groups[64];
        s32 partCount, partUses;
        struct ResourceIndex parts[600];
        s32 textureCount, textureUses;
        struct ResourceIndex textures[3600];
        s32 sharedCount;
        struct ResourceBlock shared[256];
        s32 sharedSize, instanceCount;
        struct ResourceBlock instances[1800];
        s32 instanceSize, totalSize;
        s32 savedModels, savedParts, savedTextures, savedSize;
    } *layout;
    s32 i, size;
    s32 sp14;
    s32 sp1C;
    s32 sp54;
    s32 sp5C;
    s32 sp60;
    Unknown80087634 *temp_s3;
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
    temp_s3 = arg0->value28;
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
                temp_v1_2 = (u8 *)arg0->value28 + (temp_a0 * 8);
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
            if (layout->groups[i].uses) layout->groups[i].index = layout->groupCount++;
        }
        for (i = 0; i < 600; i++) {
            if (layout->parts[i].uses) {
                layout->parts[i].index = layout->partCount++;
                layout->partUses += layout->parts[i].uses;
            }
        }
        for (i = 0; i < 3600; i++) {
            if (layout->textures[i].uses) {
                layout->textures[i].index = layout->textureCount++;
                layout->textureUses += layout->textures[i].uses;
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
        layout->savedParts = layout->partCount;
        layout->savedTextures = layout->textureCount;
        layout->savedSize = layout->instanceSize;
        var_v0 = sp14;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", sceneLoadResourceLayout);
#endif
#include "shared/bt_span_1000_code_8007a470.h"

void sceneSwapPlayerTextures(Unknown80087D30Part6 *ctx, s32 player, u32 *slots) {
    u32 swap[2][4];
    Unknown80087D30 *rec;
    Unknown80087D30Part1 *group;
    Unknown80087D30Part1 *groups;
    Unknown80087D30Part2 *node;
    Unknown80087D30Part3 *material;
    Unknown80087D30Part4 *entry;
    Unknown80087D30Part5 *texture;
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
        material = &ctx->value0C[ctx->value00[player].value2DC + idx];
        entry = &ctx->value14[material->value02];
        texture = &ctx->value18[entry->value02];
        swap[1][n] = texture->value00;
        material = &ctx->value0C[ctx->value00[player].value2DC + 0x3C];
        entry = &ctx->value14[material->value02];
        if (entry->value00 != 4) {
            return;
        }
        texture = &ctx->value18[entry->value02 + D_801260A0[i]];
        swap[0][n++] = texture->value00;
    }
    if (n == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
    }
    rec = &ctx->value00[player];
    for (g = 0; g < rec->value27C; g++) {
        groups = ctx->value04;
        group = (rec->value280 != -1) ? &groups[g + 1] : &groups[g];
        for (a = 0; a < group->value00; a++) {
            node = &ctx->value08[a + group->value02];
            material = &ctx->value0C[node->value18];
            for (b = 0; b < material->value00; b++) {
                entry = &ctx->value14[material->value02 + b];
                for (c = 0; c < entry->value00; c++) {
                    texture = &ctx->value18[entry->value02 + c];
                    for (i = 0; i < n; i++) {
                        if (texture->value00 == swap[0][i]) {
                            texture->value00 = swap[1][i];
                        }
                    }
                }
            }
        }
    }
}
s32 tableFindIndexById9370(Unknown80088004Part2 *owner, s32 id) {
    Unknown80088004Part1 *table = owner->value28;
    s32 i;

    for (i = 0; i < table->value936C; i++) {
        if (table->value9370[i].value00 == id) {
            return i;
        }
    }
    return 0;
}
s32 tableFindIndexByKeyA378(Unknown8008805CPart2 *handle, s32 key) {
    Unknown8008805CPart1 *owner = handle->value28;
    s32 i;

    for (i = 0; i < owner->valueA374; i++) {
        if (owner->valueA378[i].value00 == key) {
            return i;
        }
    }
    return 0;
}
#ifdef NON_MATCHING
#include "game/cart_boot.h"

typedef struct ModelList {
    s32 vertices, commands;
    u16 flags, reserved;
} ModelList;

s16 modelLoadFromCart(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index) {
    ModelCache *cache = (ModelCache *)src->value28;
    ModelSource *source = &src->models[index];
    s32 slot = cache->loaded++;
    ModelList *list = &dst->lists[slot];
    Gfx *commands;
    s32 i;

    list->flags = ((u32)(source->flags & 0x7FF) >> 3) | (source->flags & 0xF800);
    for (i = 0; i < cache->vertexCount; i++) {
        if (cache->vertices[i].key == source->vertexKey) {
            break;
        }
    }
    if (i >= cache->vertexCount) {
        i = 0;
    }
    list->vertices = cache->vertices[i].offset / 8;
    list->commands = cache->bytes / 8;
    cache->bytes += (source->listSize + 7) & ~7;
    commands = &dst->commands[list->commands];
    cartDmaRead((s32)&D_auto_B03EA970 + source->listKey, (s32)commands, source->listSize);
    gfxRelocateVertexCommands(commands, source->listSize / 8, (s32)commands);
    displayListScaleVertexColors((s32 *)commands, D_auto_80125C30);
    return slot;
}
#else
INCLUDE_ASM("span_1000", modelLoadFromCart);
#endif
s32 sceneCopyEntryChain(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index)
{
    s32 slot;
    Unknown80088280 *in;
    Unknown80088280 *out;
    s32 i;

    slot = src->value28->value11404++;
    out = &dst->value574[slot];
    in = &src->value14[index];
    out->value00 = in->value00;
    out->value02 = modelLoadFromCart(src, dst, in->value02);
    for (i = 1; i < out->value00; i++) {
        modelLoadFromCart(src, dst, in->value02 + i);
    }
    return slot;
}
static inline s32 copyGroup(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index)
{
    s32 slot;
    Unknown80088280 *in;
    Unknown80088280 *out;
    s32 i;

    slot = src->value28->value11404++;
    out = &dst->value574[slot];
    in = &src->value14[index];
    out->value00 = in->value00;
    out->value02 = modelLoadFromCart(src, dst, in->value02);
    for (i = 1; i < out->value00; i++) {
        modelLoadFromCart(src, dst, in->value02 + i);
    }
    return slot;
}

s32 sceneCopyGroupSet(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index)
{
    s32 slot;
    Unknown80088360 *in;
    Unknown80088360 *out;
    s32 i;

    slot = src->value28->value11400++;
    out = &dst->value570[slot];
    in = &src->value0C[index];
    out->value04 = in->value04;
    out->value06 = in->value06;
    out->value08 = in->value08;
    out->value0A = in->value0A;
    out->value00 = in->value00;
    out->value02 = copyGroup(src, dst, in->value02);
    for (i = 1; i < out->value00; i++) {
        copyGroup(src, dst, in->value02 + i);
    }
    return slot;
}
