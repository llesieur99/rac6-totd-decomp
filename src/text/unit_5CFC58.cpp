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
 * Slots    : 0x008A86B0, 0x008A86B4, 0x008A86B8, 0x008A86BC (disc)
 * Global   : `g_106D1D00`, at 0x106D1D00 (disc)
 * Global   : `job_10193C80`, at 0x10193C80 (disc)
 * Global   : `job_10193C80_size`, at 0x000024A0 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005CFC58
 * Extent   : 0x005CFC58 .. 0x005CFD38 (224 bytes)
 * Symbol   : `_GLOBAL__D_registration_5CFC58`
 * Address  : 0x005CFD38
 * Extent   : 0x005CFD38 .. 0x005CFD48 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_5CFC58`
 * Address  : 0x005CFD48
 * Extent   : 0x005CFD48 .. 0x005CFD58 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 9376 bytes.
 * Its value is passed as a count and never dereferenced.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_5CFC58.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_106D1D00[];
    extern char job_10193C80[];
    extern char job_10193C80_size[];
    void sub_7E6A40(Address, Address, int, const char *, int);
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_5CFC58 {
    JobRegistration_5CFC58()
    {
        const Address base = (unsigned int)g_106D1D00;
        sub_7E6A40(base + 0x4, base + 0x80, 0x2080, "dynamicjoint", 1);
        sub_7E4380(base + 0x2100, base + 0x2180, 0x18080);
        sub_7E7838(base + 0x1a200, job_10193C80,
                   (unsigned int)job_10193C80_size, 0);
    }

    ~JobRegistration_5CFC58()
    {
        const Address base = (unsigned int)g_106D1D00;
        sub_7E7268(base + 0x1a200);
    }
};

JobRegistration_5CFC58 registration_5CFC58;
