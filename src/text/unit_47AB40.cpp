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
 * Symbol   : `sub_47AB40`
 * Address  : 0x0047AB40
 * Extent   : 0x0047AB40 .. 0x0047AD18 (472 bytes, 118 instructions)
 * Symbol   : `sub_47AD18`
 * Address  : 0x0047AD18
 * Extent   : 0x0047AD18 .. 0x0047AD28 (16 bytes, 4 instructions)
 * Callee   : `sub_466540`, at 0x00466540 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A6444, 0x008A6464, 0x008A6468, 0x008A646C,
 *            0x008A6470, 0x008A6474 (disc)
 * BSS      : `g_10369F70`, at 0x10369F70 (disc), 144 bytes
 * Global   : `g_101BF284`, at 0x101BF284 (disc)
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
 * of the European disc, 488 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_47AB40`.  When its arguments are 1 and 0xFFFF, it calls
 *   `sub_466540` with `g_10369F70.m80`, `g_101BF284`, and constant
 *   arguments, then clears and populates eight vector slots at
 *   `g_10369F70`.
 * * `sub_47AD18`.  Calls `sub_47AB40(1, (unsigned short)-1)`.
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
 * * The extent.  The last 4 bytes of `sub_47AB40` are a `nop` the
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

struct Vec4 {
    union {
        vector float v;
        struct { float x, y, z, w; };
    };
};

struct Obj47A8E8 {
    union {
        vector float vf[8];
        Vec4 v[8];
    };
    char m80[4];
};

static Obj47A8E8 g_10369F70 __asm__("g_10369F70");
extern char g_101BF284[] __asm__("g_101BF284");

extern "C" void sub_466540(
    void *a0, int a1, void *a2, int a3, int a4, int a5, int a6, int a7,
    int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
    int a16, int a17, int a18, int a19, int a20, int a21, int a22, int a23,
    int a24, int a25, int a26, int a27, int a28, int a29, int a30);

extern "C" void sub_47AB40(int a, int b)
{
    if (a != 1 || b != 0xFFFF)
        return;

    Obj47A8E8 *p = &g_10369F70;
    sub_466540(
        p->m80, 3, g_101BF284, 35, 1, 35, 1, 487,
        0, 1024, 6, 85, 0, 91, 153, 1424,
        431, 1597, 1597, 179, 180, 1, 4, -1,
        -1, -1, 0, 0, -1, -1, -1);

    vector float z = { 0.0f, 0.0f, 0.0f, 0.0f };
    p->vf[0] = z;
    p->vf[1] = z;
    p->vf[2] = z;
    p->vf[3] = z;
    p->vf[4] = z;
    p->vf[5] = z;
    p->vf[6] = z;
    p->vf[7] = z;

    p->v[1].x = 0.0f;
    p->v[1].y = 0.0f;
    p->v[1].z = 0.0f;
    p->v[1].w = 0.0f;

    p->v[2].x = 10.0f;
    p->v[3].x = 0.0f;
    p->v[3].y = -0.8f;
    p->v[3].z = 5.0f;
    p->v[3].w = 0.0f;

    p->v[4].x = 10.0f;
    p->v[5].x = 0.0f;
    p->v[5].y = -0.8f;
    p->v[5].z = 5.0f;
    p->v[5].w = 0.0f;

    p->v[6].x = 10.0f;
    p->v[7].x = 0.0f;
    p->v[7].y = -2.0f;
    p->v[7].z = 5.0f;
    p->v[7].w = 0.0f;
}

extern "C" void sub_47AD18(void)
{
    sub_47AB40(1, (unsigned short)-1);
}
