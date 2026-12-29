/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_211FE0`
 * Address  : 0x00211FE0 (disc)
 * Extent   : 0x00211FE0 .. 0x00212014 (52 bytes, 13 instructions)
 * Symbol   : `sub_2130E0`
 * Address  : 0x002130E0 (disc)
 * Extent   : 0x002130E0 .. 0x00213228 (328 bytes, 82 instructions)
 * Callee   : `sub_108C0`, at 0x000108C0 (disc)
 * Callee   : `sub_12B30`, at 0x00012B30 (disc)
 * Callee   : `sub_12F70`, at 0x00012F70 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Global   : `g_100292C4`, at 0x100292C4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008968CC, 0x008968D0, 0x008968DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections -fno-strict-aliasing
 *
 * `sub_2130E0` was matched on the European disc, BCES00052 v01.00, and has
 * the disc's address here.  `sub_211FE0` matched the disc in a file of its
 * own; the two were matched together on the European disc, and the gate
 * has not been run on this file on the US disc.
 * The types of `sub_211FE0` are those its caller shows: it takes a node and
 * gives the body whose velocity the caller reads.
 * The names, the types and the layouts are inferences.
 */

struct __attribute__((aligned(16))) Vec { float x,y,z,w; };
struct Node { char pad[200]; void *object; };
struct Action { char pad[224]; Vec delta; char gap[16]; Node *node; };
struct Body { char pad[80]; Vec velocity; };

extern "C" {
extern char *sub_108C0(Node *);
extern Body *sub_12F70(void *);
}

extern "C" Body *sub_211FE0(Node *p0)
{
    char *r0 = sub_108C0(p0);
    Body *r1 = sub_12F70(r0);
    return r1;
}

extern const int g_100292C4,g_100292B4;
extern "C" int sub_12B30(unsigned long long);
static inline bool is_group(Action *s,int id)
{
    void *obj=s->node->object;
    if(obj) return sub_12B30((unsigned)obj)==id;
    return id==g_100292B4;
}
static inline Vec zero() { Vec v; v.x=0; v.y=0; v.z=0; v.w=0; return v; }
extern "C" {
Vec sub_2130E0(Action *s)
{
    Vec v=zero();
    if(s->node) {
        if(is_group(s,g_100292C4)) v=sub_211FE0(s->node)->velocity;
        else v=s->delta;
        v.x*=5; v.y*=5; v.z*=5; v.w*=5;
    }
    return v;
}
}
