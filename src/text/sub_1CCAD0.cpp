/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1CCAD0`
 * Address  : 0x001CCAD0 (disc)
 * Extent   : 0x001CCAD0 .. 0x001CCB88 (184 bytes, 46 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_13E00`, at 0x00013E00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1CCAD0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Actor;

struct ActorTable {
    char pad_0[0x2C];
    void (*show)(Actor *);
    void (*hide)(Actor *);
};

struct Actor {
    const ActorTable *table;
};

struct Node {
    char pad_0[0x40];
    Actor *actor;
};

struct Owner {
    char pad_0[0x5D0];
    int target;
};

extern "C" Node *sub_12830(unsigned int);
extern "C" bool sub_13E00(Actor *, int);

extern "C" void sub_1CCAD0(Owner *owner, int on)
{
    if (owner->target == -1)
        return;
    Node *node = sub_12830(owner->target);
    if (!node)
        return;
    Actor *actor = node->actor;
    if (!actor)
        return;
    if (!sub_13E00(actor, 1617))
        return;
    if (on)
        actor->table->show(actor);
    else
        actor->table->hide(actor);
}
