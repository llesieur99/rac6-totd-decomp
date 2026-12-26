/*
 * Target   : EU (BCES00052)
 * Address  : 0x00137FF8 (disc)
 * Extent   : 0x00137FF8 .. 0x001381A8 (432 bytes, 108 instructions)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892150, 0x00892154 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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
extern unsigned char sub_CFB18(ActionCtrl *);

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

void sub_137FF8(Owner *o)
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
        if (sub_CFB18(ctrl)) {
            ctrl->f_72 ^= 1;
            o->f_b0 = 5;
            change(p, 1);
        }
        break;
    }
    }
}
