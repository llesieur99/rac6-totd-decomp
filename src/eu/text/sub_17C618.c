/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017C618 (disc)
 * Extent   : 0x0017C618 .. 0x0017C770 (344 bytes, 86 instructions)
 * Callee   : `sub_17C428`, at 0x0017C428 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089319C, 0x008931D4, 0x008931DC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor {
    char pad_0[0x14];
    void *entry;
    char pad_18[0xa58];
    unsigned int flags;
};
struct Key { unsigned int value; };
struct Request {
    void *entry;
    char pad_4[76];
    int f_50;
    char pad_54[8];
    int f_5c;
    char pad_60[4];
    int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));
extern struct Settings { char pad[0xac0]; float speed; } g_101B9EE8;

extern void sub_17C428(struct Actor *, float, float, int) __attribute__((visibility("hidden")));
extern void sub_137E0(struct Request *, int);
extern void sub_11070(struct Key *, struct Request *);

void sub_17C618(struct Actor *a, float time)
{
    if (time > 13.5f && !(a->flags & 2)) {
        sub_17C428(a, 3.5f, g_101B9EE8.speed, 3);
        sub_17C428(a, 3.5f, g_101B9EE8.speed, 4);
        a->flags |= 2;
        struct Key two, one;
        struct Request first;
        sub_137E0(&first, 76);
        first.f_5c = 2;
        first.f_50 = 3;
        first.entry = a->entry;
        first.f_64 = 1;
        sub_11070(&one, &first);
        struct Request second;
        sub_137E0(&second, 76);
        second.f_5c = 1;
        second.f_64 = 1;
        second.f_50 = 4;
        second.entry = a->entry;
        sub_11070(&two, &second);
    }
}
