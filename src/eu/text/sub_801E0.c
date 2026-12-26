/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_801E0
 * Address  : 0x000801E0 (disc)
 * Extent   : 0x000801E0 .. 0x00080398 (440 bytes, 110 instructions)
 * Callee   : `sub_10400`, at 0x00010400 (disc)
 * Callee   : `sub_12E50`, at 0x00012E50 (disc)
 * Callee   : `sub_13950`, at 0x00013950 (disc)
 * Callee   : `sub_139F0`, at 0x000139F0 (disc)
 * Callee   : `sub_800D0`, at 0x000800D0 (disc)
 * Callee   : `sub_80700`, at 0x00080700 (disc)
 * Global   : `g_10006260`, at 0x10006260 (disc)
 * Global   : `g_10006278`, at 0x10006278 (disc)
 * Global   : `g_10006288`, at 0x10006288 (disc)
 * Global   : `g_10006298`, at 0x10006298 (disc)
 * Global   : `g_100062A8`, at 0x100062A8 (disc)
 * Global   : `g_100062D8`, at 0x100062D8 (disc)
 * Global   : `g_1002AF10`, at 0x1002AF10 (disc)
 * Global   : `g_101E7C14`, at 0x101E7C14 (disc)
 * Global   : `g_1036AC84`, at 0x1036AC84 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B24C, 0x0088B250, 0x0088B254, 0x0088B258, 0x0088B25C, 0x0088B260, 0x0088B264, 0x0088B268, 0x0088B26C, 0x0088B270, 0x0088B274, 0x0088B278 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

typedef unsigned int Word;
typedef struct { Word key, size; } Request;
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
extern const char g_1002AF10[], g_10006260[], g_10006278[], g_10006288[];
extern const char g_10006298[], g_100062A8[], g_100062D8[];
extern void sub_13950(void *, const char *, const char *);
extern void sub_10400(void *, const char *, float);
extern int sub_12E50(const char *, const char *);
extern char *sub_800D0(Request *) __attribute__((visibility("hidden")));
extern void sub_139F0(void *, const char *, Word), sub_80700(void *);

static inline void defaults(Config *c)
{
    sub_10400(c->context, g_10006260, 20.0f);
    sub_10400(c->context, g_10006278, 24.0f);
    sub_10400(c->context, g_10006288, 100.0f);
}

static inline void load(Config *c, Sheet *s)
{
    sub_13950(c->context, g_10006298, sub_800D0(&s->file));
    c->methods[7](c, g_100062A8);
    sub_139F0(c->output, g_100062D8, s->value);
    sub_80700(c->output);
}

void sub_801E0(Config *c, const char *name, const char *level)
{
    if (!level) level = g_1036AC84;
    sub_13950(c->context, g_1002AF10, level);
    defaults(c);
    Word count = ((Word *)*g_101E7C14.sheets)[-1], i;
    for (i = 0; i < count; i++) {
        Sheet *s = &(*g_101E7C14.sheets)[i];
        if (!sub_12E50(name, s->name)) load(c, s);
    }
}
