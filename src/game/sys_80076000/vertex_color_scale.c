#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>

/**
 * Scale the three color bytes of a vertex and hold each at 255.
 * @param arg0 the vertex
 * @param arg1 the scale |
 */
inline void colorScaleClamped(u8 *arg0, f32 arg1) {
    f32 redScaled;
    f32 greenScaled;
    f32 blueScaled;
    u8 red;
    u8 green;
    u8 blue;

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

#include "game/mapped_data.h"

#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/view_transform.h"

/**
 * Scale the colors of some vertices.
 * @param count how many vertices
 * @param vertices the vertices
 * @param scale the scale |
 */
inline void vertexColorsScale(s32 count, FrameVertex *vertices, f32 scale) {
    s32 i;

    for (i = 0; i < count; i++) {
        colorScaleClamped((u8 *)&vertices[i], scale);
    }
}

/**
 * Scale the colors of every vertex a display list loads.
 * @param list the display list
 * @param scale the scale |
 */
void displayListScaleVertexColors(s32 *list, f32 scale) {
    VertexCommand *commands = (VertexCommand *)list;
    s32 i;

    for (i = 0; *(u32 *)&commands[i] != 0xB8000000; i++) {
        if (commands[i].op == 4) {
            vertexColorsScale(commands[i].count >> 10, commands[i].vertices, scale);
        }
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

inline s32 sceneRegisterKeyA(ResourceBank *owner, s32 key, s32 value, s32 addRef) {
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
inline s32 sceneRegisterKeyB(ResourceBank *owner, s32 key, s32 value, s32 addRef) {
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
/**
 * Count one more user of a model part and register its vertices and display list on the first use.
 * @param bank the resource bank
 * @param index which model part
 * @param hold nonzero to keep it loaded
 * @return 0, or -1 when the part or a table is out of range
 */
s32 modelCacheAddModel(ResourceBank *bank, s32 index, s32 hold) {
    ResourceLayout *cache = bank->layout;
    ModelSource *source;

    if (index >= 3600) {
        return -1;
    }
    if (cache->parts[index].uses == 0) {
        cache->parts[index].uses = hold ? 2 : 1;
        source = &bank->parts[index];
        if (sceneRegisterKeyA(bank, source->vertexKey, source->vertexSize, 0) < 0) {
            return -1;
        }
        if (sceneRegisterKeyB(bank, source->listKey, source->listSize, hold) < 0) {
            return -1;
        }
    } else if (hold) {
        cache->parts[index].uses++;
        source = &bank->parts[index];
        if (sceneRegisterKeyB(bank, source->listKey, source->listSize, hold) < 0) {
            return -1;
        }
    }
    return 0;
}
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
/**
 * Count the use of a set of models, and of each group in it.
 * @param bank the resource tables
 * @param group which set
 * @return 0, or -1 when there is no such set or a group is missing
 */
inline s32 sceneLoadGroup(ResourceBank *bank, s32 group) {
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
/* Take one placement of an object group, count it and read which model set it wants. */
#define PLACEMENT_TAKE(placement, set, total, bank, group, number)     \
    do {                                                               \
        placement = &(bank)->placements[(group)->first + (number)];    \
        (total)++;                                                     \
        set = placement->modelSet;                                     \
    } while (0)

/**
 * Count what a level loads: each model set and model its placements use, then give every used resource its place and
 * size in the scene.
 * @param bank the resources
 * @param number the level
 * @return how many placements it has, -1 when a resource does not fit
 */
s32 sceneLoadResourceLayout(ResourceBank *bank, s32 number) {
    SceneLevel *level = &bank->levels[number];
    ResourceLayout *layout = bank->layout;
    s32 total = 0;
    ObjectGroup *group;
    ObjectPlacement *placement;
    s32 set;
    s32 i, j, k, size;

    for (k = 0; k < level->objectGroupCount; k++) {
        group = &bank->objectGroups[level->alternateGroup != -1 ? k + 1 : k];
        for (j = 0; j < group->count; j++) {
            PLACEMENT_TAKE(placement, set, total, bank, group, j);
            if (set != -1) {
                if (sceneLoadGroup(bank, set) < 0) {
                    return -1;
                }
            }
            if (placement->model != -1) {
                if (sceneLoadGroupSetRefCounted(bank, placement->model, placement->flags & 1) < 0) {
                    return -1;
                }
            }
        }
    }
    for (i = 0; i < 182; i++) {
        if (D_auto_802D5A30[i] != -1) {
            sceneLoadGroupSetRefCounted(bank, i + level->firstModel, 0);
        }
    }
    for (i = 0; i < 450; i++) {
        if (layout->models[i].uses) {
            layout->models[i].index = layout->modelCount++;
            layout->modelUses += layout->models[i].uses;
        }
    }
    for (i = 0; i < 64; i++) {
        if (layout->sets[i].uses) {
            layout->sets[i].index = layout->setCount++;
        }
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
        size += layout->shared[i].size;
        size = (size + 7) & ~7;
    }
    layout->sharedSize = size;
    size = 0;
    for (i = 0; i < layout->instanceCount; i++) {
        layout->instances[i].offset = size;
        size += layout->instances[i].size;
        size = (size + 7) & ~7;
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
    return total;
}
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
    out->minZ = in->minZ;
    out->maxX = in->maxX;
    out->maxZ = in->maxZ;
    out->count = in->count;
    out->first = copyGroup(src, dst, in->first);
    for (i = 1; i < out->count; i++) {
        copyGroup(src, dst, in->first + i);
    }
    return slot;
}
