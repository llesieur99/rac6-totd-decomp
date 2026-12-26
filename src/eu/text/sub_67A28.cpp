/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN12object_67A28D1Ev`
 * Address  : 0x00067A28 (disc)
 * Extent   : 0x00067A28 .. 0x00067A40 (24 bytes, 6 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A978, 0x0088A97C (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZTV12class_842720`, at 0x00842720 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
class class_841820 {
public:
    virtual ~class_841820() {}
};

class Intermediate : public class_841820 {
public:
    virtual ~Intermediate() {}
};

class class_842720 : public Intermediate {
public:
    virtual ~class_842720() {}
};

class object_67A28 : public class_842720 {
public:
    virtual ~object_67A28();
};

object_67A28::~object_67A28()
{
}
