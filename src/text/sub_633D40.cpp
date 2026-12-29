/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 46 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_633D40`
 * Address  : 0x00633D40
 * Extent   : 0x00633D40 .. 0x006340EC (940 bytes, 235 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_66BA38`, at 0x0066BA38 (disc)
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A7CC0`, at 0x006A7CC0 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9604, 0x008A9608, 0x008A960C, 0x008A9610,
 *            0x008A9614, 0x008A9618, 0x008A961C, 0x008A9620,
 *            0x008A9624, 0x008A9628, 0x008A962C, 0x008A9630,
 *            0x008A9634, 0x008A9638, 0x008A963C, 0x008A9640,
 *            0x008A9644, 0x008A9648, 0x008A964C, 0x008A9650,
 *            0x008A9654, 0x008A9658, 0x008A965C, 0x008A9660,
 *            0x008A9664, 0x008A9668, 0x008A966C, 0x008A9670,
 *            0x008A9674, 0x008A9678, 0x008A967C, 0x008A9680,
 *            0x008A9684, 0x008A9688, 0x008A968C, 0x008A9690,
 *            0x008A9694, 0x008A9698, 0x008A969C, 0x008A96A0,
 *            0x008A96A4, 0x008A96A8, 0x008A96AC, 0x008A96B0,
 *            0x008A96B4, 0x008A96B8, 0x008A96BC, 0x008A96C0,
 *            0x008A96C4, 0x008A96C8, 0x008A96CC, 0x008A96D0,
 *            0x008A96D4, 0x008A96D8, 0x008A96DC, 0x008A96E0,
 *            0x008A96E4, 0x008A96E8, 0x008A96EC, 0x008A96F0,
 *            0x008A96F4, 0x008A96F8, 0x008A96FC, 0x008A9700,
 *            0x008A9704, 0x008A9708, 0x008A970C, 0x008A9710,
 *            0x008A9714, 0x008A9718, 0x008A971C, 0x008A9720,
 *            0x008A9724, 0x008A9728, 0x008A972C, 0x008A9730,
 *            0x008A9734, 0x008A9738 (disc),
 *            the slots of the 78 TOC entries it reads
 * Global   : `g_100E5240`, at 0x100E5240 (disc)
 * Function : `sub_6340F0`, at 0x006340F0 (disc), its descriptor at 0x0087BFA0
 * Function : `sub_6341F8`, at 0x006341F8 (disc), its descriptor at 0x0087BFA8
 * Function : `sub_6342F0`, at 0x006342F0 (disc), its descriptor at 0x0087BFB0
 * Function : `sub_634380`, at 0x00634380 (disc), its descriptor at 0x0087BFB8
 * Function : `sub_634450`, at 0x00634450 (disc), its descriptor at 0x0087BFC0
 * Function : `sub_634618`, at 0x00634618 (disc), its descriptor at 0x0087BFC8
 * Function : `sub_6347F8`, at 0x006347F8 (disc), its descriptor at 0x0087BFD0
 * Function : `sub_634988`, at 0x00634988 (disc), its descriptor at 0x0087BFD8
 * Function : `sub_634A68`, at 0x00634A68 (disc), its descriptor at 0x0087BFE0
 * Function : `sub_634B18`, at 0x00634B18 (disc), its descriptor at 0x0087BFE8
 * Function : `sub_634BA8`, at 0x00634BA8 (disc), its descriptor at 0x0087BFF0
 * Function : `sub_634C60`, at 0x00634C60 (disc), its descriptor at 0x0087BFF8
 * Function : `sub_634D20`, at 0x00634D20 (disc), its descriptor at 0x0087C000
 * Function : `sub_634DB0`, at 0x00634DB0 (disc), its descriptor at 0x0087C008
 * Function : `sub_634E60`, at 0x00634E60 (disc), its descriptor at 0x0087C010
 * Function : `sub_634F08`, at 0x00634F08 (disc), its descriptor at 0x0087C018
 * Function : `sub_635010`, at 0x00635010 (disc), its descriptor at 0x0087C020
 * Function : `sub_635108`, at 0x00635108 (disc), its descriptor at 0x0087C028
 * Function : `sub_635210`, at 0x00635210 (disc), its descriptor at 0x0087C030
 * Function : `sub_6352E8`, at 0x006352E8 (disc), its descriptor at 0x0087C038
 * Function : `sub_6353C0`, at 0x006353C0 (disc), its descriptor at 0x0087C040
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 940 bytes at
 *            0x00633D40 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_633D40.cpp
 *     disc: match: 940 bytes at 0x633D40, and its TOC entries at 0x8A9604,
 *       0x8A9608, 0x8A960C, 0x8A9610, 0x8A9614, 0x8A9618, 0x8A961C, 0x8A9620,
 *       0x8A9624, 0x8A9628, 0x8A962C, 0x8A9630, 0x8A9634, 0x8A9638, 0x8A963C,
 *       0x8A9640, 0x8A9644, 0x8A9648, 0x8A964C, 0x8A9650, 0x8A9654, 0x8A9658,
 *       0x8A965C, 0x8A9660, 0x8A9664, 0x8A9668, 0x8A966C, 0x8A9670, 0x8A9674,
 *       0x8A9678, 0x8A967C, 0x8A9680, 0x8A9684, 0x8A9688, 0x8A968C, 0x8A9690,
 *       0x8A9694, 0x8A9698, 0x8A969C, 0x8A96A0, 0x8A96A4, 0x8A96A8, 0x8A96AC,
 *       0x8A96B0, 0x8A96B4, 0x8A96B8, 0x8A96BC, 0x8A96C0, 0x8A96C4, 0x8A96C8,
 *       0x8A96CC, 0x8A96D0, 0x8A96D4, 0x8A96D8, 0x8A96DC, 0x8A96E0, 0x8A96E4,
 *       0x8A96E8, 0x8A96EC, 0x8A96F0, 0x8A96F4, 0x8A96F8, 0x8A96FC, 0x8A9700,
 *       0x8A9704, 0x8A9708, 0x8A970C, 0x8A9710, 0x8A9714, 0x8A9718, 0x8A971C,
 *       0x8A9720, 0x8A9724, 0x8A9728, 0x8A972C, 0x8A9730, 0x8A9734, 0x8A9738,
 *       and its strings at 0x10014738, 0x1002A068, 0x1002A078, 0x1002A088,
 *       0x1002A098, 0x1002A0A8, 0x1002A0B8, 0x1002A0C8, 0x1002A0D8,
 *       0x1002A0E8, 0x1002A0F8, 0x1002A108, 0x1002A118, 0x1002A128,
 *       0x1002A138, 0x1002A148, 0x1002A158, 0x1002A168, 0x1002A178,
 *       0x1002A180, 0x1002A198, 0x1002A1B8, 0x1002A1D8, 0x1002A1E0,
 *       0x1002A1E8, 0x1002A1F0, 0x1002A200, 0x1002A210, 0x1002A220,
 *       0x1002A230, 0x1002A240, 0x1002A250, 0x1002A260, 0x1002A270,
 *       0x1002A288, 0x1002A298, 0x1002A2A8, 0x1002A2B8, 0x1002A2D0, 0x1002A2E8
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectText"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_JAPANESE"`; and the float constant 0.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_ENGLISH"`; and the float constant 1.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_FRENCH"`; and the float constant 2.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_SPANISH"`; and the float constant 3.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_GERMAN"`; and the float constant 4.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_ITALIAN"`; and the float constant 5.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_DUTCH"`; and the float constant 6.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_PORTUGUESE"`; and the float constant 7.0.
 * It then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_RUSSIAN"`; and the float constant 8.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_KOREAN"`; and the float constant 9.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_CHINESE_T"`; and the float constant 10.0.
 * It then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_CHINESE_S"`; and the float constant 11.0.
 * It then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_FINNISH"`; and the float constant 12.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_SWEDISH"`; and the float constant 13.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_DANISH"`; and the float constant 14.0. It
 * then calls `sub_6A7CC0` and passes it three arguments: its first
 * argument; the string `"LANG_NORWEGIAN"`; and the float constant 15.0.
 * It then calls `sub_6A8338` and passes it three arguments: its first
 * argument; the string `"LOC"`; and 0. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and the string `"LOC"`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"GetMaxNumberArguments"`; and the address of the
 * function `sub_6353C0`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"DoesLocalizedStringExist"`;
 * and the address of the function `sub_6352E8`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"GetLengthOfLocalizedString"`; and the address of the function
 * `sub_635210`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"SetTag"`; and the address of the
 * function `sub_635108`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"SetText"`; and the address
 * of the function `sub_635010`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"OpenTag"`; and the
 * address of the function `sub_634F08`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"PushFloat"`; and the address of the function `sub_634E60`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"PushString"`; and the address of the function
 * `sub_634DB0`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"CloseTag"`; and the address of the
 * function `sub_634D20`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"OpenSpillTag"`; and the
 * address of the function `sub_634C60`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"PushTextElement"`; and the address of the function `sub_634BA8`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"CloseSpillTag"`; and the address of the function
 * `sub_634B18`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"OpenSpillText"`; and the address of
 * the function `sub_634A68`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"GetLanguage"`; and
 * the address of the function `sub_634988`. It then calls `sub_6A7C30`
 * and passes it three arguments: its first argument; the string
 * `"GetTextElementInfo"`; and the address of the function `sub_6347F8`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"GetTagInfo"`; and the address of the function
 * `sub_634618`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"GetTextInfo"`; and the address of the
 * function `sub_634450`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"GetHeightOfLine"`; and the
 * address of the function `sub_634380`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"DestroyCreatedHeights"`; and the address of the function
 * `sub_6342F0`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"ConcatenateString"`; and the address
 * of the function `sub_6341F8`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"ConcatenateTag"`; and
 * the address of the function `sub_6340F0`. It then calls `sub_6A7798`
 * and passes it its first argument. It then calls `sub_66BA38` and passes
 * it four arguments: its first argument; the address of the global
 * `g_100E5240`; 0x1235; and the string `"tolua: embedded Lua code 1"`. It
 * then calls `sub_6A7798` and passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 46 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC ------- The function reads 78 entries of the TOC, the first
 * time with `lwz r4,-0x6858(r2)`; they follow each other, but the code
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
 * * The name.  `sub_633D40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_6340F0(void);
extern void sub_6341F8(void);
extern void sub_6342F0(void);
extern void sub_634380(void);
extern void sub_634450(void);
extern void sub_634618(void);
extern void sub_6347F8(void);
extern void sub_634988(void);
extern void sub_634A68(void);
extern void sub_634B18(void);
extern void sub_634BA8(void);
extern void sub_634C60(void);
extern void sub_634D20(void);
extern void sub_634DB0(void);
extern void sub_634E60(void);
extern void sub_634F08(void);
extern void sub_635010(void);
extern void sub_635108(void);
extern void sub_635210(void);
extern void sub_6352E8(void);
extern void sub_6353C0(void);
extern char g_100E5240[];
extern int sub_66BA38(int, void *, int, const char *);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, const char *);
extern void sub_6A7C30(int, const char *, unsigned int);
extern void sub_6A7CC0(int, const char *, float);
extern void sub_6A8338(int, const char *, int);
extern void sub_6A8948(int, const char *);
extern void sub_6A8AB0(int);
}

extern "C" int sub_633D40(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectText");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A7CC0(p0, "LANG_JAPANESE", 0.0f);
    sub_6A7CC0(p0, "LANG_ENGLISH", 1.0f);
    sub_6A7CC0(p0, "LANG_FRENCH", 2.0f);
    sub_6A7CC0(p0, "LANG_SPANISH", 3.0f);
    sub_6A7CC0(p0, "LANG_GERMAN", 4.0f);
    sub_6A7CC0(p0, "LANG_ITALIAN", 5.0f);
    sub_6A7CC0(p0, "LANG_DUTCH", 6.0f);
    sub_6A7CC0(p0, "LANG_PORTUGUESE", 7.0f);
    sub_6A7CC0(p0, "LANG_RUSSIAN", 8.0f);
    sub_6A7CC0(p0, "LANG_KOREAN", 9.0f);
    sub_6A7CC0(p0, "LANG_CHINESE_T", 10.0f);
    sub_6A7CC0(p0, "LANG_CHINESE_S", 11.0f);
    sub_6A7CC0(p0, "LANG_FINNISH", 12.0f);
    sub_6A7CC0(p0, "LANG_SWEDISH", 13.0f);
    sub_6A7CC0(p0, "LANG_DANISH", 14.0f);
    sub_6A7CC0(p0, "LANG_NORWEGIAN", 15.0f);
    sub_6A8338(p0, "LOC", 0);
    sub_6A77C0(p0, "LOC");
    sub_6A7C30(p0, "GetMaxNumberArguments", (unsigned int)sub_6353C0);
    sub_6A7C30(p0, "DoesLocalizedStringExist", (unsigned int)sub_6352E8);
    sub_6A7C30(p0, "GetLengthOfLocalizedString", (unsigned int)sub_635210);
    sub_6A7C30(p0, "SetTag", (unsigned int)sub_635108);
    sub_6A7C30(p0, "SetText", (unsigned int)sub_635010);
    sub_6A7C30(p0, "OpenTag", (unsigned int)sub_634F08);
    sub_6A7C30(p0, "PushFloat", (unsigned int)sub_634E60);
    sub_6A7C30(p0, "PushString", (unsigned int)sub_634DB0);
    sub_6A7C30(p0, "CloseTag", (unsigned int)sub_634D20);
    sub_6A7C30(p0, "OpenSpillTag", (unsigned int)sub_634C60);
    sub_6A7C30(p0, "PushTextElement", (unsigned int)sub_634BA8);
    sub_6A7C30(p0, "CloseSpillTag", (unsigned int)sub_634B18);
    sub_6A7C30(p0, "OpenSpillText", (unsigned int)sub_634A68);
    sub_6A7C30(p0, "GetLanguage", (unsigned int)sub_634988);
    sub_6A7C30(p0, "GetTextElementInfo", (unsigned int)sub_6347F8);
    sub_6A7C30(p0, "GetTagInfo", (unsigned int)sub_634618);
    sub_6A7C30(p0, "GetTextInfo", (unsigned int)sub_634450);
    sub_6A7C30(p0, "GetHeightOfLine", (unsigned int)sub_634380);
    sub_6A7C30(p0, "DestroyCreatedHeights", (unsigned int)sub_6342F0);
    sub_6A7C30(p0, "ConcatenateString", (unsigned int)sub_6341F8);
    sub_6A7C30(p0, "ConcatenateTag", (unsigned int)sub_6340F0);
    sub_6A7798(p0);
    sub_66BA38(p0, g_100E5240, 0x1235, "tolua: embedded Lua code 1");
    sub_6A7798(p0);
    return 1;
}
