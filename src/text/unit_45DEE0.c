/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_45F060` calls `sub_45DEE0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_45DEE0`
 * Address  : 0x0045DEE0
 * Extent   : 0x0045DEE0 .. 0x0045DF00 (32 bytes, 8 instructions)
 * Symbol   : `sub_45F060`
 * Address  : 0x0045F060
 * Extent   : 0x0045F060 .. 0x0045F13C (220 bytes, 55 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5D50, 0x008A5D58 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 252 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_45DEE0.c
 *     disc: match: 32 bytes at 0x45DEE0, and its TOC entries at 0x8A5D50,
 *       0x8A5D58
 *     disc: match: 220 bytes at 0x45F060, and its TOC entries at 0x8A5D50,
 *       0x8A5D58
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
 * * `sub_45DEE0`.  It tests a condition: when it holds, it returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_45F060`.  It calls `sub_45DEE0` and `sub_253048` and
 *   `sub_252E28` and `sub_24F0E8` and writes eight fields.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_45F060_s0;
struct sub_45F060_s1;
struct sub_45F060_s2;
int sub_45DEE0(char *p0);
void sub_45F060(struct sub_45F060_s2 *p0);

int sub_45DEE0(char *p0)
{
    if (*(const float *)(p0 + 0x100) == *(const float *)(p0 + 0x104)) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_45F060_l0 {
    unsigned short f_0;
    unsigned short f_2;
    char pad_4[12];
};
struct sub_45F060_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_45F060_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_45F060_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_45F060_s2 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x6];
    unsigned short f_1e;
    unsigned short f_20;
    char pad_22[0x11A];
    float f_13c;
    float f_140;
    char pad_144[0x1];
    unsigned char f_145;
};

extern struct sub_45F060_s1 g_10731D00[];
extern void sub_24F0E8(struct sub_45F060_l0 *, char *);
extern void sub_252E28(char *, int);
extern void sub_253048(char *, int);

void sub_45F060(struct sub_45F060_s2 *p0)
{
    struct sub_45F060_l0 l0;
    struct sub_45F060_l1 l1;
    struct sub_45F060_s0 *q0 = (struct sub_45F060_s0 *)((char *)p0 + 0x28);
    q0->f_8 = 1;
    q0->f_0 = 4;
    q0->f_4 = g_10731D00->f_b4;
    p0->f_13c = 1.0f;
    unsigned char r0 = sub_45DEE0((char *)p0);
    p0->f_145 = r0;
    char *q1 = (char *)p0 + 0x22;
    p0->f_140 = 1.0f;
    sub_253048(q1, 0);
    sub_252E28(&l1, 0x4A);
    l1.f_7e = 1;
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    p0->f_1e = l0.f_0;
    p0->f_20 = l0.f_2;
}
