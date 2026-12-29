/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_78840` calls `sub_78798`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_78798`
 * Address  : 0x00078798
 * Extent   : 0x00078798 .. 0x0007880C (116 bytes, 29 instructions)
 * Symbol   : `sub_78840`
 * Address  : 0x00078840
 * Extent   : 0x00078840 .. 0x00078900 (192 bytes, 48 instructions)
 * Callee   : `sub_10650`, at 0x00010650 (disc)
 * Callee   : `sub_11570`, at 0x00011570 (disc)
 * Callee   : `sub_12C10`, at 0x00012C10 (disc)
 * Callee   : `sub_13D50`, at 0x00013D50 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088AF54, 0x0088AF58, 0x0088AF5C, 0x0088AF60 (disc),
 *            the slots of the four TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 308 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_78798.cpp
 *     disc: match: 116 bytes at 0x78798, and its TOC entries at 0x88AF54,
 *       0x88AF58, 0x88AF5C, 0x88AF60
 *     disc: match: 192 bytes at 0x78840, and its TOC entries at 0x88AF54,
 *       0x88AF58, 0x88AF5C, 0x88AF60
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_78798`.  It calls `sub_11570` and passes it nothing. It then
 *   calls the function whose pointer is the 32-bit field at 0x20 of the
 *   object pointed to by the pointer at 0x0 of the object the first call
 *   returns, and passes it the result of the first call. It then calls
 *   `sub_13D50` and passes it five arguments: its second argument; the
 *   result of the second call; 0; the float constant 1.0; and 0.
 * * `sub_78840`.  It tests `m_p1->f_2114 == m_p0`: when it holds, it
 *   calls `sub_68428` and tests again.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_78798` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_78840_s0;
struct sub_78840_s1;
extern "C" {
extern char *sub_11570(void);
extern void sub_13D50(void *, int, int, float, int);
void sub_78798(void *p0, char *p1);
void sub_78840(char *p0, struct sub_78840_s1 *p1);
}

extern "C" void sub_78798(void *p0, char *p1)
{
    char *r0 = sub_11570();
    char *v0 = *(char *const *)r0;
    char *v1 = *(char *const *)(v0 + 0x20);
    int r1 = ((int (*)(void *))v1)(r0);
    sub_13D50(p1, (int)r1, 0, 1.0f, 0);
}

struct sub_78840_s0 {
    char pad_0[0x54];
    unsigned int f_54;
};
struct sub_78840_s1 {
    char pad_0[0x2114];
    unsigned int f_2114;
};

extern "C" {
extern float sub_10650(float, float, float);
extern float sub_12C10(void *, int);
extern char *sub_68428(void *);
}

extern "C" void sub_78840(char *p0, struct sub_78840_s1 *p1)
{
    char *m_p0 = p0;
    struct sub_78840_s1 *m_p1 = p1;
    if ((char *)m_p1->f_2114 == m_p0) {
        struct sub_78840_s0 *r0 = (struct sub_78840_s0 *)(sub_68428(m_p1));
        char *q0 = m_p0 + 0x74;
        if (r0->f_54 != 0x179 && r0->f_54 != 0x1D7) {
            sub_78798(m_p0, (char *)m_p1);
        } else {
            float r2 = sub_12C10(q0, 0);
            float r3 = sub_10650(r2, 0.35f, 0.7f);
            if (r3 > 0.0f) {
                sub_78798(m_p0, (char *)m_p1);
            }
        }
    }
}
