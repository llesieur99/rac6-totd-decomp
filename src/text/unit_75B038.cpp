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
 * Symbol   : `sub_75B038`
 * Address  : 0x0075B038
 * Extent   : 0x0075B038 .. 0x0075B16C (308 bytes, 77 instructions)
 * Symbol   : `sub_75BD30`
 * Address  : 0x0075BD30
 * Extent   : 0x0075BD30 .. 0x0075BFAC (636 bytes, 159 instructions)
 * Symbol   : `sub_75BFAC`
 * Address  : 0x0075BFAC
 * Extent   : 0x0075BFAC .. 0x0075BFB0 (4 bytes, 1 instruction)
 * Symbol   : `sub_75BFB0`
 * Address  : 0x0075BFB0
 * Extent   : 0x0075BFB0 .. 0x0075BFB4 (4 bytes, 1 instruction)
 * Callee   : `sub_8140C0`, at 0x008140C0 (disc)
 * Callee   : `sqrtf`, at 0x006CC060 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC118 (disc)
 * Global   : `g_101367B8`, at 0x101367B8 (disc)
 * Global   : `g_101367C8`, at 0x101367C8 (disc)
 * Global   : `g_1003DB00`, at 0x1003DB00 (disc)
 * File TOC : 0x00857D28 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857D28, 0x00857D30, 0x00857D38, 0x00857D3C,
 *            0x00857D44, 0x00857D48 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 952 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * sub_75B038: makes a quaternion of unit length, or the identity when it is
 *   close to zero.
 * sub_75BD30: converts Euler angles with an order word to a quaternion.
 * sub_75BFAC, sub_75BFB0: jump to sub_75BD30.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (4 of its 4 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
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

struct Quat {
    float x;
    float y;
    float z;
    float w;
};

struct EulerAngles {
    float x;
    float y;
    float z;
    int unk_C;
    int unk_10;
    unsigned int order;
};

extern int g_101367B8[4];
extern int g_101367C8[4];
extern float g_1003DB00;

extern "C" float sub_8140C0(float angle, int quadrant);
extern "C" float sqrtf(float);

extern "C" Quat *sub_75B038(Quat *q)
{
    float length = q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;

    if (length < g_1003DB00) {
        q->w = 1.0f;
        q->x = 0.0f;
        q->y = 0.0f;
        q->z = 0.0f;
    } else if (g_1003DB00 < __builtin_fabsf(length - 1.0f)) {
        float scale = 1.0f / __builtin_sqrtf(length);
        q->x *= scale;
        q->y *= scale;
        q->z *= scale;
        q->w *= scale;
    }
    return q;
}

extern "C" Quat *sub_75BD30(Quat *q, const EulerAngles *angles)
{
    float e[3] = { -angles->y, -angles->x, -angles->z };
    unsigned int order = angles->order;
    int frame = order & 1;
    order >>= 1;
    int repeat = order & 1;
    order >>= 1;
    int parity = order & 1;
    order >>= 1;
    int i = g_101367B8[order & 3];
    int j = g_101367C8[(i + parity) & 3];
    int k = g_101367C8[(i + 1 - parity) & 3];
    float a[3];

    if (frame == 1) {
        float t = e[0];
        e[0] = e[2];
        e[2] = t;
    }
    if (parity == 1) {
        e[1] = -e[1];
    }

    float ti = e[0] * 0.5f;
    float tj = e[1] * 0.5f;
    float th = e[2] * 0.5f;
    float ci = sub_8140C0(ti, 1);
    float cj = sub_8140C0(tj, 1);
    float ch = sub_8140C0(th, 1);
    float si = sub_8140C0(ti, 0);
    float sj = sub_8140C0(tj, 0);
    float sh = sub_8140C0(th, 0);
    float cc = ci * ch;
    float cs = ci * sh;
    float sc = si * ch;
    float ss = si * sh;

    if (repeat == 1) {
        a[i] = cj * (cs + sc);
        a[j] = sj * (cc + ss);
        a[k] = sj * (cs - sc);
        q->w = cj * (cc - ss);
    } else {
        a[i] = cj * sc - sj * cs;
        a[j] = cj * ss + sj * cc;
        a[k] = cj * cs - sj * sc;
        q->w = cj * cc + sj * ss;
    }
    if (parity == 1) {
        a[j] = -a[j];
    }
    q->x = a[0];
    q->y = a[1];
    q->z = a[2];
    return sub_75B038(q);
}

extern "C" Quat *sub_75BFAC(Quat *q, const EulerAngles *angles)
{
    return sub_75BD30(q, angles);
}

extern "C" Quat *sub_75BFB0(Quat *q, const EulerAngles *angles)
{
    return sub_75BD30(q, angles);
}
