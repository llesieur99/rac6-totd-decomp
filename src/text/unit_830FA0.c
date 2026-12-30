/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_830FA0`
 * Address  : 0x00830FA0
 * Extent   : 0x00830FA0 .. 0x00831018 (120 bytes, 30 instructions)
 * Symbol   : `sub_831018`
 * Address  : 0x00831018
 * Extent   : 0x00831018 .. 0x0083106C (84 bytes, 21 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AD42C (disc)
 * Global   : `g_10143E98`, at 0x10143E98 (disc)
 * Global   : `g_1004A140`, at 0x1004A140 (disc)
 * Global   : `g_1003E958`, at 0x1003E958 (disc)
 * Global   : `g_1004A148`, at 0x1004A148 (disc)
 * Callee   : `sub_814C18`, at 0x00814C18 (disc)
 * Callee   : `sub_8153D0`, at 0x008153D0 (disc)
 * Callee   : `sub_8284E0`, at 0x008284E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 *            -fno-strict-aliasing
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 204 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_830FA0` writes a heading and a text to a stream and does not return.
 * * `sub_831018` passes it the string the third slot of its argument's table returns.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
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

extern char g_10143E98[];
extern const char g_1004A140[];
extern const char g_1003E958[];
extern const char g_1004A148[];
extern void sub_814C18(void *);
extern int sub_8153D0(const char *, char *);
extern void sub_8284E0(void) __attribute__((noreturn));

void sub_830FA0(const char *head, const char *text)
{
    char *out = g_10143E98;
    sub_814C18(0);
    sub_8153D0(head, out);
    if (!text)
        text = g_1004A140;
    sub_8153D0(text, out);
    sub_8153D0(g_1003E958, out);
    sub_8284E0();
}

struct sub_831018_s0;
struct sub_831018_s1 {
    void (*slot_0)(struct sub_831018_s0 *);
    void (*slot_4)(struct sub_831018_s0 *);
    const char *(*slot_8)(struct sub_831018_s0 *);
};
struct sub_831018_s0 {
    struct sub_831018_s1 *table_0;
};

void sub_831018(struct sub_831018_s0 *p0)
{
    const char *text = p0->table_0->slot_8(p0);
    sub_830FA0(g_1004A148, text);
}
