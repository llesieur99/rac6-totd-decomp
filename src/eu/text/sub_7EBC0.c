/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7EBC0
 * Address  : 0x0007EBC0 (disc)
 * Extent   : 0x0007EBC0 .. 0x0007EC60 (160 bytes, 40 instructions)
 * Callee   : `sub_11E40`, at 0x00011E40 (disc)
 * Callee   : `sub_13E90`, at 0x00013E90 (disc)
 * Callee   : `sub_7EA88`, at 0x0007EA88 (disc)
 * Callee   : `sub_7EB18`, at 0x0007EB18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

/* With strict aliasing the LR store precedes the r31 save at +12. */
typedef unsigned int Word;
typedef struct { Word field[32]; } Entry;
typedef struct {
    Entry entries[8];
    Word next, count;
} Queue;
extern int sub_7EB18(Queue *) __attribute__((visibility("hidden")));
extern Entry *sub_7EA88(Queue *) __attribute__((visibility("hidden")));
extern void sub_11E40(Entry *, void *);
extern void sub_13E90(void *, int);

void sub_7EBC0(Queue *q, void *arg)
{
    if (!q->count && !(unsigned char)sub_7EB18(q)) {
        sub_13E90(arg, 0);
        return;
    }
    {
        Entry *e = sub_7EA88(q);
        sub_11E40(e, arg);
        e->field[9] = 1;
    }
}
