/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 17 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_635AF8`
 * Address  : 0x00635AF8
 * Extent   : 0x00635AF8 .. 0x00635C60 (360 bytes, 90 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_66BA38`, at 0x0066BA38 (disc)
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A97E8, 0x008A97EC, 0x008A97F0, 0x008A97F4,
 *            0x008A97F8, 0x008A97FC, 0x008A9800, 0x008A9804,
 *            0x008A9808, 0x008A980C, 0x008A9810, 0x008A9814,
 *            0x008A9818, 0x008A981C, 0x008A9820, 0x008A9824,
 *            0x008A9828, 0x008A982C, 0x008A9830, 0x008A9834 (disc),
 *            the slots of the 20 TOC entries it reads
 * Global   : `g_100E69C0`, at 0x100E69C0 (disc)
 * Function : `sub_635C60`, at 0x00635C60 (disc), its descriptor at 0x0087C088
 * Function : `sub_635CF0`, at 0x00635CF0 (disc), its descriptor at 0x0087C090
 * Function : `sub_635D98`, at 0x00635D98 (disc), its descriptor at 0x0087C098
 * Function : `sub_635E40`, at 0x00635E40 (disc), its descriptor at 0x0087C0A0
 * Function : `sub_635EF8`, at 0x00635EF8 (disc), its descriptor at 0x0087C0A8
 * Function : `sub_635F88`, at 0x00635F88 (disc), its descriptor at 0x0087C0B0
 * Function : `sub_636040`, at 0x00636040 (disc), its descriptor at 0x0087C0B8
 * Function : `sub_6360E8`, at 0x006360E8 (disc), its descriptor at 0x0087C0C0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 360 bytes at
 *            0x00635AF8 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_635AF8.cpp
 *     disc: match: 360 bytes at 0x635AF8, and its TOC entries at 0x8A97E8,
 *       0x8A97EC, 0x8A97F0, 0x8A97F4, 0x8A97F8, 0x8A97FC, 0x8A9800, 0x8A9804,
 *       0x8A9808, 0x8A980C, 0x8A9810, 0x8A9814, 0x8A9818, 0x8A981C, 0x8A9820,
 *       0x8A9824, 0x8A9828, 0x8A982C, 0x8A9830, 0x8A9834, and its strings at
 *       0x10014738, 0x1002A658, 0x1002A7D0, 0x1002A7D8, 0x1002A7E8,
 *       0x1002A800, 0x1002A820, 0x1002A840, 0x1002A860, 0x1002A870, 0x1002A878
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectNode"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A8338` and passes it three arguments: its first
 * argument; the string `"LSTX"`; and 0. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and the string `"LSTX"`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"SetTexture"`; and the address of the function
 * `sub_6360E8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"IsBlockAllocationUsed"`; and the
 * address of the function `sub_636040`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"SetDynamicAllocationSize"`; and the address of the function
 * `sub_635F88`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"ResetDynamicAllocationSize"`; and the
 * address of the function `sub_635EF8`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"GetCurrentDynamicAllocationSize"`; and the address of the function
 * `sub_635E40`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"IsWideScreen"`; and the address of the
 * function `sub_635D98`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"Is4by3"`; and the address
 * of the function `sub_635CF0`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string
 * `"UpdateConceptArtScreen"`; and the address of the function
 * `sub_635C60`. It then calls `sub_6A7798` and passes it its first
 * argument. It then calls `sub_66BA38` and passes it four arguments: its
 * first argument; the address of the global `g_100E69C0`; 0x238; and the
 * string `"tolua: embedded Lua code 1"`. It then calls `sub_6A7798` and
 * passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 17 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC ------- The function reads 20 entries of the TOC, the first
 * time with `lwz r4,-0x6674(r2)`; they follow each other, but the code
 * first reads them in another order than the disc lays them.  The
 * compiler writes a file's entries in the order of their first use, so
 * another function of the game's file reads one of them first, or the
 * compiler's order of their first use is not the code's.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a global is relocated to the global, which the link places at its
 * disc address; an entry that holds the address of a function holds its
 * descriptor's - the function's name - and the link places the name at
 * the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base; an entry that holds the address of a string is
 * relocated to the literal of the source; the gate gives each literal
 * (what a label of `.rodata` opens) a section of its own too, the link
 * places it at the address the disc's entry at the slot holds, and the
 * gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The result of `sub_66BA38`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_635AF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_635C60(void);
extern void sub_635CF0(void);
extern void sub_635D98(void);
extern void sub_635E40(void);
extern void sub_635EF8(void);
extern void sub_635F88(void);
extern void sub_636040(void);
extern void sub_6360E8(void);
extern char g_100E69C0[];
extern int sub_66BA38(int, void *, int, const char *);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, const char *);
extern void sub_6A7C30(int, const char *, unsigned int);
extern void sub_6A8338(int, const char *, int);
extern void sub_6A8948(int, const char *);
extern void sub_6A8AB0(int);
}

extern "C" int sub_635AF8(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectNode");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8338(p0, "LSTX", 0);
    sub_6A77C0(p0, "LSTX");
    sub_6A7C30(p0, "SetTexture", (unsigned int)sub_6360E8);
    sub_6A7C30(p0, "IsBlockAllocationUsed", (unsigned int)sub_636040);
    sub_6A7C30(p0, "SetDynamicAllocationSize", (unsigned int)sub_635F88);
    sub_6A7C30(p0, "ResetDynamicAllocationSize", (unsigned int)sub_635EF8);
    sub_6A7C30(p0,
               "GetCurrentDynamicAllocationSize",
               (unsigned int)sub_635E40);
    sub_6A7C30(p0, "IsWideScreen", (unsigned int)sub_635D98);
    sub_6A7C30(p0, "Is4by3", (unsigned int)sub_635CF0);
    sub_6A7C30(p0, "UpdateConceptArtScreen", (unsigned int)sub_635C60);
    sub_6A7798(p0);
    sub_66BA38(p0, g_100E69C0, 0x238, "tolua: embedded Lua code 1");
    sub_6A7798(p0);
    return 1;
}
