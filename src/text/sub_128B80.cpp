/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_128B80`
 * Address  : 0x00128B80 (disc)
 * Extent   : 0x00128B80 .. 0x00128C58 (216 bytes, 54 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_128B80.cpp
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

struct Table { char pad[88]; int (*get)(void *,int); };
struct Owner { struct Table *table; };
extern "C" unsigned char sub_11190(void *);
extern "C" unsigned char sub_BEE48(void *,int,int);
struct State { char pad[16]; struct Owner *owner; char gap[20516]; int mode; };

static inline int call(struct State *s,int code)
{
    int id=s->owner->table->get(s->owner,code);
    return sub_BEE48(s->owner,id,1);
}
extern "C" int sub_128B80(struct State *s)
{
    if(s->mode==7) {
        char *p=(char *)s->owner+600;
        if(p && sub_11190(p)) return call(s,8);
        return call(s,7);
    }
    return 0;
}
