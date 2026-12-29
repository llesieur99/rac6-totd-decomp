/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 85 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_379B0`
 * Address  : 0x000379B0
 * Extent   : 0x000379B0 .. 0x00038140 (1936 bytes, 484 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10FC0`, at 0x00010FC0 (disc)
 * Callee   : `sub_118A0`, at 0x000118A0 (disc)
 * Callee   : `sub_12790`, at 0x00012790 (disc)
 * Callee   : `sub_12990`, at 0x00012990 (disc)
 * Callee   : `sub_12A50`, at 0x00012A50 (disc)
 * Callee   : `sub_12EC0`, at 0x00012EC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00889B60, 0x00889B64, 0x00889B68, 0x00889B6C,
 *            0x00889B70, 0x00889B74, 0x00889B78, 0x00889B7C,
 *            0x00889B80, 0x00889B84, 0x00889B88, 0x00889B8C,
 *            0x00889B90, 0x00889B94, 0x00889B98, 0x00889B9C,
 *            0x00889BA0, 0x00889BA4, 0x00889BA8, 0x00889BAC,
 *            0x00889BB0, 0x00889BB4, 0x00889BB8, 0x00889BBC,
 *            0x00889BC0, 0x00889BC4, 0x00889BC8, 0x00889BCC,
 *            0x00889BD0, 0x00889BD4, 0x00889BD8, 0x00889BDC,
 *            0x00889BE0, 0x00889BE4, 0x00889BE8, 0x00889BEC,
 *            0x00889BF0, 0x00889BF4, 0x00889BF8, 0x00889BFC,
 *            0x00889C00, 0x00889C04, 0x00889C08, 0x00889C0C,
 *            0x00889C10, 0x00889C14, 0x00889C18, 0x00889C1C,
 *            0x00889C20, 0x00889C24, 0x00889C28, 0x00889C2C,
 *            0x00889C30, 0x00889C34, 0x00889C38, 0x00889C3C,
 *            0x00889C40, 0x00889C44, 0x00889C48, 0x00889C4C,
 *            0x00889C50, 0x00889C54, 0x00889C58, 0x00889C5C,
 *            0x00889C60, 0x00889C64, 0x00889C68, 0x00889C6C,
 *            0x00889C70, 0x00889C74, 0x00889C78, 0x00889C7C,
 *            0x00889C80, 0x00889C84, 0x00889C88, 0x00889C8C,
 *            0x00889C90, 0x00889C94, 0x00889C98, 0x00889C9C,
 *            0x00889CA0, 0x00889CA4, 0x00889CA8, 0x00889CAC,
 *            0x00889CB0, 0x00889CB4, 0x00889CB8, 0x00889CBC,
 *            0x00889CC0, 0x00889CC4, 0x00889CC8, 0x00889CCC,
 *            0x00889CD0, 0x00889CD4, 0x00889CD8, 0x00889CDC,
 *            0x00889CE0, 0x00889CE4, 0x00889CE8, 0x00889CEC,
 *            0x00889CF0, 0x00889CF4, 0x00889CF8, 0x00889CFC,
 *            0x00889D00, 0x00889D04, 0x00889D08, 0x00889D0C,
 *            0x00889D10, 0x00889D14, 0x00889D18, 0x00889D1C,
 *            0x00889D20, 0x00889D24, 0x00889D28, 0x00889D2C,
 *            0x00889D30, 0x00889D34, 0x00889D38, 0x00889D3C,
 *            0x00889D40, 0x00889D44, 0x00889D48, 0x00889D4C,
 *            0x00889D50, 0x00889D54, 0x00889D58, 0x00889D5C,
 *            0x00889D60, 0x00889D64, 0x00889D68, 0x00889D6C,
 *            0x00889D70, 0x00889D74, 0x00889D78, 0x00889D7C,
 *            0x00889D80 (disc),
 *            the slots of the 137 TOC entries it reads
 * Function : `sub_38140`, at 0x00038140 (disc), its descriptor at 0x0085ABA8
 * Function : `sub_38218`, at 0x00038218 (disc), its descriptor at 0x0085ABB0
 * Function : `sub_38328`, at 0x00038328 (disc), its descriptor at 0x0085ABB8
 * Function : `sub_383B8`, at 0x000383B8 (disc), its descriptor at 0x0085ABC0
 * Function : `sub_38470`, at 0x00038470 (disc), its descriptor at 0x0085ABC8
 * Function : `sub_38528`, at 0x00038528 (disc), its descriptor at 0x0085ABD0
 * Function : `sub_385E0`, at 0x000385E0 (disc), its descriptor at 0x0085ABD8
 * Function : `sub_38698`, at 0x00038698 (disc), its descriptor at 0x0085ABE0
 * Function : `sub_38728`, at 0x00038728 (disc), its descriptor at 0x0085ABE8
 * Function : `sub_38850`, at 0x00038850 (disc), its descriptor at 0x0085ABF0
 * Function : `sub_38978`, at 0x00038978 (disc), its descriptor at 0x0085ABF8
 * Function : `sub_38AA0`, at 0x00038AA0 (disc), its descriptor at 0x0085AC00
 * Function : `sub_38BC8`, at 0x00038BC8 (disc), its descriptor at 0x0085AC08
 * Function : `sub_38CF0`, at 0x00038CF0 (disc), its descriptor at 0x0085AC10
 * Function : `sub_38E00`, at 0x00038E00 (disc), its descriptor at 0x0085AC18
 * Function : `sub_38ED8`, at 0x00038ED8 (disc), its descriptor at 0x0085AC20
 * Function : `sub_38FB0`, at 0x00038FB0 (disc), its descriptor at 0x0085AC28
 * Function : `sub_39088`, at 0x00039088 (disc), its descriptor at 0x0085AC30
 * Function : `sub_39198`, at 0x00039198 (disc), its descriptor at 0x0085AC38
 * Function : `sub_392A8`, at 0x000392A8 (disc), its descriptor at 0x0085AC40
 * Function : `sub_393B8`, at 0x000393B8 (disc), its descriptor at 0x0085AC48
 * Function : `sub_39490`, at 0x00039490 (disc), its descriptor at 0x0085AC50
 * Function : `sub_395A0`, at 0x000395A0 (disc), its descriptor at 0x0085AC58
 * Function : `sub_396B0`, at 0x000396B0 (disc), its descriptor at 0x0085AC60
 * Function : `sub_39788`, at 0x00039788 (disc), its descriptor at 0x0085AC68
 * Function : `sub_39860`, at 0x00039860 (disc), its descriptor at 0x0085AC70
 * Function : `sub_39938`, at 0x00039938 (disc), its descriptor at 0x0085AC78
 * Function : `sub_399F0`, at 0x000399F0 (disc), its descriptor at 0x0085AC80
 * Function : `sub_39AC8`, at 0x00039AC8 (disc), its descriptor at 0x0085AC88
 * Function : `sub_39BA0`, at 0x00039BA0 (disc), its descriptor at 0x0085AC90
 * Function : `sub_39C78`, at 0x00039C78 (disc), its descriptor at 0x0085AC98
 * Function : `sub_39D30`, at 0x00039D30 (disc), its descriptor at 0x0085ACA0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 1936 bytes at
 *            0x000379B0 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_379B0.cpp
 *     disc: match: 1936 bytes at 0x379B0, and its TOC entries at 0x889B60,
 *       0x889B64, 0x889B68, 0x889B6C, 0x889B70, 0x889B74, 0x889B78, 0x889B7C,
 *       0x889B80, 0x889B84, 0x889B88, 0x889B8C, 0x889B90, 0x889B94, 0x889B98,
 *       0x889B9C, 0x889BA0, 0x889BA4, 0x889BA8, 0x889BAC, 0x889BB0, 0x889BB4,
 *       0x889BB8, 0x889BBC, 0x889BC0, 0x889BC4, 0x889BC8, 0x889BCC, 0x889BD0,
 *       0x889BD4, 0x889BD8, 0x889BDC, 0x889BE0, 0x889BE4, 0x889BE8, 0x889BEC,
 *       0x889BF0, 0x889BF4, 0x889BF8, 0x889BFC, 0x889C00, 0x889C04, 0x889C08,
 *       0x889C0C, 0x889C10, 0x889C14, 0x889C18, 0x889C1C, 0x889C20, 0x889C24,
 *       0x889C28, 0x889C2C, 0x889C30, 0x889C34, 0x889C38, 0x889C3C, 0x889C40,
 *       0x889C44, 0x889C48, 0x889C4C, 0x889C50, 0x889C54, 0x889C58, 0x889C5C,
 *       0x889C60, 0x889C64, 0x889C68, 0x889C6C, 0x889C70, 0x889C74, 0x889C78,
 *       0x889C7C, 0x889C80, 0x889C84, 0x889C88, 0x889C8C, 0x889C90, 0x889C94,
 *       0x889C98, 0x889C9C, 0x889CA0, 0x889CA4, 0x889CA8, 0x889CAC, 0x889CB0,
 *       0x889CB4, 0x889CB8, 0x889CBC, 0x889CC0, 0x889CC4, 0x889CC8, 0x889CCC,
 *       0x889CD0, 0x889CD4, 0x889CD8, 0x889CDC, 0x889CE0, 0x889CE4, 0x889CE8,
 *       0x889CEC, 0x889CF0, 0x889CF4, 0x889CF8, 0x889CFC, 0x889D00, 0x889D04,
 *       0x889D08, 0x889D0C, 0x889D10, 0x889D14, 0x889D18, 0x889D1C, 0x889D20,
 *       0x889D24, 0x889D28, 0x889D2C, 0x889D30, 0x889D34, 0x889D38, 0x889D3C,
 *       0x889D40, 0x889D44, 0x889D48, 0x889D4C, 0x889D50, 0x889D54, 0x889D58,
 *       0x889D5C, 0x889D60, 0x889D64, 0x889D68, 0x889D6C, 0x889D70, 0x889D74,
 *       0x889D78, 0x889D7C, 0x889D80, and its strings at 0x10000508,
 *       0x10000520, 0x10000530, 0x10000548, 0x10000558, 0x10000570,
 *       0x10000590, 0x100005B0, 0x100005C8, 0x100005E0, 0x100005F0,
 *       0x10000600, 0x10000610, 0x10000628, 0x10000640, 0x10000658,
 *       0x10000670, 0x10000688, 0x100006A0, 0x100006B8, 0x10000740,
 *       0x10000750, 0x10000768, 0x10000778, 0x10000788, 0x100007A0,
 *       0x100007B8, 0x100007D0, 0x100007E0, 0x100007F8, 0x10000808,
 *       0x10000820, 0x10000838, 0x10000850, 0x10000868, 0x10000880,
 *       0x10000890, 0x100008A0, 0x100008B0, 0x100008C0, 0x100008D0,
 *       0x100008E8, 0x100008F8, 0x10000908, 0x100032C8, 0x100032E0,
 *       0x100032F8, 0x10003310, 0x10003328, 0x10003340, 0x10003358,
 *       0x10003378, 0x100033F0, 0x10003400, 0x10003418, 0x10003528,
 *       0x10003580, 0x10005BD8, 0x10005BE8, 0x10005BF8, 0x10005C10,
 *       0x10005C20, 0x10005C30, 0x10005C48, 0x10005C58, 0x10005C70,
 *       0x10005C88, 0x10005C98, 0x10005CA8, 0x10005CB8, 0x10005CD8,
 *       0x10005CF8, 0x10005D10, 0x10005D20, 0x10005D38, 0x10005D50,
 *       0x10005D60, 0x10005D70, 0x10005D80, 0x10005D98, 0x10005DB0
 *
 * What the code does
 * ------------------
 * It calls `sub_118A0` and passes it its first argument. It then calls
 * `sub_12A50` and passes it three arguments: its first argument; 0; and
 * 0. It then calls `sub_10FC0` and passes it two arguments: its first
 * argument and 0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string `"LEVEL_METROPOLIS"`; and the
 * float constant 0.0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string `"LEVEL_COBALIA"`; and the
 * float constant 1.0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string `"LEVEL_STRATUS_CITY"`; and
 * the float constant 2.0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string `"LEVEL_FASTOON"`; and the
 * float constant 3.0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string `"LEVEL_SPACE_COMBAT_I"`; and
 * the float constant 4.0. It then calls `sub_12990` and passes it three
 * arguments: its first argument; the string
 * `"LEVEL_IMPERIAL_FIGHT_FEST"`; and the float constant 5.0. It then
 * calls `sub_12990` and passes it three arguments: its first argument;
 * the string `"LEVEL_APOGEE_SPACE_STATION"`; and the float constant 6.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_PIRATE_BASE"`; and the float constant 7.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_SPACE_COMBAT_II"`; and the float constant
 * 8.0. It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_RYKAN_V"`; and the float constant 9.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_SARGASSO"`; and the float constant 10.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_IRIS"`; and the float constant 11.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"LEVEL_ZORDOOM_PRISON"`; and the float constant
 * 12.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"LEVEL_SPACE_COMBAT_III"`; and the float
 * constant 13.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_KERCHU_CITY"`; and the float
 * constant 14.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_SLAGS_FLEET"`; and the float
 * constant 15.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_CRAGMITE_RUINS"`; and the float
 * constant 16.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_MERIDIAN_CITY"`; and the float
 * constant 17.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_FASTOON_II"`; and the float
 * constant 18.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"LEVEL_COUNT"`; and the float constant
 * 19.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"SECTOR_SOLANA"`; and the float constant
 * 0.0. It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"SECTOR_CERULEAN"`; and the float constant 1.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"SECTOR_VERDIGRIS"`; and the float constant 2.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"SECTOR_PRAXUS"`; and the float constant 3.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"SECTOR_COUNT"`; and the float constant 4.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_HELI_PACK"`; and the float constant 0.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_THRUSTER_PACK"`; and the float constant 1.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_HYDRO_PACK"`; and the float constant 2.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_GRIND_BOOTS"`; and the float constant 3.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_GRAVITY_BOOTS"`; and the float constant 4.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_CHARGE_BOOTS"`; and the float constant 5.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_TREASURE_MAPPER"`; and the float constant
 * 6.0. It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_BOX_BASHER"`; and the float constant 7.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_ARMOR_MAGNETIZER"`; and the float constant
 * 8.0. It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_O2_MASK"`; and the float constant 9.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_QWARK_INFO_BOT"`; and the float constant
 * 10.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"OBJ_GOLDEN_GROOVITRON"`; and the float
 * constant 11.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"OBJ_VERDIGRIS_UPGRADE"`; and the float
 * constant 12.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"OBJ_PRAXUS_UPGRADE"`; and the float
 * constant 13.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"OBJ_HEXAGONAL_WASHER"`; and the float
 * constant 14.0. It then calls `sub_12990` and passes it three arguments:
 * its first argument; the string `"OBJ_STATUES"`; and the float constant
 * 15.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"OBJ_SOULS"`; and the float constant 16.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_SHIP_PARTS"`; and the float constant 17.0.
 * It then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_TURRETS"`; and the float constant 18.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_TIMER"`; and the float constant 19.0. It
 * then calls `sub_12990` and passes it three arguments: its first
 * argument; the string `"OBJ_TIMER_DETONATOR"`; and the float constant
 * 20.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"OBJ_TIMER_CLOCK"`; and the float constant
 * 21.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"OBJ_ARENA_COUNT"`; and the float constant
 * 22.0. It then calls `sub_12990` and passes it three arguments: its
 * first argument; the string `"OBJ_TYPE_COUNT"`; and the float constant
 * 23.0. It then calls `sub_12EC0` and passes it three arguments: its
 * first argument; the string `"exit_galactic_map"`; and the address of
 * the function `sub_39D30`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"load_level"`; and the
 * address of the function `sub_39C78`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"is_level_visitable"`; and the address of the function `sub_39BA0`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"is_level_visible"`; and the address of the
 * function `sub_39AC8`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"is_level_seen"`; and the
 * address of the function `sub_399F0`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"get_next_level"`; and the address of the function `sub_39938`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"get_level_name"`; and the address of the
 * function `sub_39860`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"get_level_image"`; and the
 * address of the function `sub_39788`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"get_location_name"`; and the address of the function `sub_396B0`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"get_level_missions_completed"`; and the address
 * of the function `sub_395A0`. It then calls `sub_12EC0` and passes it
 * three arguments: its first argument; the string
 * `"get_level_missions_total"`; and the address of the function
 * `sub_39490`. It then calls `sub_12EC0` and passes it three arguments:
 * its first argument; the string `"get_level_description"`; and the
 * address of the function `sub_393B8`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"get_special_bolts_collected"`; and the address of the function
 * `sub_392A8`. It then calls `sub_12EC0` and passes it three arguments:
 * its first argument; the string `"get_special_bolts_total"`; and the
 * address of the function `sub_39198`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"get_level_sector"`; and the address of the function `sub_39088`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"get_sector_name"`; and the address of the
 * function `sub_38FB0`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"is_sector_visible"`; and
 * the address of the function `sub_38ED8`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"is_sector_visitable"`; and the address of the function `sub_38E00`.
 * It then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"get_num_missions"`; and the address of the
 * function `sub_38CF0`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"is_mission_complete"`; and
 * the address of the function `sub_38BC8`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"is_mission_optional"`; and the address of the function `sub_38AA0`.
 * It then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"is_mission_available"`; and the address of the
 * function `sub_38978`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"get_mission_name"`; and the
 * address of the function `sub_38850`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"get_mission_desc"`; and the address of the function `sub_38728`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"set_global_view"`; and the address of the
 * function `sub_38698`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"set_sector_view"`; and the
 * address of the function `sub_385E0`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"set_level_view"`; and the address of the function `sub_38528`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"set_highlight_level"`; and the address of the
 * function `sub_38470`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"set_highlight_sector"`; and
 * the address of the function `sub_383B8`. It then calls `sub_12EC0` and
 * passes it three arguments: its first argument; the string
 * `"set_highlight_off"`; and the address of the function `sub_38328`. It
 * then calls `sub_12EC0` and passes it three arguments: its first
 * argument; the string `"get_num_objects"`; and the address of the
 * function `sub_38218`. It then calls `sub_12EC0` and passes it three
 * arguments: its first argument; the string `"has_blueprint"`; and the
 * address of the function `sub_38140`. It then calls `sub_12790` and
 * passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 85 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC ------- The function reads 137 entries of the TOC, the first
 * time with `lwz r4,-0x63D8(r2)`; they follow each other, but the code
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
 * * The name.  `sub_379B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_38140(void);
extern void sub_38218(void);
extern void sub_38328(void);
extern void sub_383B8(void);
extern void sub_38470(void);
extern void sub_38528(void);
extern void sub_385E0(void);
extern void sub_38698(void);
extern void sub_38728(void);
extern void sub_38850(void);
extern void sub_38978(void);
extern void sub_38AA0(void);
extern void sub_38BC8(void);
extern void sub_38CF0(void);
extern void sub_38E00(void);
extern void sub_38ED8(void);
extern void sub_38FB0(void);
extern void sub_39088(void);
extern void sub_39198(void);
extern void sub_392A8(void);
extern void sub_393B8(void);
extern void sub_39490(void);
extern void sub_395A0(void);
extern void sub_396B0(void);
extern void sub_39788(void);
extern void sub_39860(void);
extern void sub_39938(void);
extern void sub_399F0(void);
extern void sub_39AC8(void);
extern void sub_39BA0(void);
extern void sub_39C78(void);
extern void sub_39D30(void);
extern void sub_10FC0(int, int);
extern void sub_118A0(int);
extern void sub_12790(int);
extern void sub_12990(int, const char *, float);
extern void sub_12A50(int, int, int);
extern void sub_12EC0(int, const char *, unsigned int);
}

extern "C" int sub_379B0(int p0)
{
    sub_118A0(p0);
    sub_12A50(p0, 0, 0);
    sub_10FC0(p0, 0);
    sub_12990(p0, "LEVEL_METROPOLIS", 0.0f);
    sub_12990(p0, "LEVEL_COBALIA", 1.0f);
    sub_12990(p0, "LEVEL_STRATUS_CITY", 2.0f);
    sub_12990(p0, "LEVEL_FASTOON", 3.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_I", 4.0f);
    sub_12990(p0, "LEVEL_IMPERIAL_FIGHT_FEST", 5.0f);
    sub_12990(p0, "LEVEL_APOGEE_SPACE_STATION", 6.0f);
    sub_12990(p0, "LEVEL_PIRATE_BASE", 7.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_II", 8.0f);
    sub_12990(p0, "LEVEL_RYKAN_V", 9.0f);
    sub_12990(p0, "LEVEL_SARGASSO", 10.0f);
    sub_12990(p0, "LEVEL_IRIS", 11.0f);
    sub_12990(p0, "LEVEL_ZORDOOM_PRISON", 12.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_III", 13.0f);
    sub_12990(p0, "LEVEL_KERCHU_CITY", 14.0f);
    sub_12990(p0, "LEVEL_SLAGS_FLEET", 15.0f);
    sub_12990(p0, "LEVEL_CRAGMITE_RUINS", 16.0f);
    sub_12990(p0, "LEVEL_MERIDIAN_CITY", 17.0f);
    sub_12990(p0, "LEVEL_FASTOON_II", 18.0f);
    sub_12990(p0, "LEVEL_COUNT", 19.0f);
    sub_12990(p0, "SECTOR_SOLANA", 0.0f);
    sub_12990(p0, "SECTOR_CERULEAN", 1.0f);
    sub_12990(p0, "SECTOR_VERDIGRIS", 2.0f);
    sub_12990(p0, "SECTOR_PRAXUS", 3.0f);
    sub_12990(p0, "SECTOR_COUNT", 4.0f);
    sub_12990(p0, "OBJ_HELI_PACK", 0.0f);
    sub_12990(p0, "OBJ_THRUSTER_PACK", 1.0f);
    sub_12990(p0, "OBJ_HYDRO_PACK", 2.0f);
    sub_12990(p0, "OBJ_GRIND_BOOTS", 3.0f);
    sub_12990(p0, "OBJ_GRAVITY_BOOTS", 4.0f);
    sub_12990(p0, "OBJ_CHARGE_BOOTS", 5.0f);
    sub_12990(p0, "OBJ_TREASURE_MAPPER", 6.0f);
    sub_12990(p0, "OBJ_BOX_BASHER", 7.0f);
    sub_12990(p0, "OBJ_ARMOR_MAGNETIZER", 8.0f);
    sub_12990(p0, "OBJ_O2_MASK", 9.0f);
    sub_12990(p0, "OBJ_QWARK_INFO_BOT", 10.0f);
    sub_12990(p0, "OBJ_GOLDEN_GROOVITRON", 11.0f);
    sub_12990(p0, "OBJ_VERDIGRIS_UPGRADE", 12.0f);
    sub_12990(p0, "OBJ_PRAXUS_UPGRADE", 13.0f);
    sub_12990(p0, "OBJ_HEXAGONAL_WASHER", 14.0f);
    sub_12990(p0, "OBJ_STATUES", 15.0f);
    sub_12990(p0, "OBJ_SOULS", 16.0f);
    sub_12990(p0, "OBJ_SHIP_PARTS", 17.0f);
    sub_12990(p0, "OBJ_TURRETS", 18.0f);
    sub_12990(p0, "OBJ_TIMER", 19.0f);
    sub_12990(p0, "OBJ_TIMER_DETONATOR", 20.0f);
    sub_12990(p0, "OBJ_TIMER_CLOCK", 21.0f);
    sub_12990(p0, "OBJ_ARENA_COUNT", 22.0f);
    sub_12990(p0, "OBJ_TYPE_COUNT", 23.0f);
    sub_12EC0(p0, "exit_galactic_map", (unsigned int)sub_39D30);
    sub_12EC0(p0, "load_level", (unsigned int)sub_39C78);
    sub_12EC0(p0, "is_level_visitable", (unsigned int)sub_39BA0);
    sub_12EC0(p0, "is_level_visible", (unsigned int)sub_39AC8);
    sub_12EC0(p0, "is_level_seen", (unsigned int)sub_399F0);
    sub_12EC0(p0, "get_next_level", (unsigned int)sub_39938);
    sub_12EC0(p0, "get_level_name", (unsigned int)sub_39860);
    sub_12EC0(p0, "get_level_image", (unsigned int)sub_39788);
    sub_12EC0(p0, "get_location_name", (unsigned int)sub_396B0);
    sub_12EC0(p0, "get_level_missions_completed", (unsigned int)sub_395A0);
    sub_12EC0(p0, "get_level_missions_total", (unsigned int)sub_39490);
    sub_12EC0(p0, "get_level_description", (unsigned int)sub_393B8);
    sub_12EC0(p0, "get_special_bolts_collected", (unsigned int)sub_392A8);
    sub_12EC0(p0, "get_special_bolts_total", (unsigned int)sub_39198);
    sub_12EC0(p0, "get_level_sector", (unsigned int)sub_39088);
    sub_12EC0(p0, "get_sector_name", (unsigned int)sub_38FB0);
    sub_12EC0(p0, "is_sector_visible", (unsigned int)sub_38ED8);
    sub_12EC0(p0, "is_sector_visitable", (unsigned int)sub_38E00);
    sub_12EC0(p0, "get_num_missions", (unsigned int)sub_38CF0);
    sub_12EC0(p0, "is_mission_complete", (unsigned int)sub_38BC8);
    sub_12EC0(p0, "is_mission_optional", (unsigned int)sub_38AA0);
    sub_12EC0(p0, "is_mission_available", (unsigned int)sub_38978);
    sub_12EC0(p0, "get_mission_name", (unsigned int)sub_38850);
    sub_12EC0(p0, "get_mission_desc", (unsigned int)sub_38728);
    sub_12EC0(p0, "set_global_view", (unsigned int)sub_38698);
    sub_12EC0(p0, "set_sector_view", (unsigned int)sub_385E0);
    sub_12EC0(p0, "set_level_view", (unsigned int)sub_38528);
    sub_12EC0(p0, "set_highlight_level", (unsigned int)sub_38470);
    sub_12EC0(p0, "set_highlight_sector", (unsigned int)sub_383B8);
    sub_12EC0(p0, "set_highlight_off", (unsigned int)sub_38328);
    sub_12EC0(p0, "get_num_objects", (unsigned int)sub_38218);
    sub_12EC0(p0, "has_blueprint", (unsigned int)sub_38140);
    sub_12790(p0);
    return 1;
}
