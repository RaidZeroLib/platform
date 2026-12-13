// USB Serial Communication
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Writes a single byte to the serial FIFO output buffer.
///
/// # Arguments
///
/// - `channel`: The serial communications channel to write to. Use `1` for stdio.
/// - `c`: The byte to write.
///
/// # Return
///
/// The number of bytes written, or -1 if an internal error occurred.
V5_SDK_FUNCTION int32_t vexSerialWriteChar(uint32_t channel, uint8_t c) {
    return V5_SDK_CALL(0x898, int32_t, (uint32_t, uint8_t))(channel, c);
}

/// Writes an arbitrary buffer to the serial FIFO output buffer, returning how
/// many bytes were written. The output buffer has a maximum size of 2048 bytes,
/// meaning that a larger buffer may be truncated.
///
/// # Arguments
///
/// - `channel`: The serial communications channel to write to. Use `1` for stdio.
/// - `data`: A buffer of bytes to write.
/// - `data_len`: The length of the specified buffer.
///
/// # Return
///
/// The number of bytes written, or -1 if an internal error occurred.
V5_SDK_FUNCTION int32_t vexSerialWriteBuffer(uint32_t channel, const uint8_t *data, uint32_t data_len) {
    return V5_SDK_CALL(0x89c, int32_t, (uint32_t, const uint8_t *, uint32_t))(channel, data, data_len);
}

/// Reads a single byte from the input buffer.
///
/// # Arguments
///
/// - `channel`: The serial communications channel to read from. Use `1` for stdio.
///
/// # Return
///
/// The next byte in the input buffer, or -1 if no character is available to be read.
V5_SDK_FUNCTION int32_t vexSerialReadChar(uint32_t channel) {
    return V5_SDK_CALL(0x8a0, int32_t, (uint32_t))(channel);
}

/// Returns the next available byte to be read in the input buffer without removing
/// it from the buffer.
///
/// # Arguments
///
/// - `channel`: The serial communications channel to read from. Use `1` for stdio.
///
/// # Return
///
/// The next byte in the input buffer, or -1 if no character is available to be read.
V5_SDK_FUNCTION int32_t vexSerialPeekChar(uint32_t channel) {
    return V5_SDK_CALL(0x8a4, int32_t, (uint32_t))(channel);
}

/// Returns the number of free bytes (out of `2048`) remaining in the serial output
/// buffer.
///
/// # Arguments
///
/// - `channel`: The serial communications channel to read from. Use `1` for stdio.
///
/// # Return
///
/// The number of remaining available bytes.
V5_SDK_FUNCTION int32_t vexSerialWriteFree(uint32_t channel) {
    return V5_SDK_CALL(0x8ac, int32_t, (uint32_t))(channel);
}

#ifdef __cplusplus
}
#endif
