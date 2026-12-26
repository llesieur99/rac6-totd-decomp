/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7ED58
 * Address  : 0x0007ED58 (disc)
 * Extent   : 0x0007ED58 .. 0x0007EDBC (100 bytes, 25 instructions)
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

Entry *sub_7ED58(Queue *q)
{
    if (!q->count) return 0;
    Word index = wrap(q->next - q->count);
    q->count--;
    return &q->entries[index];
}
