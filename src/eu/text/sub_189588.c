/*
 * Target   : EU (BCES00052)
 * Address  : 0x00189588 (disc)
 * Extent   : 0x00189588 .. 0x001895F4 (108 bytes, 27 instructions)
 * Callee   : `sub_189198`, at 0x00189198 (disc)
 * Global   : `g_101BAB64`, at 0x101BAB64 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008937BC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Actor Actor;
typedef struct {
    char pad[76];
    void (*bind)(Actor *, const void *);
} Table;
struct Actor {
    const Table *table;
    char pad[36];
    int mode;
};
extern const char g_101BAB64[];
extern void sub_189198(Actor *) __attribute__((visibility("hidden")));

void sub_189588(Actor *a)
{
    a->table->bind(a, g_101BAB64);
    sub_189198(a);
    a->mode = 7;
}
