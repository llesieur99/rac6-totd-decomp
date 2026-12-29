/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Follow-camera pitch target. The call at 0x70E9C supplies a camera,
 * a second object and the axis. Use the second object's pitch when
 * enabled, otherwise convert the camera pitch to radians. Interpolate
 * towards the lower or upper limit according to the sign of the input.
 * The return is followed by four bytes of section alignment.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6D548`
 * Address  : 0x0006D548
 * Extent   : 0x0006D548 .. 0x0006D610 (200 bytes)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088ABFC, 0x0088AC00, 0x0088AC04, 0x0088AC08,
 *            0x0088AC10, 0x0088AC14, 0x0088AC18 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_1006036C`, at 0x1006036C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6D548.cpp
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

extern "C" float sub_6D548(struct FollowCamera *camera, struct FollowMode
    *mode,
                float axis)
{
    const float radians = 0.017453292519943295f;
    float speed = g_101EFB20.speed;
    float direction = g_101EFB20.invert_pitch ? -1.0f : 1.0f;
    float v = ((0.1f + speed) * direction) * -axis;
    float start = camera->pitch;
    if (!mode->enabled)
        start = start * radians;
    else
        start = mode->pitch;

    if (v < 0.0f)
        return (-v) * (g_1006036C[0] * radians - start) + start;
    return v * (g_1006036C[1] * radians - start) + start;
}
