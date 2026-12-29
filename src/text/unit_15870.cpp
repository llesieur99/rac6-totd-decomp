/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_15870`: a leaf routine.
 * * `sub_15A28`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15870`
 * Address  : 0x00015870
 * Extent   : 0x00015870 .. 0x0001588C (28 bytes, 7 instructions)
 * Symbol   : `sub_15A28`
 * Address  : 0x00015A28
 * Extent   : 0x00015A28 .. 0x00015B08 (224 bytes, 56 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_15870.cpp
 *
 * The source of `sub_15A28` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

typedef unsigned long long Handle;

struct Reference {
    Handle handle;
    unsigned int flags;
};

struct Selection {
    Reference target;
    int index;
    void *first, *second;
};

extern "C" Reference sub_15870(const Selection *self)
{
    Reference out;
    out.handle = self->target.handle;
    out.flags = self->target.flags;
    return out;
}

extern "C" bool sub_11190(const Reference *);
extern "C" Vec sub_13310(const Reference *);

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

extern "C" Vec sub_15A28(const Selection *self)
{
    Reference r = sub_15870(self);
    return sub_11190(&r) ? sub_13310(&r) : zero();
}
