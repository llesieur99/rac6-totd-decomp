/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_141988` calls `sub_141960`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place `sub_141960`, and a match in the package
 *            is not claimed
 * Symbol   : `sub_141960`
 * Address  : 0x00141960
 * Extent   : 0x00141960 .. 0x00141988 (40 bytes, 10 instructions)
 * Symbol   : `sub_141988`
 * Address  : 0x00141988
 * Extent   : 0x00141988 .. 0x00141A20 (152 bytes, 38 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00892438 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc. Where this header says "the disc" of a
 * comparison or of a measure of the flags, it was taken on that disc.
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
 * * `sub_141960`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x68 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1397; otherwise it returns 0.
 * * `sub_141988`.  It calls `sub_141960` and writes seven fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00892438 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code shows it: the same statements in C, with the
 *   same flags, give other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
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
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_141988_s0;
struct sub_141988_s1;
struct sub_141988_s2;
struct sub_141988_s3;
struct sub_141988_s4;
struct sub_141988_entry;
extern "C" {
struct sub_141988_s1 *sub_141960(const struct sub_141988_s3 *object);
void sub_141988(struct sub_141988_s3 *p0);
}

struct sub_141988_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_141988_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_141988_s1 {
    struct sub_141988_vec4 f_0;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_141988_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_141988_s3 {
    char pad_0[0x10];
    const struct sub_141988_s4 *f_10;
    struct sub_141988_s0 f_14;
    struct sub_141988_vec4 f_20;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
};

struct sub_141988_entry {
    struct sub_141988_s1 *f_0;
    char pad_4[0x4];
    int f_8;
};
struct sub_141988_s4 {
    char pad_0[0x68];
    struct sub_141988_entry f_68;
};

extern "C" struct sub_141988_s1 *sub_141960(const struct sub_141988_s3 *object)
{
    const struct sub_141988_entry *entry = &object->f_10->f_68;

    if (entry->f_8 == 1397)
        return entry->f_0;
    return 0;
}

extern "C" {
extern struct sub_141988_s2 g_10731D00[];
}

extern "C" void sub_141988(struct sub_141988_s3 *p0)
{
    struct sub_141988_s1 *r0 = sub_141960(p0);
    unsigned int v0 = r0->f_10;
    struct sub_141988_s0 *q0 = &p0->f_14;
    p0->f_30 = v0;
    unsigned int v1 = r0->f_14;
    p0->f_34 = v1;
    p0->f_20 = r0->f_0;
    unsigned int v4 = r0->f_18;
    p0->f_38 = v4;
    q0->f_8 = 1;
    q0->f_0 = (v4 == 0);
    float v5 = g_10731D00->f_b4;
    q0->f_4 = v5;
}
