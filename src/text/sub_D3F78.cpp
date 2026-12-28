/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_D1FD8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_D3F78`
 * Address  : 0x000D3F78
 * Extent   : 0x000D3F78 .. 0x000D4040 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_D1FD8`, at 0x000D1FD8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00890584 (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x000D3F78 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00890584.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_D3F78.cpp
 *     disc: match: 200 bytes at 0xD3F78, and its TOC entries at 0x890584
 *
 * What the code does
 * ------------------
 * It calls `sub_D1FD8` and writes three fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,0x64C(r2)`.  The base is the module descriptor's for this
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
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_D1FD8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r7`, `r8` is its own.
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
 *   `struct sub_D3F78_s0`, `struct sub_D3F78_s1`, `struct sub_D3F78_s2`,
 *   `struct sub_D3F78_s3`, `struct sub_D3F78_v0`, `struct sub_D3F78_vec4`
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_D3F78` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_D3F78_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_D3F78_vec4 sub_D3F78_vec4(float x,
                                                   float y,
                                                   float z,
                                                   float w)
{
    struct sub_D3F78_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_D3F78_v0 {
    char pad_0[0x120];
    struct sub_D3F78_vec4 f_120;
};

struct sub_D3F78_s0;
struct sub_D3F78_s1;
struct sub_D3F78_s2;
struct sub_D3F78_s3;
struct sub_D3F78_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_D3F78_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_D3F78_s2 {
    char pad_0[0xA4];
    float f_a4;
};
struct sub_D3F78_s3 {
    char pad_0[0x40];
    struct sub_D3F78_vec4 f_40;
    char pad_50[0xD0];
    struct sub_D3F78_vec4 f_120;
    char pad_130[0x10];
    struct sub_D3F78_vec4 f_140;
    char pad_150[0x18];
    float f_168;
};

extern "C" {
extern struct sub_D3F78_s2 g_10731D00[];
extern void sub_D1FD8(void *);
}

extern "C" void sub_D3F78(struct sub_D3F78_s3 *p0)
{
    struct sub_D3F78_s0 *q0 = (struct sub_D3F78_s0 *)((char *)p0 + 0x50);
    struct sub_D3F78_s1 *q1 = (struct sub_D3F78_s1 *)((char *)p0 + 0x60);
    p0->f_168 = g_10731D00->f_a4;
    p0->f_140 = p0->f_40;
    p0->f_120 =
        sub_D3F78_vec4((q1->f_0 - q0->f_0),
                       (q1->f_4 - q0->f_4),
                       (q1->f_8 - q0->f_8),
                       (q1->f_c - q0->f_c));
    sub_D1FD8(p0);
}
