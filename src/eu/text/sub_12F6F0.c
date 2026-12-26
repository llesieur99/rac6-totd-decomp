/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_12F6F0`
 * Address  : 0x0012F6F0 (disc)
 * Extent   : 0x0012F6F0 .. 0x0012F770 (128 bytes, 32 instructions)
 * Callee   : `sub_12F588`, at 0x0012F588 (disc)
 * Callee   : `sub_12F3B0`, at 0x0012F3B0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
typedef struct { char gap[16]; void *unit; } Action;
extern int sub_12F588(Action *) __attribute__((visibility("hidden")));
extern int sub_12F3B0(Action *) __attribute__((visibility("hidden")));
int sub_12F6F0(Action *a)
{
    if (!a->unit) return 0;
    if ((unsigned char)sub_12F588(a)) return 1;
    return (unsigned char)sub_12F3B0(a);
}

