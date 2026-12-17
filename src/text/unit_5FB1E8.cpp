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
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A8E74, 0x008A8E78, 0x008A8E7C, 0x008A8E80 (disc)
 * BSS      : `g_10701400`, at 0x10701400 (disc), 29192 bytes
 * Global   : `job_10162000`, at 0x10162000 (disc)
 * Global   : `job_10162000_size`, at 0x0000E1A0 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005FB1E8
 * Extent   : 0x005FB1E8 .. 0x005FB2D0 (232 bytes)
 * Symbol   : `_GLOBAL__D_g_10701400`
 * Address  : 0x005FB2D0
 * Extent   : 0x005FB2D0 .. 0x005FB2E0 (16 bytes)
 * Symbol   : `_GLOBAL__I_g_10701400`
 * Address  : 0x005FB2E0
 * Extent   : 0x005FB2E0 .. 0x005FB2F0 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 57760 bytes.
 * Its value is passed as a count and never dereferenced.
 * The loop clears 256 entries at a stride of eight bytes,
 * a halfword at offset zero and a word at offset four.
 * Only the observed prefix of the zero-filled state is modelled.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_5FB1E8.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char job_10162000[];
    extern char job_10162000_size[];
    void sub_7E6A40(Address, Address, int, const char *, int);
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct Entry {
    unsigned short half;
    unsigned int word;

    Entry() : half(0), word(0) {}
};

struct JobRegistration_5FB1E8 {
    Entry entries[256];
    char storage[27144];

    JobRegistration_5FB1E8()
    {
        const Address base = (unsigned int)this;
        sub_7E6A40(base + 0x800, base + 0x880, 0x880, "PhysColl", 1);
        sub_7E4380(base + 0x1100, base + 0x1180, 0x6080);
        sub_7E7838(base + 0x7200, job_10162000,
                   (unsigned int)job_10162000_size, 0);
    }

    ~JobRegistration_5FB1E8()
    {
        const Address base = (unsigned int)this;
        sub_7E7268(base + 0x7200);
    }
};

JobRegistration_5FB1E8 g_10701400;
