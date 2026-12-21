#include "patch.h"

#define PATCH_ADDRESS 0x07800000
#define SCRATCH_ADDRESS 0x07c00000
#define PATCH_LIMIT (3u << 20)
#define IMAGE_LIMIT (4u << 20)
#define V5PT_MAGIC 0x54503556

static bool valid_image_size(uint32_t size) {
    // The V5 header occupies 32 bytes, followed by the first ARM instruction.
    return size >= 36 && size <= IMAGE_LIMIT;
}

// Match the host's zlib.crc32, processing four bits at a time to keep the table small.
static uint32_t crc32(const uint8_t *data, uint32_t size) {
    static const uint32_t table[] = {
        0x00000000, 0x1db71064, 0x3b6e20c8, 0x26d930ac,
        0x76dc4190, 0x6b6b51f4, 0x4db26158, 0x5005713c,
        0xedb88320, 0xf00f9344, 0xd6d6a3e8, 0xcb61b38c,
        0x9b64c2b0, 0x86d3d2d4, 0xa00ae278, 0xbdbdf21c,
    };

    uint32_t sum = ~0u;
    while (size--) {
        sum ^= *data++;
        sum = (sum >> 4) ^ table[sum & 15];
        sum = (sum >> 4) ^ table[sum & 15];
    }
    return ~sum;
}

// boot.S uses the returned image size for cache maintenance. Zero signals failure.
uint32_t bootstrap(uint8_t *base, uint32_t base_size) {
    const Patch *patch = (const Patch *)PATCH_ADDRESS;

    if (patch->magic != V5PT_MAGIC || patch->version != 1 || patch->mode > 7) {
        return 0;
    }

    if (!valid_image_size(base_size) || !valid_image_size(patch->target_size)) {
        return 0;
    }

    if (patch->payload_size > PATCH_LIMIT - sizeof(Patch)) {
        return 0;
    }

    if (patch->block_count > patch->payload_size / sizeof(Block)) {
        return 0;
    }

    if (crc32(base, base_size) != patch->base_crc || crc32(patch->payload, patch->payload_size) != patch->payload_crc) {
        return 0;
    }

    // An empty patch launches the original image.
    if (patch->payload_size == 0) {
        if (patch->target_size == base_size && patch->target_crc == patch->base_crc) {
            return base_size;
        } else {
            return 0;
        }
    }

    // Leave the base intact until the entire reconstruction has been verified.
    uint8_t *target = (uint8_t *)SCRATCH_ADDRESS;

    if (!apply_patch(patch, base, base_size, target)) {
        return 0;
    }

    if (crc32(target, patch->target_size) != patch->target_crc) {
        return 0;
    }

    for (uint32_t i = 0; i < patch->target_size; ++i) {
        base[i] = target[i];
    }
    
    return patch->target_size;
}
