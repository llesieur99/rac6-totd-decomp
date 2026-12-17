"""Recover small library operations, bounded searches and vector stores.

These recognisers propose C from control flow and operand relationships.
They provide no matches on their own. lift_idioms.py screens the forms
with the stock compiler and leaves their full verification to the gate.
"""
from __future__ import annotations

from collections import Counter
from dataclasses import dataclass
import re

import ppu_lift as lift
import ppu_predicates


@dataclass(frozen=True)
class Form:
    kind: str
    code: str
    slots: tuple[int, ...] = ()


def edges(rows):
    """Relative branch destinations in instruction indices, including
    negative displacements. Objdump's printed target is in a joined blob."""
    jumps = {}
    for i, (word, _) in enumerate(rows):
        op = word >> 26
        if op not in (16, 18):
            continue
        if word & 3:  # neither absolute branches nor calls here
            return None
        bits = 16 if op == 16 else 26
        signed = 1 << (bits - 1)
        to = i + (((word & (2 * signed - 4)) ^ signed) - signed) // 4
        if not 0 <= to < len(rows):
            return None
        jumps[i] = to
    return jumps


def character_set(ops, jumps):
    """An outer scan of the input with a fresh search in the character
    set on each iteration. A hit either advances the outer cursor or
    leaves both loops. The latter can return a length or a pointer."""
    back = sorted((to, i) for i, to in jumps.items() if to < i and ops[i][0] == "bne")
    if len(back) != 2:
        return None
    (outer, end), (inner, latch) = back
    if not outer < inner < latch < end or ops[inner][0] != "beq" or inner not in jumps:
        return None
    # The first element of each input is read before entering the loops.
    initial = {args[1] for op, args in ops[:outer] if op == "lbz"}
    if not {"0(r3)", "0(r4)"} <= initial:
        return None
    step = [i for i, (op, args) in enumerate(ops) if op == "addi" and args == ["r3", "r3", "1"]]
    if len(step) != 1 or not latch < step[0] < end:
        return None
    if not any(op == "lbz" for op, _ in ops[inner:latch]) or not any(
            op == "lbz" for op, _ in ops[step[0]:end]):
        return None
    hit = jumps[inner]
    length = any(op == "subf" and args[-1] == "r3" for op, args in ops)
    if hit == step[0] and length:
        kind = "strspn"
    elif hit > end:
        kind = "strcspn" if length else "strpbrk"
    else:
        return None
    if kind == "strspn":
        loop = """        for (q = set; ; ++q) {
            if (!*q)
                return p - text;
            if (*p == *q)
                break;
        }"""
    else:
        result = "p - text" if length else "(char *)p"
        loop = f"""        for (q = set; *q; ++q)
            if (*p == *q)
                return {result};"""
    rtype, tail = ("unsigned int ", "p - text") if length else ("char *", "0")
    return Form(kind, f"""{rtype}{{fn}}(const char *text, const char *set)
{{
    const char *p, *q;
    for (p = text; *p; ++p) {{
{loop}
    }}
    return {tail};
}}
""")


