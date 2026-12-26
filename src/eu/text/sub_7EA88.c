/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7EA88
 * Address  : 0x0007EA88 (disc)
 * Extent   : 0x0007EA88 .. 0x0007EB14 (140 bytes, 35 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B1F8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

typedef unsigned int Word;
typedef struct { Word field[32]; } Entry;
typedef struct {
    Entry entries[8];
    Word next, count;
} Queue;

static inline Word wrap(Word index)
{
    Word adjusted = index + 8;
    Word negative = ((long long)index - 0xfffffff8LL) >> 63;
    Word value = adjusted - ((adjusted - index) & negative);
    Word below = ((long long)value - 8) >> 63;
    Word reduced = value - 8;
    return reduced - ((reduced - value) & below);
}

Entry *sub_7EA88(Queue *q)
{
    Entry *e = &q->entries[q->next];
    e->field[11] = e->field[10] = -1;
    e->field[13] = e->field[12] = 1;
    e->field[14] = 0;
    q->next = wrap(q->next + 1);
    q->count++;
    return e;
}
