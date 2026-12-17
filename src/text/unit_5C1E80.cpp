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
 * Slots    : 0x008A842C, 0x008A8450, 0x008A8454, 0x008A8458,
 *            0x008A845C (disc)
 * Global   : `g_10690700`, at 0x10690700 (disc)
 * Global   : `job_10196180`, at 0x10196180 (disc)
 * Global   : `job_10196180_size`, at 0x00001E90 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005C1E80
 * Extent   : 0x005C1E80 .. 0x005C1F88 (264 bytes)
 * Symbol   : `_GLOBAL__D_registration_5C1E80`
 * Address  : 0x005C1F88
 * Extent   : 0x005C1F88 .. 0x005C1F98 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_5C1E80`
 * Address  : 0x005C1F98
 * Extent   : 0x005C1F98 .. 0x005C1FA8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 7824 bytes.
 * Its value is passed as a count and never dereferenced.
 * The first section includes four bytes of alignment after the return.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_5C1E80.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_10690700[];
    extern char job_10196180[];
    extern char job_10196180_size[];
    void sub_7E6A40(Address, Address, int, const char *, int);
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_5C1E80 {
    JobRegistration_5C1E80()
    {
        const Address base = (unsigned int)g_10690700;
        sub_7E6A40(base + 0x50, base + 0x100, 0x80, "geomcullclip0", 1);
        sub_7E6A40(base + 0x74, base + 0x180, 0x80, "geomcullclip1", 1);
        sub_7E4380(base + 0x200, base + 0x280, 0x80);
        sub_7E4380(base + 0x380, base + 0x300, 0x80);
        sub_7E7838(base + 0x98, job_10196180,
                   (unsigned int)job_10196180_size, 0);
    }

    ~JobRegistration_5C1E80()
    {
        const Address base = (unsigned int)g_10690700;
        sub_7E7268(base + 0x98);
    }
};

JobRegistration_5C1E80 registration_5C1E80;
