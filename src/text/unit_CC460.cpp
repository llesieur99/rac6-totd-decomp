/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_CC630` calls `sub_CC460`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_CC460`
 * Address  : 0x000CC460
 * Extent   : 0x000CC460 .. 0x000CC4C0 (96 bytes, 24 instructions)
 * Symbol   : `sub_CC630`
 * Address  : 0x000CC630
 * Extent   : 0x000CC630 .. 0x000CC698 (104 bytes, 26 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00890450 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00890450.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_CC460.cpp
 *     disc: match: 96 bytes at 0xCC460, and its TOC entries at 0x890450
 *     disc: match: 104 bytes at 0xCC630, and its TOC entries at 0x890450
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
 * * `sub_CC460`.
 * * `sub_CC630`.  It calls `sub_CC460`. It tests `r0 != -1`: when it
 *   holds, it writes two fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00890450 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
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
 *   of the functions in it is their order on the disc.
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

struct sub_CC630_s0;
struct sub_CC630_s1;
struct sub_CC630_s2;
struct sub_CC460_table;
struct sub_CC460_key;
extern "C" {
unsigned int sub_CC460(const struct sub_CC460_table *table,
                       const struct sub_CC460_key *key);
void sub_CC630(char *p0, struct sub_CC630_s2 *p1);
}

struct sub_CC460_key {
    char prefix[72];
    unsigned long long target;
};
struct sub_CC460_table {
    char prefix[8];
    unsigned long long items[6];
    unsigned int count;
};

extern "C" unsigned int sub_CC460(const struct sub_CC460_table *table,
                                  const struct sub_CC460_key *key)
{
    unsigned int i;
    unsigned long long target = key->target;
    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}

struct sub_CC630_a0 {
    char pad_0[0x8];
    unsigned long long a[1];
};

struct sub_CC630_s0 {
    unsigned long long f_0;
};
struct sub_CC630_s1 {
    char pad_0[0x544];
    unsigned char f_544;
};
struct sub_CC630_s2 {
    char pad_0[0x40];
    struct sub_CC630_s1 *f_40;
};

extern "C" {
extern struct sub_CC630_s0 g_10650288[];
}

extern "C" void sub_CC630(char *p0, struct sub_CC630_s2 *p1)
{
    int r0 =
        sub_CC460((struct sub_CC460_table *)p0, (struct sub_CC460_key *)p1);
    if (r0 != -1) {
        ((struct sub_CC630_a0 *)p0)->a[r0] = g_10650288->f_0;
        struct sub_CC630_s1 *v0 = p1->f_40;
        v0->f_544 = 0;
    }
}
