#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Both sides must make the same guesses. Sparse corrections fix any wrong guesses.
enum Prediction { PREDICT_POINTER = 1, PREDICT_ARM = 2, PREDICT_THUMB = 4 };
enum { IMAGE_ADDRESS = 0x03800000, SHIFT_PAGE_SIZE = 256, MIN_MATCH = 16 };

static unsigned shift_page_count(unsigned size) {
    return (size + SHIFT_PAGE_SIZE - 1) / SHIFT_PAGE_SIZE;
}

// Round the start to the nearest page boundary, rounding ties down.
static void record_relocation(int *shifts, int offset, int length, int shift) {
    if (length < MIN_MATCH) {
        return;
    }

    int first_page = (offset + SHIFT_PAGE_SIZE / 2 - 1) / SHIFT_PAGE_SIZE;
    for (int page = first_page; page * SHIFT_PAGE_SIZE < offset + length; ++page) {
        shifts[page] = shift;
    }
}

static bool adjust_arm_branch(uint32_t *word, int pos, int shift, const int *shifts, int size) {
    // Sign-extend the 24-bit displacement in words and convert it to bytes.
    int displacement = (int32_t)(*word << 8) >> 6;
    int target = pos + 8 + displacement;
    if (target < 0 || target >= size) {
        return false;
    }

    displacement += shifts[target / SHIFT_PAGE_SIZE] - shift;
    *word = (*word & 0xff000000) | ((displacement >> 2) & 0xffffff);
    return true;
}

static bool adjust_thumb_branch(uint32_t *word, int pos, int shift, const int *shifts, int size) {
    unsigned first = *word & 0xffff;
    unsigned second = *word >> 16;

    // Thumb-2 splits the signed halfword displacement across S, J1, J2, imm10 and imm11.
    unsigned sign = (first >> 10) & 1;
    unsigned i1 = 1 ^ ((second >> 13) & 1) ^ sign;
    unsigned i2 = 1 ^ ((second >> 11) & 1) ^ sign;
    unsigned immediate = (sign << 23) | (i1 << 22) | (i2 << 21) | ((first & 0x3ff) << 11) | (second & 0x7ff);

    int pc = pos + 4;
    int new_pc = pc + shift;
    if (!(second & 0x1000)) { // BLX uses a word-aligned PC.
        pc &= ~3;
        new_pc &= ~3;
    }

    int displacement = (int32_t)(immediate << 8) >> 7;
    int target = pc + displacement;
    if (target < 0 || target >= size) {
        return false;
    }

    immediate = (immediate + (shifts[target / SHIFT_PAGE_SIZE] + pc - new_pc) / 2) & 0xffffff;
    sign = immediate >> 23;
    unsigned j1 = 1 ^ ((immediate >> 22) & 1) ^ sign;
    unsigned j2 = 1 ^ ((immediate >> 21) & 1) ^ sign;

    first = (first & 0xf800) | (sign << 10) | ((immediate >> 11) & 0x3ff);
    second = (second & 0xd000) | (j1 << 13) | (j2 << 11) | (immediate & 0x7ff);
    *word = (second << 16) | first;
    return true;
}

static void predict_relocations(uint8_t *output, const uint8_t *base, int size, int offset, int length,
                                int shift, const int *shifts, unsigned mode) {
    // Thumb instructions can start at any halfword. ARM instructions and pointers need word alignment.
    for (int pos = offset + (offset & 1); pos + 4 <= offset + length; pos += 2) {
        uint32_t word;
        memcpy(&word, base + pos, sizeof(word));
        bool aligned = pos % 4 == 0;
        uint32_t pointer_offset = word - IMAGE_ADDRESS;

        if ((mode & PREDICT_POINTER) && aligned && pointer_offset < (unsigned)size) {
            word += shifts[pointer_offset / SHIFT_PAGE_SIZE];
        } else if ((mode & PREDICT_ARM) && aligned && (word & 0x0e000000) == 0x0a000000) {
            if (!adjust_arm_branch(&word, pos, shift, shifts, size)) {
                continue;
            }
        } else if ((mode & PREDICT_THUMB) && (word & 0xf800) == 0xf000 &&
                   (word & 0x80000000) && (word & 0x50000000)) {
            if (!adjust_thumb_branch(&word, pos, shift, shifts, size)) {
                continue;
            }
        } else {
            continue;
        }

        memcpy(output + (pos + shift), &word, sizeof(word));
        pos += 2; // Skip the second halfword of the value just written.
    }
}
