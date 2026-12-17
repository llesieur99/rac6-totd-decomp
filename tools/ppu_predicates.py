"""Recover complete vector predicates, including scans of affine pairs.

A CR6 test reduces a mask to a scalar. Recover the operands, the branch
and both return values before proposing source. Keep the comparison in
the vector domain, including NaNs and the rounding of multiply-add.
"""
from __future__ import annotations

from dataclasses import dataclass, replace
import re

import ppu_branch as branch
import ppu_lift as lift
from ppu_lift import Node, Unknown, same_value


def operation(node, op):
    return node.kind == "OP" and node.args[0] == op


def vector(node, mn):
    return node.kind == "OP" and node.args[:2] == ("vector", mn)


def split_offset(base):
    """The pointer and byte displacement of an aligned vector load."""
    offset = 0
    while True:
        if base.kind == "Z":
            base = base.args[0]
        elif base.kind == "A":
            offset += base.args[1]
            base = base.args[0]
        elif operation(base, "+") and base.args[2].kind == "K":
            offset += base.args[2].args[0]
            base = base.args[1]
        else:
            return base, offset


def vector_address(node):
    if node.kind != "L" or node.args[0] != lift.VECTOR:
        raise Unknown("expected a vector load")
    base, offset = split_offset(node.args[1])
    offset += node.args[2]
    if offset < 0 or offset % 16:
        raise Unknown("unaligned vector displacement")
    return base, offset


def affine(node):
    """Recover the three coordinate products and their constant term."""
    rows = {}
    point = None
    for lane in (2, 1, 0):
        if not vector(node, "vmaddfp"):
            raise Unknown("expected a vector multiply-add")
        splat, row, node = node.args[2:]
        if not vector(splat, "vspltw") or splat.args[3] != lane:
            raise Unknown("unexpected input lane")
        if point is not None and not same_value(point, splat.args[2]):
            raise Unknown("different coordinate sources")
        point = splat.args[2]
        rows[lane] = vector_address(row)
    rows[3] = vector_address(node)
    base, offset = rows[0]
    if not all(same_value(p, base) and d == offset + 16*i for i, (p, d) in rows.items()):
        raise Unknown("expected four consecutive vectors")
    return point, base, offset


def boolean(node):
    if (node is None or not operation(node, "&") or node.args[1].kind != "K"
            or node.args[1].args[0] not in (0, 1) or node.args[2].kind != "K"
            or node.args[2].args[0] != 1):
        raise Unknown("expected a one-bit return")
    return node.args[1].args[0]


@dataclass(frozen=True)
class Layout:
    # direct arguments, constant offsets in a record, indexed array or scan
    kind: str
    offset: int = 0
    global_address: int = 0
    stride: int = 0
    indirect: bool = False
    two_points: bool = False


def cursor(fn, base):
    """The failure test reads bit zero of the last word of the second
    group. The value being tested must precede the cursor update."""
    loop, = fn.loops
    if (base.kind != "V" or len(loop.carried) != 1 or not loop.test_before_update
            or loop.kind != "cond" or loop.cond[2:] != ("eq", True)):
        raise Unknown("unsupported scan condition")
    v = base.args[0]
    step = loop.update[v]
    if not (operation(step, "+") and same_value(step.args[1], base)
            and step.args[2].kind == "K"):
        raise Unknown("expected fixed forward stride")
    stride = step.args[2].args[0]
    width, value, zero = loop.cond[1].args
    if (width != "w" or not same_value(zero, Node("K", 0)) or not operation(value, "&")
            or not same_value(value.args[2], Node("K", 1))):
        raise Unknown("expected a low-bit sentinel")
    load = value.args[1]
    if load.kind != "L" or load.args[0] != "unsigned int":
        raise Unknown("expected a word load")
    source, delta = split_offset(load.args[1])
    if not same_value(source, base) or delta + load.args[2] != 124:
        raise Unknown("sentinel does not belong to current pair")
    initial = loop.init[v]
    indirect = initial.kind == "L" and initial.args[0] == "unsigned int" and initial.args[2] == 0
    if indirect:
        initial = initial.args[1]
    if initial.kind != "G":
        raise Unknown("expected global start")
    return Layout("scan", global_address=initial.args[0], stride=stride, indirect=indirect)


