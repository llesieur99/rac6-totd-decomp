/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Ten functions of one source file: `sub_832980` calls `sub_832970`;
 * `sub_8329C8` calls `sub_832970`; `sub_8329E0` calls `sub_832970`;
 * `sub_8329F8` calls `sub_8329E0`; `sub_832A40` calls `sub_8329E0`;
 * `sub_832A58` calls `sub_8329E0`; `sub_832A70` calls `sub_8329E0`;
 * `sub_832AB8` calls `sub_8329E0`; `sub_832AD0` calls `sub_8329E0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_832970`
 * Address  : 0x00832970
 * Extent   : 0x00832970 .. 0x0083297C (12 bytes, 3 instructions)
 * Symbol   : `sub_832980`
 * Address  : 0x00832980
 * Extent   : 0x00832980 .. 0x008329C8 (72 bytes, 18 instructions)
 * Symbol   : `sub_8329C8`
 * Address  : 0x008329C8
 * Extent   : 0x008329C8 .. 0x008329DC (20 bytes, 5 instructions)
 * Symbol   : `sub_8329E0`
 * Address  : 0x008329E0
 * Extent   : 0x008329E0 .. 0x008329F4 (20 bytes, 5 instructions)
 * Symbol   : `sub_8329F8`
 * Address  : 0x008329F8
 * Extent   : 0x008329F8 .. 0x00832A40 (72 bytes, 18 instructions)
 * Symbol   : `sub_832A40`
 * Address  : 0x00832A40
 * Extent   : 0x00832A40 .. 0x00832A54 (20 bytes, 5 instructions)
 * Symbol   : `sub_832A58`
 * Address  : 0x00832A58
 * Extent   : 0x00832A58 .. 0x00832A6C (20 bytes, 5 instructions)
 * Symbol   : `sub_832A70`
 * Address  : 0x00832A70
 * Extent   : 0x00832A70 .. 0x00832AB8 (72 bytes, 18 instructions)
 * Symbol   : `sub_832AB8`
 * Address  : 0x00832AB8
 * Extent   : 0x00832AB8 .. 0x00832ACC (20 bytes, 5 instructions)
 * Symbol   : `sub_832AD0`
 * Address  : 0x00832AD0
 * Extent   : 0x00832AD0 .. 0x00832AE4 (20 bytes, 5 instructions)
 * Callee   : `sub_5A6678`, at 0x005A6678 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AD490 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101449F8`, at 0x101449F8 (disc)
 * Global   : `g_10144A28`, at 0x10144A28 (disc)
 * Global   : `g_10144A58`, at 0x10144A58 (disc)
 * Global   : `g_10144A88`, at 0x10144A88 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 348 bytes of
 *            the ten functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008AD490.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_832970.c
 *     disc: match: 12 bytes at 0x832970, and its TOC entries at 0x8AD490
 *     disc: match: 72 bytes at 0x832980, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x8329C8, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x8329E0, and its TOC entries at 0x8AD490
 *     disc: match: 72 bytes at 0x8329F8, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x832A40, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x832A58, and its TOC entries at 0x8AD490
 *     disc: match: 72 bytes at 0x832A70, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x832AB8, and its TOC entries at 0x8AD490
 *     disc: match: 20 bytes at 0x832AD0, and its TOC entries at 0x8AD490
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
 * * `sub_832970`.  It writes the address of the global `g_10144A88` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 * * `sub_832980`.  It writes the address of the global `g_10144A58` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_832970` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument. It then calls
 *   `sub_5A6678` and passes it its first argument.
 * * `sub_8329C8`.  It writes the address of the global `g_10144A58` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_832970` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 * * `sub_8329E0`.  It writes the address of the global `g_10144A58` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_832970` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 * * `sub_8329F8`.  It writes the address of the global `g_101449F8` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument. It then calls
 *   `sub_5A6678` and passes it its first argument.
 * * `sub_832A40`.  It writes the address of the global `g_101449F8` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 * * `sub_832A58`.  It writes the address of the global `g_101449F8` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 * * `sub_832A70`.  It writes the address of the global `g_10144A28` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument. It then calls
 *   `sub_5A6678` and passes it its first argument.
 * * `sub_832AB8`.  It writes the address of the global `g_10144A28` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 * * `sub_832AD0`.  It writes the address of the global `g_10144A28` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 *   It calls `sub_8329E0` and passes it six arguments: its first
 *   argument; its second argument; its third argument; its fourth
 *   argument; its fifth argument; and its sixth argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008AD490 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_832970` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C does not let a call hand
 *   more arguments than the definition takes.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern char g_10144A88[];
extern char g_10144A58[];
extern void sub_5A6678(char *);
extern char g_101449F8[];
extern char g_10144A28[];
void sub_832970(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832980(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_8329C8(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_8329E0(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_8329F8(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832A40(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832A58(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832A70(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832AB8(char *p0, int p1, int p2, int p3, int p4, int p5);
void sub_832AD0(char *p0, int p1, int p2, int p3, int p4, int p5);

void sub_832970(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A88;
}

void sub_832980(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A58;
    sub_832970(p0, p1, p2, p3, p4, p5);
    sub_5A6678(p0);
}

void sub_8329C8(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A58;
    sub_832970(p0, p1, p2, p3, p4, p5);
}

void sub_8329E0(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A58;
    sub_832970(p0, p1, p2, p3, p4, p5);
}

void sub_8329F8(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_101449F8;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
    sub_5A6678(p0);
}

void sub_832A40(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_101449F8;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
}

void sub_832A58(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_101449F8;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
}

void sub_832A70(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A28;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
    sub_5A6678(p0);
}

void sub_832AB8(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A28;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
}

void sub_832AD0(char *p0, int p1, int p2, int p3, int p4, int p5)
{
    *(unsigned int *)p0 = g_10144A28;
    sub_8329E0(p0, p1, p2, p3, p4, p5);
}
