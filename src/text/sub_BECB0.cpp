/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Asks the object, through its table, whether to stop; calls the entry at
 * 0x1C of the object `sub_10550` returns when it does not.  The last word of
 * the extent is the `nop` the assembler pads the section with; the next
 * function starts at 0x000BEDE0.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BECB0`
 * Address  : 0x000BECB0
 * Extent   : 0x000BECB0 .. 0x000BEDB0 (256 bytes, 64 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BECB0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct target;
struct object;

struct target_table {
    char pad_0[0x1C];
    void (*f_1c)(struct target *);
};

struct target {
    const struct target_table *table;
};

struct object_table {
    char pad_0[0x50];
    bool (*f_50)(struct object *);
    char pad_54[0x14];
    bool (*f_68)(struct object *);
};

struct object {
    const struct object_table *table;
    char pad_4[0x50];
    int f_54;
    char pad_58[0x5C];
    unsigned int flags;
};

extern "C" struct target *sub_10550(int *);

extern "C" void sub_BECB0(struct object *self)
{
    bool a = (self->flags & 8) && self->table->f_68(self);
    if (a) return;
    bool b = (self->flags & 1) && self->table->f_50(self);
    if (b) return;
    struct target *target = sub_10550(&self->f_54);
    target->table->f_1c(target);
}
