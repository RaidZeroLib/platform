import gzip
import struct

import pytest
import v5_patch as patch
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM
from unicorn.arm_const import UC_ARM_REG_CPSR, UC_ARM_REG_PC, UC_ARM_REG_SP

ENTRY = patch.BASE_ADDRESS + 32
BASE = b"XVX5" + bytes(28) + bytes.fromhex("08402de9") + bytes(range(256)) * 16


def execute(base, data, expected, *, valid=True):
    cpu = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    cpu.mem_map(patch.BASE_ADDRESS, 0x500000)
    cpu.mem_map(patch.PATCH_ADDRESS, 0x800000)

    linked = gzip.decompress(patch.linked_image(base))
    assert linked[:32] == base[:32]
    cpu.mem_write(patch.BASE_ADDRESS, linked)
    cpu.mem_write(patch.PATCH_ADDRESS, data)
    cpu.reg_write(UC_ARM_REG_CPSR, 0x1F)
    cpu.reg_write(UC_ARM_REG_SP, 0x04700000)

    cpu.emu_start(ENTRY, patch._symbols.boot, count=1)
    assert cpu.reg_read(UC_ARM_REG_PC) == patch._symbols.boot

    stop = ENTRY if valid else patch._symbols.failed
    cpu.emu_start(patch._symbols.boot, stop, timeout=25_000_000)

    assert cpu.reg_read(UC_ARM_REG_PC) == stop
    if valid:
        assert cpu.reg_read(UC_ARM_REG_SP) == 0x04700000
    assert cpu.mem_read(patch.BASE_ADDRESS, len(expected)) == expected


@pytest.mark.parametrize("target", [BASE, BASE[:40], BASE[:64] + b"added" + BASE[64:]])
def test_round_trip(target):
    execute(BASE, gzip.decompress(patch.patch(BASE, target)), target)


@pytest.mark.parametrize("offset", [0, 4, 7, 8, 16, 20, 24, 28, 32])
def test_reject_invalid_patch(offset):
    data = bytearray(gzip.decompress(patch.patch(BASE, BASE + b"!")))
    data[offset] ^= 1

    execute(BASE, bytes(data), BASE, valid=False)


def test_block_table_precedes_corrections_and_literals():
    blocks = patch.BLOCK.pack(0, 6, 3) + patch.BLOCK.pack(12, 4, 0)
    payload = patch._encode(b"ABCDEFGHIJKLMNOP", b"ABCXEF123MNOP", blocks, patch.Prediction.NONE)

    assert payload == blocks + bytes([3, 20, 2]) + b"123" + bytes([4])


def test_relocation():
    def pointers(offset):
        return b"".join(struct.pack("<I", patch.BASE_ADDRESS + i + offset) for i in range(40, 32000, 4))

    base = BASE[:36] + pointers(0) + BASE
    target = BASE[:36] + b"more" + pointers(4) + BASE

    execute(base, gzip.decompress(patch.patch(base, target)), target)


def test_incompatible_images():
    assert not patch.compatible(b"")
    assert not patch.compatible(BASE[:32] + bytes(4))
    assert not patch.compatible(BASE + bytes(patch.IMAGE_LIMIT))
    assert patch.patch(BASE, BASE[:4] + b"x" + BASE[5:]) is None


def test_encoder_rejects_out_of_bounds_match():
    controls = struct.pack("<III", 1, len(BASE), 0)

    with pytest.raises(ValueError, match="invalid match range"):
        patch._encode(BASE, BASE, controls, 5)
