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
 * Symbol   : `sub_1E6F08`
 * Address  : 0x001E6F08
 * Extent   : 0x001E6F08 .. 0x001E7198 (656 bytes, 164 instructions)
 * Symbol   : `sub_1E7198`
 * Address  : 0x001E7198
 * Extent   : 0x001E7198 .. 0x001E71A8 (16 bytes, 4 instructions)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895610, 0x00895618, 0x0089561C, 0x00895620,
 *            0x00895624, 0x00895628, 0x0089562C, 0x00895630 (disc)
 * Global   : `g_101D5CD0`, at 0x101D5CD0 (disc)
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
 * of the European disc, 672 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * sub_1E6F08 calls sub_10D10 past the table and initializes thirteen records.
 * sub_1E7198 invokes the initializer at the default priority.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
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

struct __attribute__((aligned(16))) Triple {
    float x, y, z;
    int last;

    Triple(float a, float b, float c) : x(a), y(b), z(c), last(0) {}
};

struct Entry {
    int id;
    Triple value;
};

extern "C" {
extern Entry g_101D5CD0[13];
void sub_10D10(unsigned long long);

void sub_1E6F08(int init, int priority)
{
    if (init == 1 && priority == 0xFFFF) {
        sub_10D10((unsigned long long)(unsigned int)g_101D5CD0 + sizeof(g_101D5CD0));
        g_101D5CD0[0] = (Entry){ 1, Triple(0.05f, 0.2f, 0.2f) };
        g_101D5CD0[1] = (Entry){ 2, Triple(0.05f, 0.2f, 0.2f) };
        g_101D5CD0[2] = (Entry){ 3, Triple(0.1f, 0.2f, 0.2f) };
        g_101D5CD0[3] = (Entry){ 4, Triple(0.25f, 0.2f, 0.2f) };
        g_101D5CD0[4] = (Entry){ 5, Triple(0.55f, 0.2f, 0.2f) };
        g_101D5CD0[5] = (Entry){ 7, Triple(0.2f, 0.2f, 0.2f) };
        g_101D5CD0[6] = (Entry){ 8, Triple(0.2f, 0.2f, 0.2f) };
        g_101D5CD0[7] = (Entry){ 9, Triple(0.2f, 0.2f, 0.2f) };
        g_101D5CD0[8] = (Entry){ 10, Triple(0.2f, 0.2f, 0.2f) };
        g_101D5CD0[9] = (Entry){ 11, Triple(0.2f, 0.2f, 0.2f) };
        g_101D5CD0[10] = (Entry){ 28, Triple(0.5f, 0.5f, 0.5f) };
        g_101D5CD0[11] = (Entry){ 16, Triple(0.3f, 0.3f, 0.3f) };
        g_101D5CD0[12] = (Entry){ 29, Triple(0.2f, 0.2f, 0.2f) };
    }
}

void sub_1E7198(void)
{
    sub_1E6F08(1, (unsigned short)-1);
}
}
