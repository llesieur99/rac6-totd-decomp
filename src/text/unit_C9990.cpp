/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C9990`: a routine of two calls and three branches.
 * * `sub_C9A38`: a routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C9990`
 * Address  : 0x000C9990
 * Extent   : 0x000C9990 .. 0x000C9A38 (168 bytes, 42 instructions)
 * Symbol   : `sub_C9A38`
 * Address  : 0x000C9A38
 * Extent   : 0x000C9A38 .. 0x000C9AE0 (168 bytes, 42 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_13E00`, at 0x00013E00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C9990.cpp
 *
 * The source of `sub_C9990` and `sub_C9A38` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "user.h"

struct Thing;

struct ThingTable { char pad_0[56]; bool (*accepts)(Thing *, void *); };

struct Thing { ThingTable *table; };

struct Found { char pad_0[64]; Thing *thing; };

struct Ref { unsigned id; bool fixed; };

extern "C" Found *sub_12830(unsigned);

extern "C" bool sub_13E00(Thing *, int);

extern "C" Thing *sub_C9990(Ref *r)
{
    Thing *out = 0;
    Found *f = sub_12830(r->id);
    if (f) {
        Thing *t = f->thing;
        if (t) {
            bool ok = sub_13E00(t, 800);
            out = t;
            if (!ok) {
                out = 0;
                r->id = 0;
            }
            return out;
        }
    }
    r->id = 0;
    return out;
}

struct Thing;

extern "C" int sub_C9A38(Ref *r, void *what)
{
    if (r->id == 0 || r->fixed)
        return true;
    Thing *t = sub_C9990(r);
    if (t)
        return t->table->accepts(t, what);
    return false;
}
