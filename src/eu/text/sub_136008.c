/*
 * Target   : EU (BCES00052)
 * Address  : 0x00136008 (disc)
 * Extent   : 0x00136008 .. 0x00136330 (808 bytes, 202 instructions)
 * Callee   : `sub_135D88`, at 0x00135D88 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008920C8, 0x008920DC, 0x008920E4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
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

extern void sub_135D88(unsigned long long) __attribute__((visibility("hidden")));
extern unsigned char sub_11190(Info12 *);
extern Vec sub_13310(Info12 *);
extern void sub_D2C10(void *, Vec *);
extern int sub_10DC0(Entry *);
extern void sub_11230(Entry *, Clip *, float, float, float);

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
            sub_D2C10(target, &d);
    }
}

static inline void play_index(Unit *u, int index)
{
    if (index != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[index], 0.0f, 1.0f, 0.1f);
    }
}

void sub_136008(Owner *o)
{
    sub_135D88((Word)o);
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
