/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 22 functions of one source file: routines of the file and the functions
 * that call them.  `sub_782B28`, which 21 of them call.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_782B28`
 * Address  : 0x00782B28
 * Extent   : 0x00782B28 .. 0x00782BA4 (124 bytes, 31 instructions)
 * Symbol   : `sub_782CC0`
 * Address  : 0x00782CC0
 * Extent   : 0x00782CC0 .. 0x00782D30 (112 bytes, 28 instructions)
 * Symbol   : `sub_782D30`
 * Address  : 0x00782D30
 * Extent   : 0x00782D30 .. 0x00782DB8 (136 bytes, 34 instructions)
 * Symbol   : `sub_782DB8`
 * Address  : 0x00782DB8
 * Extent   : 0x00782DB8 .. 0x00782E28 (112 bytes, 28 instructions)
 * Symbol   : `sub_782E28`
 * Address  : 0x00782E28
 * Extent   : 0x00782E28 .. 0x00782EB0 (136 bytes, 34 instructions)
 * Symbol   : `sub_782EB0`
 * Address  : 0x00782EB0
 * Extent   : 0x00782EB0 .. 0x00782F20 (112 bytes, 28 instructions)
 * Symbol   : `sub_782F20`
 * Address  : 0x00782F20
 * Extent   : 0x00782F20 .. 0x00782FA8 (136 bytes, 34 instructions)
 * Symbol   : `sub_782FA8`
 * Address  : 0x00782FA8
 * Extent   : 0x00782FA8 .. 0x00783018 (112 bytes, 28 instructions)
 * Symbol   : `sub_783018`
 * Address  : 0x00783018
 * Extent   : 0x00783018 .. 0x007830A0 (136 bytes, 34 instructions)
 * Symbol   : `sub_7830A0`
 * Address  : 0x007830A0
 * Extent   : 0x007830A0 .. 0x00783110 (112 bytes, 28 instructions)
 * Symbol   : `sub_783110`
 * Address  : 0x00783110
 * Extent   : 0x00783110 .. 0x00783198 (136 bytes, 34 instructions)
 * Symbol   : `sub_783198`
 * Address  : 0x00783198
 * Extent   : 0x00783198 .. 0x00783208 (112 bytes, 28 instructions)
 * Symbol   : `sub_783208`
 * Address  : 0x00783208
 * Extent   : 0x00783208 .. 0x00783290 (136 bytes, 34 instructions)
 * Symbol   : `sub_783290`
 * Address  : 0x00783290
 * Extent   : 0x00783290 .. 0x00783300 (112 bytes, 28 instructions)
 * Symbol   : `sub_783300`
 * Address  : 0x00783300
 * Extent   : 0x00783300 .. 0x00783388 (136 bytes, 34 instructions)
 * Symbol   : `sub_783388`
 * Address  : 0x00783388
 * Extent   : 0x00783388 .. 0x007833F8 (112 bytes, 28 instructions)
 * Symbol   : `sub_7833F8`
 * Address  : 0x007833F8
 * Extent   : 0x007833F8 .. 0x00783480 (136 bytes, 34 instructions)
 * Symbol   : `sub_783480`
 * Address  : 0x00783480
 * Extent   : 0x00783480 .. 0x007834F0 (112 bytes, 28 instructions)
 * Symbol   : `sub_7834F0`
 * Address  : 0x007834F0
 * Extent   : 0x007834F0 .. 0x00783578 (136 bytes, 34 instructions)
 * Symbol   : `sub_783578`
 * Address  : 0x00783578
 * Extent   : 0x00783578 .. 0x007835E8 (112 bytes, 28 instructions)
 * Symbol   : `sub_7835E8`
 * Address  : 0x007835E8
 * Extent   : 0x007835E8 .. 0x00783670 (136 bytes, 34 instructions)
 * Symbol   : `sub_783670`
 * Address  : 0x00783670
 * Extent   : 0x00783670 .. 0x0078370C (156 bytes, 39 instructions)
 * Callee   : `sub_761C98`, at 0x00761C98 (disc)
 * Callee   : `sub_776D68`, at 0x00776D68 (disc)
 * Callee   : `sub_777960`, at 0x00777960 (disc)
 * Callee   : `sub_779048`, at 0x00779048 (disc)
 * Callee   : `sub_7793A4`, at 0x007793A4 (disc)
 * Callee   : `sub_779700`, at 0x00779700 (disc)
 * Callee   : `sub_779A54`, at 0x00779A54 (disc)
 * Callee   : `sub_779DA0`, at 0x00779DA0 (disc)
 * Callee   : `sub_77A0EC`, at 0x0077A0EC (disc)
 * Callee   : `sub_77A438`, at 0x0077A438 (disc)
 * Callee   : `sub_77A77C`, at 0x0077A77C (disc)
 * Callee   : `sub_77AAB0`, at 0x0077AAB0 (disc)
 * Callee   : `sub_77B704`, at 0x0077B704 (disc)
 * Callee   : `sub_77BA6C`, at 0x0077BA6C (disc)
 * Callee   : `sub_77BDD4`, at 0x0077BDD4 (disc)
 * Callee   : `sub_77C13C`, at 0x0077C13C (disc)
 * Callee   : `sub_77C4A4`, at 0x0077C4A4 (disc)
 * Callee   : `sub_77C80C`, at 0x0077C80C (disc)
 * Callee   : `sub_77CB74`, at 0x0077CB74 (disc)
 * Callee   : `sub_77CEDC`, at 0x0077CEDC (disc)
 * Callee   : `sub_77D244`, at 0x0077D244 (disc)
 * Callee   : `sub_77DAD4`, at 0x0077DAD4 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 2760 bytes of
 *            the 22 functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_782B28.c
 *     disc: match: 124 bytes at 0x782B28
 *     disc: match: 112 bytes at 0x782CC0
 *
 * and a line like these for each of the others.
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_782B28`.  It tests `!(p1 & 0x80000000)`: when it holds, it
 *   returns `p1`. It runs a round `v0->f_c.f_c` times: each round, it
 *   tests again. It returns an `unsigned int`.
 * * `sub_782CC0`.  It calls `sub_782B28` and `sub_77AAB0` and
 *   `sub_761C98`.
 * * `sub_782D30`.  It calls `sub_782B28` and `sub_77B704` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_782DB8`.  It calls `sub_782B28` and `sub_779048` and
 *   `sub_761C98`.
 * * `sub_782E28`.  It calls `sub_782B28` and `sub_77BA6C` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_782EB0`.  It calls `sub_782B28` and `sub_7793A4` and
 *   `sub_761C98`.
 * * `sub_782F20`.  It calls `sub_782B28` and `sub_77BDD4` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_782FA8`.  It calls `sub_782B28` and `sub_779700` and
 *   `sub_761C98`.
 * * `sub_783018`.  It calls `sub_782B28` and `sub_77C13C` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_7830A0`.  It calls `sub_782B28` and `sub_779A54` and
 *   `sub_761C98`.
 * * `sub_783110`.  It calls `sub_782B28` and `sub_77C4A4` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783198`.  It calls `sub_782B28` and `sub_779DA0` and
 *   `sub_761C98`.
 * * `sub_783208`.  It calls `sub_782B28` and `sub_77C80C` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783290`.  It calls `sub_782B28` and `sub_77A0EC` and
 *   `sub_761C98`.
 * * `sub_783300`.  It calls `sub_782B28` and `sub_77CB74` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783388`.  It calls `sub_782B28` and `sub_77A438` and
 *   `sub_761C98`.
 * * `sub_7833F8`.  It calls `sub_782B28` and `sub_77CEDC` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783480`.  It calls `sub_782B28` and `sub_77A77C` and
 *   `sub_761C98`.
 * * `sub_7834F0`.  It calls `sub_782B28` and `sub_77D244` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783578`.  It calls `sub_782B28` and `sub_776D68` and
 *   `sub_761C98`.
 * * `sub_7835E8`.  It calls `sub_782B28` and `sub_777960` and
 *   `sub_761C98` and returns `r1`. It returns an `unsigned long long`.
 * * `sub_783670`.  It calls `sub_782B28` and `sub_77DAD4`. It tests
 *   `r2 != 0`: when it holds, it calls `sub_761C98`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; each of its functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_782B28_s1;
struct sub_782B28_s0;
struct sub_782CC0_s0;
struct sub_782D30_s0;
struct sub_782DB8_s0;
struct sub_782E28_s0;
struct sub_782EB0_s0;
struct sub_782F20_s0;
struct sub_782FA8_s0;
struct sub_783018_s0;
struct sub_7830A0_s0;
struct sub_783110_s0;
struct sub_783198_s0;
struct sub_783208_s0;
struct sub_783290_s0;
struct sub_783300_s0;
struct sub_783388_s0;
struct sub_7833F8_s0;
struct sub_783480_s0;
struct sub_7834F0_s0;
struct sub_783578_s0;
struct sub_7835E8_s0;
extern void sub_761C98(unsigned int, char *, void *);
extern char *sub_77DAD4(char *, unsigned int *, void *, char *);
unsigned int sub_782B28(struct sub_782B28_s0 **p0, unsigned int p1);
void sub_782CC0(struct sub_782CC0_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_782D30(struct sub_782D30_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_782DB8(struct sub_782DB8_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_782E28(struct sub_782E28_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_782EB0(struct sub_782EB0_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_782F20(struct sub_782F20_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_782FA8(struct sub_782FA8_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_783018(struct sub_783018_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_7830A0(struct sub_7830A0_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_783110(struct sub_783110_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783198(struct sub_783198_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_783208(struct sub_783208_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783290(struct sub_783290_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_783300(struct sub_783300_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783388(struct sub_783388_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_7833F8(struct sub_7833F8_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783480(struct sub_783480_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_7834F0(struct sub_7834F0_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783578(struct sub_783578_s0 *p0, unsigned int p1, int p2);
unsigned long long sub_7835E8(struct sub_7835E8_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3);
void sub_783670(char *p0, unsigned int p1, unsigned int p2, char *p3);

struct sub_782B28_s1 {
    char pad_0[0xC];
    unsigned int f_c;
    char pad_10[0x240];
    unsigned int f_250[64];
    unsigned char f_350[64];
};
struct sub_782B28_s0 {
    char pad_0[0xC];
    struct sub_782B28_s1 f_c;
};

unsigned int sub_782B28(struct sub_782B28_s0 **p0, unsigned int p1)
{
    if (!(p1 & 0x80000000)) {
        return p1;
    }
    struct sub_782B28_s0 *v0 = *p0;
    for (unsigned int i0 = 0; i0 < v0->f_c.f_c; i0++) {
        if (v0->f_c.f_250[i0] == p1) {
            p1 = v0->f_c.f_350[i0];
            break;
        }
    }
    return p1;
}

struct sub_782CC0_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_77AAB0(char *, unsigned int, int, int);

void sub_782CC0(struct sub_782CC0_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_77AAB0(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_782D30_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77B704(char *, unsigned int, int, int, int);

unsigned long long sub_782D30(struct sub_782D30_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77B704(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_782DB8_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_779048(char *, unsigned int, int, int);

void sub_782DB8(struct sub_782DB8_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_779048(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_782E28_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77BA6C(char *, unsigned int, int, int, int);

unsigned long long sub_782E28(struct sub_782E28_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77BA6C(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_782EB0_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_7793A4(char *, unsigned int, int, int);

void sub_782EB0(struct sub_782EB0_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_7793A4(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_782F20_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77BDD4(char *, unsigned int, int, int, int);

unsigned long long sub_782F20(struct sub_782F20_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77BDD4(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_782FA8_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_779700(char *, unsigned int, int, int);

void sub_782FA8(struct sub_782FA8_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_779700(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_783018_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77C13C(char *, unsigned int, int, int, int);

unsigned long long sub_783018(struct sub_783018_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77C13C(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_7830A0_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_779A54(char *, unsigned int, int, int);

void sub_7830A0(struct sub_7830A0_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_779A54(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_783110_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77C4A4(char *, unsigned int, int, int, int);

unsigned long long sub_783110(struct sub_783110_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77C4A4(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_783198_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_779DA0(char *, unsigned int, int, int);

void sub_783198(struct sub_783198_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_779DA0(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_783208_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77C80C(char *, unsigned int, int, int, int);

unsigned long long sub_783208(struct sub_783208_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77C80C(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_783290_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_77A0EC(char *, unsigned int, int, int);

void sub_783290(struct sub_783290_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_77A0EC(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_783300_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77CB74(char *, unsigned int, int, int, int);

unsigned long long sub_783300(struct sub_783300_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77CB74(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_783388_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_77A438(char *, unsigned int, int, int);

void sub_783388(struct sub_783388_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_77A438(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_7833F8_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77CEDC(char *, unsigned int, int, int, int);

unsigned long long sub_7833F8(struct sub_7833F8_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77CEDC(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_783480_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_77A77C(char *, unsigned int, int, int);

void sub_783480(struct sub_783480_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_77A77C(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_7834F0_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_77D244(char *, unsigned int, int, int, int);

unsigned long long sub_7834F0(struct sub_7834F0_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_77D244(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

struct sub_783578_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_776D68(char *, unsigned int, int, int);

void sub_783578(struct sub_783578_s0 *p0, unsigned int p1, int p2)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    sub_776D68(q0, r0, p2, 1);
    sub_761C98(p0->f_c, p0, &l0);
}

struct sub_7835E8_s0 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern unsigned long long sub_777960(char *, unsigned int, int, int, int);

unsigned long long sub_7835E8(struct sub_7835E8_s0 *p0,
                              unsigned int p1,
                              int p2,
                              int p3)
{
    unsigned int l0;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    char *q0 = (char *)p0 + 0x18;
    unsigned long long r1 = sub_777960(q0, r0, p2, p3, 1);
    sub_761C98(p0->f_c, p0, &l0);
    return r1;
}

void sub_783670(char *p0, unsigned int p1, unsigned int p2, char *p3)
{
    unsigned int l0;
    unsigned int l1;
    unsigned int r0 = sub_782B28((struct sub_782B28_s0 **)p0, p1);
    l0 = r0;
    unsigned int r1 = sub_782B28((struct sub_782B28_s0 **)p0, p2);
    l1 = r1;
    char *q0 = p0 + 0x18;
    char *q1 = p3 + 0x18;
    char *r2 = sub_77DAD4(q1, &l1, &l0, q0);
    if (r2 != 0) {
        sub_761C98(*(const unsigned int *)(p0 + 0xC), p0, &l0);
    }
}
