/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005D898 (disc)
 * Extent   : 0x0005D898 .. 0x0005DA10 (376 bytes, 94 instructions)
 * Callee   : `sub_5C968`, at 0x0005C968 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_5C8A8`, at 0x0005C8A8 (disc)
 * Callee   : `sub_5C9F8`, at 0x0005C9F8 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC, 0x0088A4E8, 0x0088A500, 0x0088A514,
 *            0x0088A51C, 0x0088A520 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef unsigned int Word;
typedef struct { char data[32]; } Clip;
typedef struct { char pad[64]; Clip *clips; } Model;
typedef struct { char pad[84]; Model *model; } Entry;
typedef struct {
    char pad[20];
    Entry *entry;
    char pad18[148];
    unsigned int f_ac;
    char padb0[1808];
    unsigned char f_7c0;
} Unit;
typedef struct { char pad[12]; float f_c; } Target;
typedef struct {
    Target *f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    float f_10;
} Info;
typedef struct { Word index; float start; unsigned char fresh; } Phase;
typedef struct {
    char pad[16];
    Unit *unit;
    Phase phase;
    Target *f_20;
    unsigned int f_24;
    char pad28[88];
    unsigned int f_80;
    unsigned int f_84;
    char pad88[24];
    unsigned int f_a0;
    float f_a4;
    float f_a8;
    unsigned int f_ac;
} Object;

extern struct { char pad[180]; float now; } g_10731D00;
extern Word g_106755B0;
extern Info *sub_5C968(Object *) __attribute__((visibility("hidden"), pure));
extern unsigned int sub_5C8A8(Object *) __attribute__((visibility("hidden")));
extern void sub_5C9F8(Object *) __attribute__((visibility("hidden")));
extern int sub_11840(Entry *, int, int);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

void sub_5D898(Object *self)
{
    Info *info = sub_5C968(self);
    self->f_24 = info->f_4;
    self->f_a0 = info->f_8;
    self->f_84 = info->f_c;
    self->f_20 = info->f_0;
    self->f_a8 = info->f_10;
    self->unit->f_7c0 = 1;
    Unit *u = self->unit;
    int idx = sub_11840(u->entry, 1, 0);
    sub_11230(u->entry, &u->entry->model->clips[idx], 0.0f, 0.5f, 0.05f);
    Word next = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = next >> 1;
    self->f_ac = 0;
    self->f_a4 = (float)(next >> 8) * 5.9604645e-08f + 1.0f;
    if (self->unit->f_ac != 5 && self->unit->f_ac != 6)
        self->f_20->f_c = 0.0f;
    self->f_80 = sub_5C8A8(self);
    sub_5C9F8(self);
    change(&self->phase, 0);
}
