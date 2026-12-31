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
 * Symbol   : `sub_76D58C`
 * Address  : 0x0076D58C
 * Extent   : 0x0076D58C .. 0x0076D610 (132 bytes, 33 instructions)
 * Symbol   : `sub_76D610`
 * Address  : 0x0076D610
 * Extent   : 0x0076D610 .. 0x0076D620 (16 bytes, 4 instructions)
 * Callee   : `sub_81B148`, at 0x0081B148 (disc)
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
 * of the European disc, 148 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_76D58C`.  Finds the first element matching `key->value` in the range
 *   at offset 0x14, shifts the tail down with `sub_81B148`, and decrements end.
 * * `sub_76D610`.  Forwards to `sub_76D58C` with swapped arguments.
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

extern "C" void *sub_81B148(void *dst, const void *src, unsigned int n);

struct Range {
    unsigned int unused;
    unsigned int *begin;
    unsigned int *end;
};

struct Owner {
    char pad[0x14];
    Range range;
};

struct Key {
    unsigned int unused;
    unsigned int value;
};

static inline unsigned int *find_val(unsigned int *first, unsigned int *last, unsigned int val)
{
    for (; first != last; ++first) {
        if (*first == val) {
            break;
        }
    }
    return first;
}

extern "C" void sub_76D58C(Owner *owner, Key *key)
{
    Range *r = &owner->range;
    unsigned int *p = find_val(r->begin, r->end, key->value);
    if (p != r->end) {
        unsigned int *next = p + 1;
        unsigned int bytes = (char *)r->end - (char *)next;
        sub_81B148(p, next, bytes / sizeof(*p) * sizeof(*p));
        --r->end;
    }
}

extern "C" void sub_76D610(Key *key, Owner *owner)
{
    sub_76D58C(owner, key);
}
