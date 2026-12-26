/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_7EC60
 * Address  : 0x0007EC60 (disc)
 * Extent   : 0x0007EC60 .. 0x0007ED58 (248 bytes, 62 instructions)
 * Callee   : `sub_12BB0`, at 0x00012BB0 (disc)
 * Callee   : `sub_7B320`, at 0x0007B320 (disc)
 * Callee   : `sub_7D718`, at 0x0007D718 (disc)
 * Callee   : `sub_7EA88`, at 0x0007EA88 (disc)
 * Callee   : `sub_7EB18`, at 0x0007EB18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

/* Extent includes the trailing four-byte alignment nop after blr. */
/* With strict aliasing the LR store precedes the r31 save at +12. */
typedef unsigned int Word;
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
typedef struct { Word field[16]; Matrix matrix; } Entry;
typedef struct { Entry entries[8]; Word next, count; } Queue;
extern int sub_7EB18(Queue *) __attribute__((visibility("hidden")));
extern Entry *sub_7EA88(Queue *) __attribute__((visibility("hidden")));
extern void *sub_7B320(void);
extern void sub_7D718(void *, Entry *);
extern void sub_12BB0(void *, const void *, unsigned);

void sub_7EC60(Queue *q, Word a, Word b, Word c, Word d, Word e, Word f, Matrix matrix)
{
    Entry item;
    item.field[8] = a;
    item.field[9] = 0;
    item.field[10] = b;
    item.field[11] = c;
    item.field[14] = d;
    item.field[12] = e;
    item.field[13] = f;
    item.matrix = matrix;
    if (!q->count && !(unsigned char)sub_7EB18(q)) {
        sub_7D718(sub_7B320(), &item);
        return;
    }
    sub_12BB0(sub_7EA88(q), &item, sizeof(item));
}
