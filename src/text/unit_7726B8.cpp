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
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x007726B8
 * Extent   : 0x007726B8 .. 0x00772784 (204 bytes, 51 instructions)
 * Symbol   : `_GLOBAL__I_g_1085030C`
 * Address  : 0x00772784
 * Extent   : 0x00772784 .. 0x00772794 (16 bytes, 4 instructions)
 * Callee   : `sub_758828`, at 0x00758828 (disc)
 * Callee   : `sub_758860`, at 0x00758860 (disc)
 * TOC      : 0x008AFE5C (disc)
 * File TOC : 0x008580CC (disc)
 * Slot     : 0x008AC150 (disc)
 * File slots : 0x008580D0, 0x008580DC, 0x008580E8, 0x0085814C,
 *            0x00858150, 0x00858154, 0x00858158 (disc)
 * Global   : `g_108502F8`, at 0x108502F8 (disc)
 * Global   : `g_10850304`, at 0x10850304 (disc)
 * Global   : `g_108502FC`, at 0x108502FC (disc)
 * Global   : `g_1085030C`, at 0x1085030C (disc)
 * Global   : `g_8844A0`, at 0x008844A0 (disc)
 * Global   : `g_884C90`, at 0x00884C90 (disc)
 * Global   : `g_1003BE58`, at 0x1003BE58 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -fno-exceptions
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
 * of the European disc, 220 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_7726B8` initialises three callbacks and the SceneGraphContext name.
 * * `sub_772784` requests initialisation at the default priority.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (2 of its 2 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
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

struct sub_7726B8_name {
    unsigned value;
    sub_7726B8_name(const char *);
    ~sub_7726B8_name();
};

extern "C" {
void sub_758828(sub_7726B8_name *, const char *);
void sub_758860(sub_7726B8_name *);
int g_8844A0(void *, void *, void *);
int g_884C90(void *, void *);
extern const char g_1003BE58[];
}

inline sub_7726B8_name::sub_7726B8_name(const char *s) { sub_758828(this, s); }
inline sub_7726B8_name::~sub_7726B8_name() { sub_758860(this); }

struct sub_7726B8_handler {
    int (*callback)(void *, void *, void *);
    void *context;
    int limit;
    sub_7726B8_handler() : callback(g_8844A0), context(0), limit(0x3fffffff) {}
};

struct sub_7726B8_callback {
    int (*callback)(void *, void *);
    void *context;
    sub_7726B8_callback() : callback(g_884C90), context(0) {}
};

sub_7726B8_handler g_1085030C;
sub_7726B8_callback g_10850304;
sub_7726B8_callback g_108502FC;
unsigned g_108502F8 = sub_7726B8_name(g_1003BE58).value;
