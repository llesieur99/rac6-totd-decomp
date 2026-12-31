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
 * Symbol   : `sub_7432D0`
 * Address  : 0x007432D0
 * Extent   : 0x007432D0 .. 0x00743524 (596 bytes, 149 instructions)
 * Symbol   : `sub_743524`
 * Address  : 0x00743524
 * Extent   : 0x00743524 .. 0x0074354C (40 bytes, 10 instructions)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668700`, at 0x00668700 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B228`, at 0x0066B228 (disc)
 * Callee   : `sub_66B308`, at 0x0066B308 (disc)
 * Callee   : `sub_81DDE0`, at 0x0081DDE0 (disc)
 * Callee   : `sub_81EA68`, at 0x0081EA68 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC0AC (disc)
 * File TOC : 0x0085705C (disc)
 * File slots : 0x00857060, 0x00857064, 0x00857068, 0x0085706C,
 *            0x00857070, 0x00857074, 0x00857078, 0x0085707C,
 *            0x00857080, 0x00857084 (disc)
 * Global   : `g_1002AE40`, at 0x1002AE40 (disc)
 * Global   : `g_1002CFB8`, at 0x1002CFB8 (disc)
 * Global   : `g_10037F08`, at 0x10037F08 (disc)
 * Global   : `g_10038378`, at 0x10038378 (disc)
 * Global   : `g_10038380`, at 0x10038380 (disc)
 * Global   : `g_10038390`, at 0x10038390 (disc)
 * Global   : `g_100383A0`, at 0x100383A0 (disc)
 * Global   : `g_100383B0`, at 0x100383B0 (disc)
 * Global   : `g_100383B8`, at 0x100383B8 (disc)
 * Global   : `g_1003E958`, at 0x1003E958 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O1 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 636 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * sub_7432D0 formats the Lua stack into a bounded buffer.
 * * sub_743524 supplies a local buffer with a 512-byte limit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (2 of its 2 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The level.  `-O1` is the file's: at `-O2` neither of its two
 *   functions matches.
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

struct Context { void *state; };
extern int sub_668680(void *);
extern const char *sub_668700(void *, int);
extern int sub_66AB40(void *, int);
extern const char *sub_66B078(void *, int);
extern int sub_66B228(void *, int);
extern float sub_66B308(void *, int);
extern int sub_81DDE0(char *, unsigned, const char *, ...);
extern unsigned sub_81EA68(char *, const char *, unsigned);
extern char g_10038378[], g_10038380[], g_10038390[], g_10037F08[], g_1002AE40[];
extern char g_100383A0[], g_100383B0[], g_100383B8[], g_1003E958[], g_1002CFB8[];

void sub_7432D0(struct Context *ctx, char *out, int size)
{
    char text[32];
    int i, count;
    if (out)
        *out = 0;
    count = sub_668680(ctx->state);
    for (i = 1; i <= count; ++i) {
        sub_81DDE0(text, sizeof text, g_10038378, i);
        sub_81EA68(out, text, size);
        int type = sub_66AB40(ctx->state, i);
        switch (type) {
        case 4:
            sub_81EA68(out, g_10038380, size);
            sub_81EA68(out, sub_66B078(ctx->state, i), size);
            break;
        case 1:
            sub_81EA68(out, g_10038390, size);
            sub_81EA68(out, sub_66B228(ctx->state, i) ? g_10037F08 : g_1002AE40, size);
            break;
        case 3:
            sub_81EA68(out, g_100383A0, size);
            sub_81DDE0(text, sizeof text, g_100383B0, sub_66B308(ctx->state, i));
            sub_81EA68(out, text, size);
            break;
        default:
            sub_81DDE0(text, sizeof text, g_100383B8, sub_668700(ctx->state, type));
            sub_81EA68(out, text, size);
        }
        sub_81EA68(out, g_1003E958, size);
    }
    sub_81EA68(out, g_1002CFB8, size);
}

void sub_743524(struct Context *ctx)
{
    char buffer[512];
    sub_7432D0(ctx, buffer, sizeof buffer);
}
