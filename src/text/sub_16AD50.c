/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x0016AD50 (disc)
 * Extent   : 0x0016AD50 .. 0x0016AF98 (584 bytes, 146 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892CBC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_16AD50.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

struct Frame {
    Vec row[3];
};

struct Object {
    char pad_0[4];
    struct Frame *f_4;
};

static inline Vec negate(Vec v)
{
    Vec r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    r.w = -v.w;
    return r;
}

Vec sub_16AD50(struct Object *p0, int kind)
{
    switch (kind) {
    case 98:
        return p0->f_4->row[2];
    case 99:
        return negate(p0->f_4->row[2]);
    case 96:
        return p0->f_4->row[0];
    case 97:
        return negate(p0->f_4->row[0]);
    case 94:
        return p0->f_4->row[1];
    case 95:
        return negate(p0->f_4->row[1]);
    default:
        return p0->f_4->row[2];
    }
}
