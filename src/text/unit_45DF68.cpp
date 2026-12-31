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
 * Symbol   : `sub_45DF68`
 * Address  : 0x0045DF68
 * Extent   : 0x0045DF68 .. 0x0045DF88 (32 bytes, 8 instructions)
 * Symbol   : `sub_45DF88`
 * Address  : 0x0045DF88
 * Extent   : 0x0045DF88 .. 0x0045E040 (184 bytes, 46 instructions)
 * Symbol   : `sub_45E128`
 * Address  : 0x0045E128
 * Extent   : 0x0045E128 .. 0x0045E180 (88 bytes, 22 instructions)
 * Callee   : `sub_24FB68`, at 0x0024FB68 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A5D50 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 304 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_45DF68`.  Compares the floats at 0x100 and 0x108.
 * * `sub_45DF88`.  Resets a record and conditionally negates a vector.
 * * `sub_45E128`.  Calls both initializers and clears two fields.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 3 functions differ).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 3 functions differ).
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

extern "C" {
int sub_45DF68(char *p0)
{
    if (*(const float *)(p0 + 0x100) == *(const float *)(p0 + 0x108)) {
        return 1;
    } else {
        return 0;
    }
}

struct Vec {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct Object {
    char pad[0x20];
    Vec v;
};

struct Record {
    unsigned int word;
    float value;
    unsigned char flag;
};

extern char g_10731D00[];
void sub_24FB68(char *);

void sub_45DF88(char *p)
{
    Record *record = (Record *)(p + 0x28);
    record->word = 0;
    record->flag = 1;
    record->value = *(float *)(g_10731D00 + 0xB4);
    if (sub_45DF68(p)) {
        Object *object = *(Object **)(p + 0x14);
        Vec old = object->v;
        float nx = -old.x;
        float ny = -old.y;
        float nz = -old.z;
        float nw = -old.w;
        object->v.x = nx;
        object->v.y = ny;
        object->v.z = nz;
        object->v.w = nw;
        *(float *)(p + 0x100) = *(float *)(p + 0x104);
    }
}

void sub_45E128(char *p)
{
    sub_24FB68(p);
    p[0x1C] = 0;
    sub_45DF88(p);
    *(unsigned int *)(p + 0xE0) = 0;
}
}
