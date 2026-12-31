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
 * Symbol   : `sub_81C818`
 * Address  : 0x0081C818
 * Extent   : 0x0081C818 .. 0x0081C9B8 (416 bytes, 104 instructions)
 * Symbol   : `sub_81C9B8`
 * Address  : 0x0081C9B8
 * Extent   : 0x0081C9B8 .. 0x0081CB08 (336 bytes, 84 instructions)
 * Symbol   : `sub_81CB08`
 * Address  : 0x0081CB08
 * Extent   : 0x0081CB08 .. 0x0081CCE0 (472 bytes, 118 instructions)
 * Symbol   : `sub_81CCE0`
 * Address  : 0x0081CCE0
 * Extent   : 0x0081CCE0 .. 0x0081CE40 (352 bytes, 88 instructions)
 * Symbol   : `sub_81CE40`
 * Address  : 0x0081CE40
 * Extent   : 0x0081CE40 .. 0x0081CF40 (256 bytes, 64 instructions)
 * Symbol   : `sub_81CF40`
 * Address  : 0x0081CF40
 * Extent   : 0x0081CF40 .. 0x0081D538 (1528 bytes, 382 instructions)
 * Symbol   : `sub_81D538`
 * Address  : 0x0081D538
 * Extent   : 0x0081D538 .. 0x0081D548 (16 bytes, 4 instructions)
 * Callee   : `sub_81A9A8`, at 0x0081A9A8 (disc)
 * Callee   : `sub_81B148`, at 0x0081B148 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 3376 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_81C818` rotates three elements.
 * * `sub_81C9B8` swaps two elements.
 * * `sub_81CB08` restores a heap.
 * * `sub_81CCE0` orders three elements.
 * * `sub_81CE40` moves the last element of a run to its front.
 * * `sub_81CF40` sorts: quicksort, heapsort past its depth, insertion.
 * * `sub_81D538` is the entry, with the depth set to the count.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_81C818` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The extent.  The last 4 bytes of `sub_81CB08` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The extent.  The last 4 bytes of `sub_81CF40` are a `nop` the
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

typedef int (*compare_t)(const void *, const void *);

extern void *sub_81A9A8(void *, const void *, unsigned int);
extern void *sub_81B148(void *, const void *, unsigned int);

void sub_81C818(char *a, char *b, char *c, unsigned int size)
{
    char buf[256];

    if (size < 64) {
        unsigned int i;

        for (i = 0; i < size; i++) {
            char t = a[i];

            a[i] = c[i];
            c[i] = b[i];
            b[i] = t;
        }
    } else {
        unsigned int n = size;

        while (n != 0) {
            unsigned int m = n > 256 ? 256 : n;

            sub_81A9A8(buf, a, m);
            sub_81A9A8(a, c, m);
            sub_81A9A8(c, b, m);
            sub_81A9A8(b, buf, m);
            n -= m;
            a += m;
            b += m;
            c += m;
        }
    }
}

void sub_81C9B8(char *a, char *b, unsigned int size)
{
    char buf[256];

    if (size < 64) {
        unsigned int i;

        for (i = 0; i < size; i++) {
            char t = a[i];

            a[i] = b[i];
            b[i] = t;
        }
    } else {
        unsigned int n = size;

        while (n != 0) {
            unsigned int m = n > 256 ? 256 : n;

            sub_81A9A8(buf, a, m);
            sub_81A9A8(a, b, m);
            sub_81A9A8(b, buf, m);
            n -= m;
            a += m;
            b += m;
        }
    }
}

void sub_81CB08(char *base, unsigned int hole, unsigned int bottom,
                unsigned int size, compare_t cmp)
{
    unsigned int top = hole;
    unsigned int i = 2 * hole + 2;
    char *h = base + hole * size;
    char *p;

    for (p = base + i * size; i <= bottom; i = 2 * i + 2, p = base + i * size) {
        if (i == bottom || cmp(p, p - size) < 0) {
            --i;
            p -= size;
        }
        sub_81C9B8(h, p, size);
        h = p;
        hole = i;
    }
    while (top < hole) {
        i = (hole - 1) / 2;
        p = base + i * size;
        if (cmp(h, p) <= 0)
            break;
        sub_81C9B8(p, h, size);
        h = p;
        hole = i;
    }
}

