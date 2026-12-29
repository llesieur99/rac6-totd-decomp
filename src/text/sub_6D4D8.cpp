/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Follow-camera yaw rate. The caller at 0x70E84 passes the axis and
 * stores the result at offset 0x118. Choose the direction before the
 * multiply so both signs use the same floating-point expression.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6D4D8`
 * Address  : 0x0006D4D8
 * Extent   : 0x0006D4D8 .. 0x0006D548 (112 bytes)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088ABFC, 0x0088AC00, 0x0088AC04, 0x0088AC08,
 *            0x0088AC0C (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6D4D8.cpp
 *
 * The function and the TOC values are compared after linking. The
 * control changes the direction test, a constant, a slot or the base
 * of the settings. The names and meanings of the fields are inferences.
 *
 * The file is C++, as the game's own files are where this function lies:
 * classes and their destructors are found all around it, and the source
 * names the executable keeps end in `.cpp`.  The code does not show it:
 * the same statements in C give the same bytes (docs/COMPILER.md, the
 * language of the game's files).
 *
 * `extern "C"` keeps the aliases as the symbols the gate places; the
 * authors' names, and their parameters' types, are not known.
 * `-fno-exceptions` keeps the file from naming the exception runtime, and
 * `-ffunction-sections` places the function; neither is measured on the
 * code.
 */

#include "follow_camera.h"

extern "C" float sub_6D4D8(struct FollowCamera *camera, float axis)
{
    float speed = g_101EFB20.speed;
    float direction = g_101EFB20.invert_yaw ? -1.0f : 1.0f;
    return ((0.1f + speed) * direction) *
           (3.1415927f * axis * camera->sensitivity);
}
