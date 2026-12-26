/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN12class_651380D0Ev`
 * Address  : 0x00065138 (disc)
 * Extent   : 0x00065138 .. 0x00065178 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZTV12class_842720`, at 0x00842720 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A7FC, 0x0088A800 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
class class_841820 {
public:
    virtual ~class_841820() {}
};

class class_651380_b1 : public class_841820 {
public:
    virtual ~class_651380_b1() {}
};

class class_842720 : public class_651380_b1 {
public:
    virtual ~class_842720() {}
};

class class_651380 : public class_842720 {
public:
    virtual ~class_651380();
};

class_651380::~class_651380()
{
}
