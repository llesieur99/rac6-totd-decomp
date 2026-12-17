/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Static registration of an embedded SPU job. The two callers pass
 * priority 0xffff and select destruction (0) or construction (1).
 * The constructor sets up storage and registers the image. The
 * destructor releases the same handle. The names and the original
 * types are hypotheses. Offsets are in bytes.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-exceptions -ffunction-sections
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A7BA0, 0x008A7BA4, 0x008A7BA8 (disc)
 * Global   : `g_10673480`, at 0x10673480 (disc)
 * Global   : `job_101A2000`, at 0x101A2000 (disc)
 * Global   : `job_101A2000_size`, at 0x00002C90 (disc)
 * Callee   : `sub_250488`, at 0x00250488 (disc), to 0x7E4380
 * Callee   : `sub_2529F8`, at 0x002529F8 (disc), to 0x7E7838
 * Callee   : `sub_251658`, at 0x00251658 (disc), to 0x7E7268
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x00557A20
 * Extent   : 0x00557A20 .. 0x00557AD8 (184 bytes)
 * Symbol   : `_GLOBAL__D_registration_557A20`
 * Address  : 0x00557AD8
 * Extent   : 0x00557AD8 .. 0x00557AE8 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_557A20`
 * Address  : 0x00557AE8
 * Extent   : 0x00557AE8 .. 0x00557AF8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 11408 bytes.
 * Its value is passed as a count and never dereferenced. The first
 * section includes four bytes of assembler alignment after the return.
 *
 * Verify all three linked sections and the three TOC entries together.
 *     python tools/verify_bodies.py --disc-only unit_557A20.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_10673480[];
    extern char job_101A2000[];
    extern char job_101A2000_size[];
    void sub_250488(Address, Address, int);
    void sub_2529F8(Address, char *, unsigned int, int);
    void sub_251658(Address);
}

struct JobRegistration_557A20 {
    JobRegistration_557A20()
    {
        const Address base = (unsigned int)g_10673480;
        sub_250488(base, base + 0x80, 0x80);
        sub_2529F8(base + 0x100, job_101A2000,
                   (unsigned int)job_101A2000_size, 0);
    }

    ~JobRegistration_557A20()
    {
        const Address base = (unsigned int)g_10673480;
        sub_251658(base + 0x100);
    }
};

JobRegistration_557A20 registration_557A20;