def layout(fn, point, left, right):
    _, a, x = left
    _, b, y = right
    if same_value(point, Node("L", lift.VECTOR, Node("P", 0), 0)):
        if (not fn.loops and same_value(a, Node("P", 1)) and same_value(b, Node("P", 2))
                and x == y == 0):
            return Layout("direct")
        if fn.loops and same_value(a, b) and (x, y) == (0, 64):
            return cursor(fn, a)
    if (not fn.loops and same_value(point, Node("L", lift.VECTOR, Node("P", 1), 0))
            and same_value(a, b) and y == x + 64):
        if same_value(a, Node("P", 0)):
            return Layout("record", offset=x)
        if operation(a, "+") and not x:
            scaled, g = a.args[1:]
            if (operation(scaled, "<<") and same_value(scaled.args[1], Node("P", 0))
                    and scaled.args[2].kind == "K" and g.kind == "G"
                    and 7 <= scaled.args[2].args[0] < 31):
                return Layout("indexed", global_address=g.args[0], stride=1 << scaled.args[2].args[0])
    raise Unknown("unrecognised input and coefficient layout")


def predicate(fn):
    """Return (layout, use fourth lane, write second predicate)."""
    if fn.calls or len(fn.loops) > 1 or len(fn.slots) > 1:
        raise Unknown("expected a leaf")
    events = [(b, e) for b, es in fn.events.items() for e in es]
    if any(e[0] not in ("cond", "mat", "load", "store", "loop") for _, e in events):
        raise Unknown("another effect")
    conditions = [(b, e) for b, e in events if e[0] == "cond"]
    if len(conditions) != 1 + len(fn.loops):
        raise Unknown("unexpected control flow")
    header, event = next(((b, e) for b, e in conditions
                          if operation(e[1].args[1], "vector-test")), (None, None))
    if event is None or event[2] != "eq" or not same_value(event[1].args[2], Node("K", 1)):
        raise Unknown("expected a CR6 reduction")
    test = event[1].args[1]
    if test.args[1:3] != ("vcmpgefp", 2) or not vector(test.args[3], "vminfp"):
        raise Unknown("expected an all-lanes test of a minimum")
    lower, threshold = test.args[3:]
    sides = lower.args[2:]
    pair = all(vector(side, "vmaxfp") for side in sides)
    if pair:
        # For each block take the maximum of the two transformed
        # points before taking the minimum across the two blocks.
        first = [affine(side.args[2]) for side in sides]
        second = [affine(side.args[3]) for side in sides]
        for (_, base, at), (other, base2, at2) in zip(first, second):
            if (not same_value(other, Node("L", lift.VECTOR, Node("P", 1), 0))
                    or not same_value(base, base2) or at != at2):
                raise Unknown("inconsistent second point or coefficient block")
        left, right = first
    else:
        left, right = map(affine, sides)
    point = left[0]
    if not same_value(point, right[0]):
        raise Unknown("different points")
    fourth = Node("OP", "vector", "vspltw", point, 3)
    zero = Node("OP", "vector", "zero")
    use_w = same_value(threshold, Node("OP", "vector", "vsubfp", zero, fourth))
    if not use_w and not same_value(threshold, zero):
        raise Unknown("unexpected threshold")
    shape = layout(fn, point, left, right)
    if pair:
        if shape.kind != "scan" or use_w:
            raise Unknown("expected a zero threshold on a two-point scan")
        shape = replace(shape, two_points=True)
    if shape.kind in ("scan", "indexed"):
        if (shape.stride < 128 or shape.stride % 16 or len(fn.slots) != 1
                or shape.global_address % (4 if shape.indirect else 16)):
            raise Unknown("inconsistent vector table")
    elif fn.slots:
        raise Unknown("unexpected global")
    returns = [(ways, end[1], boolean(regs.get(("r", 3))))
               for ways, end, regs, _ in fn.ends if end[0] == "ret"]
    if len(returns) != 2 or {value for _, _, value in returns} != {0, 1}:
        raise Unknown("expected both boolean results")
    for ways, block, value in returns:
        if header not in ways:
            if not fn.loops or block != fn.loops[0].exit or value:
                raise Unknown("unexpected return outside the scan")
        elif value != (ways[header] == event[3]):
            raise Unknown("wrong comparison sense")
    stores = [(b, e) for b, e in events if e[0] == "store"]
    if stores:
        if len(stores) != 2 or not use_w or shape.kind != "record":
            raise Unknown("unexpected output")
        by_block = {b: v for _, b, v in returns}
        if set(by_block) != {b for b, _ in stores}:
            raise Unknown("expected one output on each path")
        for block, e in stores:
            expected = (Node("OP", "vector-test", "vcmpgefp", 2, lower, fourth)
                        if by_block[block] else Node("K", 0))
            if (e[1] != "unsigned int" or e[3] != 0 or not same_value(e[2], Node("P", 2))
                    or not same_value(e[4], expected)):
                raise Unknown("wrong second comparison")
    return shape, use_w, bool(stores)

