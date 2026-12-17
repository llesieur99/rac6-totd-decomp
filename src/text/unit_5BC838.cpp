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
 * Slots    : 0x008A82D4, 0x008A8304, 0x008A8308 (disc)
 * Global   : `g_1067BF80`, at 0x1067BF80 (disc)
 * Global   : `job_1018F580`, at 0x1018F580 (disc)
 * Global   : `job_1018F580_size`, at 0x000046C0 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005BC838
 * Extent   : 0x005BC838 .. 0x005BC8F8 (192 bytes)
 * Symbol   : `_GLOBAL__D_registration_5BC838`
 * Address  : 0x005BC8F8
 * Extent   : 0x005BC8F8 .. 0x005BC908 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_5BC838`
 * Address  : 0x005BC908
 * Extent   : 0x005BC908 .. 0x005BC918 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 18112 bytes.
 * Its value is passed as a count and never dereferenced.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_5BC838.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_1067BF80[];
    extern char job_1018F580[];
    extern char job_1018F580_size[];
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_5BC838 {
    JobRegistration_5BC838()
    {
        const Address base = (unsigned int)g_1067BF80;
        sub_7E4380(base + 0x14180, base + 0x14200, 0x80);
        sub_7E7838(base + 0x14198, job_1018F580,
                   (unsigned int)job_1018F580_size, 0);
    }

    ~JobRegistration_5BC838()
    {
        const Address base = (unsigned int)g_1067BF80;
        sub_7E7268(base + 0x14198);
    }
};

JobRegistration_5BC838 registration_5BC838;
