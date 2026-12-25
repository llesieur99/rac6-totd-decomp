/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_54178`
 * Address  : 0x00054178 (disc)
 * Extent   : 0x00054178 .. 0x00054210 (152 bytes, 38 instructions)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A174, 0x0088A1B0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 *
 * Once the timer at 0x6c8 has run out, puts the object in state 19 and sets
 * the timer to 4, unless its state is one that keeps it.  Names are
 * provisional.
 */

struct Object {
    char pad_0[0x6c8];
    float timer;
    char pad_6cc[0x96];
    unsigned char state;
};

extern void sub_53460(struct Object *, int) __attribute__((visibility("hidden")));

static inline int held(int state)
{
    if (state > 14u)
        return 1;
    if (state == 5)
        return 1;
    if (state == 6)
        return 1;
    if (state == 8)
        return 1;
    if (state == 9)
        return 1;
    if (state == 10)
        return 1;
    if (state == 11)
        return 1;
    return 0;
}

void sub_54178(struct Object *p)
{
    if (p->timer <= 0.0f && !held(p->state)) {
        sub_53460(p, 19);
        p->timer = 4.0f;
    }
}
