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
 * Symbol   : `sub_760D1C`
 * Address  : 0x00760D1C
 * Extent   : 0x00760D1C .. 0x00760EC4 (424 bytes, 106 instructions)
 * Symbol   : `sub_760EC4`
 * Address  : 0x00760EC4
 * Extent   : 0x00760EC4 .. 0x00760EDC (24 bytes, 6 instructions)
 * Callee   : `sub_76F550`, at 0x0076F550 (disc)
 * Callee   : `sub_62BB58`, at 0x0062BB58 (disc)
 * Callee   : `sub_6D8F40`, at 0x006D8F40 (disc)
 * Callee   : `sub_76F548`, at 0x0076F548 (disc)
 * Callee   : `sub_79BAF0`, at 0x0079BAF0 (disc)
 * Callee   : `sub_76F644`, at 0x0076F644 (disc)
 * TOC      : 0x008AFE5C (disc)
 * File TOC : 0x00857E0C (disc)
 * Slot     : 0x008AC130 (disc)
 * File slots : 0x00857E10, 0x00857E24, 0x00857E28, 0x00857E2C,
 *            0x00857E30, 0x00857E34 (disc)
 * Global   : `g_108502C8`, at 0x108502C8 (disc)
 * Global   : `g_1003B568`, at 0x1003B568 (disc)
 * Global   : `g_1003B508`, at 0x1003B508 (disc)
 * Global   : `_ZTV14class_101367F0`, at 0x101367F0 (disc)
 * Global   : `g_1003B4F0`, at 0x1003B4F0 (disc)
 * Global   : `g_883E48`, at 0x00883E48 (disc)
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
 * of the European disc, 448 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_760D1C`. Sets or clears the current presentation or registers contract data.
 * * `sub_760EC4`. Forwards the event and presentation to the supplied context.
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
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The source file.  Both allocation sites name AKContractContext.cpp.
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

struct Presentation;
struct Context;
struct class_101367F0;
struct Callback;
typedef int Handler(void *, Callback *);

struct Context {
    char pad_0[0x1c];
    Presentation *current;
    class_101367F0 *data;
};

extern "C" {
extern unsigned int g_108502C8;
extern const char g_1003B568[], g_1003B508[], g_1003B4F0[];
extern Handler g_883E48;
class_101367F0 *sub_76F550(Presentation *, unsigned int);
void *sub_62BB58(unsigned int, const char *, int, const char *);
void *sub_6D8F40(void *, int, unsigned int);
void *sub_76F548(Presentation *);
void sub_79BAF0(void *, int, Callback *);
void sub_76F644(Presentation *, class_101367F0 *);
}

struct Callback {
    Handler *handler;
    class_101367F0 *data;
    int limit;

    Callback(class_101367F0 *d) : handler(g_883E48), data(d), limit(0x3fffffff) {}
};

inline void *operator new(unsigned int size, const char *file, int line, const char *function)
{
    return sub_62BB58(size, file, line, function);
}

struct Base {
    virtual void f();
};

struct class_101367F0 : Base {
    Context *owner;
    Presentation *presentation;
    Callback *callback;
    char buffer[4096];

    virtual void f();

    class_101367F0(Context *c, Presentation *p)
        : owner(c), presentation(p)
    {
        sub_6D8F40(buffer, 0, sizeof(buffer));
        callback = new (g_1003B568, 94, g_1003B4F0) Callback(this);
        sub_79BAF0(sub_76F548(presentation), 0, callback);
    }
};

extern "C" void sub_760D1C(Context *context, int event, Presentation *p)
{
    switch (event) {
    case 1: {
        class_101367F0 *data = new (g_1003B568, 269, g_1003B508) class_101367F0(context, p);
        sub_76F644(p, data);
        break;
    }
    case 6:
        context->current = p;
        context->data = sub_76F550(p, g_108502C8);
        break;
    case 7:
        context->current = 0;
        context->data = 0;
        break;
    }
}

extern "C" void sub_760EC4(int event, Presentation *p, Context *context)
{
    sub_760D1C(context, event, p);
}
