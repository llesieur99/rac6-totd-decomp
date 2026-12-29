/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and 13 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x000BBB78
 * Extent   : 0x000BBB78 .. 0x000BBD40 (456 bytes, 114 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008900E8, 0x008900EC (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_BBB78.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

typedef unsigned long long Handle;

struct Node {
    char pad0[64];
    void *type;
    char pad44[4];
    Handle handle;
    char pad50[8];
    unsigned next;
    char pad5C[8];
    unsigned key;
    char pad68[280];
};

struct Pool {
    struct Node *nodes;
    char pad4[12];
    unsigned limit;
};

struct Result { Handle first, second, third; };

extern struct Pool g_1064FC80;
extern Handle g_10650288;
extern unsigned char sub_13C10(void *, int);

static inline struct Node *lookup(struct Pool *pool, unsigned key)
{
    unsigned index = key & 0xFFFF;
    if (index > pool->limit)
        return 0;
    struct Node *n = &pool->nodes[index];
    int mask = (int)((n->key - key) | (key - n->key)) >> 31;
    return (struct Node *)((unsigned)n & ~mask);
}

static inline int is_type(struct Node *n, int id)
{
    if (!n->type)
        return 0;
    return sub_13C10(n->type, id) != 0;
}

void sub_BBB78(struct Result *out, struct Node *n, int follow)
{
    out->second = g_10650288;
    out->third = g_10650288;
    out->first = g_10650288;
    if (follow) {
        struct Pool *pool = &g_1064FC80;
        struct Node *cur = n;
        while (cur) {
            if (is_type(cur, 166))
                out->third = cur->handle;
            else if (is_type(cur, 131))
                out->second = cur->handle;
            else if (is_type(cur, 233) || is_type(cur, 185)) {
                out->first = cur->handle;
                break;
            } else
                out->first = cur->handle;
            cur = lookup(pool, cur->next);
        }
    } else if (n) {
        out->first = n->handle;
    }
}
