/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The construction of a C++ file's static objects, which is empty: the
 * routine GCC writes for them returns at once, and the function that runs
 * it at start-up still calls it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`,
 *            the routine that constructs the file's static objects
 * Address  : 0x004AC308
 * Extent   : 0x004AC308 .. 0x004AC30C (4 bytes, 1 instruction)
 * Symbol   : `_GLOBAL__I_objects_4AC308`, the function that runs it
 * Address  : 0x004AC310
 * Extent   : 0x004AC310 .. 0x004AC320 (16 bytes, 4 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 20 bytes of the
 *            two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address; each
 * function is compared with the disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4AC308.cpp
 *     disc: match: 4 bytes at 0x4AC308
 *     disc: match: 16 bytes at 0x4AC310
 *
 * The control: the same file with a single object instead of the array.
 * The compiler drops the call, `_GLOBAL__I_objects_4AC308` is a lone
 * return, and the gate refuses it (the linked body is 4 bytes, the claim
 * says 16).
 *
 * What the code does
 * ------------------
 * * `_Z41__static_initialization_and_destruction_0ii`.  It returns at
 *   once.
 * * `_GLOBAL__I_objects_4AC308`.  It hands the routine two arguments, 1
 *   and `0xFFFF` - initialise, at the default priority - and jumps to it:
 *   the routine is the file's own, so the jump needs no `nop` after it.
 *
 * The file
 * --------
 * GCC writes the two functions for a C++ file that defines objects with a
 * constructor.  Written in C, as an empty routine and a function that
 * calls it, the pair does not give these bytes: the compiler finds the
 * routine without effect and drops the call, and the caller is a lone
 * return.  An array of objects whose constructor is empty gives them: the
 * routine loops over the array when the compiler decides on the call, so
 * the call stays; the loop, which does nothing, is removed after.  With a
 * single object the call is dropped, as the control shows.
 *
 * What is still a hypothesis
 * --------------------------
 * * The objects.  The bytes show an array of objects whose constructor is
 *   empty, and nothing more: `objects_4AC308`, its type and its length
 *   are aliases, one element gives the same bytes as more, and a field
 *   changes none of them.  The array is in zeroed data, which the gate
 *   does not compare.
 * * The names.  `_Z41__static_initialization_and_destruction_0ii` is
 *   GCC's; GCC names the function that runs it after the first object the
 *   file defines, here the array, so `_GLOBAL__I_objects_4AC308` is an
 *   alias too.
 * * The flags.  `-O2 -falign-functions=4` are those of the routine,
 *   matched alone before; `-ffunction-sections` places each function and
 *   changes no instruction.
 * * The file.  The game's file held other code too, which these two
 *   functions do not show.
 * * The routine was claimed alone, as an empty C function, in
 *   `sub_4AC308.c`; this file claims it with its caller.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct object_4AC308 {
    object_4AC308() {}
};

object_4AC308 objects_4AC308[1];
