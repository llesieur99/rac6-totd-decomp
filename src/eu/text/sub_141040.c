/*
 * Target   : EU (BCES00052)
 * Address  : 0x00141040 (disc)
 * Extent   : 0x00141040 .. 0x00141140 (256 bytes, 64 instructions)
 * Callee   : `sub_1ADE48`, at 0x001ADE48 (disc)
 * Callee   : `sub_140ED0`, at 0x00140ED0 (disc)
 * Callee   : `sub_140E00`, at 0x00140E00 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1AEA58`, at 0x001AEA58 (disc)
 * Callee   : `sub_140D50`, at 0x00140D50 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    char pad_0[0x258];
    unsigned long long f258;
} Unit;

typedef struct {
    char pad_0[0x10];
    Unit *unit;
} Actor;

extern _Bool sub_1ADE48(Unit *);
extern _Bool sub_1AEA58(Unit *);
extern _Bool sub_11190(void *);
extern _Bool sub_140ED0(Actor *) __attribute__((visibility("hidden")));
extern _Bool sub_140E00(Actor *) __attribute__((visibility("hidden")));
extern _Bool sub_140D50(Actor *) __attribute__((visibility("hidden")));

int sub_141040(Actor *a)
{
    Unit *u = a->unit;
    if (u && sub_1ADE48(u)) {
        if (sub_140ED0(a))
            return 1;
        if (sub_140E00(a))
            return 1;
        {
        _Bool ok = !sub_11190(&u->f258) || sub_1AEA58(u);
        if (ok)
            return sub_140D50(a);
        }
    }
    return 0;
}