def indexed_search(ops, jumps):
    """Return the first matching index or -1. The duplicated comparisons
    share a success exit. Infer the stride and count field from the loads."""
    latches = [(i, to) for i, to in jumps.items() if ops[i][0] == "bdnz" and to < i]
    if len(latches) != 1:
        return None
    latch, first = latches[0]
    if latch + 3 != len(ops) - 1 or ops[latch+1][0] != "li" or ops[latch+1][1][-1] != "-1":
        return None
    if not any(first < i < latch and to == latch+2 and ops[i][0] == "beq"
               for i, to in jumps.items()):
        return None
    if not any(i < first and to == latch+2 for i, to in jumps.items()):
        return None
    width = {"lwz": 4, "ld": 8}.get(ops[first][0])
    if not width:
        return None
    compare = "cmpw" if width == 4 else "cmpd"
    if sum(op == compare for op, _ in ops) != 2:
        return None
    step = str(width)
    if ("addi", ["r3", "r3", step]) not in ops[first:latch]:
        return None
    loads = [(op, lift.mem(args[1])) for op, args in ops[:first] if op in ("lwz", "ld")]
    own = [(op, d) for op, (d, r) in loads if r == ("r", 3)]
    if len(own) != 2 or own[0][0] != "lwz" or own[1][0] != ops[first][0]:
        return None
    count, start = own[0][1], own[1][1]
    if (start < 0 or start % width or count <= start or (count-start) % width
            or lift.mem(ops[first][1][1])[0] != start):
        return None
    size = (count - start) // width
    elem = "int" if width == 4 else "unsigned long long"
    signed = any(i < first and to == latch+1 and ops[i][0] == "ble" for i, to in jumps.items())
    index = "int" if signed else "unsigned int"
    if not signed and not any(to == latch+1 and ops[i][0] == "beq" for i, to in jumps.items()):
        return None
    decl, arg, local = "", elem + " target", ""
    keys = [(op, at) for op, (at, reg) in loads if reg == ("r", 4)]
    if keys:
        op, at = keys[0]
        if len(keys) != 1 or op != ops[first][0] or at < 0 or at % width:
            return None
        pad = f"    char prefix[{at}];\n" if at else ""
        decl = "struct {fn}_key {\n" + pad + "    " + elem + " target;\n};\n"
        arg = "const struct {fn}_key *key"
        local = "    " + elem + " target = key->target;\n"
    pad = f"    char prefix[{start}];\n" if start else ""
    return Form("bounded-search", decl + f"""struct {{fn}}_table {{
{pad}    {elem} items[{size}];
    {index} count;
}};

{index} {{fn}}(const struct {{fn}}_table *table, {arg})
{{
    {index} i;
{local}    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}}
""")


def arithmetic(ops, counts):
    if counts["divw"] == counts["mullw"] == counts["subf"] == 1 and counts["stw"] == 2:
        if not any(op == "divw" and args[1:] == ["r4", "r5"] for op, args in ops):
            return None
        return Form("quotient-remainder", """struct {fn}_result {
    int quotient;
    int remainder;
};

struct {fn}_result {fn}(int dividend, int divisor)
{
    struct {fn}_result result;
    result.quotient = dividend / divisor;
    result.remainder = dividend % divisor;
    return result;
}
""")
    if counts["bdnz"] == counts["stb"] == counts["mtctr"] == 1:
        constants = {int(args[-1], 0) for op, args in ops if op in ("li", "addi")}
        if ({16, 15, 48, 87} <= constants and
                any(op == "clrlwi" and args[-1] == "28" for op, args in ops)
                and any(op == "rldicl" and args[-2:] == ["60", "4"] for op, args in ops)):
            return Form("hexadecimal", """char *{fn}(unsigned long long value, char *out)
{
    int i;
    for (i = 15; i >= 0; --i) {
        unsigned int digit = value & 15;
        out[i] = digit < 10 ? digit + 48 : digit + 87;
        value >>= 4;
    }
    return out;
}
""")
    return None



def vector_clear(rows, address, target):
    """An aligned run of zero-vector stores and a scalar flag. The scalar
    can only be separated if its storage is disjoint from the whole run."""
    fn = lift.lift(rows, address, target)
    offsets = []
    array = flag = value = None
    for e in fn.events:
        if e[0] != "store":
            return None
        _, typ, base, off, node = e
        if base.kind == "A":
            base, displacement = base.args
            off += displacement
        if base.kind != "G":
            return None
        if typ == lift.VECTOR and node.kind == "OP" and node.args == ("vector", "zero"):
            if array is not None and base.args[0] != array:
                return None
            array = base.args[0]
            offsets.append(off)
        elif typ == "unsigned int" and flag is None and node.kind == "K" and not off:
            flag, value = base.args[0], node.args[0]
        else:
            return None
    length = 16 * len(offsets)
    if (not offsets or len(fn.slots) != 2 or flag is None or flag % 4 or array % 16
            or sorted(offsets) != list(range(0, length, 16))
            or (array < flag + 4 and flag < array + length)):
        return None
    for start, size in ((array, length), (flag, 4)):
        ph = target.elf.segment_for(start)
        if ph is None or not ph.flags & 2 or start + size > ph.vaddr + ph.memsz:
            return None
    lines = [f"extern vector unsigned int g_{array:08X}[];",
             f"extern unsigned int g_{flag:08X};", "",
             "void {fn}(void)", "{", "    vector unsigned int zero = {0, 0, 0, 0};"]
    lines += [f"    g_{array:08X}[{i}] = zero;" for i in range(len(offsets))]
    lines += [f"    g_{flag:08X} = {value};", "}", ""]
    return Form("vector-clear", "\n".join(lines), tuple(sorted(fn.slots)))


