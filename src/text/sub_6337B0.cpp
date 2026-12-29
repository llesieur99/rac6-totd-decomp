/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 23 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_6337B0`
 * Address  : 0x006337B0
 * Extent   : 0x006337B0 .. 0x006339E4 (564 bytes, 141 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_66BA38`, at 0x0066BA38 (disc)
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A7CC0`, at 0x006A7CC0 (disc)
 * Callee   : `sub_6A8130`, at 0x006A8130 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9590, 0x008A9594, 0x008A9598, 0x008A959C,
 *            0x008A95A0, 0x008A95A4, 0x008A95A8, 0x008A95AC,
 *            0x008A95B0, 0x008A95B4, 0x008A95B8, 0x008A95BC,
 *            0x008A95C0, 0x008A95C4, 0x008A95C8, 0x008A95CC,
 *            0x008A95D0, 0x008A95D4, 0x008A95D8, 0x008A95DC,
 *            0x008A95E0, 0x008A95E4, 0x008A95E8, 0x008A95EC,
 *            0x008A95F0, 0x008A95F4 (disc),
 *            the slots of the 26 TOC entries it reads
 * Global   : `g_100E51D0`, at 0x100E51D0 (disc)
 * Function : `sub_6339E8`, at 0x006339E8 (disc), its descriptor at 0x0087BF80
 * Function : `sub_633B70`, at 0x00633B70 (disc), its descriptor at 0x0087BF88
 * Function : `sub_633CE0`, at 0x00633CE0 (disc), its descriptor at 0x0087BF90
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 564 bytes at
 *            0x006337B0 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6337B0.cpp
 *     disc: match: 564 bytes at 0x6337B0, and its TOC entries at 0x8A9590,
 *       0x8A9594, 0x8A9598, 0x8A959C, 0x8A95A0, 0x8A95A4, 0x8A95A8, 0x8A95AC,
 *       0x8A95B0, 0x8A95B4, 0x8A95B8, 0x8A95BC, 0x8A95C0, 0x8A95C4, 0x8A95C8,
 *       0x8A95CC, 0x8A95D0, 0x8A95D4, 0x8A95D8, 0x8A95DC, 0x8A95E0, 0x8A95E4,
 *       0x8A95E8, 0x8A95EC, 0x8A95F0, 0x8A95F4, and its strings at 0x10014738,
 *       0x10029EA0, 0x10029EC0, 0x10029ED0, 0x10029EE8, 0x10029F00,
 *       0x10029F10, 0x10029F20, 0x10029F38, 0x10029F48, 0x10029F58,
 *       0x10029F70, 0x10029F80, 0x10029F98, 0x10029FB0, 0x1002CE68
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"AnarkEffectsConduitInterface"`. It then calls `sub_6A8338` and
 * passes it three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"EVENT_SELECTED"`; and the float constant 0.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"EVENT_GAINED_FOCUS"`; and the float constant
 * 1.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"EVENT_LOST_FOCUS"`; and the float constant
 * 2.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"EVENT_SUCCESS"`; and the float constant
 * 3.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"EVENT_FAILED"`; and the float constant
 * 4.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"EVENT_TYPE_COUNT"`; and the float constant
 * 5.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"CLASS_FOCUSABLE"`; and the float constant
 * 0.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"CLASS_BUTTON"`; and the float constant
 * 1.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"CLASS_HIGHLIGHT_BOX"`; and the float
 * constant 2.0. It then calls `sub_6A7CC0` and passes it three arguments:
 * its first argument; the string `"CLASS_MENU"`; and the float constant
 * 3.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"CLASS_PAUSE_MENU"`; and the float constant
 * 4.0. It then calls `sub_6A7CC0` and passes it three arguments: its
 * first argument; the string `"CLASS_TYPE_COUNT"`; and the float constant
 * 5.0. It then calls `sub_6A8130` and passes it five arguments: its first
 * argument; the string `"AnarkEffectsConduitInterface"`; the string
 * `"AnarkEffectsConduitInterface"`; the string `""`; and the address of
 * the function `sub_633CE0`. It then calls `sub_6A77C0` and passes it two
 * arguments: its first argument and the string
 * `"AnarkEffectsConduitInterface"`. It then calls `sub_6A7C30` and passes
 * it three arguments: its first argument; the string
 * `"EffectEventTriggered"`; and the address of the function `sub_6339E8`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"EffectEventTriggered"`; and the address of the
 * function `sub_633B70`. It then calls `sub_6A7798` and passes it its
 * first argument. It then calls `sub_66BA38` and passes it four
 * arguments: its first argument; the address of the global `g_100E51D0`;
 * 0x6E; and the string `"tolua: embedded Lua code 1"`. It then calls
 * `sub_6A7798` and passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 23 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC ------- The function reads 26 entries of the TOC, the first
 * time with `lfs f26,-0x6868(r2)`; they follow each other, but the code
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
 * disc address; an entry that holds a constant is the constant itself, so
 * the literal of the source is checked bit for bit; an entry that holds
 * the address of a function holds its descriptor's - the function's name
 * - and the link places the name at the descriptor the disc has for it,
 * the `Function` line; the gate checks that this descriptor's first word
 * is the function's code and its second a TOC base; an entry that holds
 * the address of a string is relocated to the literal of the source; the
 * gate gives each literal (what a label of `.rodata` opens) a section of
 * its own too, the link places it at the address the disc's entry at the
 * slot holds, and the gate compares its bytes with the disc's there.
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_6337B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_6339E8(void);
extern void sub_633B70(void);
extern void sub_633CE0(void);
extern char g_100E51D0[];
extern int sub_66BA38(int, char *, int, const char *);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, const char *);
extern void sub_6A7C30(int, const char *, char *);
extern void sub_6A7CC0(int, const char *, float);
extern void sub_6A8130(int, const char *, const char *, const char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, const char *);
extern void sub_6A8AB0(int);
}

extern "C" int sub_6337B0(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "AnarkEffectsConduitInterface");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A7CC0(p0, "EVENT_SELECTED", 0.0f);
    sub_6A7CC0(p0, "EVENT_GAINED_FOCUS", 1.0f);
    sub_6A7CC0(p0, "EVENT_LOST_FOCUS", 2.0f);
    sub_6A7CC0(p0, "EVENT_SUCCESS", 3.0f);
    sub_6A7CC0(p0, "EVENT_FAILED", 4.0f);
    sub_6A7CC0(p0, "EVENT_TYPE_COUNT", 5.0f);
    sub_6A7CC0(p0, "CLASS_FOCUSABLE", 0.0f);
    sub_6A7CC0(p0, "CLASS_BUTTON", 1.0f);
    sub_6A7CC0(p0, "CLASS_HIGHLIGHT_BOX", 2.0f);
    sub_6A7CC0(p0, "CLASS_MENU", 3.0f);
    sub_6A7CC0(p0, "CLASS_PAUSE_MENU", 4.0f);
    sub_6A7CC0(p0, "CLASS_TYPE_COUNT", 5.0f);
    sub_6A8130(p0,
               "AnarkEffectsConduitInterface",
               "AnarkEffectsConduitInterface",
               "",
               (char *)sub_633CE0);
    sub_6A77C0(p0, "AnarkEffectsConduitInterface");
    sub_6A7C30(p0, "EffectEventTriggered", (char *)sub_6339E8);
    sub_6A7C30(p0, "EffectEventTriggered", (char *)sub_633B70);
    sub_6A7798(p0);
    sub_66BA38(p0, g_100E51D0, 0x6E, "tolua: embedded Lua code 1");
    sub_6A7798(p0);
    return 1;
}
