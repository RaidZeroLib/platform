"""Build a linked V5 image and compressed patches against its original bytes."""

import gzip
import struct
import zlib
from enum import IntFlag
from pathlib import Path

from . import _symbols, core
from .encode import encode as _encode

BASE_ADDRESS = 0x03800000
PATCH_ADDRESS = 0x07800000
IMAGE_LIMIT = _symbols.boot - BASE_ADDRESS
FILE_LIMIT = 3 << 20
ENTRY = 32
HEADER = struct.Struct("<4sHH6I")
BLOCK = struct.Struct("<III")

_ROOT = Path(__file__).parent
_boot = (_ROOT / "boot.bin").read_bytes()


class Prediction(IntFlag):
    """V5PT prediction bits shared with the ARM decoder."""

    NONE = 0
    POINTER = 1
    ARM = 2
    THUMB = 4


STRATEGIES = (
    Prediction.NONE,
    Prediction.POINTER | Prediction.THUMB,
    Prediction.POINTER | Prediction.THUMB | Prediction.ARM,
)

SMALL_PATCH = 256
MIN_SAVINGS = 16


def compatible(image: bytes) -> bool:
    """Accept standalone V5 images with a recognized ARM entry at offset 32."""
    if not 36 <= len(image) <= IMAGE_LIMIT or image[:4] != b"XVX5":
        return False

    word = int.from_bytes(image[ENTRY : ENTRY + 4], "little")
    # PROS pushes registers on entry. Other runtimes may branch to startup.
    if word >> 16 == 0xE92D:
        return bool(word & 0xFFFF)

    if word >> 24 == 0xEA:
        displacement = int.from_bytes(image[ENTRY : ENTRY + 3], "little", signed=True)
        return ENTRY <= ENTRY + 8 + displacement * 4 <= len(image) - 4
    return False


def linked_image(base: bytes) -> bytes:
    """Return the gzip file to install at BASE_ADDRESS."""
    if not compatible(base):
        raise ValueError("unsupported V5 base image")

    image = bytearray(base + bytes(IMAGE_LIMIT - len(base)) + _boot)
    struct.pack_into("<I", image, _symbols.saved_size - BASE_ADDRESS, len(base))
    struct.pack_into("<4s", image, _symbols.saved_word - BASE_ADDRESS, base[ENTRY : ENTRY + 4])

    # The ARM branch displacement is relative to PC (instruction address + 8).
    struct.pack_into("<I", image, ENTRY, 0xEA000000 | ((IMAGE_LIMIT - ENTRY - 8) >> 2))
    return gzip.compress(image, 9, mtime=0)


def _matches(base: bytes, target: bytes) -> bytes:
    controls, _, _ = core.diff(base, target)
    result = bytearray()
    offset = length = 0

    for match, literal, seek in struct.iter_unpack("<QQQ", controls):
        length += match + literal
        if length > len(target):
            raise ValueError("invalid BSDIFF match")

        if match + literal:
            # Out-of-bounds matches in BSDIFF are literal bytes in our format.
            n = match if 0 <= offset <= len(base) - match else 0
            result += BLOCK.pack(offset if n else 0, n, match + literal - n)

        offset += match + (seek if seek < 2**63 else 2**63 - seek)

    if length != len(target):
        raise ValueError("incomplete BSDIFF output")
    return bytes(result)


def _pack(
    strategy: Prediction, payload: bytes, base_crc: int, target_crc: int, target_size: int, block_count: int
) -> bytes | None:
    """Both the expanded patch in RAM and the compressed file in flash must fit."""
    if HEADER.size + len(payload) > FILE_LIMIT:
        return None

    header = HEADER.pack(
        b"V5PT", 1, strategy, base_crc, zlib.crc32(payload), target_crc, len(payload), target_size, block_count
    )

    compressed = gzip.compress(header + payload, 9, mtime=0)
    return compressed if len(compressed) <= FILE_LIMIT else None


def patch(base: bytes, target: bytes) -> bytes | None:
    """Return the gzip slot file, or None when a new base is required."""
    if not compatible(base) or not compatible(target) or base[:ENTRY] != target[:ENTRY]:
        return None

    base_crc, target_crc = zlib.crc32(base), zlib.crc32(target)
    if base == target:
        return _pack(Prediction.NONE, b"", base_crc, target_crc, len(target), 0)

    controls = _matches(base, target)
    block_count = len(controls) // BLOCK.size
    best = None

    for strategy in STRATEGIES:
        payload = _encode(base, target, controls, strategy)
        candidate = _pack(strategy, payload, base_crc, target_crc, len(target), block_count)
        if candidate is None:
            continue

        if best is None or len(best) - len(candidate) > MIN_SAVINGS:
            best = candidate

        if len(best) <= SMALL_PATCH:
            break

    return best
