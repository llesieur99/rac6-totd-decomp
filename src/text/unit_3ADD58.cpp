/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_3ADEA8` calls `sub_3ADD58`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3ADD58`
 * Address  : 0x003ADD58
 * Extent   : 0x003ADD58 .. 0x003ADDF8 (160 bytes, 40 instructions)
 * Symbol   : `sub_3ADEA8`
 * Address  : 0x003ADEA8
 * Extent   : 0x003ADEA8 .. 0x003ADF18 (112 bytes, 28 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A32B8, 0x008A32BC (disc),
 *            the slots of the two TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3ADD58.cpp
 *     disc: match: 160 bytes at 0x3ADD58, and its TOC entries at 0x8A32B8,
 *       0x8A32BC
 *     disc: match: 112 bytes at 0x3ADEA8, and its TOC entries at 0x8A32B8,
 *       0x8A32BC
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
 * * `sub_3ADD58`.  It tests `p0->f_3c <= 0.0f`: when it holds, it calls
 *   `sub_252E28` and `sub_24F0E8` and writes one field.
 * * `sub_3ADEA8`.  It tests `p0 != 0`: when it holds, it tests again;
 *   otherwise it returns `(1 & 1)`. It returns an `unsigned int`.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they follow each other, but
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
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_3ADD58_s0;
struct sub_3ADEA8_s0;
struct sub_3ADEA8_s1;
extern "C" {
void sub_3ADD58(struct sub_3ADD58_s0 *p0);
unsigned int sub_3ADEA8(struct sub_3ADEA8_s1 *p0);
}

struct sub_3ADD58_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_3ADD58_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x24];
    float f_3c;
};

extern "C" {
extern void sub_24F0E8(void *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_3ADD58(struct sub_3ADD58_s0 *p0)
{
    char l0[16];
    struct sub_3ADD58_l1 l1;
    if (p0->f_3c <= 0.0f) {
        p0->f_3c = 1.0f;
        sub_252E28(&l1, 0x47);
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(l0, &l1);
    }
}

struct sub_3ADEA8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_3ADEA8_s1 {
    char pad_0[0x40];
    struct sub_3ADEA8_s0 *f_40;
};


extern "C" unsigned int sub_3ADEA8(struct sub_3ADEA8_s1 *p0)
{
    if (p0 != 0) {
        struct sub_3ADEA8_s0 *v0 = p0->f_40;
        if ((v0->f_40 & 8) != 0) {
            v0->f_40 = (v0->f_40 | 4);
            return (1 & 1);
        } else {
            v0->f_40 = (v0->f_40 | 0xC);
            sub_3ADD58((struct sub_3ADD58_s0 *)v0);
            return (0 & 1);
        }
    } else {
        return (1 & 1);
    }
}
