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
 * Symbol   : `sub_5D5638`
 * Address  : 0x005D5638
 * Extent   : 0x005D5638 .. 0x005D58A4 (620 bytes, 155 instructions)
 * Symbol   : `sub_5D58A8`
 * Address  : 0x005D58A8
 * Extent   : 0x005D58A8 .. 0x005D58AC (4 bytes, 1 instruction)
 * Callee   : `memcpy`, at 0x0081A9A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 624 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_5D5638`.  Copies nine variable-length arrays from a source struct
 *   into a sequential output buffer (rounding each byte size up to a
 *   4-byte boundary), advances the buffer cursor, and converts each
 *   member pointer into a relative offset from its own field address.
 * * `sub_5D58A8`.  Tail-calls `sub_5D5638`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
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

struct sub_5D5638_s;

extern "C" {
void *memcpy(void *dst, const void *src, unsigned int n);
void sub_5D5638(int p0, struct sub_5D5638_s *p1, unsigned char **p2);
void sub_5D58A8(int p0, struct sub_5D5638_s *p1, unsigned char **p2);
}

struct sub_5D5638_s {
    unsigned int f_00;
    unsigned char *f_04;
    unsigned char pad_08[0x10];
    unsigned char f_18;
    unsigned char pad_19[3];
    unsigned char *f_1c;
    unsigned char pad_20[8];
    unsigned char f_28;
    unsigned char pad_29[3];
    unsigned char *f_2c;
    unsigned char pad_30[4];
    unsigned char f_34;
    unsigned char pad_35[3];
    unsigned char *f_38;
    unsigned char pad_3c[4];
    unsigned char f_40;
    unsigned char pad_41[3];
    unsigned char *f_44;
    unsigned char pad_48[4];
    unsigned char f_4c;
    unsigned char pad_4d[3];
    unsigned char *f_50;
    unsigned char pad_54[4];
    unsigned char f_58;
    unsigned char pad_59[3];
    unsigned char *f_5c;
    unsigned char pad_60[4];
    unsigned char f_64;
    unsigned char pad_65[3];
    unsigned char *f_68;
    unsigned char pad_6c[4];
    unsigned char f_70;
    unsigned char pad_71[3];
    unsigned char *f_74;
    unsigned char pad_78[4];
    unsigned char f_7c;
};

#define PACK_ARRAY(field, count, elem_size) \
    do { \
        unsigned char *dst = *p2; \
        unsigned int size = ((unsigned int)p1->count * (elem_size) + 3u) & ~3u; \
        memcpy(dst, p1->field, size); \
        *p2 += size; \
        p1->field = (unsigned char *)((unsigned int)dst - (unsigned int)&p1->field); \
    } while (0)

extern "C" void sub_5D5638(int p0, struct sub_5D5638_s *p1, unsigned char **p2)
{
    (void)p0;
    PACK_ARRAY(f_04, f_18, 8);
    PACK_ARRAY(f_1c, f_28, 16);
    PACK_ARRAY(f_2c, f_34, 16);
    PACK_ARRAY(f_38, f_40, 8);
    PACK_ARRAY(f_44, f_4c, 6);
    PACK_ARRAY(f_50, f_58, 8);
    PACK_ARRAY(f_5c, f_64, 12);
    PACK_ARRAY(f_68, f_70, 6);
    PACK_ARRAY(f_74, f_7c, 8);
}

extern "C" void sub_5D58A8(int p0, struct sub_5D5638_s *p1, unsigned char **p2)
{
    sub_5D5638(p0, p1, p2);
}
