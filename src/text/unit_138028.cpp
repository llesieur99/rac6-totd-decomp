/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_138028`: a routine of one call and nine branches.
 * * `sub_138420`: a routine of 11 calls and 19 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_138028`
 * Address  : 0x00138028 (disc)
 * Extent   : 0x00138028 .. 0x001381D8 (432 bytes, 108 instructions)
 * Symbol   : `sub_138420`
 * Address  : 0x00138420 (disc)
 * Extent   : 0x00138420 .. 0x00138868 (1096 bytes, 274 instructions)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Callee   : `sub_D0A28`, at 0x000D0A28 (disc)
 * Callee   : `sub_D2848`, at 0x000D2848 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_D0430`, at 0x000D0430 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892150, 0x00892154, 0x00892158, 0x0089215C, 0x00892160,
 *            0x00892168, 0x0089216C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_138028.cpp
 *
 * The source of `sub_138028` and `sub_138420` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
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

typedef struct { char data[32]; } Clip;

typedef struct { char pad[0x40]; Clip *clips; } Model;

typedef struct {
    char pad_0[0x30];
    Vec pos;
    char pad_40[0x14];
    Model *model;
} Entry;

typedef struct {
    char pad_0[0x14];
    Entry *entry;
    char pad_18[0x504 - 0x18];
    int path_id;
    char pad_508[0x550 - 0x508];
    void *mover;
} Unit;

typedef struct {
    char pad_0[4];
    unsigned short *indices;
    char pad_8[2];
    unsigned short count;
    char pad_c[4];
} PathEntry;

typedef struct {
    char pad_0[0x30];
    Vec pos;
    char pad_40[0x50];
} Waypoint;

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    char pad_14[12];
    char ctrl[128];
    Phase phase;
    int f_ac;
    int f_b0;
    int f_b4;
    float f_b8;
    int f_bc;
    Vec target;
    int f_d0;
    float f_d4;
    int f_d8;
    unsigned short f_dc;
    unsigned short waypoint;
} State;

extern PathEntry *g_10723AD4;

extern Waypoint *g_10723AC0;

extern "C" void sub_D0A28(void *);

extern "C" void sub_D0430(void *);

extern "C" void sub_D2848(void *, Vec *, Vec *, int);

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

static inline void play(State *s, int *index)
{
    if (sub_10DC0(s->node) != *index && *index != -1) {
        Entry *e = s->unit->entry;
        sub_11230(e, &e->model->clips[*index], 0.0f, 1.0f, 0.25f);
    }
}

static inline PathEntry *get_path(int id)
{
    return id == -1 ? 0 : &g_10723AD4[id];
}

static inline Waypoint *get_waypoint(int id)
{
    return id == -1 ? 0 : &g_10723AC0[id];
}

extern "C" void sub_138420(State *s)
{
    sub_138028((Owner *)((Word)s));
    Phase *p = &s->phase;
    switch (p->index) {
    case 1:
        if (entered(p))
            play(s, &s->f_ac);
        break;
    case 3: {
        if (entered(p))
            play(s, &s->f_b4);
        Vec *v = &s->target, *b = &s->node->pos;
        Vec d = vec_sub(v, b);
        sub_D2848(s->unit->mover, v, &d, 0);
        break;
    }
    case 4: {
        if (entered(p)) {
            play(s, &s->f_b4);
            PathEntry *pe = get_path(s->unit->path_id);
            s->waypoint++;
            if (s->waypoint >= pe->count)
                s->waypoint = 0;
            Waypoint *wp = get_waypoint(pe->indices[s->waypoint]);
            if (wp != 0)
                s->target = wp->pos;
        }
        Vec *v = &s->target, *b = &s->node->pos;
        Vec d = vec_sub(v, b);
        sub_D2848(s->unit->mover, v, &d, 0);
        break;
    }
    case 5:
        if (entered(p))
            sub_D0430(s->ctrl);
        sub_D0A28(s->ctrl);
        break;
    }
}
