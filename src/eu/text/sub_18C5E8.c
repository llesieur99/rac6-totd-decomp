/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018C5E8 (disc)
 * Extent   : 0x0018C5E8 .. 0x0018C654 (108 bytes, 27 instructions)
 * Callee   : `sub_18C3F8`, at 0x0018C3F8 (disc)
 * Global   : `g_101BAB2C`, at 0x101BAB2C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089390C (disc)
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
extern const char g_101BAB2C[];
extern void sub_18C3F8(Actor *) __attribute__((visibility("hidden")));

void sub_18C5E8(Actor *a)
{
    a->table->bind(a, g_101BAB2C);
    sub_18C3F8(a);
    a->mode = 8;
}
