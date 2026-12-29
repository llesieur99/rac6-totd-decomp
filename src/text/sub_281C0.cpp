/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 13 calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_281C0`
 * Address  : 0x000281C0 (disc)
 * Extent   : 0x000281C0 .. 0x000283B8 (504 bytes, 126 instructions)
 * Callee   : `sub_11650`, at 0x00011650 (disc)
 * Callee   : `sub_12920`, at 0x00012920 (disc)
 * Callee   : `sub_137A0`, at 0x000137A0 (disc)
 * Callee   : `sub_13C00`, at 0x00013C00 (disc)
 * Callee   : `sub_13E10`, at 0x00013E10 (disc)
 * Callee   : `sub_1E08A0`, at 0x001E08A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888664, 0x00888668, 0x0088866C, 0x00888690 (disc)
 * Global   : `g_1002CE68`, at 0x1002CE68 (disc)
 * Global   : `g_101AEF28`, at 0x101AEF28 (disc)
 * Global   : `g_101AF0D8`, at 0x101AF0D8 (disc)
 * Function : `sub_25198`, at 0x00025198 (disc), its descriptor at 0x00859FB8
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_281C0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct S {
    char pad[16];
};

struct Entry {
    char pad_0[8];
    const char *text;
};

struct Item {
    char pad_0[4];
    unsigned short f_4;
    unsigned short f_6;
};

struct VTable {
    char pad_0[0x28];
    void *(*f_28)(void *, unsigned short, int);
};

struct Mgr {
    VTable *vt;
};

extern "C" {
extern void sub_25198(void);
extern const char g_1002CE68[];
extern long long g_101AEF28;
extern S g_101AF0D8;
extern void sub_13C00(S *);
extern void sub_13E10(void (*)(void));
extern void *sub_137A0(S *, unsigned int);
extern Entry *sub_12920(S *, void *, int);
extern Item *sub_1E08A0(unsigned long long);
extern Mgr *sub_11650(int);
}

static inline S &get_s()
{
    if (!*(char *)&g_101AEF28) {
        sub_13C00(&g_101AF0D8);
        *(char *)&g_101AEF28 = 1;
        sub_13E10(sub_25198);
    }
    return g_101AF0D8;
}

static inline const char *get_str(unsigned short id)
{
    void *h = sub_137A0(&get_s(), id);
    Entry *e = sub_12920(&get_s(), h, 0);
    const char *r = g_1002CE68;
    if (e != 0)
        r = e->text;
    return r;
}

extern "C" const char *sub_281C0(int p0);
const char *sub_281C0(int p0)
{
    Item *item = sub_1E08A0((unsigned int)p0);
    if (item == 0)
        return 0;
    if (item->f_4 != 0) {
        Mgr *m = sub_11650(2);
        void *h = m->vt->f_28(m, item->f_4, 0);
        Entry *e = sub_12920(&get_s(), h, 1);
        if (e != 0)
            return e->text;
        return 0;
    } else {
        return get_str(item->f_6);
    }
}