def affine_source(shape, use_w, extra_output):
    """Use typed vector blocks and preserve the multiply-add evaluation tree."""
    scan = shape.kind == "scan"
    lines = ["typedef vector float V;", ""]
    before = []
    if shape.kind in ("scan", "indexed"):
        name = f"g_{shape.global_address:08X}"
        lines += ["union Block {", "    V vectors[4];", "    unsigned int words[16];", "};",
                  "struct Entry {", "    V a[4];", "    union Block b;"]
        if shape.stride > 128:
            lines.append(f"    V rest[{shape.stride // 16 - 8}];")
        symbol = "*" + name if shape.indirect else name + "[]"
        lines += ["};", f"extern struct Entry {symbol};", ""]
        if scan:
            params = "const V *v, const V *w" if shape.two_points else "const V *v"
            before.append(f"    const struct Entry *p = {name};")
        else:
            params = "int index, const V *v"
    elif shape.kind == "direct":
        params = "const V *v, const V *a, const V *b"
    else:
        params = "const V *data, const V *v"
        if extra_output:
            params += ", unsigned int *out"
        i = shape.offset // 16
        before = [f"    const V *a = data + {i};", f"    const V *b = data + {i + 4};"]
    # The low-bit conversion after the comparison distinguishes these
    # from returning the raw int predicate or a promoted C _Bool.
    result = "unsigned int" if scan or extra_output else "unsigned char"
    lines += [result + " {fn}(" + params + ")", "{", *before, "    V zero = {0, 0, 0, 0};"]
    lines += [f"    V s{i} = __builtin_vec_splat(*v, {i});" for i in range(4 if use_w else 3)]
    if shape.two_points:
        lines += [f"    V t{i} = __builtin_vec_splat(*w, {i});" for i in range(3)]
    pad = "    "
    if scan:
        lines += ["    unsigned int hit;", "    for (;;) {"]
        pad *= 2
    elif shape.kind == "indexed":
        lines.append(f"    const struct Entry *p = &{name}[index];")
    if scan or shape.kind == "indexed":
        lines.append(pad + "const V *a = p->a;")
        if scan:
            lines += [pad + "const union Block *block = &p->b;",
                      pad + "const V *b = block->vectors;"]
        else:
            lines.append(pad + "const V *b = p->b.vectors;")
    for side in ("abcd" if shape.two_points else "ab"):
        if shape.two_points:
            group, lanes = {"a": ("a", "s"), "b": ("b", "s"),
                            "c": ("a", "t"), "d": ("b", "t")}[side]
            lines += [pad + f"V {side}2 = __builtin_vec_madd({lanes}2, __builtin_vec_ld(32, {group}),",
                      pad + f"    __builtin_vec_madd({lanes}1, __builtin_vec_ld(16, {group}),",
                      pad + f"        __builtin_vec_madd({lanes}0, __builtin_vec_ld(0, {group}),",
                      pad + f"                           __builtin_vec_ld(48, {group}))));"]
        elif shape.kind == "indexed" or (scan and not shape.indirect):
            lines += [pad + f"V {side}2 = __builtin_vec_madd(s2, {side}[2],",
                      pad + f"    __builtin_vec_madd(s1, {side}[1],",
                      pad + f"        __builtin_vec_madd(s0, {side}[0], {side}[3])));"]
        else:
            for lane in range(3):
                previous = f"{side}{lane-1}" if lane else f"{side}[3]"
                lines.append(pad + f"V {side}{lane} = __builtin_vec_madd(s{lane}, {side}[{lane}], {previous});")
    if shape.two_points:
        lines += [pad + "V lower = __builtin_vec_min(__builtin_vec_max(a2, c2),",
                  pad + "                            __builtin_vec_max(b2, d2));"]
    else:
        lines.append(pad + "V lower = __builtin_vec_min(a2, b2);")
    limit = "zero - s3" if use_w else "zero"
    test = f"__builtin_altivec_vcmpgefp_p(2, lower, {limit}) != 0"
    if scan:
        lines += [pad + "hit = " + test + ";", "        if (hit)", "            return 1;",
                  "        if (block->words[15] & 1)", "            break;",
                  "        ++p;", "    }", "    return hit;"]
    elif extra_output:
        lines += [f"    if ({test}) {{", "        *out = __builtin_altivec_vcmpgefp_p(2, lower, s3);",
                  "        return 1;", "    }", "    *out = 0;", "    return 0;"]
    else:
        lines.append("    return " + test + ";")
    return "\n".join(lines + ["}", ""])


