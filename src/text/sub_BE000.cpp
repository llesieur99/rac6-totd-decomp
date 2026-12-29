/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 23 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_BE000`
 * Address  : 0x000BE000
 * Extent   : 0x000BE000 .. 0x000BE09C (156 bytes, 39 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0089013C (disc), the TOC entry it reads
 * Global   : `g_101D33D0`, at 0x101D33D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes at
 *            0x000BE000 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0089013C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_BE000.cpp
 *     disc: match: 156 bytes at 0xBE000, and its TOC entries at 0x89013C
 *
 * What the code does
 * ------------------
 * It writes 23 fields, at offsets from 0x0 to 0x84 of the global
 * `g_101D33D0`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,0x204(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_BE000_s0`, `struct sub_BE000_v0`, `struct sub_BE000_vec4`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_BE000` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_BE000_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_BE000_vec4 sub_BE000_vec4(float x,
                                                   float y,
                                                   float z,
                                                   float w)
{
    struct sub_BE000_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_BE000_v0 {
    char pad_0[0x70];
    struct sub_BE000_vec4 f_70;
};

struct sub_BE000_s0;
struct sub_BE000_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    char pad_24[0x18];
    unsigned int f_3c;
    unsigned int f_40;
    unsigned int f_44;
    unsigned int f_48;
    unsigned int f_4c;
    unsigned int f_50;
    unsigned int f_54;
    unsigned int f_58;
    char pad_5c[0x4];
    unsigned int f_60;
    unsigned int f_64;
    unsigned int f_68;
    char pad_6c[0x4];
    struct sub_BE000_vec4 f_70;
    unsigned int f_80;
    unsigned int f_84;
};

extern "C" {
extern struct sub_BE000_s0 g_101D33D0[];
}

extern "C" void sub_BE000(void)
{
    g_101D33D0->f_0 = 0;
    g_101D33D0->f_8 = 0;
    g_101D33D0->f_c = 0;
    g_101D33D0->f_4 = 0;
    g_101D33D0->f_10 = 1;
    g_101D33D0->f_14 = 0;
    g_101D33D0->f_18 = 0;
    g_101D33D0->f_1c = 0;
    g_101D33D0->f_20 = 0;
    g_101D33D0->f_3c = 0;
    g_101D33D0->f_40 = 0;
    g_101D33D0->f_44 = 0;
    g_101D33D0->f_48 = 1;
    g_101D33D0->f_4c = 1;
    g_101D33D0->f_50 = 0;
    g_101D33D0->f_54 = 1;
    g_101D33D0->f_58 = 0;
    g_101D33D0->f_60 = 1;
    g_101D33D0->f_64 = 0;
    g_101D33D0->f_68 = 0;
    g_101D33D0->f_70 = sub_BE000_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    g_101D33D0->f_80 = 0;
    g_101D33D0->f_84 = -1;
}
