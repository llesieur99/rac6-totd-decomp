/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of ten calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_137B88`
 * Address  : 0x00137B88 (disc)
 * Extent   : 0x00137B88 .. 0x00137E58 (720 bytes, 180 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11CD0`, at 0x00011CD0 (disc)
 * Callee   : `sub_12E20`, at 0x00012E20 (disc)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13DC0`, at 0x00013DC0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089213C, 0x00892140, 0x00892144, 0x00892148,
 *            0x0089214C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_137B88.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

typedef unsigned int Word;
typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec;
typedef struct { char pad_0[0x10]; float f_10; } Msg;
typedef struct { char data[16]; } Iter;

typedef struct {
    char pad_0[0x30];
    Vec pos;
    void *unit;
    char pad_44[0x90 - 0x44];
    Word f_90;
} Entry;

typedef struct {
    char pad_0[0x258];
    unsigned long long target;
} Unit;

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    char pad_14[0xD4 - 0x14];
    float f_d4;
} Owner;

extern "C" {
extern Word g_106755B0;
Msg *sub_12960(char *, int);
Vec sub_13310(unsigned long long *);
void sub_11CD0(Iter *);
void sub_12E20(Iter *, Vec, float, Word);
Entry *sub_14220(Iter *);
bool sub_13C10(void *, int);
Msg *sub_10710(int);
Entry *sub_11870(Iter *);
void sub_13DC0(Iter *);
void sub_137B88(Owner *o);
}

static inline float random_delay(void)
{
    Word v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return (v >> 8) * (1.0f / 16777216.0f) + 0.5f;
}

static inline float dist_sq(const Vec *a, const Vec *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

void sub_137B88(Owner *o)
{
    Msg *m = sub_12960((char *)o->unit + 8, 1425);
    if (m != 0) {
        o->f_d4 = m->f_10;
        return;
    }
    Vec target = sub_13310(&o->unit->target);
    Iter iter;
    sub_11CD0(&iter);
    sub_12E20(&iter, o->node->pos, 20.0f, o->node->f_90);
    Entry *best = 0;
    float best_d2 = 0x1p64f;
    Entry *cur = sub_14220(&iter);
    while (cur != 0) {
        if (cur->unit != 0 && sub_13C10(cur->unit, 638)) {
            float d2 = dist_sq(&target, &cur->pos);
            if (best_d2 > d2) {
                Entry *prev = best;
                best = cur;
                best_d2 = d2;
                if (prev != 0) {
                    float delay = random_delay();
                    Msg *msg = sub_10710(1425);
                    msg->f_10 = delay;
                }
            } else {
                float delay = random_delay();
                Msg *msg = sub_10710(1425);
                msg->f_10 = delay;
            }
        }
        cur = sub_11870(&iter);
    }
    if (o->node != best) {
        o->f_d4 = random_delay();
        Msg *msg = sub_10710(1425);
        msg->f_10 = 0.0f;
    } else {
        o->f_d4 = 0.0f;
    }
    sub_13DC0(&iter);
}
