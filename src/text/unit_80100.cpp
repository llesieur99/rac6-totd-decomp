/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_80100`
 * Address  : 0x00080100 (disc)
 * Extent   : 0x00080100 .. 0x00080210 (272 bytes, 68 instructions)
 * Symbol   : `sub_80210`
 * Address  : 0x00080210 (disc)
 * Extent   : 0x00080210 .. 0x000803C8 (440 bytes, 110 instructions)
 * Callee   : `sub_10320`, at 0x00010320 (disc)
 * Callee   : `sub_10400`, at 0x00010400 (disc)
 * Callee   : `sub_10D60`, at 0x00010D60 (disc)
 * Callee   : `sub_12160`, at 0x00012160 (disc)
 * Callee   : `sub_12E50`, at 0x00012E50 (disc)
 * Callee   : `sub_13950`, at 0x00013950 (disc)
 * Callee   : `sub_139F0`, at 0x000139F0 (disc)
 * Callee   : `sub_80730`, at 0x00080730 (disc)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * Global   : `g_10006260`, at 0x10006260 (disc)
 * Global   : `g_10006278`, at 0x10006278 (disc)
 * Global   : `g_10006288`, at 0x10006288 (disc)
 * Global   : `g_10006298`, at 0x10006298 (disc)
 * Global   : `g_100062A8`, at 0x100062A8 (disc)
 * Global   : `g_100062D8`, at 0x100062D8 (disc)
 * Global   : `g_1002AF18`, at 0x1002AF18 (disc)
 * Global   : `g_101E7C14`, at 0x101E7C14 (disc)
 * Global   : `g_1036AC84`, at 0x1036AC84 (disc)
 * Global   : `g_10690580`, at 0x10690580 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B248, 0x0088B24C, 0x0088B250, 0x0088B254, 0x0088B258, 0x0088B25C, 0x0088B260, 0x0088B264, 0x0088B268, 0x0088B26C, 0x0088B270, 0x0088B274, 0x0088B278 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * `sub_80210` was matched on the European disc, BCES00052 v01.00, and has
 * the disc's address here.  `sub_80100` matched the disc in a file of its
 * own; the two were matched together on the European disc, and the gate
 * has not been run on this file on the US disc.
 * The names, the types and the layouts are inferences.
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
extern "C" void sub_827F38(void *, int, Word);
extern "C" void *sub_10320(void);
extern "C" void *sub_10D60(void *, int, Word, void *, int, Word);
extern "C" int sub_12160(void *, int);

extern "C" char *sub_80100(Request *p)
{
    Word size = p->size;
    Word padded = (size + 1023) & ~1023;
    char *data = (char *)allocate(g_10690580, padded, 16);
    sub_827F38(data, 0, padded);
    void *result = sub_10D60(sub_10320(), 0, p->key, data, 0, size);
    if (sub_12160(result, 0)) data[0] = 0;
    return data;
}

extern "C" {
typedef struct {
    const char *name;
    Request file;
    char pad[24];
    Word value;
    char tail[12];
} Sheet;
typedef struct Config Config;
struct Config {
    void (**methods)(Config *, const char *);
    void *context;
    char pad[1040];
    char output[1];
};
extern struct { char prefix[264]; Sheet **sheets; } g_101E7C14;
extern const char *g_1036AC84;
extern const char g_1002AF18[], g_10006260[], g_10006278[], g_10006288[];
extern const char g_10006298[], g_100062A8[], g_100062D8[];
extern void sub_13950(void *, const char *, const char *);
extern void sub_10400(void *, const char *, float);
extern int sub_12E50(const char *, const char *);
extern void sub_139F0(void *, const char *, Word), sub_80730(void *);

static inline void defaults(Config *c)
{
    sub_10400(c->context, g_10006260, 20.0f);
    sub_10400(c->context, g_10006278, 24.0f);
    sub_10400(c->context, g_10006288, 100.0f);
}

static inline void load(Config *c, Sheet *s)
{
    sub_13950(c->context, g_10006298, sub_80100(&s->file));
    c->methods[7](c, g_100062A8);
    sub_139F0(c->output, g_100062D8, s->value);
    sub_80730(c->output);
}

void sub_80210(Config *c, const char *name, const char *level)
{
    if (!level) level = g_1036AC84;
    sub_13950(c->context, g_1002AF18, level);
    defaults(c);
    Word count = ((Word *)*g_101E7C14.sheets)[-1], i;
    for (i = 0; i < count; i++) {
        Sheet *s = &(*g_101E7C14.sheets)[i];
        if (!sub_12E50(name, s->name)) load(c, s);
    }
}
}
