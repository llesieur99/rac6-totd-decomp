/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 13 tests: it calls `sub_81A9A8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006F6594
 * Extent   : 0x006F6594 .. 0x006F6798 (516 bytes, 129 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_81A9A8`, at 0x0081A9A8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AB88C (disc), the first of the 13 TOC entries it reads
 * Global   : `g_10846C00`, at 0x10846C00 (disc)
 * Global   : `g_10846C04`, at 0x10846C04 (disc)
 * Global   : `g_10846C08`, at 0x10846C08 (disc)
 * Global   : `g_10846C0C`, at 0x10846C0C (disc)
 * Global   : `g_10846C10`, at 0x10846C10 (disc)
 * Global   : `g_10846C14`, at 0x10846C14 (disc)
 * Global   : `g_10846C18`, at 0x10846C18 (disc)
 * Global   : `g_10846C1C`, at 0x10846C1C (disc)
 * Global   : `g_10846C20`, at 0x10846C20 (disc)
 * Global   : `g_10846C24`, at 0x10846C24 (disc)
 * Global   : `g_10846C28`, at 0x10846C28 (disc)
 * Global   : `g_10846C2C`, at 0x10846C2C (disc)
 * Global   : `g_10846C40`, at 0x10846C40 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 516 bytes at
 *            0x006F6594 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AB88C.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6F6594.c
 *     disc: match: 516 bytes at 0x6F6594, and its TOC entries at 0x8AB88C
 *
 * What the code does
 * ------------------
 * It tests `g_10846C40->f_0 != p1`: when it holds, it tests again;
 * otherwise it calls `sub_81A9A8` and returns `1`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads 13 entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,-0x45D0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes 13 four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_81A9A8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6F6594_s0`, `struct sub_6F6594_s1`,
 *   `struct sub_6F6594_s10`, `struct sub_6F6594_s11`,
 *   `struct sub_6F6594_s12`, `struct sub_6F6594_s13`,
 *   `struct sub_6F6594_s14`, `struct sub_6F6594_s2`,
 *   `struct sub_6F6594_s3`, `struct sub_6F6594_s4`,
 *   `struct sub_6F6594_s5`, `struct sub_6F6594_s6`,
 *   `struct sub_6F6594_s7`, `struct sub_6F6594_s8`,
 *   `struct sub_6F6594_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6F6594` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6F6594_s0;
struct sub_6F6594_s1;
struct sub_6F6594_s10;
struct sub_6F6594_s11;
struct sub_6F6594_s12;
struct sub_6F6594_s13;
struct sub_6F6594_s14;
struct sub_6F6594_s2;
struct sub_6F6594_s3;
struct sub_6F6594_s4;
struct sub_6F6594_s5;
struct sub_6F6594_s6;
struct sub_6F6594_s7;
struct sub_6F6594_s8;
struct sub_6F6594_s9;
struct sub_6F6594_s0 {
    unsigned int f_0;
};
struct sub_6F6594_s1 {
    unsigned int f_0;
};
struct sub_6F6594_s10 {
    unsigned int f_0;
};
struct sub_6F6594_s11 {
    unsigned int f_0;
};
struct sub_6F6594_s12 {
    unsigned int f_0;
};
struct sub_6F6594_s13 {
    char pad_0[0x44];
    float f_44;
    float f_48;
    float f_4c;
    float f_50;
    float f_54;
    float f_58;
    float f_5c;
    float f_60;
    float f_64;
    float f_68;
    float f_6c;
    float f_70;
};
struct sub_6F6594_s14 {
    union {
        float f;
        unsigned int u;
    } f_0;
};
struct sub_6F6594_s2 {
    unsigned int f_0;
};
struct sub_6F6594_s3 {
    unsigned int f_0;
};
struct sub_6F6594_s4 {
    unsigned int f_0;
};
struct sub_6F6594_s5 {
    unsigned int f_0;
};
struct sub_6F6594_s6 {
    unsigned int f_0;
};
struct sub_6F6594_s7 {
    unsigned int f_0;
};
struct sub_6F6594_s8 {
    unsigned int f_0;
};
struct sub_6F6594_s9 {
    unsigned int f_0;
};

extern struct sub_6F6594_s0 g_10846C00[];
extern struct sub_6F6594_s1 g_10846C04[];
extern struct sub_6F6594_s2 g_10846C08[];
extern struct sub_6F6594_s3 g_10846C0C[];
extern struct sub_6F6594_s4 g_10846C10[];
extern struct sub_6F6594_s5 g_10846C14[];
extern struct sub_6F6594_s6 g_10846C18[];
extern struct sub_6F6594_s7 g_10846C1C[];
extern struct sub_6F6594_s8 g_10846C20[];
extern struct sub_6F6594_s9 g_10846C24[];
extern struct sub_6F6594_s10 g_10846C28[];
extern struct sub_6F6594_s11 g_10846C2C[];
extern struct sub_6F6594_s12 g_10846C40[];
extern void sub_81A9A8(unsigned int, char *, int);

int sub_6F6594(struct sub_6F6594_s13 *p0, int p1, struct sub_6F6594_s14 *p2)
{
    if (g_10846C40->f_0 != p1) {
        if (g_10846C2C->f_0 != p1) {
            if (g_10846C28->f_0 != p1) {
                if (g_10846C24->f_0 != p1) {
                    if (g_10846C20->f_0 != p1) {
                        if (g_10846C1C->f_0 != p1) {
                            if (g_10846C18->f_0 != p1) {
                                if (g_10846C14->f_0 != p1) {
                                    if (g_10846C10->f_0 != p1) {
                                        if (g_10846C0C->f_0 != p1) {
                                            if (g_10846C08->f_0 == p1) {
                                                p2->f_0.f = p0->f_68;
                                                return 1;
                                            } else {
                                                if (g_10846C04->f_0 == p1) {
                                                    p2->f_0.f = p0->f_6c;
                                                    return 1;
                                                } else {
                                                    if (g_10846C00->f_0
                                                            == p1) {
                                                        p2->f_0.f = p0->f_70;
                                                        return 1;
                                                    } else {
                                                        return 0;
                                                    }
                                                }
                                            }
                                        } else {
                                            p2->f_0.f = p0->f_64;
                                            return 1;
                                        }
                                    } else {
                                        p2->f_0.f = p0->f_60;
                                        return 1;
                                    }
                                } else {
                                    p2->f_0.f = p0->f_5c;
                                    return 1;
                                }
                            } else {
                                p2->f_0.f = p0->f_58;
                                return 1;
                            }
                        } else {
                            p2->f_0.f = p0->f_54;
                            return 1;
                        }
                    } else {
                        p2->f_0.f = p0->f_50;
                        return 1;
                    }
                } else {
                    p2->f_0.f = p0->f_4c;
                    return 1;
                }
            } else {
                p2->f_0.f = p0->f_48;
                return 1;
            }
        } else {
            p2->f_0.f = p0->f_44;
            return 1;
        }
    } else {
        char *q0 = (char *)p0 + 0x40;
        sub_81A9A8(p2->f_0.u, q0, 0x90);
        return 1;
    }
}
