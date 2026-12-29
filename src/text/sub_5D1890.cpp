/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_59E650`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5D1890`
 * Address  : 0x005D1890
 * Extent   : 0x005D1890 .. 0x005D19A4 (276 bytes, 69 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A86FC (disc), the TOC entry it reads
 * Global   : `g_106EE188`, at 0x106EE188 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 276 bytes at
 *            0x005D1890 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A86FC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5D1890.cpp
 *     disc: match: 276 bytes at 0x5D1890, and its TOC entries at 0x8A86FC
 *
 * What the code does
 * ------------------
 * It calls `sub_59E650`, writes 20 fields and returns `r3`. It returns an
 * `unsigned long long`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_59E650` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r29,-0x7760(r2)`.  The base is the module descriptor's for this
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 *   `struct sub_5D1890_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5D1890` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5D1890_s0;
struct sub_5D1890_s0 {
    char pad_0[0x144];
    unsigned int f_144;
    unsigned int f_148;
    unsigned int f_14c;
    unsigned int f_150;
    unsigned int f_154;
    char pad_158[0xC];
    unsigned int f_164;
    unsigned int f_168;
    unsigned int f_16c;
    unsigned int f_170;
    unsigned int f_174;
    char pad_178[0xC];
    unsigned int f_184;
    unsigned int f_188;
    unsigned int f_18c;
    unsigned int f_190;
    unsigned int f_194;
    char pad_198[0xC];
    unsigned int f_1a4;
    unsigned int f_1a8;
    unsigned int f_1ac;
    unsigned int f_1b0;
    unsigned int f_1b4;
};

extern "C" {
extern struct sub_5D1890_s0 g_106EE188[];
extern unsigned long long sub_59E650(unsigned long long, int, int);
}

extern "C" unsigned long long sub_5D1890(void)
{
    sub_59E650(((unsigned long long)(unsigned int)g_106EE188 + 0x140),
               0,
               0x20);
    g_106EE188->f_14c = -0x80000000;
    g_106EE188->f_154 = 0x2022000;
    g_106EE188->f_148 = 0x10101;
    g_106EE188->f_144 = 0x1A12A;
    g_106EE188->f_150 = 0xA9E4;
    sub_59E650(((unsigned long long)(unsigned int)g_106EE188 + 0x160),
               0,
               0x20);
    g_106EE188->f_16c = -0x80000000;
    g_106EE188->f_174 = 0x2022000;
    g_106EE188->f_168 = 0x10101;
    g_106EE188->f_164 = 0x1A12A;
    g_106EE188->f_170 = 0xA9E4;
    sub_59E650(((unsigned long long)(unsigned int)g_106EE188 + 0x180),
               0,
               0x20);
    g_106EE188->f_18c = -0x80000000;
    g_106EE188->f_194 = 0x2022000;
    g_106EE188->f_188 = 0x10101;
    g_106EE188->f_184 = 0x1A12A;
    g_106EE188->f_190 = 0xA9E4;
    unsigned long long r3 =
        sub_59E650(((unsigned long long)(unsigned int)g_106EE188 + 0x1A0),
                   0,
                   0x20);
    g_106EE188->f_1ac = -0x80000000;
    g_106EE188->f_1b4 = 0x2022000;
    g_106EE188->f_1a8 = 0x10101;
    g_106EE188->f_1a4 = 0x1A12A;
    g_106EE188->f_1b0 = 0xA9E4;
    return r3;
}