def recover(rows, address, target):
    fn = branch.Function(rows, address, target)
    shape, use_w, extra = predicate(fn)
    if fn.slots:
        ph = target.elf.segment_for(shape.global_address)
        minimum = 4 if shape.indirect else shape.stride
        if (target.entry(fn.slots[0]) != shape.global_address or ph is None
                or shape.global_address + minimum > ph.vaddr + ph.memsz):
            raise Unknown("expected a mapped table or pointer at the TOC entry")
    code = affine_source(shape, use_w, extra)
    # In a screen the candidate shares its translation unit with others.
    code = re.sub(r"\b(V|Block|Entry)\b", r"{fn}_\1", code)
    return "vector-" + shape.kind, code, tuple(fn.slots)


def key_scan(ops, jumps, address, target):
    """A vector key selects objects in a parallel table. Infer the key's
    calling convention from register saves before the scan."""
    tests = [i for i, (op, args) in enumerate(ops) if op == "vcmpequw."]
    if len(tests) != 1:
        raise Unknown("expected one equality test")
    test = tests[0]
    back, = [(i, to) for i, to in jumps.items() if to < i]
    latch, start = back
    if (not start < test < latch or ops[latch][0] != "bne"
            or ops[test+1][0] != "bge" or ops[test+1][1][0] != "cr6"
            or jumps[test+1] != latch - 2 or len(jumps) != 3):
        raise Unknown("unexpected key scan exits")
    early, = [i for i, to in jumps.items() if i < start and to == latch+1]
    if (ops[early][0] != "beq" or ops[latch+1:] != [("li", ["r3", "1"]), ("blr", [])]
            or ops[start][0] != "clrldi" or ops[start][1][-1] != "32"):
        raise Unknown("expected empty range check and success return")
    ptr, cursor, _ = ops[start][1]
    _, needle, key = ops[test][1]
    if (ops[test-1] != ("lvx", [key, "r0", ptr])
            or ops[latch-2] != ("addi", [cursor, cursor, "16"])):
        raise Unknown("expected vector stride")
    toc = [(args[0], lift.mem(args[1])[0]) for op, args in ops[:start]
           if op == "lwz" and args[1].endswith("(r2)")]
    (table, displacement), = toc
    slot = target.bases[address] + displacement
    global_address = target.entry(slot)
    ph = target.elf.segment_for(global_address)
    words = [(a[0], lift.mem(a[1])[0]) for op, a in ops[:start]
             if op == "lwz" and a[1].endswith("(" + table + ")")]
    (size, count_offset), (first, key_offset) = words
    if (ph is None or global_address % 4 or global_address + key_offset + 4 > ph.vaddr + ph.memsz
            or first != cursor or count_offset <= 4 or key_offset <= count_offset+4
            or key_offset % 4 or count_offset % 4):
        raise Unknown("expected a count scaled by 16")
    scaled, = [a[0] for op, a in ops[:early] if op == "rlwinm" and a[1:] == [size, "4", "0", "27"]]
    end, = [a[0] for op, a in ops[:early] if op == "add" and a[1:] == [cursor, scaled]]
    for pos in (early - 1, latch - 1):
        cmp, operands = ops[pos]
        if cmp != "cmpw" or set(operands[-2:]) != {cursor, end}:
            raise Unknown("different start and end checks")
    writes = [(i, a) for i, (op, a) in enumerate(ops) if op == "stw" and i > start]
    (store, (value, location)), = writes
    at, obj = lift.mem(location)
    if at <= 0 or at % 4 or store != latch-3 or ops[store-1][0] != "ori":
        raise Unknown("expected word flag update")
    output, old, mask = ops[store-1][1]
    mask = int(mask, 0)
    # Reload the base after the comparison. The byte difference divided
    # by 16 selects a pointer, so the effective byte stride becomes four.
    reloads = [(args[0], lift.mem(args[1])) for op, args in ops[test+2:store-2]
               if op == "lwz"]
    (keys, key_loc), (objects, objects_loc), (object_reg, ptr_loc) = reloads
    arithmetic = ops[test+2:store-2]
    delta, = [args[0] for op, args in arithmetic if op == "subf" and args[1:] == [keys, cursor]]
    index, = [a[0] for op, a in arithmetic if op == "rlwinm" and a[1:] == [delta, "30", "2", "29"]]
    element, = [a[0] for op, a in arithmetic if op == "add" and a[1:] == [index, objects]]
    ptr_reg, = [a[0] for op, a in arithmetic if op == "clrldi" and a[1:] == [element, "32"]]
    if (output != value or not 0 < mask < 65536 or ops[store-2] != ("lwz", [old, location])
            or key_loc != (key_offset, lift.reg(table)) or objects_loc != (0, lift.reg(table))
            or ptr_loc != (0, lift.reg(ptr_reg)) or obj != lift.reg(object_reg)):
        raise Unknown("expected an indexed word update")
    spills = [(op, args[0], lift.mem(args[1])[0]) for op, args in ops[:start]
              if op in ("stw", "std") and args[1].endswith("(r1)")]
    if not spills and needle == "v2":
        kind = "vector"
    else:
        stack = {a[0] for op, a in ops[:start] if op == "addi" and a[1:] == ["r1", "-16"]}
        stack |= {a[0] for op, a in ops[:start] if op == "clrldi"
                  and a[1] in stack and a[2] == "32"}
        if not any(op == "lvx" and a[:2] == [needle, "r0"] and a[2] in stack
                   for op, a in ops[:start]):
            raise Unknown("expected a vector reloaded from the frame")
        if spills == [("std", "r3", -16), ("std", "r4", -8)]:
            kind = "pair"
        elif spills == [("stw", f"r{i+3}", 4*i-16) for i in range(4)]:
            kind = "words"
        else:
            raise Unknown("unknown key layout")
    return kind, slot, global_address, count_offset, key_offset, at, mask


