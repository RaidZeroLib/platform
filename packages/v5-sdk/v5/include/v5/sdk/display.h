// Brain Display
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

/// A decoded image written to by VEXos.
typedef struct __attribute__((packed)) v5_image {
    /// Definitive width of the output image.
    uint16_t width;
    /// Definitive height of the output image.
    uint16_t height;
    /// Buffer of RGB8 pixels that containing the image's data.
    ///
    /// This field must be set before the read operation as a pointer to the pre-allocated pixel buffer.
    /// After an image read operation, said image’s pixels are written to the location specified by this field.
    uint32_t *data;
    /// Points to the first pixel of the second row in the pixel buffer.
    ///
    /// Only set by the SDK after a [`vexImageBmpRead`] call.
    uint32_t *p;
} v5_image;

/// Sets the color (encoded as RGB8) used for all future non-erasing display draws.
V5_SDK_FUNCTION void vexDisplayForegroundColor(uint32_t col) {
    V5_SDK_CALL(0x640, void, (uint32_t))(col);
}

/// Sets the color (encoded as RGB8) used for all future erasing display draws.
V5_SDK_FUNCTION void vexDisplayBackgroundColor(uint32_t col) {
    V5_SDK_CALL(0x644, void, (uint32_t))(col);
}

/// Fills the entire framebuffer with the current background color.
V5_SDK_FUNCTION void vexDisplayErase(void) {
    V5_SDK_CALL(0x648, void, (void))();
}

/// Moves a region of the screen defined by all the pixels whose y-axis coordinate are
/// within the range [nStartLine, 272) `nLines` pixels upwards, without affecting portions
/// of the screen outside the specified scroll region.
///
/// Since `nLines` is a signed integer, a negative value will move the pixels in the
/// region downwards instead. Pixels that move outside the region being scrolled are
/// discarded, and any portions of the region that no longer have a value after the
/// operation are set to the background color.
V5_SDK_FUNCTION void vexDisplayScroll(int32_t nStartLine, int32_t nLines) {
    V5_SDK_CALL(0x64c, void, (int32_t, int32_t))(nStartLine, nLines);
}

V5_SDK_FUNCTION void vexDisplayTextSize(uint32_t n, uint32_t d) {
    V5_SDK_CALL(0x6a8, void, (uint32_t, uint32_t))(n, d);
}

V5_SDK_FUNCTION void vexDisplayFontNamedSet(const char *pFontName) {
    V5_SDK_CALL(0x6b4, void, (const char *))(pFontName);
}

/// Gets the currently set foreground color as an RGB8 color.
V5_SDK_FUNCTION uint32_t vexDisplayForegroundColorGet(void) {
    return V5_SDK_CALL(0x6b8, uint32_t, (void))();
}

/// Gets the currently set background color as an RGB8 color.
V5_SDK_FUNCTION uint32_t vexDisplayBackgroundColorGet(void) {
    return V5_SDK_CALL(0x6bc, uint32_t, (void))();
}

/// Returns the calculated width (in pixels) of a string if it were to be drawn to the display.
///
/// This function uses the text size of the last text drawing operation for calculating width.
V5_SDK_FUNCTION int32_t vexDisplayStringWidthGet(const char *pString) {
    return V5_SDK_CALL(0x6c0, int32_t, (const char *))(pString);
}

/// Returns the calculated height (in pixels) of a string if it were to be drawn to the display.
///
/// This function uses the text size of the last text drawing operation for calculating height.
V5_SDK_FUNCTION int32_t vexDisplayStringHeightGet(const char *pString) {
    return V5_SDK_CALL(0x6c4, int32_t, (const char *))(pString);
}

/// Enables double-buffered mode on the display, flushing the intermediate framebuffer.
///
/// The first time this function is called, double-buffered mode will be enabled. In order for future draws to be
/// seen, this function will need to be called each frame to draw the secondary buffer to the display.
///
/// To re-enable immediate-mode rendering (single-buffer), see [`vexDisplayDoubleBufferDisable`].
///
/// # Arguments
///
/// - `bVsyncWait`: Sleep the current task until the screen is ready to refresh.
/// - `bRunScheduler`: Call [`vexTasksRun`] while waiting for a refresh.
V5_SDK_FUNCTION bool vexDisplayRender(bool bVsyncWait, bool bRunScheduler) {
    return V5_SDK_CALL(0x7a0, bool, (bool, bool))(bVsyncWait, bRunScheduler);
}

/// Disables double-buffered mode, switching back to immediate mode rendering.
V5_SDK_FUNCTION void vexDisplayDoubleBufferDisable(void) {
    V5_SDK_CALL(0x7a4, void, (void))();
}

