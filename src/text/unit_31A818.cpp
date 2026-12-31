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
 * Symbol   : `sub_31A818`
 * Address  : 0x0031A818
 * Extent   : 0x0031A818 .. 0x0031A824 (12 bytes, 3 instructions)
 * Symbol   : `sub_31AB00`
 * Address  : 0x0031AB00
 * Extent   : 0x0031AB00 .. 0x0031ABD8 (216 bytes, 54 instructions)
 * Symbol   : `sub_31ABD8`
 * Address  : 0x0031ABD8
 * Extent   : 0x0031ABD8 .. 0x0031AC30 (88 bytes, 22 instructions)
 * Callee   : `sub_24ED78`, at 0x0024ED78 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * TOC      : 0x0089FF20 (disc), the base given by the module descriptor
 * Slots    : 0x008A089C, 0x008A08B4, 0x008A08B8 (disc)
 * Global   : `g_10063280`, at 0x10063280 (disc)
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
 * of the European disc, 316 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * sub_31A818 writes 16.0 to the float at 0x3C0.
 * sub_31AB00 resets the float and sends 0x79 on a counter increment in state 1 or 2.
 * sub_31ABD8 calls the routine on the linked object and sets the receiving object's state to 4.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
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

struct State {
    int value;
    bool is(int s) const { return value == s; }
    float f_4;
    unsigned char flag;
};

struct Object {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x44];
    char f_5c[0x284];
    State state;
    char pad_2ec[0xd4];
    float f_3c0;
    char pad_3c4[0x14];
    unsigned char counter;
};

struct Link {
    char pad_0[0x40];
    Object *object;
};

struct Entry {
    char pad_0[12];
    float f_c;
};

struct Settings {
    char pad_0[0xb4];
    float f_b4;
};

struct Message {
    unsigned int f_0;
    char pad_4[0x60];
    unsigned int f_64;
    char pad_68[0x10];
    unsigned short f_78;
    char pad_7a[6];
};

extern "C" {
extern Entry g_10063280[];
extern Settings g_10731D00[];
void sub_24ED78(void *, float);
void sub_252E28(Message *, int);
void sub_24F0E8(void *, Message *);
}

extern "C" void sub_31A818(Object *obj)
{
    obj->f_3c0 = 16.0f;
}

extern "C" int sub_31AB00(Object *obj)
{
    sub_31A818(obj);
    if ((obj->state.is(1) || obj->state.is(2)) && obj->counter < 2) {
        ++obj->counter;
        sub_24ED78(obj->f_5c, g_10063280[obj->counter].f_c);
        char out[16];
        Message msg;
        sub_252E28(&msg, 0x79);
        msg.f_78 = obj->counter + 1;
        msg.f_0 = obj->f_14;
        msg.f_64 = 1;
        sub_24F0E8(out, &msg);
        return 1;
    }
    return 0;
}

extern "C" int sub_31ABD8(Object *obj, Link *link)
{
    sub_31AB00(link->object);
    State *state = &obj->state;
    state->value = 4;
    state->flag = 1;
    state->f_4 = g_10731D00->f_b4;
    return 1;
}
