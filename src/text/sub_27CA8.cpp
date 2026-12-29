/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_27CA8`
 * Address  : 0x00027CA8 (disc)
 * Extent   : 0x00027CA8 .. 0x00027E10 (360 bytes, 90 instructions)
 * Callee   : `sub_11D30`, at 0x00011D30 (disc)
 * Callee   : `sub_13C00`, at 0x00013C00 (disc)
 * Callee   : `sub_13E10`, at 0x00013E10 (disc)
 * Callee   : `sub_137A0`, at 0x000137A0 (disc)
 * Callee   : `sub_12920`, at 0x00012920 (disc)
 * Global   : `g_101AEF28`, at 0x101AEF28 (disc)
 * Global   : `g_101AF0D8`, at 0x101AF0D8 (disc)
 * Global   : `g_1002CE68`, at 0x1002CE68 (disc)
 * Function : `sub_25198`, at 0x00025198 (disc), its descriptor at 0x00859FB8
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888664, 0x00888668, 0x0088866C, 0x00888690 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_27CA8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_27CA8_pair {
    unsigned int f_0;
    unsigned int f_4;
};

struct sub_27CA8_str {
    char pad_0[8];
    char *f_8;
};

extern "C" void sub_25198(void);
extern char g_101AEF28[];
struct Texts {
    char raw[16];
};
extern struct Texts g_101AF0D8;
extern char g_1002CE68[];
extern "C" struct sub_27CA8_pair *sub_11D30(char *, unsigned int);
extern "C" void sub_13C00(Texts *);
extern "C" void sub_13E10(void (*)(void));
extern "C" unsigned int sub_137A0(Texts *, unsigned int);
extern "C" struct sub_27CA8_str *sub_12920(Texts *, unsigned int, int);

static inline Texts &get_mgr(void)
{
    if (*(unsigned char *)g_101AEF28 == 0) {
        sub_13C00(&g_101AF0D8);
        *(unsigned char *)g_101AEF28 = 1;
        sub_13E10(sub_25198);
    }
    return g_101AF0D8;
}

static inline char *lookup_str(unsigned int id)
{
    unsigned int key = sub_137A0(&get_mgr(), id);
    struct sub_27CA8_str *e = sub_12920(&get_mgr(), key, 0);
    if (e != 0)
        return e->f_8;
    return g_1002CE68;
}

extern "C" char *sub_27CA8(char *p0, unsigned int p1)
{
    struct sub_27CA8_pair *p = sub_11D30(p0, p1 - 1);
    return lookup_str(p->f_0);
}
