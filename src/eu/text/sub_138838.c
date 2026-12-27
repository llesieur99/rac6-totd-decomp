/*
 * Target   : EU (BCES00052)
 * Address  : 0x00138838 (disc)
 * Extent   : 0x00138838 .. 0x00138930 (248 bytes, 62 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Callee   : `sub_137B58`, at 0x00137B58 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089215C, 0x00892164, 0x00892170 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad4[596]; unsigned long long handle; };
typedef struct { char pad[16]; Owner *owner; char gap[192]; float timer; } State;
extern unsigned char sub_11190(unsigned long long *);
extern _Bool sub_BEE18(Owner *, int, int);
extern void sub_137B58(unsigned long long) __attribute__((visibility("hidden")));
extern unsigned char sub_14000(void *, float *, float);
extern char g_10731DA0[];
static inline _Bool moving(unsigned long long *h)
{
    return h && sub_11190(h);
}
int sub_138838(State *s)
{
    if (!moving(&s->owner->handle))
        return 0;
    if (s->timer == -1)
        sub_137B58((unsigned)s);
    if (!sub_14000(g_10731DA0, &s->timer, 1))
        return 0;
    int action = s->owner->table->select(s->owner, 7);
    return sub_BEE18(s->owner, action, 1);
}
