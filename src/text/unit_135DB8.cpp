/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_135DB8`: a routine of two calls and four branches.
 * * `sub_136038`: a routine of nine calls and 11 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_135DB8`
 * Address  : 0x00135DB8
 * Extent   : 0x00135DB8 .. 0x00135EA8 (240 bytes, 60 instructions)
 * Symbol   : `sub_136038`
 * Address  : 0x00136038 (disc)
 * Extent   : 0x00136038 .. 0x00136360 (808 bytes, 202 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_D2C40`, at 0x000D2C40 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008920C4, 0x008920C8, 0x008920CC, 0x008920DC,
 *            0x008920E4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_135DB8.cpp
 *
 * The source of `sub_136038` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_135DB8_s0;

struct sub_135DB8_s1;

struct sub_135DB8_s2;

struct sub_135DB8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};

struct sub_135DB8_s1 {
    char pad_0[0xB4];
    float f_b4;
};

struct sub_135DB8_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x34];
    float f_3c;
    unsigned int f_40;
    float f_44;
};

extern struct sub_135DB8_s1 g_10731D00[];

extern char g_10731DA0[];

extern "C" unsigned char sub_11330(unsigned int);

extern "C" unsigned char sub_14000(void *, void *, float);

extern "C" void sub_135DB8(struct sub_135DB8_s2 *p0)
{
    struct sub_135DB8_s0 *q0 = (struct sub_135DB8_s0 *)((char *)p0 + 0x28);
    char *q1 = (char *)p0 + 0x3C;
    if (q0->f_0 == 0) {
        unsigned char r1 = sub_14000(g_10731DA0, q1, 1.0f);
        if (r1 != 0) {
            q0->f_0 = p0->f_40;
            q0->f_8 = 1;
            q0->f_4 = g_10731D00->f_b4;
        }
    } else {
        if (q0->f_0 == 2 && sub_11330(p0->f_4) != 0) {
            p0->f_40 = 3;
            p0->f_3c = p0->f_44;
            q0->f_0 = 0;
            q0->f_8 = 1;
            q0->f_4 = g_10731D00->f_b4;
        }
    }
}

typedef unsigned int Word;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

typedef struct { Word words[3]; } Info12 __attribute__((aligned(8)));

typedef struct { char data[32]; } Clip;

typedef struct { char pad[0x40]; Clip *clips; } Model;

typedef struct { char pad[0x30]; Vec pos; char pad40[0x14]; Model *model; } Entry;

typedef struct { char pad[0x14]; Entry *entry; char pad18[0x550 - 0x18]; void *target; } Unit;

typedef struct { Word index; float start; unsigned char fresh; } Phase;

typedef struct {
    char pad_0[4];
    Entry *body;
    char pad_8[8];
    Unit *unit;
    char pad_14[4];
    Info12 f_18;
    char pad_24[4];
    Phase phase;
    int f_34;
    int f_38;
} Owner;

extern "C" unsigned char sub_11190(Info12 *);

extern "C" Vec sub_13310(Info12 *);

extern "C" void sub_D2C40(void *, Vec *);

extern "C" int sub_10DC0(Entry *);

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline void aim_target(Owner *o)
{
    if (sub_11190(&o->f_18)) {
        Vec pos = sub_13310(&o->f_18);
        Vec d = vec_sub(&pos, &o->body->pos);
        void *target = o->unit->target;
        if (target)
            sub_D2C40(target, &d);
    }
}

static inline void play_index(Unit *u, int index)
{
    if (index != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[index], 0.0f, 1.0f, 0.1f);
    }
}

extern "C" void sub_136038(Owner *o)
{
    sub_135DB8((struct sub_135DB8_s2 *)((Word)o));
    Phase *p = &o->phase;
    switch (p->index) {
    case 0:
        if (entered(p)) {
            if (sub_10DC0(o->body) != o->f_34)
                play_index(o->unit, o->f_34);
        }
        aim_target(o);
        break;
    case 2:
        if (entered(p))
            play_index(o->unit, o->f_38);
        aim_target(o);
        break;
    }
}
