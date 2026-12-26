/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_800D0
 * Address  : 0x000800D0 (disc)
 * Extent   : 0x000800D0 .. 0x000801E0 (272 bytes, 68 instructions)
 * Callee   : `sub_10320`, at 0x00010320 (disc)
 * Callee   : `sub_10D60`, at 0x00010D60 (disc)
 * Callee   : `sub_12160`, at 0x00012160 (disc)
 * Callee   : `sub_827CB8`, at 0x00827CB8 (disc)
 * Global   : `g_10690580`, at 0x10690580 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B248 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

/* Strict aliasing moves the LR store ahead of a saved register at +12. */
typedef unsigned int Word;
typedef struct {
    Word base, size, front, back;
    unsigned char reverse;
} Arena;
extern Arena *g_10690580;

static inline void *allocate(Arena *a, Word size, Word alignment)
{
    if (a->reverse) {
        a->reverse = 1;
        Word pos = (a->base + a->size - a->back - size) & -alignment;
        a->back = a->size - (pos - a->base);
        return (void *)pos;
    }
    Word start = (a->front + alignment - 1) & -alignment;
    a->front = start + size;
    return (void *)(a->base + start);
}
typedef struct { Word key, size; } Request;
extern void sub_827CB8(void *, int, Word);
extern void *sub_10320(void);
extern void *sub_10D60(void *, int, Word, void *, int, Word);
extern int sub_12160(void *, int);

char *sub_800D0(Request *p)
{
    Word size = p->size;
    Word padded = (size + 1023) & ~1023;
    char *data = allocate(g_10690580, padded, 16);
    sub_827CB8(data, 0, padded);
    void *result = sub_10D60(sub_10320(), 0, p->key, data, 0, size);
    if (sub_12160(result, 0)) data[0] = 0;
    return data;
}
