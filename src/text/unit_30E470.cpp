/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_30EE58` calls `sub_30E470`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place `sub_30E470`, and a match in the package
 *            is not claimed
 * Symbol   : `sub_30E470`
 * Address  : 0x0030E470
 * Extent   : 0x0030E470 .. 0x0030E480 (16 bytes, 4 instructions)
 * Symbol   : `sub_30EE58`
 * Address  : 0x0030EE58
 * Extent   : 0x0030EE58 .. 0x0030EF18 (192 bytes, 48 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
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
 * of the European disc. Where this header says "the disc" of a
 * comparison or of a measure of the flags, it was taken on that disc.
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
 * * `sub_30E470`.  It writes its second argument into the 32-bit field at
 *   0x78 of the object its first argument points to; it writes 0 into the
 *   32-bit field at 0x7C of the object its first argument points to.
 * * `sub_30EE58`.  It calls `sub_309A78` and `sub_252E28` and
 *   `sub_24F0E8` and `sub_30E470` and `sub_24F4F8` and writes three
 *   fields.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The order of the stores.  `sub_30EE58` writes stores in another order
 *   than the code: the compiler's scheduler moves stores, and the source
 *   writes them in an order that gives the retail one, which need not be
 *   the authors' order.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_30EE58_s0;
struct sub_30EE58_s1;
extern "C" {
void sub_30E470(struct sub_30EE58_s1 *object, unsigned int value);
void sub_30EE58(struct sub_30EE58_s1 *p0);
}

struct sub_30EE58_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_30EE58_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_30EE58_s0 {
    char pad_0[0x30];
    struct sub_30EE58_vec4 f_30;
};
struct sub_30EE58_s1 {
    char pad_0[0x14];
    struct sub_30EE58_s0 *f_14;
    char pad_18[0x38];
    float f_50;
    char pad_54[0xC];
    struct sub_30EE58_vec4 f_60;
    char pad_70[0x8];
    unsigned int f_78;
    unsigned int f_7c;
    char pad_80[0x3];
    unsigned char f_83;
};

extern "C" void sub_30E470(struct sub_30EE58_s1 *object, unsigned int value)
{
    object->f_78 = value;
    object->f_7c = 0;
}

extern "C" {
extern int sub_24F0E8(void *, void *);
extern void sub_24F4F8(void *, int);
extern void sub_252E28(void *, int);
extern void sub_309A78(void *);
}

extern "C" void sub_30EE58(struct sub_30EE58_s1 *p0)
{
    char l0[16];
    struct sub_30EE58_l1 l1;
    sub_309A78(p0);
    sub_252E28(&l1, 0x79);
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(l0, &l1);
    sub_30E470(p0, 0);
    struct sub_30EE58_s0 *v0 = p0->f_14;
    p0->f_60 = v0->f_30;
    p0->f_50 = 0.0f;
    p0->f_83 = 0;
    sub_24F4F8(v0, 0);
}
