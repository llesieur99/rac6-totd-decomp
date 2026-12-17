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
 * Slots    : 0x008A8C68, 0x008A8C6C, 0x008A8C70, 0x008A8C74 (disc)
 * BSS      : `g_106EE900`, at 0x106EE900 (disc), 28424 bytes
 * Global   : `job_10144B00`, at 0x10144B00 (disc)
 * Global   : `job_10144B00_size`, at 0x0001D4F0 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005EF558
 * Extent   : 0x005EF558 .. 0x005EF640 (232 bytes)
 * Symbol   : `_GLOBAL__D_g_106EE900`
 * Address  : 0x005EF640
 * Extent   : 0x005EF640 .. 0x005EF650 (16 bytes)
 * Symbol   : `_GLOBAL__I_g_106EE900`
 * Address  : 0x005EF650
 * Extent   : 0x005EF650 .. 0x005EF660 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 120048 bytes.
 * Its value is passed as a count and never dereferenced.
 * The loop clears 251 entries at a stride of eight bytes,
 * a halfword at offset zero and a word at offset four.
 * Only the observed prefix of the zero-filled state is modelled.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_5EF558.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char job_10144B00[];
    extern char job_10144B00_size[];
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

struct JobRegistration_5EF558 {
    Entry entries[251];
    char storage[26416];

    JobRegistration_5EF558()
    {
        const Address base = (unsigned int)this;
        sub_7E6A40(base + 0x7d8, base + 0x800, 0x800, "fxvis", 1);
        sub_7E4380(base + 0x1000, base + 0x1080, 0x5e80);
        sub_7E7838(base + 0x6f00, job_10144B00,
                   (unsigned int)job_10144B00_size, 0);
    }

    ~JobRegistration_5EF558()
    {
        const Address base = (unsigned int)this;
        sub_7E7268(base + 0x6f00);
    }
};

JobRegistration_5EF558 g_106EE900;
