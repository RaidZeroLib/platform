#pragma once

#include <stdbool.h>
#include <stdint.h>

// V5PT wire layout, little endian. Keep in sync with BLOCK and HEADER in v5_patch.
typedef struct {
    uint32_t offset, match, literal;
} Block;

_Static_assert(sizeof(Block) == 12, "V5PT block layout");

typedef struct {
    uint32_t magic;
    uint16_t version, mode;
    uint32_t base_crc, payload_crc, target_crc;
    uint32_t payload_size, target_size, block_count;
    uint8_t payload[];  // Block table followed by each block's corrections and literals.
} Patch;

_Static_assert(sizeof(Patch) == 32, "V5PT header layout");

static inline const Block *patch_blocks(const Patch *patch) {
    return (const Block *)patch->payload;
}

static inline const uint8_t *patch_data(const Patch *patch) {
    return patch->payload + patch->block_count * sizeof(Block);
}

bool apply_patch(const Patch *patch, const uint8_t *base, uint32_t base_size, uint8_t *target);
