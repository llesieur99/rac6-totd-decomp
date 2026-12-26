/*
 * Target   : EU (BCES00052)
 * Address  : 0x001383F0 (disc)
 * Extent   : 0x001383F0 .. 0x00138838 (1096 bytes, 274 instructions)
 * Callee   : `sub_137FF8`, at 0x00137FF8 (disc)
 * Callee   : `sub_D09F8`, at 0x000D09F8 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_D0400`, at 0x000D0400 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892158, 0x0089215C, 0x00892160, 0x00892168,
 *            0x0089216C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef unsigned int Word;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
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
typedef struct { Word index; float start; unsigned char fresh; } Phase;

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
extern void sub_137FF8(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_D09F8(void *);
extern void sub_D0400(void *);
extern void sub_D2818(void *, Vec *, Vec *, int);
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

void sub_1383F0(State *s)
{
    sub_137FF8((Word)s);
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
        sub_D2818(s->unit->mover, v, &d, 0);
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
        sub_D2818(s->unit->mover, v, &d, 0);
        break;
    }
    case 5:
        if (entered(p))
            sub_D0400(s->ctrl);
        sub_D09F8(s->ctrl);
        break;
    }
}
