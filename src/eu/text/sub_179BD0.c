/*
 * Target   : EU (BCES00052)
 * Address  : 0x00179BD0 (disc)
 * Extent   : 0x00179BD0 .. 0x00179D48 (376 bytes, 94 instructions)
 * Callee   : `sub_11B00`, at 0x00011B00 (disc)
 * Callee   : `sub_12170`, at 0x00012170 (disc)
 * Callee   : `sub_13F10`, at 0x00013F10 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089312C, 0x00893130, 0x00893134 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    Vec *points;
    unsigned int count;
    char pad8[8];
} Path;

typedef struct {
    int count;
} PathCount;

typedef struct {
    char pad0[0x14];
    void *entry;
    char pad18[0x5A8];
    Vec points[9];
    char pad650[0x420];
    unsigned int flags;
} Object;

extern PathCount g_10723AC4;
extern Path *g_10723AC8;

extern float sub_11B00(Path *, int);
extern Vec sub_12170(Path *, float);
extern float sub_13F10(Path *, Vec *, unsigned char, int);
extern void sub_13960(void *);

static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}

void sub_179BD0(Object *self, int index, float along)
{
    Path *path = path_at(index);
    if (path) {
        float length = sub_11B00(path, 0);
        int i;
        self->points[0] = sub_12170(path, along);
        for (i = 1; i < 9; ++i) {
            float d = sub_13F10(path, &self->points[i], 0, 0);
            if (d > 0.0f && d < length)
                self->points[i] = sub_12170(path, d);
        }
        self->flags |= 0x10;
        sub_13960(self->entry);
    }
}
