/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018ED00 (disc)
 * Extent   : 0x0018ED00 .. 0x0018ED1C (28 bytes, 7 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad[2224];
    unsigned :21;
    unsigned mode:3;
    unsigned active:1;
    unsigned :7;
} Object;

void sub_18ED00(Object *p)
{
    p->active=0;
    p->mode=0;
}
