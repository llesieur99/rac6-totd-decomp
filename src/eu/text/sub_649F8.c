/*
 * Target   : EU (BCES00052)
 * Address  : 0x000649F8 (disc)
 * Extent   : 0x000649F8 .. 0x00064A98 (160 bytes, 40 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_64908`, at 0x00064908 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Entry Entry;

typedef struct {
    Entry *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[24];
} __attribute__((aligned(16))) Effect;

typedef struct {
    unsigned int value;
} EffectKey;

typedef struct Actor Actor;
typedef void (*Action)(Actor *);

struct Actor {
    char *vtable;
    char pad_4[0x10];
    Entry *moby;
};

extern void sub_137E0(Effect *, int);
extern void sub_11070(EffectKey *, Effect *);
extern void sub_64908(Actor *) __attribute__((visibility("hidden")));

void sub_649F8(Actor *self)
{
    EffectKey res;
    Effect req;
    sub_137E0(&req, 49);
    req.moby = self->moby;
    req.f_64 = 1;
    sub_11070(&res, &req);
    sub_64908(self);
    (*(Action *)(self->vtable + 0x18))(self);
}
