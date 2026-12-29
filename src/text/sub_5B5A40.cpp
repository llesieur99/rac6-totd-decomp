/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * For every equal four-word key, set bit 2 of the corresponding object
 * flags. The key is assembled from two doublewords. The extent includes
 * four bytes of alignment.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_5B5A40`
 * Address  : 0x005B5A40
 * Extent   : 0x005B5A40 .. 0x005B5AC0 (128 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A8178 (disc)
 * Global   : `g_1067BEA0`, at 0x1067BEA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5B5A40.cpp
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
 *
 * The file is C++, as the game's own files are where this function lies:
 * classes and their destructors are found all around it, and the source
 * names the executable keeps end in `.cpp`.  The code does not show it:
 * the same statements in C give the same bytes (docs/COMPILER.md, the
 * language of the game's files).
 *
 * `extern "C"` keeps the aliases as the symbols the gate places; the
 * authors' names, and their parameters' types, are not known.
 * `-fno-exceptions` keeps the file from naming the exception runtime, and
 * `-ffunction-sections` places the function; neither is measured on the
 * code.
 */

#include "vector_keys.h"

extern "C" int sub_5B5A40(unsigned long long a, unsigned long long b)
{
    union { struct Key key; V vector_value; } value;
    value.key.high = a;
    value.key.low = b;
    V needle = *(V *)&value.key;
    const V *p = g_1067BEA0.keys;
    const V *end = p + g_1067BEA0.count;
    for (; p != end; ++p) {
        if (__builtin_vec_vcmpeq_p(2, needle, *p)) {
            unsigned int i = ((unsigned int)p -
                              (unsigned int)g_1067BEA0.keys) / 16;
            g_1067BEA0.objects[i]->flags |= 4;
        }
    }
    return 1;
}