def key_source(kind, slot, base, count, keys, flags, mask):
    name = f"g_{base:08X}"
    decl = f"""typedef vector unsigned int V;
struct Object {{
    char prefix[{flags}];
    unsigned int flags;
}};
struct Index {{
    struct Object **objects;
    char gap[{count-4}];
    unsigned int count;
    char gap2[{keys-count-4}];
    const V *keys;
}};
extern struct Index {name};
"""
    if kind == "vector":
        params, init = "V needle", ""
    elif kind == "words":
        params = "unsigned int a, unsigned int b,\n               unsigned int c, unsigned int d"
        init = "    V needle = {a, b, c, d};\n"
    else:
        decl += "struct Key { unsigned long long high, low; };\n"
        params = "unsigned long long a, unsigned long long b"
        init = """    union { struct Key key; V vector_value; } value;
    value.key.high = a;
    value.key.low = b;
    V needle = *(V *)&value.key;
"""
    return decl + f"""
int {{fn}}({params})
{{
{init}    const V *p = {name}.keys;
    const V *end = p + {name}.count;
    for (; p != end; ++p) {{
        if (__builtin_vec_vcmpeq_p(2, needle, *p)) {{
            unsigned int i = ((unsigned int)p -
                              (unsigned int){name}.keys) / 16;
            {name}.objects[i]->flags |= {mask};
        }}
    }}
    return 1;
}}
"""
