/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Each body creates a frame and returns zero after the three calls.
 * The names are the strings selected by the retail TOC base and offsets.
 * Definitions follow ascending source-line arguments. At -O2 the compiler
 * anchors the __func__ objects and places them in reverse definition order.
 * The BossAsteroidCrusherConfig and WeaponConfig definitions provide the
 * leading names of the string pool as compilation context.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `sub_10440`, at 0x00010440 (disc)
 * Callee   : `sub_12570`, at 0x00012570 (disc)
 * Global   : `lua_config_methods_file`, at 0x10019668 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890070 (disc)
 * Strings  : 0x100062E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Symbol   : `tolua_collect_WeaponConfig`
 * Address  : 0x000B5B08 (disc)
 * Extent   : 0x000B5B08 .. 0x000B5B68 (96 bytes, 24 instructions)
 * Symbol   : `tolua_collect_BossAsteroidCrusherConfig`
 * Address  : 0x000B5B68 (disc)
 * Extent   : 0x000B5B68 .. 0x000B5BCC (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_SpaceDestructibleConfig`
 * Address  : 0x000B5BD0 (disc)
 * Extent   : 0x000B5BD0 .. 0x000B5C34 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_BossGraveRobberConfig`
 * Address  : 0x000B5C38 (disc)
 * Extent   : 0x000B5C38 .. 0x000B5C9C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_SpaceHealingObjectConfig`
 * Address  : 0x000B5CA0 (disc)
 * Extent   : 0x000B5CA0 .. 0x000B5D04 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_ArmorVendorConfig`
 * Address  : 0x000B5D08 (disc)
 * Extent   : 0x000B5D08 .. 0x000B5D6C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_DifficultySegmentConfig`
 * Address  : 0x000B5D70 (disc)
 * Extent   : 0x000B5D70 .. 0x000B5DD4 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_BossSolarHarvesterConfig`
 * Address  : 0x000B5DD8 (disc)
 * Extent   : 0x000B5DD8 .. 0x000B5E3C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_DifficultyLevelConfig`
 * Address  : 0x000B5E40 (disc)
 * Extent   : 0x000B5E40 .. 0x000B5EA4 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_LevelConfig`
 * Address  : 0x000B5EA8 (disc)
 * Extent   : 0x000B5EA8 .. 0x000B5F0C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_SpaceCombatConfig`
 * Address  : 0x000B5F10 (disc)
 * Extent   : 0x000B5F10 .. 0x000B5F74 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_DifficultyConfig`
 * Address  : 0x000B5F78 (disc)
 * Extent   : 0x000B5F78 .. 0x000B5FDC (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_ArmorConfig`
 * Address  : 0x000B5FE0 (disc)
 * Extent   : 0x000B5FE0 .. 0x000B6044 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_BotConfig`
 * Address  : 0x000B6048 (disc)
 * Extent   : 0x000B6048 .. 0x000B60AC (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_WeaponVendorConfig`
 * Address  : 0x000B60B0 (disc)
 * Extent   : 0x000B60B0 .. 0x000B6114 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_HeroConfig`
 * Address  : 0x000B6118 (disc)
 * Extent   : 0x000B6118 .. 0x000B617C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_HazardConfig`
 * Address  : 0x000B6180 (disc)
 * Extent   : 0x000B6180 .. 0x000B61E4 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_SpaceBattleShipTurretConfig`
 * Address  : 0x000B61E8 (disc)
 * Extent   : 0x000B61E8 .. 0x000B624C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_ArenaConfig`
 * Address  : 0x000B6250 (disc)
 * Extent   : 0x000B6250 .. 0x000B62B4 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_SpaceHeroConfig`
 * Address  : 0x000B62B8 (disc)
 * Extent   : 0x000B62B8 .. 0x000B631C (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_MonolithicConfig`
 * Address  : 0x000B6320 (disc)
 * Extent   : 0x000B6320 .. 0x000B6384 (100 bytes, 25 instructions)
 * Symbol   : `tolua_collect_WeaponModConfig`
 * Address  : 0x000B6388 (disc)
 * Extent   : 0x000B6388 .. 0x000B63EC (100 bytes, 25 instructions)
 *
 *     python tools/verify_bodies.py --disc-only config_collectors.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct lua_State lua_State;

extern "C" void *sub_11F20(lua_State *, int, void *);
extern "C" void sub_10440(void *, const char *, int, const char *);
extern "C" void sub_12570(lua_State *);
extern const char lua_config_methods_file[];

extern "C" int tolua_collect_WeaponModConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 37, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_MonolithicConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 46, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_SpaceHeroConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 55, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_ArenaConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 64, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_SpaceBattleShipTurretConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 73, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_HazardConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 82, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_HeroConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 91, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_WeaponVendorConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 100, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_BotConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 109, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_ArmorConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 118, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_DifficultyConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 127, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_SpaceCombatConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 136, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_LevelConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 145, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_DifficultyLevelConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 154, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_BossSolarHarvesterConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 163, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_DifficultySegmentConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 172, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_ArmorVendorConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 181, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_SpaceHealingObjectConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 190, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_BossGraveRobberConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 199, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_SpaceDestructibleConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 208, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_BossAsteroidCrusherConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 217, __func__);
    sub_12570(state);
    return 0;
}

extern "C" int tolua_collect_WeaponConfig(lua_State *state)
{
    sub_10440(sub_11F20(state, 1, 0), lua_config_methods_file, 226, __func__);
    sub_12570(state);
    return 0;
}
