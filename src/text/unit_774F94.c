/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_774F94`
 * Address  : 0x00774F94
 * Extent   : 0x00774F94 .. 0x00775880 (2284 bytes, 571 instructions)
 * Symbol   : `sub_775880`
 * Address  : 0x00775880
 * Extent   : 0x00775880 .. 0x00775890 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC15C (disc)
 * File TOC : 0x008581DC (disc)
 * Global   : `g_101368B0`, at 0x101368B0 (disc)
 * Global   : `g_108505E8`, at 0x108505E8 (disc)
 * Global   : `g_108505EC`, at 0x108505EC (disc)
 * Global   : `g_108505E0`, at 0x108505E0 (disc)
 * Global   : `g_108505D8`, at 0x108505D8 (disc)
 * Global   : `g_108505DC`, at 0x108505DC (disc)
 * Global   : `g_108505D4`, at 0x108505D4 (disc)
 * Global   : `g_108505E4`, at 0x108505E4 (disc)
 * Global   : `g_108505D0`, at 0x108505D0 (disc)
 * Global   : `g_108505C8`, at 0x108505C8 (disc)
 * Global   : `g_108505C0`, at 0x108505C0 (disc)
 * Global   : `g_108505B8`, at 0x108505B8 (disc)
 * Global   : `g_108505B4`, at 0x108505B4 (disc)
 * Global   : `g_108505BC`, at 0x108505BC (disc)
 * Global   : `g_108505B0`, at 0x108505B0 (disc)
 * Global   : `g_108505CC`, at 0x108505CC (disc)
 * Global   : `g_108505C4`, at 0x108505C4 (disc)
 * Global   : `g_10850580`, at 0x10850580 (disc)
 * Global   : `g_10850584`, at 0x10850584 (disc)
 * Global   : `g_1085057C`, at 0x1085057C (disc)
 * Global   : `g_108505A8`, at 0x108505A8 (disc)
 * Global   : `g_10850594`, at 0x10850594 (disc)
 * Global   : `g_10850588`, at 0x10850588 (disc)
 * Global   : `g_108505A4`, at 0x108505A4 (disc)
 * Global   : `g_10850598`, at 0x10850598 (disc)
 * Global   : `g_108505AC`, at 0x108505AC (disc)
 * Global   : `g_108505A0`, at 0x108505A0 (disc)
 * Global   : `g_10850590`, at 0x10850590 (disc)
 * Global   : `g_1085059C`, at 0x1085059C (disc)
 * Global   : `g_10850578`, at 0x10850578 (disc)
 * Global   : `g_1085058C`, at 0x1085058C (disc)
 * Global   : `g_10850574`, at 0x10850574 (disc)
 * Global   : `g_10850570`, at 0x10850570 (disc)
 * Global   : `g_1085056C`, at 0x1085056C (disc)
 * Global   : `g_10850568`, at 0x10850568 (disc)
 * Global   : `g_10850554`, at 0x10850554 (disc)
 * Global   : `g_10850540`, at 0x10850540 (disc)
 * Global   : `g_10850564`, at 0x10850564 (disc)
 * Global   : `g_1085054C`, at 0x1085054C (disc)
 * Global   : `g_1085053C`, at 0x1085053C (disc)
 * Global   : `g_10850550`, at 0x10850550 (disc)
 * Global   : `g_10850544`, at 0x10850544 (disc)
 * Global   : `g_10850548`, at 0x10850548 (disc)
 * Global   : `g_1085055C`, at 0x1085055C (disc)
 * Global   : `g_10850560`, at 0x10850560 (disc)
 * Global   : `g_10850558`, at 0x10850558 (disc)
 * Global   : `g_10850520`, at 0x10850520 (disc)
 * Global   : `g_1085051C`, at 0x1085051C (disc)
 * Global   : `g_10850530`, at 0x10850530 (disc)
 * Global   : `g_10850514`, at 0x10850514 (disc)
 * Global   : `g_10850538`, at 0x10850538 (disc)
 * Global   : `g_10850528`, at 0x10850528 (disc)
 * Global   : `g_1085052C`, at 0x1085052C (disc)
 * Global   : `g_10850534`, at 0x10850534 (disc)
 * Global   : `g_10850524`, at 0x10850524 (disc)
 * Global   : `g_10850518`, at 0x10850518 (disc)
 * Global   : `g_10850510`, at 0x10850510 (disc)
 * Global   : `g_1085050C`, at 0x1085050C (disc)
 * Global   : `g_108504F8`, at 0x108504F8 (disc)
 * Global   : `g_108504F4`, at 0x108504F4 (disc)
 * Global   : `g_10850500`, at 0x10850500 (disc)
 * Global   : `g_10850508`, at 0x10850508 (disc)
 * Global   : `g_108504F0`, at 0x108504F0 (disc)
 * Global   : `g_10850504`, at 0x10850504 (disc)
 * Global   : `g_108504FC`, at 0x108504FC (disc)
 * Global   : `g_108504C8`, at 0x108504C8 (disc)
 * Global   : `g_108504CC`, at 0x108504CC (disc)
 * Global   : `g_108504D4`, at 0x108504D4 (disc)
 * Global   : `g_108504DC`, at 0x108504DC (disc)
 * Global   : `g_108504D8`, at 0x108504D8 (disc)
 * Global   : `g_108504BC`, at 0x108504BC (disc)
 * Global   : `g_108504D0`, at 0x108504D0 (disc)
 * Global   : `g_108504E8`, at 0x108504E8 (disc)
 * Global   : `g_108504EC`, at 0x108504EC (disc)
 * Global   : `g_108504E4`, at 0x108504E4 (disc)
 * Global   : `g_108504E0`, at 0x108504E0 (disc)
 * Global   : `g_108504C4`, at 0x108504C4 (disc)
 * Global   : `g_108504C0`, at 0x108504C0 (disc)
 * Global   : `g_1085049C`, at 0x1085049C (disc)
 * Global   : `g_108504B0`, at 0x108504B0 (disc)
 * Global   : `g_10850494`, at 0x10850494 (disc)
 * Global   : `g_10850490`, at 0x10850490 (disc)
 * Global   : `g_108504B8`, at 0x108504B8 (disc)
 * Global   : `g_108504B4`, at 0x108504B4 (disc)
 * Global   : `g_10850498`, at 0x10850498 (disc)
 * Global   : `g_1085048C`, at 0x1085048C (disc)
 * Global   : `g_10850488`, at 0x10850488 (disc)
 * Global   : `g_108504A4`, at 0x108504A4 (disc)
 * Global   : `g_108504A0`, at 0x108504A0 (disc)
 * Global   : `g_108504A8`, at 0x108504A8 (disc)
 * Global   : `g_108504AC`, at 0x108504AC (disc)
 * Global   : `g_10850454`, at 0x10850454 (disc)
 * Global   : `g_10850468`, at 0x10850468 (disc)
 * Global   : `g_10850464`, at 0x10850464 (disc)
 * Global   : `g_10850484`, at 0x10850484 (disc)
 * Global   : `g_10850440`, at 0x10850440 (disc)
 * Global   : `g_1085044C`, at 0x1085044C (disc)
 * Global   : `g_10850480`, at 0x10850480 (disc)
 * Global   : `g_1085046C`, at 0x1085046C (disc)
 * Global   : `g_10850478`, at 0x10850478 (disc)
 * Global   : `g_10850444`, at 0x10850444 (disc)
 * Global   : `g_10850474`, at 0x10850474 (disc)
 * Global   : `g_10850470`, at 0x10850470 (disc)
 * Global   : `g_1085047C`, at 0x1085047C (disc)
 * Global   : `g_10850448`, at 0x10850448 (disc)
 * Global   : `g_1085045C`, at 0x1085045C (disc)
 * Global   : `g_10850450`, at 0x10850450 (disc)
 * Global   : `g_10850460`, at 0x10850460 (disc)
 * Global   : `g_10850458`, at 0x10850458 (disc)
 * Global   : `g_1085043C`, at 0x1085043C (disc)
 * Global   : `g_10850438`, at 0x10850438 (disc)
 * Global   : `g_10850430`, at 0x10850430 (disc)
 * Global   : `g_10850434`, at 0x10850434 (disc)
 * Global   : `g_1085042C`, at 0x1085042C (disc)
 * Global   : `g_10850424`, at 0x10850424 (disc)
 * Global   : `g_10850428`, at 0x10850428 (disc)
 * Global   : `g_10850414`, at 0x10850414 (disc)
 * Global   : `g_10850418`, at 0x10850418 (disc)
 * Global   : `g_10850420`, at 0x10850420 (disc)
 * Global   : `g_1085041C`, at 0x1085041C (disc)
 * Global   : `g_10850410`, at 0x10850410 (disc)
 * Global   : `g_108503F8`, at 0x108503F8 (disc)
 * Global   : `g_108503FC`, at 0x108503FC (disc)
 * Global   : `g_1085040C`, at 0x1085040C (disc)
 * Global   : `g_10850408`, at 0x10850408 (disc)
 * Global   : `g_10850400`, at 0x10850400 (disc)
 * Global   : `g_10850404`, at 0x10850404 (disc)
 * Global   : `g_108503F0`, at 0x108503F0 (disc)
 * Global   : `g_108503F4`, at 0x108503F4 (disc)
 * Global   : `g_108503EC`, at 0x108503EC (disc)
 * Global   : `g_108503E4`, at 0x108503E4 (disc)
 * Global   : `g_108503E0`, at 0x108503E0 (disc)
 * Global   : `g_108503E8`, at 0x108503E8 (disc)
 * Global   : `g_108503DC`, at 0x108503DC (disc)
 * Global   : `g_108503D8`, at 0x108503D8 (disc)
 * Global   : `g_108503D4`, at 0x108503D4 (disc)
 * Global   : `g_108503CC`, at 0x108503CC (disc)
 * Global   : `g_108503D0`, at 0x108503D0 (disc)
 * Global   : `g_108503C8`, at 0x108503C8 (disc)
 * Global   : `g_108503C4`, at 0x108503C4 (disc)
 * Global   : `g_108503BC`, at 0x108503BC (disc)
 * Global   : `g_108503C0`, at 0x108503C0 (disc)
 * Global   : `g_108503AC`, at 0x108503AC (disc)
 * Global   : `g_108503B8`, at 0x108503B8 (disc)
 * Global   : `g_10850398`, at 0x10850398 (disc)
 * Global   : `g_108503A4`, at 0x108503A4 (disc)
 * Global   : `g_108503A8`, at 0x108503A8 (disc)
 * Global   : `g_10850394`, at 0x10850394 (disc)
 * Global   : `g_10850390`, at 0x10850390 (disc)
 * Global   : `g_108503B0`, at 0x108503B0 (disc)
 * Global   : `g_1085039C`, at 0x1085039C (disc)
 * Global   : `g_108503B4`, at 0x108503B4 (disc)
 * Global   : `g_108503A0`, at 0x108503A0 (disc)
 * Global   : `g_1085038C`, at 0x1085038C (disc)
 * Global   : `g_10850388`, at 0x10850388 (disc)
 * Global   : `g_10850384`, at 0x10850384 (disc)
 * Global   : `g_10850380`, at 0x10850380 (disc)
 * Global   : `g_10850370`, at 0x10850370 (disc)
 * Global   : `g_1085036C`, at 0x1085036C (disc)
 * Global   : `g_10850378`, at 0x10850378 (disc)
 * Global   : `g_1085037C`, at 0x1085037C (disc)
 * Global   : `g_10850374`, at 0x10850374 (disc)
 * Global   : `g_10850368`, at 0x10850368 (disc)
 * Global   : `g_10850364`, at 0x10850364 (disc)
 * Global   : `g_10850350`, at 0x10850350 (disc)
 * Global   : `g_10850358`, at 0x10850358 (disc)
 * Global   : `g_10850354`, at 0x10850354 (disc)
 * Global   : `g_10850330`, at 0x10850330 (disc)
 * Global   : `g_10850334`, at 0x10850334 (disc)
 * Global   : `g_10850338`, at 0x10850338 (disc)
 * Global   : `g_10850340`, at 0x10850340 (disc)
 * Global   : `g_10850348`, at 0x10850348 (disc)
 * Global   : `g_10850360`, at 0x10850360 (disc)
 * Global   : `g_1085034C`, at 0x1085034C (disc)
 * Global   : `g_1085035C`, at 0x1085035C (disc)
 * Global   : `g_1085033C`, at 0x1085033C (disc)
 * Global   : `g_10850344`, at 0x10850344 (disc)
 * Global   : `g_1085032C`, at 0x1085032C (disc)
 * Global   : `g_10850320`, at 0x10850320 (disc)
 * Global   : `g_10850328`, at 0x10850328 (disc)
 * Global   : `g_10850324`, at 0x10850324 (disc)
 * Global   : `g_1085031C`, at 0x1085031C (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 2300 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_774F94` fills the first word of each record for (1, 65535).
 * * `sub_775880` tail-calls the initializer with those arguments.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (2 of its 2 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct entry {
    unsigned int value;
    unsigned int other[2];
};

extern struct entry g_101368B0[];
extern const unsigned int g_108505E8;
extern const unsigned int g_108505EC;
extern const unsigned int g_108505E0;
extern const unsigned int g_108505D8;
extern const unsigned int g_108505DC;
extern const unsigned int g_108505D4;
extern const unsigned int g_108505E4;
extern const unsigned int g_108505D0;
extern const unsigned int g_108505C8;
extern const unsigned int g_108505C0;
extern const unsigned int g_108505B8;
extern const unsigned int g_108505B4;
extern const unsigned int g_108505BC;
extern const unsigned int g_108505B0;
extern const unsigned int g_108505CC;
extern const unsigned int g_108505C4;
extern const unsigned int g_10850580;
extern const unsigned int g_10850584;
extern const unsigned int g_1085057C;
extern const unsigned int g_108505A8;
extern const unsigned int g_10850594;
extern const unsigned int g_10850588;
extern const unsigned int g_108505A4;
extern const unsigned int g_10850598;
extern const unsigned int g_108505AC;
extern const unsigned int g_108505A0;
extern const unsigned int g_10850590;
extern const unsigned int g_1085059C;
extern const unsigned int g_10850578;
extern const unsigned int g_1085058C;
extern const unsigned int g_10850574;
extern const unsigned int g_10850570;
extern const unsigned int g_1085056C;
extern const unsigned int g_10850568;
extern const unsigned int g_10850554;
extern const unsigned int g_10850540;
extern const unsigned int g_10850564;
extern const unsigned int g_1085054C;
extern const unsigned int g_1085053C;
extern const unsigned int g_10850550;
extern const unsigned int g_10850544;
extern const unsigned int g_10850548;
extern const unsigned int g_1085055C;
extern const unsigned int g_10850560;
extern const unsigned int g_10850558;
extern const unsigned int g_10850520;
extern const unsigned int g_1085051C;
extern const unsigned int g_10850530;
extern const unsigned int g_10850514;
extern const unsigned int g_10850538;
extern const unsigned int g_10850528;
extern const unsigned int g_1085052C;
extern const unsigned int g_10850534;
extern const unsigned int g_10850524;
extern const unsigned int g_10850518;
extern const unsigned int g_10850510;
extern const unsigned int g_1085050C;
extern const unsigned int g_108504F8;
extern const unsigned int g_108504F4;
extern const unsigned int g_10850500;
extern const unsigned int g_10850508;
extern const unsigned int g_108504F0;
extern const unsigned int g_10850504;
extern const unsigned int g_108504FC;
extern const unsigned int g_108504C8;
extern const unsigned int g_108504CC;
extern const unsigned int g_108504D4;
extern const unsigned int g_108504DC;
extern const unsigned int g_108504D8;
extern const unsigned int g_108504BC;
extern const unsigned int g_108504D0;
extern const unsigned int g_108504E8;
extern const unsigned int g_108504EC;
extern const unsigned int g_108504E4;
extern const unsigned int g_108504E0;
extern const unsigned int g_108504C4;
extern const unsigned int g_108504C0;
extern const unsigned int g_1085049C;
extern const unsigned int g_108504B0;
extern const unsigned int g_10850494;
extern const unsigned int g_10850490;
extern const unsigned int g_108504B8;
extern const unsigned int g_108504B4;
extern const unsigned int g_10850498;
extern const unsigned int g_1085048C;
extern const unsigned int g_10850488;
extern const unsigned int g_108504A4;
extern const unsigned int g_108504A0;
extern const unsigned int g_108504A8;
extern const unsigned int g_108504AC;
extern const unsigned int g_10850454;
extern const unsigned int g_10850468;
extern const unsigned int g_10850464;
extern const unsigned int g_10850484;
extern const unsigned int g_10850440;
extern const unsigned int g_1085044C;
extern const unsigned int g_10850480;
extern const unsigned int g_1085046C;
extern const unsigned int g_10850478;
extern const unsigned int g_10850444;
extern const unsigned int g_10850474;
extern const unsigned int g_10850470;
extern const unsigned int g_1085047C;
extern const unsigned int g_10850448;
extern const unsigned int g_1085045C;
extern const unsigned int g_10850450;
extern const unsigned int g_10850460;
extern const unsigned int g_10850458;
extern const unsigned int g_1085043C;
extern const unsigned int g_10850438;
extern const unsigned int g_10850430;
extern const unsigned int g_10850434;
extern const unsigned int g_1085042C;
extern const unsigned int g_10850424;
extern const unsigned int g_10850428;
extern const unsigned int g_10850414;
extern const unsigned int g_10850418;
extern const unsigned int g_10850420;
extern const unsigned int g_1085041C;
extern const unsigned int g_10850410;
extern const unsigned int g_108503F8;
extern const unsigned int g_108503FC;
extern const unsigned int g_1085040C;
extern const unsigned int g_10850408;
extern const unsigned int g_10850400;
extern const unsigned int g_10850404;
extern const unsigned int g_108503F0;
extern const unsigned int g_108503F4;
extern const unsigned int g_108503EC;
extern const unsigned int g_108503E4;
extern const unsigned int g_108503E0;
extern const unsigned int g_108503E8;
extern const unsigned int g_108503DC;
extern const unsigned int g_108503D8;
extern const unsigned int g_108503D4;
extern const unsigned int g_108503CC;
extern const unsigned int g_108503D0;
extern const unsigned int g_108503C8;
extern const unsigned int g_108503C4;
extern const unsigned int g_108503BC;
extern const unsigned int g_108503C0;
extern const unsigned int g_108503AC;
extern const unsigned int g_108503B8;
extern const unsigned int g_10850398;
extern const unsigned int g_108503A4;
extern const unsigned int g_108503A8;
extern const unsigned int g_10850394;
extern const unsigned int g_10850390;
extern const unsigned int g_108503B0;
extern const unsigned int g_1085039C;
extern const unsigned int g_108503B4;
extern const unsigned int g_108503A0;
extern const unsigned int g_1085038C;
extern const unsigned int g_10850388;
extern const unsigned int g_10850384;
extern const unsigned int g_10850380;
extern const unsigned int g_10850370;
extern const unsigned int g_1085036C;
extern const unsigned int g_10850378;
extern const unsigned int g_1085037C;
extern const unsigned int g_10850374;
extern const unsigned int g_10850368;
extern const unsigned int g_10850364;
extern const unsigned int g_10850350;
extern const unsigned int g_10850358;
extern const unsigned int g_10850354;
extern const unsigned int g_10850330;
extern const unsigned int g_10850334;
extern const unsigned int g_10850338;
extern const unsigned int g_10850340;
extern const unsigned int g_10850348;
extern const unsigned int g_10850360;
extern const unsigned int g_1085034C;
extern const unsigned int g_1085035C;
extern const unsigned int g_1085033C;
extern const unsigned int g_10850344;
extern const unsigned int g_1085032C;
extern const unsigned int g_10850320;
extern const unsigned int g_10850328;
extern const unsigned int g_10850324;
extern const unsigned int g_1085031C;

void sub_774F94(int initialize, int priority)
{
    if (priority != 65535 || initialize != 1)
        return;

    g_101368B0[0].value = g_108505E8;
    g_101368B0[1].value = g_108505EC;
    g_101368B0[2].value = g_108505E0;
    g_101368B0[3].value = g_108505D8;
    g_101368B0[4].value = g_108505DC;
    g_101368B0[5].value = g_108505D4;
    g_101368B0[6].value = g_108505E4;
    g_101368B0[7].value = g_108505D0;
    g_101368B0[8].value = g_108505C8;
    g_101368B0[9].value = g_108505C0;
    g_101368B0[10].value = g_108505B8;
    g_101368B0[11].value = g_108505B4;
    g_101368B0[12].value = g_108505BC;
    g_101368B0[13].value = g_108505B0;
    g_101368B0[14].value = g_108505CC;
    g_101368B0[15].value = g_108505C4;
    g_101368B0[16].value = g_10850580;
    g_101368B0[17].value = g_10850584;
    g_101368B0[18].value = g_1085057C;
    g_101368B0[19].value = g_108505A8;
    g_101368B0[20].value = g_10850594;
    g_101368B0[21].value = g_10850588;
    g_101368B0[22].value = g_108505A4;
    g_101368B0[23].value = g_10850598;
    g_101368B0[24].value = g_108505AC;
    g_101368B0[25].value = g_108505A0;
    g_101368B0[26].value = g_10850590;
    g_101368B0[27].value = g_1085059C;
    g_101368B0[28].value = g_10850578;
    g_101368B0[29].value = g_1085058C;
    g_101368B0[30].value = g_10850574;
    g_101368B0[31].value = g_10850570;
    g_101368B0[32].value = g_1085056C;
    g_101368B0[33].value = g_10850568;
    g_101368B0[34].value = g_10850554;
    g_101368B0[35].value = g_10850540;
    g_101368B0[36].value = g_10850564;
    g_101368B0[37].value = g_1085054C;
    g_101368B0[38].value = g_1085053C;
    g_101368B0[39].value = g_10850550;
    g_101368B0[40].value = g_10850544;
    g_101368B0[41].value = g_10850548;
    g_101368B0[42].value = g_1085055C;
    g_101368B0[43].value = g_10850560;
    g_101368B0[44].value = g_10850558;
    g_101368B0[45].value = g_10850520;
    g_101368B0[46].value = g_1085051C;
    g_101368B0[47].value = g_10850530;
    g_101368B0[48].value = g_10850514;
    g_101368B0[49].value = g_10850538;
    g_101368B0[50].value = g_10850528;
    g_101368B0[51].value = g_1085052C;
    g_101368B0[52].value = g_10850534;
    g_101368B0[53].value = g_10850524;
    g_101368B0[54].value = g_10850518;
    g_101368B0[55].value = g_10850510;
    g_101368B0[56].value = g_1085050C;
    g_101368B0[57].value = g_108504F8;
    g_101368B0[58].value = g_108504F4;
    g_101368B0[59].value = g_10850500;
    g_101368B0[60].value = g_10850508;
    g_101368B0[61].value = g_108504F0;
    g_101368B0[62].value = g_10850504;
    g_101368B0[63].value = g_108504FC;
    g_101368B0[64].value = g_108504C8;
    g_101368B0[65].value = g_108504CC;
    g_101368B0[66].value = g_108504D4;
    g_101368B0[67].value = g_108504DC;
    g_101368B0[68].value = g_108504D8;
    g_101368B0[69].value = g_108504BC;
    g_101368B0[70].value = g_108504D0;
    g_101368B0[71].value = g_108504E8;
    g_101368B0[72].value = g_108504EC;
    g_101368B0[73].value = g_108504E4;
    g_101368B0[74].value = g_108504E0;
    g_101368B0[75].value = g_108504C4;
    g_101368B0[76].value = g_108504C0;
    g_101368B0[77].value = g_1085049C;
    g_101368B0[78].value = g_108504B0;
    g_101368B0[79].value = g_10850494;
    g_101368B0[80].value = g_10850490;
    g_101368B0[81].value = g_108504B8;
    g_101368B0[82].value = g_108504B4;
    g_101368B0[83].value = g_10850498;
    g_101368B0[84].value = g_1085048C;
    g_101368B0[85].value = g_10850488;
    g_101368B0[86].value = g_108504A4;
    g_101368B0[87].value = g_108504A0;
    g_101368B0[88].value = g_108504A8;
    g_101368B0[89].value = g_108504AC;
    g_101368B0[90].value = g_10850454;
    g_101368B0[91].value = g_10850468;
    g_101368B0[92].value = g_10850464;
    g_101368B0[93].value = g_10850484;
    g_101368B0[94].value = g_10850440;
    g_101368B0[95].value = g_1085044C;
    g_101368B0[96].value = g_10850480;
    g_101368B0[97].value = g_1085046C;
    g_101368B0[98].value = g_10850478;
    g_101368B0[99].value = g_10850444;
    g_101368B0[100].value = g_10850474;
    g_101368B0[101].value = g_10850470;
    g_101368B0[102].value = g_1085047C;
    g_101368B0[103].value = g_10850448;
    g_101368B0[104].value = g_1085045C;
    g_101368B0[105].value = g_10850450;
    g_101368B0[106].value = g_10850460;
    g_101368B0[107].value = g_10850458;
    g_101368B0[108].value = g_1085043C;
    g_101368B0[109].value = g_10850438;
    g_101368B0[110].value = g_10850430;
    g_101368B0[111].value = g_10850434;
    g_101368B0[112].value = g_1085042C;
    g_101368B0[113].value = g_10850424;
    g_101368B0[114].value = g_10850428;
    g_101368B0[115].value = g_10850414;
    g_101368B0[116].value = g_10850418;
    g_101368B0[117].value = g_10850420;
    g_101368B0[118].value = g_1085041C;
    g_101368B0[119].value = g_10850410;
    g_101368B0[120].value = g_108503F8;
    g_101368B0[121].value = g_108503FC;
    g_101368B0[122].value = g_1085040C;
    g_101368B0[123].value = g_10850408;
    g_101368B0[124].value = g_10850400;
    g_101368B0[125].value = g_10850404;
    g_101368B0[126].value = g_108503F0;
    g_101368B0[127].value = g_108503F4;
    g_101368B0[128].value = g_108503EC;
    g_101368B0[129].value = g_108503E4;
    g_101368B0[130].value = g_108503E0;
    g_101368B0[131].value = g_108503E8;
    g_101368B0[132].value = g_108503DC;
    g_101368B0[133].value = g_108503D8;
    g_101368B0[134].value = g_108503D4;
    g_101368B0[135].value = g_108503CC;
    g_101368B0[136].value = g_108503D0;
    g_101368B0[137].value = g_108503C8;
    g_101368B0[138].value = g_108503C4;
    g_101368B0[139].value = g_108503BC;
    g_101368B0[140].value = g_108503C0;
    g_101368B0[141].value = g_108503AC;
    g_101368B0[142].value = g_108503B8;
    g_101368B0[143].value = g_10850398;
    g_101368B0[144].value = g_108503A4;
    g_101368B0[145].value = g_108503A8;
    g_101368B0[146].value = g_10850394;
    g_101368B0[147].value = g_10850390;
    g_101368B0[148].value = g_108503B0;
    g_101368B0[149].value = g_1085039C;
    g_101368B0[150].value = g_108503B4;
    g_101368B0[151].value = g_108503A0;
    g_101368B0[152].value = g_1085038C;
    g_101368B0[153].value = g_10850388;
    g_101368B0[154].value = g_10850384;
    g_101368B0[155].value = g_10850380;
    g_101368B0[156].value = g_10850370;
    g_101368B0[157].value = g_1085036C;
    g_101368B0[158].value = g_10850378;
    g_101368B0[159].value = g_1085037C;
    g_101368B0[160].value = g_10850374;
    g_101368B0[161].value = g_10850368;
    g_101368B0[162].value = g_10850364;
    g_101368B0[163].value = g_10850350;
    g_101368B0[164].value = g_10850358;
    g_101368B0[165].value = g_10850354;
    g_101368B0[166].value = g_10850330;
    g_101368B0[167].value = g_10850334;
    g_101368B0[168].value = g_10850338;
    g_101368B0[169].value = g_10850340;
    g_101368B0[170].value = g_10850348;
    g_101368B0[171].value = g_10850360;
    g_101368B0[172].value = g_1085034C;
    g_101368B0[173].value = g_1085035C;
    g_101368B0[174].value = g_1085033C;
    g_101368B0[175].value = g_10850344;
    g_101368B0[176].value = g_1085032C;
    g_101368B0[177].value = g_10850320;
    g_101368B0[178].value = g_10850328;
    g_101368B0[179].value = g_10850324;
    g_101368B0[180].value = g_1085031C;
}

void sub_775880(void)
{
    sub_774F94(1, (unsigned short)-1);
}