/// Decodes a bitmap-encoded image passed to `ibuf` into a buffer of pixels that can be drawn to the display.
///
/// # Arguments
///
/// - `ibuf`: The PNG file as a buffer of bytes.
/// - `obuf`: A decoded image encoded as RGB8 pixels that will be written to if the operation succeeds.
/// - `maxw`: Width capacity of the image buffer.
/// - `maxh`: Height capacity of the image buffer.
///
/// # Return
///
/// `1` if the operation is successful, `0` if it failed.
///
/// # Safety
///
/// - `oBuf` must point to an initialized [`v5_image`] struct or null.
/// - `(*oBuf).data` must point to a mutable allocated image buffer that is at least `maxw * maxh * 4` bytes long or be null.
V5_SDK_FUNCTION uint32_t vexImageBmpRead(const uint8_t *ibuf, v5_image *oBuf, uint32_t maxw, uint32_t maxh) {
    return V5_SDK_CALL(0x990, uint32_t, (const uint8_t *, v5_image *, uint32_t, uint32_t))(ibuf, oBuf, maxw, maxh);
}

/// Decodes a PNG file passed to `ibuf` into a buffer of pixels that can be drawn to the display. This function uses
/// `libpng` internally to decode the file's contents.
///
/// # Arguments
///
/// - `ibuf`: The PNG file as a buffer of bytes.
/// - `obuf`: A decoded image encoded as RGB8 pixels that will be written to if the operation succeeds.
/// - `maxw`: Width capacity of the image buffer.
/// - `maxh`: Height capacity of the image buffer.
/// - `ibuflen`: Length of the input buffer.
///
/// # Return
///
/// `1` if the operation is successful, `0` if it failed.
///
/// # Safety
///
/// - `ibuf` must be null, OR point to a buffer of at least length ibuflen.
/// - `oBuf` must point to an initialized [`v5_image`] struct or null.
/// - `(*oBuf).data` must point to a mutable allocated image buffer that is at least `maxw * maxh * 4` bytes long or be null.
V5_SDK_FUNCTION uint32_t vexImagePngRead(const uint8_t *ibuf, v5_image *oBuf, uint32_t maxw, uint32_t maxh, uint32_t ibuflen) {
    return V5_SDK_CALL(0x994, uint32_t, (const uint8_t *, v5_image *, uint32_t, uint32_t, uint32_t))(ibuf, oBuf, maxw, maxh, ibuflen);
}

/// Draws a string of text to the display at a given line.
///
/// Uses the current foreground color for the text itself, and the current background color if `bOpaque` is `true`.
V5_SDK_FUNCTION void vexDisplayVString(int32_t nLineNumber, const char *format, va_list args) {
    V5_SDK_CALL(0x684, void, (int32_t, const char *, va_list))(nLineNumber, format, args);
}

/// Draws a string of large-sized text to the display at a given line.
///
/// Uses the current foreground color as the text color.
V5_SDK_FUNCTION void vexDisplayVBigString(int32_t nLineNumber, const char *format, va_list args) {
    V5_SDK_CALL(0x68c, void, (int32_t, const char *, va_list))(nLineNumber, format, args);
}

/// Draws a string of center-justified text to the display at a given line.
///
/// Uses the current foreground color as the text color.
V5_SDK_FUNCTION void vexDisplayVCenteredString(int32_t nLineNumber, const char *format, va_list args) {
    V5_SDK_CALL(0x694, void, (int32_t, const char *, va_list))(nLineNumber, format, args);
}

/// Draws a string of large-sized, center-justified text to the display at a given line.
///
/// Uses the current foreground color as the text color.
V5_SDK_FUNCTION void vexDisplayVBigCenteredString(int32_t nLineNumber, const char *format, va_list args) {
    V5_SDK_CALL(0x698, void, (int32_t, const char *, va_list))(nLineNumber, format, args);
}