def vector_fill(ops, jumps, address, target):
    """One vector store per iteration. A vector argument occupies two
    integer argument slots, so the stride then arrives in r7, not r5."""
    writes = [i for i, (op, _) in enumerate(ops) if op == "stvx"]
    latches = [i for i in jumps if ops[i][0] == "bdnz" and jumps[i] < i]
    if len(writes) != 1 or len(latches) != 1:
        return None
    at, latch = writes[0], latches[0]
    first = jumps[latch]
    if not first <= at < latch or ("cmpwi", ["cr7", "r4", "0"]) not in ops[:first]:
        return None
    if not any(op in ("beq", "beqlr") for op, _ in ops[:first]):
        return None
    src, zero, ptr = ops[at][1]
    if zero != "r0" or ("clrldi", [ptr, "r3", "32"]) not in ops[first:at]:
        return None
    prefix = ""
    slots = ()
    loads = [args for op, args in ops[:first] if op == "lvx"]
    if not loads:
        if src != "v2":
            return None
        stride, arg, value = "r7", "vector unsigned int value, ", "value"
    else:
        if len(loads) != 1 or loads[0][:2] != [src, "r0"]:
            return None
        slot_loads = [lift.mem(args[1]) for op, args in ops[:first]
                      if op == "lwz" and args[0] == loads[0][2]]
        if len(slot_loads) != 1 or slot_loads[0][1] != ("r", 2):
            return None
        slot = target.bases[address] + slot_loads[0][0]
        source = target.entry(slot)
        ph = target.elf.segment_for(source)
        if (source % 16 or ph is None or source + 16 > ph.vaddr + ph.filesz):
            return None
        stride, arg, value = "r5", "", f"g_{source:08X}"
        prefix = f"extern const vector unsigned int {value};\n\n"
        slots = (slot,)
    if ("add", ["r3", "r3", stride]) not in ops[first:latch]:
        return None
    return Form("vector-fill", prefix + f"""void {{fn}}(char *p, unsigned int count, {arg}int stride)
{{
    unsigned int i;
    for (i = 0; i < count; ++i) {{
        *(vector unsigned int *)p = {value};
        p += stride;
    }}
}}
""", slots)


def propose(rows, address, target):
    """Small leaf candidates only. Every proposal still needs exact
    compilation, linkage and a review of its extent and assumptions."""
    if not rows or not any(t == "blr" for _, t in rows):
        return None
    jumps = edges(rows)
    if jumps is None:
        return None
    ops = [(op.rstrip("+-"), args) for _, text in rows for op, args in [lift.parse(text)]]
    counts = Counter(op for op, _ in ops)
    if counts["bctrl"] or counts["bctr"]:
        return None
    if counts["vcmpgefp."] and counts["vmaddfp"] >= 6 and counts["vminfp"]:
        return Form(*ppu_predicates.recover(rows, address, target))
    if counts["vcmpequw."] == 1 and counts["stvx"] == 0:
        scan = ppu_predicates.key_scan(ops, jumps, address, target)
        code = ppu_predicates.key_source(*scan)
        code = re.sub(r"\b(V|Key|Index|Object)\b", r"{fn}_\1", code)
        return Form("vector-keys-" + scan[0], code, (scan[1],))
    if counts["lbz"] >= 4 and counts["extsb"] >= 4 and not counts["stb"]:
        return character_set(ops, jumps)
    if counts["bdnz"] and counts["li"] and counts["lwz"] and not counts["stvx"]:
        candidate = indexed_search(ops, jumps)
        if candidate:
            return candidate
    if counts["stvx"]:
        if counts["vxor"] and not jumps:
            return vector_clear(rows, address, target)
        if counts["bdnz"]:
            return vector_fill(ops, jumps, address, target)
    return arithmetic(ops, counts)