void sub_81CCE0(char *a, char *b, char *c, unsigned int size, compare_t cmp)
{
    if (cmp(b, a) < 0)
        sub_81C9B8(a, b, size);
    if (cmp(c, b) < 0)
        sub_81C9B8(b, c, size);
    if (cmp(b, a) < 0)
        sub_81C9B8(a, b, size);
}

void sub_81CE40(char *first, char *mid, unsigned int size)
{
    char buf[256];
    unsigned int n;
    unsigned int len = mid - first + size;

    for (n = size; n != 0; ) {
        unsigned int m = n > 256 ? 256 : n;

        sub_81A9A8(buf, mid + (size - m), m);
        sub_81B148(first + m, first, len - m);
        sub_81A9A8(first, buf, m);
        n -= m;
    }
}

void sub_81CF40(char *base, unsigned int n, unsigned int ideal,
                unsigned int size, compare_t cmp)
{
    while (ideal != 0 && n > 32) {
        char *last = base + n * size;
        char *mid = base + (n / 2) * size;
        char *e = last - size;
        char *plast = mid + size;
        char *pfirst;
        char *gfirst;
        char *glast;
        unsigned int n1;

        if ((unsigned int)(e - base) > 40 * size) {
            unsigned int step = ((unsigned int)(e - base) / size / 8 + 1) * size;

            sub_81CCE0(base, base + step, base + 2 * step, size, cmp);
            sub_81CCE0(mid - step, mid, mid + step, size, cmp);
            sub_81CCE0(e - 2 * step, e - step, e, size, cmp);
            sub_81CCE0(base + step, mid, e - step, size, cmp);
        } else {
            sub_81CCE0(base, mid, e, size, cmp);
        }

        pfirst = mid;
        while (base < pfirst && cmp(pfirst - size, pfirst) == 0)
            pfirst -= size;
        while (plast < last && cmp(plast, pfirst) == 0)
            plast += size;
        gfirst = plast;
        glast = pfirst;

        for (;;) {
            for (; gfirst < last; gfirst += size) {
                int c = cmp(pfirst, gfirst);

                if (c < 0)
                    continue;
                if (c != 0)
                    break;
                sub_81C9B8(plast, gfirst, size);
                plast += size;
            }
            for (; base < glast; glast -= size) {
                int c = cmp(glast - size, pfirst);

                if (c < 0)
                    continue;
                if (c != 0)
                    break;
                pfirst -= size;
                sub_81C9B8(pfirst, glast - size, size);
            }
            if (glast == base) {
                if (gfirst == last)
                    break;
                if (plast != gfirst)
                    sub_81C818(gfirst, pfirst, plast, size);
                else
                    sub_81C9B8(plast, pfirst, size);
                gfirst += size;
                pfirst += size;
                plast += size;
            } else if (gfirst == last) {
                glast -= size;
                pfirst -= size;
                plast -= size;
                if (glast != pfirst)
                    sub_81C818(glast, plast, pfirst, size);
                else
                    sub_81C9B8(pfirst, plast, size);
            } else {
                glast -= size;
                sub_81C9B8(gfirst, glast, size);
                gfirst += size;
            }
        }

        ideal = ideal / 2 + ideal / 4;
        n1 = (unsigned int)(pfirst - base) / size;
        n = (unsigned int)(last - plast) / size;
        if (n1 <= n) {
            sub_81CF40(base, n1, ideal, size, cmp);
            base = plast;
        } else {
            sub_81CF40(plast, n, ideal, size, cmp);
            n = n1;
        }
    }

    if (n > 32) {
        unsigned int i;
        char *end;

        for (i = n / 2; i != 0; ) {
            --i;
            sub_81CB08(base, i, n, size, cmp);
        }
        for (end = base + n * size; n > 1; --n) {
            end -= size;
            sub_81C9B8(base, end, size);
            sub_81CB08(base, 0, n - 1, size, cmp);
        }
    } else if (n > 1) {
        char *p = base;

        while (--n != 0) {
            p += size;
            if (cmp(p, base) < 0) {
                sub_81CE40(base, p, size);
            } else {
                char *q = p;
                char *r = p;

                while (cmp(p, q -= size) < 0)
                    r = q;
                if (r != p)
                    sub_81CE40(r, p, size);
            }
        }
    }
}

void sub_81D538(char *base, unsigned int n, unsigned int size, compare_t cmp)
{
    sub_81CF40(base, n, n, size, cmp);
}