/// Moves a rectangular region of the screen `nLines` pixels upwards, without affecting
/// portions of the screen outside the specified scroll region.
///
/// Since `nLine` is a signed integer, a negative value will move the pixels in the
/// region downwards instead. Pixels that move outside the region being scrolled are
/// discarded, and any portions of the region that no longer have a value after the
/// operation are set to the background color.
///
/// # Bugs
///
/// It appears that this function is somewhat bugged at the time of writing (on VEXos 1.1.4),
/// as it will overwrite one too many lines, setting the bottommost row of scroll data to the
/// background color.
V5_SDK_FUNCTION void vexDisplayScrollRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t nLines) {
    V5_SDK_CALL(0x650, void, (int32_t, int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32, nLines);
}

/// Draw a buffer of pixels to a rectangular region of the screen.
///
/// Each u32 element in the buffer is considered a pixel and is parsed in the same format
/// used by vexDisplayForegroundColor (RGB8). The function allows you to specify the region
/// to write to, the pointer to your image buffer, and the stride (or the number of u32
/// pixels in your buffer per 1 row).
V5_SDK_FUNCTION void vexDisplayCopyRect(int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t *pSrc, int32_t srcStride) {
    V5_SDK_CALL(0x654, void, (int32_t, int32_t, int32_t, int32_t, uint32_t *, int32_t))(x1, y1 + 32, x2, y2 + 32, pSrc, srcStride);
}

V5_SDK_FUNCTION void vexDisplayPixelSet(uint32_t x, uint32_t y) {
    V5_SDK_CALL(0x658, void, (uint32_t, uint32_t))(x, y + 32);
}

V5_SDK_FUNCTION void vexDisplayPixelClear(uint32_t x, uint32_t y) {
    V5_SDK_CALL(0x65c, void, (uint32_t, uint32_t))(x, y + 32);
}

V5_SDK_FUNCTION void vexDisplayLineDraw(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x660, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayLineClear(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x664, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayRectDraw(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x668, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayRectClear(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x66c, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayRectFill(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x670, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayCircleDraw(int32_t xc, int32_t yc, int32_t radius) {
    V5_SDK_CALL(0x674, void, (int32_t, int32_t, int32_t))(xc, yc + 32, radius);
}

V5_SDK_FUNCTION void vexDisplayCircleClear(int32_t xc, int32_t yc, int32_t radius) {
    V5_SDK_CALL(0x678, void, (int32_t, int32_t, int32_t))(xc, yc + 32, radius);
}

V5_SDK_FUNCTION void vexDisplayCircleFill(int32_t xc, int32_t yc, int32_t radius) {
    V5_SDK_CALL(0x67c, void, (int32_t, int32_t, int32_t))(xc, yc + 32, radius);
}

V5_SDK_FUNCTION void vexDisplayClipRegionSet(int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x794, void, (int32_t, int32_t, int32_t, int32_t))(x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayClipRegionSetWithIndex(int32_t index, int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    V5_SDK_CALL(0x7a8, void, (int32_t, int32_t, int32_t, int32_t, int32_t))(index, x1, y1 + 32, x2, y2 + 32);
}

V5_SDK_FUNCTION void vexDisplayVPrintf(int32_t xpos, int32_t ypos, uint32_t bOpaque, const char *format, va_list args) {
    V5_SDK_CALL(0x680, void, (int32_t, int32_t, uint32_t, const char *, va_list))(xpos, ypos + 32, bOpaque, format, args);
}

V5_SDK_FUNCTION void vexDisplayVStringAt(int32_t xpos, int32_t ypos, const char *format, va_list args) {
    V5_SDK_CALL(0x688, void, (int32_t, int32_t, const char *, va_list))(xpos, ypos + 32, format, args);
}

V5_SDK_FUNCTION void vexDisplayVBigStringAt(int32_t xpos, int32_t ypos, const char *format, va_list args) {
    V5_SDK_CALL(0x690, void, (int32_t, int32_t, const char *, va_list))(xpos, ypos + 32, format, args);
}

V5_SDK_FUNCTION void vexDisplayVSmallStringAt(int32_t xpos, int32_t ypos, const char *format, va_list args) {
    V5_SDK_CALL(0x6b0, void, (int32_t, int32_t, const char *, va_list))(xpos, ypos + 32, format, args);
}

V5_SDK_FUNCTION void vexDisplayPrintf(int32_t xpos, int32_t ypos, uint32_t bOpaque, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVPrintf(xpos, ypos, bOpaque, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayString(int32_t nLineNumber, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVString(nLineNumber, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayStringAt(int32_t xpos, int32_t ypos, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVStringAt(xpos, ypos, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayBigString(int32_t nLineNumber, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVBigString(nLineNumber, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayBigStringAt(int32_t xpos, int32_t ypos, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVBigStringAt(xpos, ypos, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplaySmallStringAt(int32_t xpos, int32_t ypos, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVSmallStringAt(xpos, ypos, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayCenteredString(int32_t nLineNumber, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVCenteredString(nLineNumber, format, args);
    va_end(args);
}

V5_SDK_FUNCTION void vexDisplayBigCenteredString(int32_t nLineNumber, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vexDisplayVBigCenteredString(nLineNumber, format, args);
    va_end(args);
}

#ifdef __cplusplus
}
#endif
