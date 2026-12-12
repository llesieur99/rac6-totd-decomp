/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 20 functions of one source file: `sub_4631C8` calls `sub_463190`;
 * `sub_4631F8` calls `sub_463190`; `sub_463220` calls `sub_463190`;
 * `sub_463248` calls `sub_463190`; `sub_4632B0` calls `sub_463190`;
 * `sub_463BB0` calls `sub_463190`; `sub_463BF8` calls `sub_463190`;
 * `sub_463C28` calls `sub_463190`; `sub_463C70` calls `sub_463190`;
 * `sub_463CB8` calls `sub_463190`; `sub_463D00` calls `sub_463190`;
 * `sub_463D48` calls `sub_463190`; `sub_463D90` calls `sub_463190`;
 * `sub_463E28` calls `sub_463190`; `sub_463E70` calls `sub_463190`;
 * `sub_463EC0` calls `sub_463190`; `sub_463F08` calls `sub_463190`;
 * `sub_463F50` calls `sub_463190`; `sub_463F98` calls `sub_463190`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_463190`
 * Address  : 0x00463190
 * Extent   : 0x00463190 .. 0x004631C4 (52 bytes, 13 instructions)
 * Symbol   : `sub_4631C8`
 * Address  : 0x004631C8
 * Extent   : 0x004631C8 .. 0x004631F8 (48 bytes, 12 instructions)
 * Symbol   : `sub_4631F8`
 * Address  : 0x004631F8
 * Extent   : 0x004631F8 .. 0x00463220 (40 bytes, 10 instructions)
 * Symbol   : `sub_463220`
 * Address  : 0x00463220
 * Extent   : 0x00463220 .. 0x00463248 (40 bytes, 10 instructions)
 * Symbol   : `sub_463248`
 * Address  : 0x00463248
 * Extent   : 0x00463248 .. 0x00463270 (40 bytes, 10 instructions)
 * Symbol   : `sub_4632B0`
 * Address  : 0x004632B0
 * Extent   : 0x004632B0 .. 0x004632D4 (36 bytes, 9 instructions)
 * Symbol   : `sub_463BB0`
 * Address  : 0x00463BB0
 * Extent   : 0x00463BB0 .. 0x00463BF8 (72 bytes, 18 instructions)
 * Symbol   : `sub_463BF8`
 * Address  : 0x00463BF8
 * Extent   : 0x00463BF8 .. 0x00463C28 (48 bytes, 12 instructions)
 * Symbol   : `sub_463C28`
 * Address  : 0x00463C28
 * Extent   : 0x00463C28 .. 0x00463C6C (68 bytes, 17 instructions)
 * Symbol   : `sub_463C70`
 * Address  : 0x00463C70
 * Extent   : 0x00463C70 .. 0x00463CB4 (68 bytes, 17 instructions)
 * Symbol   : `sub_463CB8`
 * Address  : 0x00463CB8
 * Extent   : 0x00463CB8 .. 0x00463D00 (72 bytes, 18 instructions)
 * Symbol   : `sub_463D00`
 * Address  : 0x00463D00
 * Extent   : 0x00463D00 .. 0x00463D48 (72 bytes, 18 instructions)
 * Symbol   : `sub_463D48`
 * Address  : 0x00463D48
 * Extent   : 0x00463D48 .. 0x00463D90 (72 bytes, 18 instructions)
 * Symbol   : `sub_463D90`
 * Address  : 0x00463D90
 * Extent   : 0x00463D90 .. 0x00463DDC (76 bytes, 19 instructions)
 * Symbol   : `sub_463E28`
 * Address  : 0x00463E28
 * Extent   : 0x00463E28 .. 0x00463E70 (72 bytes, 18 instructions)
 * Symbol   : `sub_463E70`
 * Address  : 0x00463E70
 * Extent   : 0x00463E70 .. 0x00463EBC (76 bytes, 19 instructions)
 * Symbol   : `sub_463EC0`
 * Address  : 0x00463EC0
 * Extent   : 0x00463EC0 .. 0x00463F08 (72 bytes, 18 instructions)
 * Symbol   : `sub_463F08`
 * Address  : 0x00463F08
 * Extent   : 0x00463F08 .. 0x00463F50 (72 bytes, 18 instructions)
 * Symbol   : `sub_463F50`
 * Address  : 0x00463F50
 * Extent   : 0x00463F50 .. 0x00463F98 (72 bytes, 18 instructions)
 * Symbol   : `sub_463F98`
 * Address  : 0x00463F98
 * Extent   : 0x00463F98 .. 0x00463FE0 (72 bytes, 18 instructions)
 * Callee   : `sub_4663D0`, at 0x004663D0 (disc)
 * Callee   : `sub_4663F8`, at 0x004663F8 (disc)
 * Callee   : `sub_466420`, at 0x00466420 (disc)
 * Callee   : `sub_466448`, at 0x00466448 (disc)
 * Callee   : `sub_466470`, at 0x00466470 (disc)
 * Callee   : `sub_466498`, at 0x00466498 (disc)
 * Callee   : `sub_4664C0`, at 0x004664C0 (disc)
 * Callee   : `sub_4664E8`, at 0x004664E8 (disc)
 * Callee   : `sub_466528`, at 0x00466528 (disc)
 * Callee   : `sub_466540`, at 0x00466540 (disc)
 * Callee   : `sub_466568`, at 0x00466568 (disc)
 * Callee   : `sub_466590`, at 0x00466590 (disc)
 * Callee   : `sub_4665B8`, at 0x004665B8 (disc)
 * Callee   : `sub_467B18`, at 0x00467B18 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5E84 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_103697B8`, at 0x103697B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 1240 bytes of
 *            the 20 functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A5E84.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_463190.c
 *     disc: match: 52 bytes at 0x463190, and its TOC entries at 0x8A5E84
 *     disc: match: 48 bytes at 0x4631C8, and its TOC entries at 0x8A5E84
 *     disc: match: 40 bytes at 0x4631F8, and its TOC entries at 0x8A5E84
 *     disc: match: 40 bytes at 0x463220, and its TOC entries at 0x8A5E84
 *     disc: match: 40 bytes at 0x463248, and its TOC entries at 0x8A5E84
 *     disc: match: 36 bytes at 0x4632B0, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463BB0, and its TOC entries at 0x8A5E84
 *     disc: match: 48 bytes at 0x463BF8, and its TOC entries at 0x8A5E84
 *     disc: match: 68 bytes at 0x463C28, and its TOC entries at 0x8A5E84
 *     disc: match: 68 bytes at 0x463C70, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463CB8, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463D00, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463D48, and its TOC entries at 0x8A5E84
 *     disc: match: 76 bytes at 0x463D90, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463E28, and its TOC entries at 0x8A5E84
 *     disc: match: 76 bytes at 0x463E70, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463EC0, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463F08, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463F50, and its TOC entries at 0x8A5E84
 *     disc: match: 72 bytes at 0x463F98, and its TOC entries at 0x8A5E84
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
 * * `sub_463190`.  It calls `sub_467B18` and passes it two arguments: the
 *   address 0x20 bytes into the address of the global `g_103697B8` and
 *   its first argument. It returns the result of the first call.
 * * `sub_4631C8`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It returns the 32-bit field at 0x4C of
 *   the object the first call returns.
 * * `sub_4631F8`.  It calls `sub_463190` and passes it its first
 *   argument. It returns the 32-bit field at 0x460 of the object pointed
 *   to by the pointer at 0x48 of the object the first call returns.
 * * `sub_463220`.  It calls `sub_463190` and passes it its first
 *   argument. It returns a value computed from the 32-bit field at 0x18
 *   of the object the first call returns.
 * * `sub_463248`.  It calls `sub_463190` and passes it its first
 *   argument. It returns a value computed from the 32-bit field at 0x18
 *   of the object the first call returns.
 * * `sub_4632B0`.  It calls `sub_463190` and passes it its first
 *   argument. It returns the 32-bit field at 0x48 of the object the first
 *   call returns.
 * * `sub_463BB0`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_4663D0` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463BF8`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It returns the 32-bit field at 0x50 of
 *   the object the first call returns.
 * * `sub_463C28`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466528` and passes
 *   it two arguments: the result of the first call and the byte at 0x11
 *   of its first argument.
 * * `sub_463C70`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_4664E8` and passes
 *   it two arguments: the result of the first call and the byte at 0x11
 *   of its first argument.
 * * `sub_463CB8`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_4665B8` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463D00`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466590` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463D48`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466568` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463D90`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466540` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument. It returns the result of the second call.
 * * `sub_463E28`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_4664C0` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463E70`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466498` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument. It returns the result of the second call.
 * * `sub_463EC0`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466470` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463F08`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466448` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463F50`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_466420` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 * * `sub_463F98`.  It calls `sub_463190` and passes it the 32-bit field
 *   at 0x0 of its first argument. It then calls `sub_4663F8` and passes
 *   it three arguments: the result of the first call; the byte at 0x11 of
 *   its first argument; and the 32-bit field at 0xC of its first
 *   argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5E84 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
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

extern char g_103697B8[];
extern char *sub_467B18(unsigned long long, int);
extern void sub_4663D0(char *, unsigned char, unsigned int);
extern void sub_466528(char *, unsigned char);
extern void sub_4664E8(char *, unsigned char);
extern void sub_4665B8(char *, unsigned char, unsigned int);
extern void sub_466590(char *, unsigned char, unsigned int);
extern void sub_466568(char *, unsigned char, unsigned int);
extern char *sub_466540(char *, unsigned char, unsigned int);
extern void sub_4664C0(char *, unsigned char, unsigned int);
extern char *sub_466498(char *, unsigned char, unsigned int);
extern void sub_466470(char *, unsigned char, unsigned int);
extern void sub_466448(char *, unsigned char, unsigned int);
extern void sub_466420(char *, unsigned char, unsigned int);
extern void sub_4663F8(char *, unsigned char, unsigned int);
char *sub_463190(int p0);
unsigned int sub_4631C8(char *p0);
unsigned int sub_4631F8(int p0);
unsigned long long sub_463220(int p0);
unsigned long long sub_463248(int p0);
unsigned int sub_4632B0(int p0);
void sub_463BB0(char *p0);
unsigned int sub_463BF8(char *p0);
void sub_463C28(char *p0);
void sub_463C70(char *p0);
void sub_463CB8(char *p0);
void sub_463D00(char *p0);
void sub_463D48(char *p0);
char *sub_463D90(char *p0);
void sub_463E28(char *p0);
char *sub_463E70(char *p0);
void sub_463EC0(char *p0);
void sub_463F08(char *p0);
void sub_463F50(char *p0);
void sub_463F98(char *p0);

char *sub_463190(int p0)
{
    char *r0 =
        sub_467B18(((unsigned long long)(unsigned int)g_103697B8 + 0x20), p0);
    return r0;
}

unsigned int sub_4631C8(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    return *(const unsigned int *)(r0 + 0x4C);
}

unsigned int sub_4631F8(int p0)
{
    char *r0 = sub_463190(p0);
    char *v0 = *(char *const *)(r0 + 0x48);
    return *(const unsigned int *)(v0 + 0x460);
}

unsigned long long sub_463220(int p0)
{
    char *r0 = sub_463190(p0);
    return ((*(const unsigned int *)(r0 + 0x18) >> 1) & 1);
}

unsigned long long sub_463248(int p0)
{
    char *r0 = sub_463190(p0);
    return (*(const unsigned int *)(r0 + 0x18) & 1);
}

unsigned int sub_4632B0(int p0)
{
    char *r0 = sub_463190(p0);
    return *(const unsigned int *)(r0 + 0x48);
}

void sub_463BB0(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_4663D0(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

unsigned int sub_463BF8(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    return *(const unsigned int *)(r0 + 0x50);
}

void sub_463C28(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466528(r0, *(const unsigned char *)(p0 + 0x11));
}

void sub_463C70(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_4664E8(r0, *(const unsigned char *)(p0 + 0x11));
}

void sub_463CB8(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_4665B8(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

void sub_463D00(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466590(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

void sub_463D48(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466568(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

char *sub_463D90(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    char *r1 =
        sub_466540(r0,
                   *(const unsigned char *)(p0 + 0x11),
                   *(const unsigned int *)(p0 + 0xC));
    return r1;
}

void sub_463E28(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_4664C0(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

char *sub_463E70(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    char *r1 =
        sub_466498(r0,
                   *(const unsigned char *)(p0 + 0x11),
                   *(const unsigned int *)(p0 + 0xC));
    return r1;
}

void sub_463EC0(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466470(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

void sub_463F08(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466448(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

void sub_463F50(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_466420(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}

void sub_463F98(char *p0)
{
    char *r0 = sub_463190((int)*(const unsigned int *)p0);
    sub_4663F8(r0,
               *(const unsigned char *)(p0 + 0x11),
               *(const unsigned int *)(p0 + 0xC));
}
