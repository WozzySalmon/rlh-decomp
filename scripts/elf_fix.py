"""elf_fix.py OBJ: makes the old EE assembler's object readable by modern
binutils, in place.

The 2.9-991111 assembler leaves local symbols (`gcc2_compiled.`, labels)
after its section symbols but counts only the section symbols in the
symbol table's `sh_info` (the index of the first global), which modern
`ld` refuses ("local symbol at index 6 (>= sh_info of 6)"). This puts every
local before every global, renumbers the relocations to match and sets
`sh_info`. The code and data are untouched (verified on the feasibility
samples: the linked bytes equal the object's, relocated).
"""
import struct
import sys

SHT_SYMTAB, SHT_REL, SHT_RELA = 2, 9, 4
STB_LOCAL = 0


def fix(path):
    with open(path, "rb") as f:
        elf = bytearray(f.read())
    if elf[:4] != b"\x7fELF" or elf[4] != 1 or elf[5] != 1:
        raise ValueError(f"{path}: not a 32-bit little-endian ELF")
    shoff, = struct.unpack_from("<I", elf, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", elf, 0x2E)
    sections = [list(struct.unpack_from("<10I", elf, shoff + k * shentsize)) for k in range(shnum)]
    symtabs = [k for k, s in enumerate(sections) if s[1] == SHT_SYMTAB]
    if len(symtabs) != 1:
        raise ValueError(f"{path}: {len(symtabs)} symbol tables")
    st = symtabs[0]
    _, _, _, _, off, size, _, info, _, entsize = sections[st]
    count = size // entsize
    syms = [bytes(elf[off + k * entsize:off + (k + 1) * entsize]) for k in range(count)]
    local = [k for k in range(count) if syms[k][12] >> 4 == STB_LOCAL]
    rest = [k for k in range(count) if syms[k][12] >> 4 != STB_LOCAL]
    order = local + rest
    if order == list(range(count)) and info == len(local):
        return False
    new = {old: k for k, old in enumerate(order)}
    for k, old in enumerate(order):
        elf[off + k * entsize:off + (k + 1) * entsize] = syms[old]
    struct.pack_into("<I", elf, shoff + st * shentsize + 0x1C, len(local))
    for s in sections:
        if s[1] in (SHT_REL, SHT_RELA) and s[6] == st:
            roff, rsize, rent = s[4], s[5], s[9]
            for r in range(roff, roff + rsize, rent):
                rinfo, = struct.unpack_from("<I", elf, r + 4)
                struct.pack_into("<I", elf, r + 4, new[rinfo >> 8] << 8 | (rinfo & 0xFF))
    with open(path, "wb") as f:
        f.write(elf)
    return True


if __name__ == "__main__":
    for p in sys.argv[1:]:
        fix(p)
