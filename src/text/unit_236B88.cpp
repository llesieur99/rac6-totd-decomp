/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_236B88`
 * Address  : 0x00236B88
 * Extent   : 0x00236B88 .. 0x00236C80 (248 bytes, 62 instructions)
 * Symbol   : `sub_237858`
 * Address  : 0x00237858
 * Extent   : 0x00237858 .. 0x002378A8 (80 bytes, 20 instructions)
 * Callee   : `sub_10880`, at 0x00010880 (disc)
 * Callee   : `sub_110A0`, at 0x000110A0 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13D50`, at 0x00013D50 (disc)
 * Callee   : `sub_142A0`, at 0x000142A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008977DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 328 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * sub_236B88 clears sixteen words, marks eight bytes and sets the initial options.
 * * sub_237858 configures the returned object before resetting the options.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_236B88` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct Options { unsigned words[16]; unsigned char bytes[8]; };
extern "C" {
extern void sub_10880(Options *, int, int);
extern void sub_142A0(Options *, int, int);
extern void sub_110A0(Options *, int, int, int);
extern char *sub_134C0(char *);
extern void sub_13D50(char *, int, int, float, int);

void sub_236B88(char *object)
{
    Options *p = (Options *)(object + 0x1078);
    for (int i = 0; i < 16; ++i)
        p->words[i] = 0;
    p->bytes[0] = 0xff;
    p->bytes[1] = 0xff;
    p->bytes[2] = 0xff;
    p->bytes[3] = 0xff;
    p->bytes[4] = 0xff;
    p->bytes[5] = 0xff;
    p->bytes[6] = 0xff;
    p->bytes[7] = 0xff;
    sub_10880(p, 0, 0);
    sub_10880(p, 1, 1);
    sub_142A0(p, 2, 128);
    sub_142A0(p, 0, 4);
    sub_142A0(p, 1, 8);
    sub_110A0(p, 0, 0, 1);
}

void sub_237858(char *object)
{
    sub_13D50(sub_134C0(object), 3, 0, 2.0f, 0);
    sub_236B88(object);
}
}
