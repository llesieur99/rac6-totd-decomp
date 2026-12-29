/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 60 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_39BC88`
 * Address  : 0x0039BC88
 * Extent   : 0x0039BC88 .. 0x0039C14C (1220 bytes, 305 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F968`, at 0x0024F968 (disc)
 * Callee   : `sub_24FA18`, at 0x0024FA18 (disc)
 * Callee   : `sub_251248`, at 0x00251248 (disc)
 * Callee   : `sub_2516F8`, at 0x002516F8 (disc)
 * Callee   : `sub_2522A8`, at 0x002522A8 (disc)
 * Callee   : `sub_252EB8`, at 0x00252EB8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A2AEC, 0x008A2AF0, 0x008A2AF4, 0x008A2AF8,
 *            0x008A2AFC, 0x008A2B00, 0x008A2B04, 0x008A2B08,
 *            0x008A2B0C, 0x008A2B10, 0x008A2B14, 0x008A2B18,
 *            0x008A2B1C, 0x008A2B20, 0x008A2B24, 0x008A2B28,
 *            0x008A2B2C, 0x008A2B30, 0x008A2B34, 0x008A2B38,
 *            0x008A2B3C, 0x008A2B40, 0x008A2B44, 0x008A2B48,
 *            0x008A2B4C, 0x008A2B50, 0x008A2B54, 0x008A2B58,
 *            0x008A2B5C, 0x008A2B60, 0x008A2B64, 0x008A2B68,
 *            0x008A2B6C, 0x008A2B70, 0x008A2B74, 0x008A2B78,
 *            0x008A2B7C, 0x008A2B80, 0x008A2B84, 0x008A2B88,
 *            0x008A2B8C, 0x008A2B90, 0x008A2B94, 0x008A2B98,
 *            0x008A2B9C, 0x008A2BA0, 0x008A2BA4, 0x008A2BA8,
 *            0x008A2BAC, 0x008A2BB0, 0x008A2BB4, 0x008A2BB8,
 *            0x008A2BBC, 0x008A2BC0, 0x008A2BC4, 0x008A2BC8,
 *            0x008A2BCC, 0x008A2BD0, 0x008A2BD4, 0x008A2BD8,
 *            0x008A2BDC, 0x008A2BE0, 0x008A2BE4, 0x008A2BE8,
 *            0x008A2BEC, 0x008A2BF0, 0x008A2BF4, 0x008A2BF8,
 *            0x008A2BFC, 0x008A2C00, 0x008A2C04, 0x008A2C08,
 *            0x008A2C0C, 0x008A2C10, 0x008A2C14, 0x008A2C18,
 *            0x008A2C1C, 0x008A2C20, 0x008A2C24, 0x008A2C28,
 *            0x008A2C2C, 0x008A2C30, 0x008A2C34, 0x008A2C38,
 *            0x008A2C3C, 0x008A2C40, 0x008A2C44, 0x008A2C48,
 *            0x008A2C4C, 0x008A2C50, 0x008A2C54, 0x008A2C58,
 *            0x008A2C5C, 0x008A2C60, 0x008A2C64, 0x008A2C68,
 *            0x008A2C6C, 0x008A2C70, 0x008A2C74, 0x008A2C78,
 *            0x008A2C7C, 0x008A2C80, 0x008A2C84, 0x008A2C88,
 *            0x008A2C8C, 0x008A2C90, 0x008A2C94, 0x008A2C98,
 *            0x008A2C9C, 0x008A2CA0, 0x008A2CA4, 0x008A2CA8 (disc),
 *            the slots of the 112 TOC entries it reads
 * Function : `sub_39C150`, at 0x0039C150 (disc), its descriptor at 0x008711A8
 * Function : `sub_39C1F8`, at 0x0039C1F8 (disc), its descriptor at 0x008711B0
 * Function : `sub_39C2B0`, at 0x0039C2B0 (disc), its descriptor at 0x008711B8
 * Function : `sub_39C368`, at 0x0039C368 (disc), its descriptor at 0x008711C0
 * Function : `sub_39C410`, at 0x0039C410 (disc), its descriptor at 0x008711C8
 * Function : `sub_39C4C8`, at 0x0039C4C8 (disc), its descriptor at 0x008711D0
 * Function : `sub_39C570`, at 0x0039C570 (disc), its descriptor at 0x008711D8
 * Function : `sub_39C618`, at 0x0039C618 (disc), its descriptor at 0x008711E0
 * Function : `sub_39C6C0`, at 0x0039C6C0 (disc), its descriptor at 0x008711E8
 * Function : `sub_39C778`, at 0x0039C778 (disc), its descriptor at 0x008711F0
 * Function : `sub_39C820`, at 0x0039C820 (disc), its descriptor at 0x008711F8
 * Function : `sub_39C8D8`, at 0x0039C8D8 (disc), its descriptor at 0x00871200
 * Function : `sub_39C980`, at 0x0039C980 (disc), its descriptor at 0x00871208
 * Function : `sub_39CA38`, at 0x0039CA38 (disc), its descriptor at 0x00871210
 * Function : `sub_39CAE0`, at 0x0039CAE0 (disc), its descriptor at 0x00871218
 * Function : `sub_39CB88`, at 0x0039CB88 (disc), its descriptor at 0x00871220
 * Function : `sub_39CC40`, at 0x0039CC40 (disc), its descriptor at 0x00871228
 * Function : `sub_39CCE8`, at 0x0039CCE8 (disc), its descriptor at 0x00871230
 * Function : `sub_39CDA0`, at 0x0039CDA0 (disc), its descriptor at 0x00871238
 * Function : `sub_39CE48`, at 0x0039CE48 (disc), its descriptor at 0x00871240
 * Function : `sub_39CF00`, at 0x0039CF00 (disc), its descriptor at 0x00871248
 * Function : `sub_39CFA8`, at 0x0039CFA8 (disc), its descriptor at 0x00871250
 * Function : `sub_39D060`, at 0x0039D060 (disc), its descriptor at 0x00871258
 * Function : `sub_39D108`, at 0x0039D108 (disc), its descriptor at 0x00871260
 * Function : `sub_39D1B0`, at 0x0039D1B0 (disc), its descriptor at 0x00871268
 * Function : `sub_39D258`, at 0x0039D258 (disc), its descriptor at 0x00871270
 * Function : `sub_39D300`, at 0x0039D300 (disc), its descriptor at 0x00871278
 * Function : `sub_39D3A8`, at 0x0039D3A8 (disc), its descriptor at 0x00871280
 * Function : `sub_39D450`, at 0x0039D450 (disc), its descriptor at 0x00871288
 * Function : `sub_39D4F8`, at 0x0039D4F8 (disc), its descriptor at 0x00871290
 * Function : `sub_39D588`, at 0x0039D588 (disc), its descriptor at 0x00871298
 * Function : `sub_39D630`, at 0x0039D630 (disc), its descriptor at 0x008712A0
 * Function : `sub_39D6D8`, at 0x0039D6D8 (disc), its descriptor at 0x008712A8
 * Function : `sub_39D768`, at 0x0039D768 (disc), its descriptor at 0x008712B0
 * Function : `sub_39D7F8`, at 0x0039D7F8 (disc), its descriptor at 0x008712B8
 * Function : `sub_39D888`, at 0x0039D888 (disc), its descriptor at 0x008712C0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 1220 bytes at
 *            0x0039BC88 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_39BC88.cpp
 *     disc: match: 1220 bytes at 0x39BC88, and its TOC entries at 0x8A2AEC,
 *       0x8A2AF0, 0x8A2AF4, 0x8A2AF8, 0x8A2AFC, 0x8A2B00, 0x8A2B04, 0x8A2B08,
 *       0x8A2B0C, 0x8A2B10, 0x8A2B14, 0x8A2B18, 0x8A2B1C, 0x8A2B20, 0x8A2B24,
 *       0x8A2B28, 0x8A2B2C, 0x8A2B30, 0x8A2B34, 0x8A2B38, 0x8A2B3C, 0x8A2B40,
 *       0x8A2B44, 0x8A2B48, 0x8A2B4C, 0x8A2B50, 0x8A2B54, 0x8A2B58, 0x8A2B5C,
 *       0x8A2B60, 0x8A2B64, 0x8A2B68, 0x8A2B6C, 0x8A2B70, 0x8A2B74, 0x8A2B78,
 *       0x8A2B7C, 0x8A2B80, 0x8A2B84, 0x8A2B88, 0x8A2B8C, 0x8A2B90, 0x8A2B94,
 *       0x8A2B98, 0x8A2B9C, 0x8A2BA0, 0x8A2BA4, 0x8A2BA8, 0x8A2BAC, 0x8A2BB0,
 *       0x8A2BB4, 0x8A2BB8, 0x8A2BBC, 0x8A2BC0, 0x8A2BC4, 0x8A2BC8, 0x8A2BCC,
 *       0x8A2BD0, 0x8A2BD4, 0x8A2BD8, 0x8A2BDC, 0x8A2BE0, 0x8A2BE4, 0x8A2BE8,
 *       0x8A2BEC, 0x8A2BF0, 0x8A2BF4, 0x8A2BF8, 0x8A2BFC, 0x8A2C00, 0x8A2C04,
 *       0x8A2C08, 0x8A2C0C, 0x8A2C10, 0x8A2C14, 0x8A2C18, 0x8A2C1C, 0x8A2C20,
 *       0x8A2C24, 0x8A2C28, 0x8A2C2C, 0x8A2C30, 0x8A2C34, 0x8A2C38, 0x8A2C3C,
 *       0x8A2C40, 0x8A2C44, 0x8A2C48, 0x8A2C4C, 0x8A2C50, 0x8A2C54, 0x8A2C58,
 *       0x8A2C5C, 0x8A2C60, 0x8A2C64, 0x8A2C68, 0x8A2C6C, 0x8A2C70, 0x8A2C74,
 *       0x8A2C78, 0x8A2C7C, 0x8A2C80, 0x8A2C84, 0x8A2C88, 0x8A2C8C, 0x8A2C90,
 *       0x8A2C94, 0x8A2C98, 0x8A2C9C, 0x8A2CA0, 0x8A2CA4, 0x8A2CA8, and its
 *       strings at 0x10000508, 0x10000520, 0x10000530, 0x10000548, 0x10000558,
 *       0x10000570, 0x10000590, 0x100005B0, 0x100005C8, 0x100005E0,
 *       0x100005F0, 0x10000600, 0x10000610, 0x10000628, 0x10000640,
 *       0x10000658, 0x10000670, 0x10000688, 0x100006A0, 0x100006B8,
 *       0x10003878, 0x10003888, 0x10003898, 0x100038A8, 0x100038B8,
 *       0x100038C8, 0x100038D8, 0x100038E8, 0x10003900, 0x10003910,
 *       0x10003928, 0x10003948, 0x10003968, 0x10003978, 0x10003988,
 *       0x100039A0, 0x100039B0, 0x100039F0, 0x10003A00, 0x10003A10,
 *       0x10003A20, 0x10003A30, 0x10003A48, 0x10003A60, 0x10003A78,
 *       0x10003A90, 0x10003AA8, 0x10003AC0, 0x10003AD8, 0x10003B40,
 *       0x10005C48, 0x10026F18, 0x10026F28, 0x10026F38, 0x10026F48, 0x10026F60
 *
 * What the code does
 * ------------------
 * It calls `sub_24F968` and passes it its first argument. It then calls
 * `sub_2522A8` and passes it three arguments: its first argument; 0; and
 * 0. It then calls `sub_24FA18` and passes it two arguments: its first
 * argument and 0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_METROPOLIS"`; and the
 * float constant 0.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_COBALIA"`; and the
 * float constant 1.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_STRATUS_CITY"`; and
 * the float constant 2.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_FASTOON"`; and the
 * float constant 3.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_SPACE_COMBAT_I"`; and
 * the float constant 4.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string
 * `"LEVEL_IMPERIAL_FIGHT_FEST"`; and the float constant 5.0. It then
 * calls `sub_252EB8` and passes it three arguments: its first argument;
 * the string `"LEVEL_APOGEE_SPACE_STATION"`; and the float constant 6.0.
 * It then calls `sub_252EB8` and passes it three arguments: its first
 * argument; the string `"LEVEL_PIRATE_BASE"`; and the float constant 7.0.
 * It then calls `sub_252EB8` and passes it three arguments: its first
 * argument; the string `"LEVEL_SPACE_COMBAT_II"`; and the float constant
 * 8.0. It then calls `sub_252EB8` and passes it three arguments: its
 * first argument; the string `"LEVEL_RYKAN_V"`; and the float constant
 * 9.0. It then calls `sub_252EB8` and passes it three arguments: its
 * first argument; the string `"LEVEL_SARGASSO"`; and the float constant
 * 10.0. It then calls `sub_252EB8` and passes it three arguments: its
 * first argument; the string `"LEVEL_IRIS"`; and the float constant 11.0.
 * It then calls `sub_252EB8` and passes it three arguments: its first
 * argument; the string `"LEVEL_ZORDOOM_PRISON"`; and the float constant
 * 12.0. It then calls `sub_252EB8` and passes it three arguments: its
 * first argument; the string `"LEVEL_SPACE_COMBAT_III"`; and the float
 * constant 13.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_KERCHU_CITY"`; and
 * the float constant 14.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_SLAGS_FLEET"`; and
 * the float constant 15.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_CRAGMITE_RUINS"`; and
 * the float constant 16.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_MERIDIAN_CITY"`; and
 * the float constant 17.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_FASTOON_II"`; and the
 * float constant 18.0. It then calls `sub_252EB8` and passes it three
 * arguments: its first argument; the string `"LEVEL_COUNT"`; and the
 * float constant 19.0. It then calls `sub_251248` and passes it three
 * arguments: its first argument; the string `"load_level"`; and the
 * address of the function `sub_39D888`. It then calls `sub_251248` and
 * passes it three arguments: its first argument; the string
 * `"request_save"`; and the address of the function `sub_39D7F8`. It then
 * calls `sub_251248` and passes it three arguments: its first argument;
 * the string `"request_load"`; and the address of the function
 * `sub_39D768`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"request_delete"`; and the address of
 * the function `sub_39D6D8`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string
 * `"save_load_is_interface_displayed"`; and the address of the function
 * `sub_39D630`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"save_game_exists"`; and the address of
 * the function `sub_39D588`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string `"start_game"`; and the
 * address of the function `sub_39D4F8`. It then calls `sub_251248` and
 * passes it three arguments: its first argument; the string
 * `"get_sound_vol"`; and the address of the function `sub_39D450`. It
 * then calls `sub_251248` and passes it three arguments: its first
 * argument; the string `"set_sound_vol"`; and the address of the function
 * `sub_39D3A8`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"get_music_vol"`; and the address of
 * the function `sub_39D300`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string `"set_music_vol"`; and
 * the address of the function `sub_39D258`. It then calls `sub_251248`
 * and passes it three arguments: its first argument; the string
 * `"get_voice_vol"`; and the address of the function `sub_39D1B0`. It
 * then calls `sub_251248` and passes it three arguments: its first
 * argument; the string `"set_voice_vol"`; and the address of the function
 * `sub_39D108`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"is_help_text_on"`; and the address of
 * the function `sub_39D060`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string `"set_help_text_on"`;
 * and the address of the function `sub_39CFA8`. It then calls
 * `sub_251248` and passes it three arguments: its first argument; the
 * string `"is_subtitles_on"`; and the address of the function
 * `sub_39CF00`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"set_subtitles_on"`; and the address of
 * the function `sub_39CE48`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string
 * `"is_quick_select_pause_on"`; and the address of the function
 * `sub_39CDA0`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"set_quick_select_pause_on"`; and the
 * address of the function `sub_39CCE8`. It then calls `sub_251248` and
 * passes it three arguments: its first argument; the string
 * `"is_rumble_on"`; and the address of the function `sub_39CC40`. It then
 * calls `sub_251248` and passes it three arguments: its first argument;
 * the string `"set_rumble_on"`; and the address of the function
 * `sub_39CB88`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"is_rumble_connected"`; and the address
 * of the function `sub_39CAE0`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string `"get_surround_on"`;
 * and the address of the function `sub_39CA38`. It then calls
 * `sub_251248` and passes it three arguments: its first argument; the
 * string `"set_surround_on"`; and the address of the function
 * `sub_39C980`. It then calls `sub_251248` and passes it three arguments:
 * its first argument; the string `"is_x_inverted"`; and the address of
 * the function `sub_39C8D8`. It then calls `sub_251248` and passes it
 * three arguments: its first argument; the string `"set_x_inverted"`; and
 * the address of the function `sub_39C820`. It then calls `sub_251248`
 * and passes it three arguments: its first argument; the string
 * `"is_y_inverted"`; and the address of the function `sub_39C778`. It
 * then calls `sub_251248` and passes it three arguments: its first
 * argument; the string `"set_y_inverted"`; and the address of the
 * function `sub_39C6C0`. It then calls `sub_251248` and passes it three
 * arguments: its first argument; the string `"get_camera_speed"`; and the
 * address of the function `sub_39C618`. It then calls `sub_251248` and
 * passes it three arguments: its first argument; the string
 * `"set_camera_speed"`; and the address of the function `sub_39C570`. It
 * then calls `sub_251248` and passes it three arguments: its first
 * argument; the string `"is_look_x_inverted"`; and the address of the
 * function `sub_39C4C8`. It then calls `sub_251248` and passes it three
 * arguments: its first argument; the string `"set_look_x_inverted"`; and
 * the address of the function `sub_39C410`. It then calls `sub_251248`
 * and passes it three arguments: its first argument; the string
 * `"is_look_y_inverted"`; and the address of the function `sub_39C368`.
 * It then calls `sub_251248` and passes it three arguments: its first
 * argument; the string `"set_look_y_inverted"`; and the address of the
 * function `sub_39C2B0`. It then calls `sub_251248` and passes it three
 * arguments: its first argument; the string `"set_six_axis_controls"`;
 * and the address of the function `sub_39C1F8`. It then calls
 * `sub_251248` and passes it three arguments: its first argument; the
 * string `"get_six_axis_controls"`; and the address of the function
 * `sub_39C150`. It then calls `sub_2516F8` and passes it its first
 * argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 60 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F968` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24FA18` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_251248` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2516F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_2522A8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252EB8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC ------- The function reads 112 entries of the TOC, the first
 * time with `lwz r4,0x2BCC(r2)`; they follow each other, but the code
 * first reads them in another order than the disc lays them.  The
 * compiler writes a file's entries in the order of their first use, so
 * another function of the game's file reads one of them first, or the
 * compiler's order of their first use is not the code's.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds a constant
 * is the constant itself, so the literal of the source is checked bit for
 * bit; an entry that holds the address of a function holds its
 * descriptor's - the function's name - and the link places the name at
 * the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base; an entry that holds the address of a string is
 * relocated to the literal of the source; the gate gives each literal
 * (what a label of `.rodata` opens) a section of its own too, the link
 * places it at the address the disc's entry at the slot holds, and the
 * gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_39BC88` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_39C150(void);
extern void sub_39C1F8(void);
extern void sub_39C2B0(void);
extern void sub_39C368(void);
extern void sub_39C410(void);
extern void sub_39C4C8(void);
extern void sub_39C570(void);
extern void sub_39C618(void);
extern void sub_39C6C0(void);
extern void sub_39C778(void);
extern void sub_39C820(void);
extern void sub_39C8D8(void);
extern void sub_39C980(void);
extern void sub_39CA38(void);
extern void sub_39CAE0(void);
extern void sub_39CB88(void);
extern void sub_39CC40(void);
extern void sub_39CCE8(void);
extern void sub_39CDA0(void);
extern void sub_39CE48(void);
extern void sub_39CF00(void);
extern void sub_39CFA8(void);
extern void sub_39D060(void);
extern void sub_39D108(void);
extern void sub_39D1B0(void);
extern void sub_39D258(void);
extern void sub_39D300(void);
extern void sub_39D3A8(void);
extern void sub_39D450(void);
extern void sub_39D4F8(void);
extern void sub_39D588(void);
extern void sub_39D630(void);
extern void sub_39D6D8(void);
extern void sub_39D768(void);
extern void sub_39D7F8(void);
extern void sub_39D888(void);
extern void sub_24F968(int);
extern void sub_24FA18(int, int);
extern void sub_251248(int, const char *, unsigned int);
extern void sub_2516F8(int);
extern void sub_2522A8(int, int, int);
extern void sub_252EB8(int, const char *, float);
}

extern "C" int sub_39BC88(int p0)
{
    sub_24F968(p0);
    sub_2522A8(p0, 0, 0);
    sub_24FA18(p0, 0);
    sub_252EB8(p0, "LEVEL_METROPOLIS", 0.0f);
    sub_252EB8(p0, "LEVEL_COBALIA", 1.0f);
    sub_252EB8(p0, "LEVEL_STRATUS_CITY", 2.0f);
    sub_252EB8(p0, "LEVEL_FASTOON", 3.0f);
    sub_252EB8(p0, "LEVEL_SPACE_COMBAT_I", 4.0f);
    sub_252EB8(p0, "LEVEL_IMPERIAL_FIGHT_FEST", 5.0f);
    sub_252EB8(p0, "LEVEL_APOGEE_SPACE_STATION", 6.0f);
    sub_252EB8(p0, "LEVEL_PIRATE_BASE", 7.0f);
    sub_252EB8(p0, "LEVEL_SPACE_COMBAT_II", 8.0f);
    sub_252EB8(p0, "LEVEL_RYKAN_V", 9.0f);
    sub_252EB8(p0, "LEVEL_SARGASSO", 10.0f);
    sub_252EB8(p0, "LEVEL_IRIS", 11.0f);
    sub_252EB8(p0, "LEVEL_ZORDOOM_PRISON", 12.0f);
    sub_252EB8(p0, "LEVEL_SPACE_COMBAT_III", 13.0f);
    sub_252EB8(p0, "LEVEL_KERCHU_CITY", 14.0f);
    sub_252EB8(p0, "LEVEL_SLAGS_FLEET", 15.0f);
    sub_252EB8(p0, "LEVEL_CRAGMITE_RUINS", 16.0f);
    sub_252EB8(p0, "LEVEL_MERIDIAN_CITY", 17.0f);
    sub_252EB8(p0, "LEVEL_FASTOON_II", 18.0f);
    sub_252EB8(p0, "LEVEL_COUNT", 19.0f);
    sub_251248(p0, "load_level", (unsigned int)sub_39D888);
    sub_251248(p0, "request_save", (unsigned int)sub_39D7F8);
    sub_251248(p0, "request_load", (unsigned int)sub_39D768);
    sub_251248(p0, "request_delete", (unsigned int)sub_39D6D8);
    sub_251248(p0,
               "save_load_is_interface_displayed",
               (unsigned int)sub_39D630);
    sub_251248(p0, "save_game_exists", (unsigned int)sub_39D588);
    sub_251248(p0, "start_game", (unsigned int)sub_39D4F8);
    sub_251248(p0, "get_sound_vol", (unsigned int)sub_39D450);
    sub_251248(p0, "set_sound_vol", (unsigned int)sub_39D3A8);
    sub_251248(p0, "get_music_vol", (unsigned int)sub_39D300);
    sub_251248(p0, "set_music_vol", (unsigned int)sub_39D258);
    sub_251248(p0, "get_voice_vol", (unsigned int)sub_39D1B0);
    sub_251248(p0, "set_voice_vol", (unsigned int)sub_39D108);
    sub_251248(p0, "is_help_text_on", (unsigned int)sub_39D060);
    sub_251248(p0, "set_help_text_on", (unsigned int)sub_39CFA8);
    sub_251248(p0, "is_subtitles_on", (unsigned int)sub_39CF00);
    sub_251248(p0, "set_subtitles_on", (unsigned int)sub_39CE48);
    sub_251248(p0, "is_quick_select_pause_on", (unsigned int)sub_39CDA0);
    sub_251248(p0, "set_quick_select_pause_on", (unsigned int)sub_39CCE8);
    sub_251248(p0, "is_rumble_on", (unsigned int)sub_39CC40);
    sub_251248(p0, "set_rumble_on", (unsigned int)sub_39CB88);
    sub_251248(p0, "is_rumble_connected", (unsigned int)sub_39CAE0);
    sub_251248(p0, "get_surround_on", (unsigned int)sub_39CA38);
    sub_251248(p0, "set_surround_on", (unsigned int)sub_39C980);
    sub_251248(p0, "is_x_inverted", (unsigned int)sub_39C8D8);
    sub_251248(p0, "set_x_inverted", (unsigned int)sub_39C820);
    sub_251248(p0, "is_y_inverted", (unsigned int)sub_39C778);
    sub_251248(p0, "set_y_inverted", (unsigned int)sub_39C6C0);
    sub_251248(p0, "get_camera_speed", (unsigned int)sub_39C618);
    sub_251248(p0, "set_camera_speed", (unsigned int)sub_39C570);
    sub_251248(p0, "is_look_x_inverted", (unsigned int)sub_39C4C8);
    sub_251248(p0, "set_look_x_inverted", (unsigned int)sub_39C410);
    sub_251248(p0, "is_look_y_inverted", (unsigned int)sub_39C368);
    sub_251248(p0, "set_look_y_inverted", (unsigned int)sub_39C2B0);
    sub_251248(p0, "set_six_axis_controls", (unsigned int)sub_39C1F8);
    sub_251248(p0, "get_six_axis_controls", (unsigned int)sub_39C150);
    sub_2516F8(p0);
    return 1;
}
