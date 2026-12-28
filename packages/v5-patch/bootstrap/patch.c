#include "patch.h"

#include <stddef.h>

#include "relocation.h"

#define SHIFT_TABLE_ADDRESS 0x07b00000

// Validate all ranges before copying. Forward branches need the shifts of later blocks.
static bool prepare_blocks(const Patch* patch, uint32_t base_size, int* shifts) {
    if (patch->mode) {
        for (uint32_t page = 0; page < shift_page_count(base_size); ++page) {
            shifts[page] = 0;
        }
    }

    const Block* blocks = patch_blocks(patch);
    uint32_t pos = 0;
    for (uint32_t i = 0; i < patch->block_count; ++i) {
        const Block* block = &blocks[i];
        uint32_t remaining = patch->target_size - pos;

        if (block->offset > base_size || block->match > base_size - block->offset) {
            return false;
        }
        if (block->match > remaining || block->literal > remaining - block->match) {
            return false;
        }
        if (!block->match && !block->literal) {
            return false;
        }

        if (patch->mode) {
            record_relocation(shifts, block->offset, block->match, (int)pos - (int)block->offset);
        }
        pos += block->match + block->literal;
    }
    return pos == patch->target_size;
}

// A gap skips unchanged bytes. 255 extends a gap. Any shorter gap before the
// end of the match is followed by a one-byte correction.
static const uint8_t* read_corrections(const uint8_t* cursor, const uint8_t* end, uint8_t* output,
                                       uint32_t match_size) {
    uint32_t pos = 0;
    while (cursor < end) {
        uint8_t gap = *cursor++;
        if (gap > match_size - pos) {
            return NULL;
        }
        pos += gap;

        if (gap == 255) {
            continue;
        }
        if (pos == match_size) {
            return cursor;
        }
        if (cursor == end) {
            return NULL;
        }

        output[pos++] += *cursor++;
    }
    return NULL;
}

bool apply_patch(const Patch* patch, const uint8_t* base, uint32_t base_size, uint8_t* target) {
    int* shifts = (int*)SHIFT_TABLE_ADDRESS;
    if (!prepare_blocks(patch, base_size, shifts)) {
        return false;
    }

    const Block* blocks = patch_blocks(patch);
    const uint8_t* cursor = patch_data(patch);
    const uint8_t* end = patch->payload + patch->payload_size;
    uint32_t pos = 0;

    for (uint32_t i = 0; i < patch->block_count; ++i) {
        const Block* block = &blocks[i];
        for (uint32_t j = 0; j < block->match; ++j) {
            target[pos + j] = base[block->offset + j];
        }

        if (patch->mode) {
            int shift = (int)pos - (int)block->offset;
            predict_relocations(target, base, base_size, block->offset, block->match, shift, shifts, patch->mode);
        }

        cursor = read_corrections(cursor, end, target + pos, block->match);
        if (!cursor || block->literal > (uint32_t)(end - cursor)) {
            return false;
        }
        pos += block->match;

        for (uint32_t j = 0; j < block->literal; ++j) {
            target[pos + j] = *cursor++;
        }
        pos += block->literal;
    }
    return cursor == end;
}
