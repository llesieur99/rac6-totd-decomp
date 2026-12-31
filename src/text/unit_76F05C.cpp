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
 * Symbol   : `sub_76F05C`
 * Address  : 0x0076F05C
 * Extent   : 0x0076F05C .. 0x0076F110 (180 bytes, 45 instructions)
 * Symbol   : `sub_76F110`
 * Address  : 0x0076F110
 * Extent   : 0x0076F110 .. 0x0076F120 (16 bytes, 4 instructions)
 * Callee   : `sub_76D0F0`, at 0x0076D0F0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -mminimal-toc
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
 * of the European disc, 196 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * sub_76F05C appends a word to the vector at offset 0x14, delegating insertion when full.
 * * sub_76F110 reverses the arguments and calls sub_76F05C.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (1 of its 2 functions differs).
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

struct Vector {
    unsigned allocator;
    unsigned *first;
    unsigned *end;
    unsigned *limit;

    unsigned size() const {
        return first == 0 ? 0 : (unsigned)(end - first);
    }

    unsigned capacity() const {
        return first == 0 ? 0 : (unsigned)(limit - first);
    }
};

struct Owner {
    char pad[0x14];
    Vector vector;
};

struct Item {
    unsigned tag;
    unsigned value;
};

struct Iter {
    unsigned *p;
};

void sub_76D0F0(Vector *, Iter, unsigned, const unsigned *);

void sub_76F05C(Owner *owner, const Item *item)
{
    Vector *v = &owner->vector;
    const unsigned *value = &item->value;
    if (v->size() < v->capacity()) {
        unsigned *p = v->end;
        *p = *value;
        v->end = p + 1;
    } else {
        Iter it = { v->end };
        sub_76D0F0(v, it, 1, value);
    }
}

void sub_76F110(const Item *item, Owner *owner)
{
    sub_76F05C(owner, item);
}

}
