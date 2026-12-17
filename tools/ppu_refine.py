"""Rank screened C forms and diagnose unneeded sign extensions.

Use relocations just as ppu_screen does. A close result is only a way
to choose another C form to compile. No score replaces a linked check.
"""
from __future__ import annotations

from dataclasses import dataclass
import re

import ppu_screen


@dataclass(frozen=True)
class Delta:
    length: int
    differences: tuple[int, ...]
    # Sites where a word sign extension took the place of a register
    # copy. Both must use the same input and output registers.
    copies: tuple[tuple[int, int, int], ...]

    def rank(self):
        return (len(self.differences) + abs(self.length) // 4, abs(self.length),
                -self.differences[0] if self.differences else 0)


def measure(address, retail, body, relocs):
    offsets = ppu_screen.differences(address, body, relocs, retail)
    relocated = {o & ~3 for o, _kind, _name in relocs}
    copies = []
    for offset in offsets:
        if offset in relocated:
            continue
        word = int.from_bytes(body[offset:offset+4], "big")
        if word & 0xfc00ffff != 0x7c0007b4:   # extsw without record
            continue
        src, dest = (word >> 21) & 31, (word >> 16) & 31
        move = 0x7c000378 | src << 21 | dest << 16 | src << 11
        if int.from_bytes(retail[offset:offset+4], "big") == move:
            copies.append((offset, src, dest))
    return Delta(len(body) - len(retail), tuple(offsets), tuple(copies))


def quotient_remainder(code, delta, body, retail):
    """A division followed by a multiply and subtract can come from %
    or from using the saved quotient directly. Try the latter if the
    division matched but the register flow through the multiply did not."""
    old = "result.remainder = dividend % divisor;"
    if old not in code or delta.length or not delta.differences:
        return None

    def positions(data, xo):
        return [i for i in range(0, len(data), 4)
                if int.from_bytes(data[i:i+4], "big") & 0xfc0007ff == (31 << 26 | xo << 1)]

    div, mul = positions(retail, 491), positions(retail, 235)
    if (len(div) != 1 or len(mul) != 1 or div[0] >= mul[0]
            or positions(body, 491) != div or positions(body, 235) != mul
            or div[0] in delta.differences or mul[0] not in delta.differences):
        return None
    return code.replace(old, "result.remainder = dividend - result.quotient * divisor;")


def forward_pointer(code, address, fn, delta, pointer_results, parameters):
    """When the object extends a pointer as if it were an int, try the
    pointer prototype observed at independent call sites. Require a
    direct copy of the return register into the outgoing argument and
    an unmodified result in the callee snapshot. Only handle simple
    prototypes and expressions written by the lifter."""
    if delta.length or len(delta.differences) != 1 or not delta.copies:
        return None
    offset, src, dest = delta.copies[0]
    if src != 3 or not 3 <= dest <= 10:
        return None
    index = dest - 3
    calls = sorted(fn.calls.values(), key=lambda c: c["at"])
    for first, second in zip(calls, calls[1:]):
        if not first["at"] < address + offset < second["at"]:
            continue
        producer, consumer = first["target"], second["target"]
        node = second["snap"].get(index)
        if (producer not in pointer_results or (consumer, index) not in parameters
                or node is None or node.kind != "C" or node.args[0] != first["id"]):
            continue
        var = "r%d" % first["id"]
        decl = "int %s = sub_%X(" % (var, producer)
        token = "{callee:%X}" % consumer
        if code.count(decl) != 1 or code.count(token) != 2:
            continue
        prototype = re.search(r"^extern [^;]*?" + re.escape(token) + r"\(([^()]*)\);$", code, re.M)
        if not prototype:
            continue
        args = prototype[1].split(", ")
        if index >= len(args) or args[index] not in ("int", "unsigned int"):
            continue
        args[index] = "void *"
        revised = code[:prototype.start(1)] + ", ".join(args) + code[prototype.end(1):]
        return revised.replace(decl, "void *%s = sub_%X(" % (var, producer))
    return None
