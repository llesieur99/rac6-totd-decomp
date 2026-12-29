/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_138028`
 * Address  : 0x00138028 (disc)
 * Extent   : 0x00138028 .. 0x001381D8 (432 bytes, 108 instructions)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892150, 0x00892154 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_138028.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned int Word;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Word index; float start; unsigned char fresh; } Phase;
typedef struct { char pad_0[0x30]; Vec pos; } Node;
typedef struct {
    char pad_0[0x72];
    unsigned char f_72;
    char pad_73[0xD];
} ActionCtrl;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[0x18];
    ActionCtrl ctrl;
    Phase phase;
    char pad_ac[4];
    Word f_b0;
    char pad_b4[4];
    float f_b8;
    char pad_bc[4];
    Vec f_c0;
    char pad_d0[12];
    unsigned short f_dc;
} Owner;

extern struct { char pad[0xB4]; float now; } g_10731D00;
extern "C" unsigned char sub_CFB48(ActionCtrl *);

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

static inline double dist(const Vec *a, const Vec *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return __builtin_sqrt((double)(dx * dx + dy * dy + dz * dz));
}

extern "C" void sub_138028(Owner *o)
{
    Phase *p = &o->phase;
    switch (p->index) {
    case 1:
        if (g_10731D00.now - p->start > o->f_b8) {
            if (o->f_b0 != 0)
                change(p, o->f_b0);
        }
        break;
    case 3:
        if (dist(&o->f_c0, &o->node->pos) < 0.1f) {
            change(p, o->f_dc != 0 ? 4 : 1);
            o->f_b0 = 0;
        }
        break;
    case 4:
        if (dist(&o->f_c0, &o->node->pos) < 0.1f) {
            change(p, o->f_dc != 0 ? 4 : 1);
            o->f_b0 = 0;
        }
        break;
    case 5: {
        ActionCtrl *ctrl = &o->ctrl;
        if (sub_CFB48(ctrl)) {
            ctrl->f_72 ^= 1;
            o->f_b0 = 5;
            change(p, 1);
        }
        break;
    }
    }
}
