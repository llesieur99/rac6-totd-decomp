/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00014628
 * Extent   : 0x00014628 .. 0x000146C8 (160 bytes, 40 instructions)
 * Callee   : `sub_10A00`, at 0x00010A00 (disc)
 * Global   : `g_887EE0`, at 0x00887EE0 (disc)
 * Global   : `g_101AEF08`, at 0x101AEF08 (disc)
 * Global   : `g_10060004`, at 0x10060004 (disc)
 * Global   : `g_83A50C`, at 0x0083A50C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00887F64 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 *     python tools/verify_bodies.py --disc-only sub_14628.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern _Bool g_101AEF08;
extern void (**g_10060004)(void);
extern char g_83A50C[];
/* Weak references, tested for zero before they are used. */
extern char g_887EE0[] __attribute__((weak));
extern void sub_10A00(char *);

void sub_14628(void)
{
    if (__builtin_expect(g_101AEF08, 0))
        return;
    {
        void (*f)(void);
        while ((f = *g_10060004)) {
            g_10060004++;
            f();
        }
    }
    if (g_887EE0)
        sub_10A00(g_83A50C);
    g_101AEF08 = 1;
}
