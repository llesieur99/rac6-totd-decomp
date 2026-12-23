/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 212 functions of one source file: routines of the file and the
 * functions that call them.  `sub_276D48`, which 190 of them call;
 * `sub_278878`, which 18 of them call; `sub_276E28`, which three of them
 * call; four others.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_276D28`
 * Address  : 0x00276D28
 * Extent   : 0x00276D28 .. 0x00276D48 (32 bytes, 8 instructions)
 * Symbol   : `sub_276D48`
 * Address  : 0x00276D48
 * Extent   : 0x00276D48 .. 0x00276D9C (84 bytes, 21 instructions)
 * Symbol   : `sub_276DE8`
 * Address  : 0x00276DE8
 * Extent   : 0x00276DE8 .. 0x00276E18 (48 bytes, 12 instructions)
 * Symbol   : `sub_276E28`
 * Address  : 0x00276E28
 * Extent   : 0x00276E28 .. 0x00276E50 (40 bytes, 10 instructions)
 * Symbol   : `sub_277130`
 * Address  : 0x00277130
 * Extent   : 0x00277130 .. 0x00277168 (56 bytes, 14 instructions)
 * Symbol   : `sub_277948`
 * Address  : 0x00277948
 * Extent   : 0x00277948 .. 0x00277988 (64 bytes, 16 instructions)
 * Symbol   : `sub_277DA0`
 * Address  : 0x00277DA0
 * Extent   : 0x00277DA0 .. 0x00277E28 (136 bytes, 34 instructions)
 * Symbol   : `sub_277E28`
 * Address  : 0x00277E28
 * Extent   : 0x00277E28 .. 0x00277EB0 (136 bytes, 34 instructions)
 * Symbol   : `sub_278150`
 * Address  : 0x00278150
 * Extent   : 0x00278150 .. 0x00278194 (68 bytes, 17 instructions)
 * Symbol   : `sub_278198`
 * Address  : 0x00278198
 * Extent   : 0x00278198 .. 0x002781DC (68 bytes, 17 instructions)
 * Symbol   : `sub_2781E0`
 * Address  : 0x002781E0
 * Extent   : 0x002781E0 .. 0x00278250 (112 bytes, 28 instructions)
 * Symbol   : `sub_278878`
 * Address  : 0x00278878
 * Extent   : 0x00278878 .. 0x002788B4 (60 bytes, 15 instructions)
 * Symbol   : `sub_2788B8`
 * Address  : 0x002788B8
 * Extent   : 0x002788B8 .. 0x002788E4 (44 bytes, 11 instructions)
 * Symbol   : `sub_279118`
 * Address  : 0x00279118
 * Extent   : 0x00279118 .. 0x00279158 (64 bytes, 16 instructions)
 * Symbol   : `sub_279158`
 * Address  : 0x00279158
 * Extent   : 0x00279158 .. 0x002791A4 (76 bytes, 19 instructions)
 * Symbol   : `sub_2791A8`
 * Address  : 0x002791A8
 * Extent   : 0x002791A8 .. 0x00279220 (120 bytes, 30 instructions)
 * Symbol   : `sub_279310`
 * Address  : 0x00279310
 * Extent   : 0x00279310 .. 0x002793C8 (184 bytes, 46 instructions)
 * Symbol   : `sub_2793C8`
 * Address  : 0x002793C8
 * Extent   : 0x002793C8 .. 0x002794A0 (216 bytes, 54 instructions)
 * Symbol   : `sub_2794A0`
 * Address  : 0x002794A0
 * Extent   : 0x002794A0 .. 0x00279500 (96 bytes, 24 instructions)
 * Symbol   : `sub_279500`
 * Address  : 0x00279500
 * Extent   : 0x00279500 .. 0x00279578 (120 bytes, 30 instructions)
 * Symbol   : `sub_279578`
 * Address  : 0x00279578
 * Extent   : 0x00279578 .. 0x00279618 (160 bytes, 40 instructions)
 * Symbol   : `sub_279618`
 * Address  : 0x00279618
 * Extent   : 0x00279618 .. 0x00279678 (96 bytes, 24 instructions)
 * Symbol   : `sub_279678`
 * Address  : 0x00279678
 * Extent   : 0x00279678 .. 0x00279700 (136 bytes, 34 instructions)
 * Symbol   : `sub_279700`
 * Address  : 0x00279700
 * Extent   : 0x00279700 .. 0x00279798 (152 bytes, 38 instructions)
 * Symbol   : `sub_27AFD0`
 * Address  : 0x0027AFD0
 * Extent   : 0x0027AFD0 .. 0x0027B010 (64 bytes, 16 instructions)
 * Symbol   : `sub_27B010`
 * Address  : 0x0027B010
 * Extent   : 0x0027B010 .. 0x0027B050 (64 bytes, 16 instructions)
 * Symbol   : `sub_27B050`
 * Address  : 0x0027B050
 * Extent   : 0x0027B050 .. 0x0027B090 (64 bytes, 16 instructions)
 * Symbol   : `sub_27C358`
 * Address  : 0x0027C358
 * Extent   : 0x0027C358 .. 0x0027C3F0 (152 bytes, 38 instructions)
 * Symbol   : `sub_27C3F0`
 * Address  : 0x0027C3F0
 * Extent   : 0x0027C3F0 .. 0x0027C518 (296 bytes, 74 instructions)
 * Symbol   : `sub_27C6B8`
 * Address  : 0x0027C6B8
 * Extent   : 0x0027C6B8 .. 0x0027C7C0 (264 bytes, 66 instructions)
 * Symbol   : `sub_27C7C0`
 * Address  : 0x0027C7C0
 * Extent   : 0x0027C7C0 .. 0x0027C928 (360 bytes, 90 instructions)
 * Symbol   : `sub_27C928`
 * Address  : 0x0027C928
 * Extent   : 0x0027C928 .. 0x0027CA28 (256 bytes, 64 instructions)
 * Symbol   : `sub_27CA28`
 * Address  : 0x0027CA28
 * Extent   : 0x0027CA28 .. 0x0027CB20 (248 bytes, 62 instructions)
 * Symbol   : `sub_27CB20`
 * Address  : 0x0027CB20
 * Extent   : 0x0027CB20 .. 0x0027CC90 (368 bytes, 92 instructions)
 * Symbol   : `sub_27CC90`
 * Address  : 0x0027CC90
 * Extent   : 0x0027CC90 .. 0x0027CE18 (392 bytes, 98 instructions)
 * Symbol   : `sub_27CE18`
 * Address  : 0x0027CE18
 * Extent   : 0x0027CE18 .. 0x0027CF20 (264 bytes, 66 instructions)
 * Symbol   : `sub_27CF20`
 * Address  : 0x0027CF20
 * Extent   : 0x0027CF20 .. 0x0027D028 (264 bytes, 66 instructions)
 * Symbol   : `sub_27D028`
 * Address  : 0x0027D028
 * Extent   : 0x0027D028 .. 0x0027D120 (248 bytes, 62 instructions)
 * Symbol   : `sub_27D278`
 * Address  : 0x0027D278
 * Extent   : 0x0027D278 .. 0x0027D308 (144 bytes, 36 instructions)
 * Symbol   : `sub_27D490`
 * Address  : 0x0027D490
 * Extent   : 0x0027D490 .. 0x0027D588 (248 bytes, 62 instructions)
 * Symbol   : `sub_27DFC8`
 * Address  : 0x0027DFC8
 * Extent   : 0x0027DFC8 .. 0x0027E158 (400 bytes, 100 instructions)
 * Symbol   : `sub_27E3D0`
 * Address  : 0x0027E3D0
 * Extent   : 0x0027E3D0 .. 0x0027E46C (156 bytes, 39 instructions)
 * Symbol   : `sub_27F9C0`
 * Address  : 0x0027F9C0
 * Extent   : 0x0027F9C0 .. 0x0027FA40 (128 bytes, 32 instructions)
 * Symbol   : `sub_27FA40`
 * Address  : 0x0027FA40
 * Extent   : 0x0027FA40 .. 0x0027FAD0 (144 bytes, 36 instructions)
 * Symbol   : `sub_27FF50`
 * Address  : 0x0027FF50
 * Extent   : 0x0027FF50 .. 0x0027FF9C (76 bytes, 19 instructions)
 * Symbol   : `sub_27FFA0`
 * Address  : 0x0027FFA0
 * Extent   : 0x0027FFA0 .. 0x0027FFEC (76 bytes, 19 instructions)
 * Symbol   : `sub_27FFF0`
 * Address  : 0x0027FFF0
 * Extent   : 0x0027FFF0 .. 0x0028004C (92 bytes, 23 instructions)
 * Symbol   : `sub_280050`
 * Address  : 0x00280050
 * Extent   : 0x00280050 .. 0x00280094 (68 bytes, 17 instructions)
 * Symbol   : `sub_280098`
 * Address  : 0x00280098
 * Extent   : 0x00280098 .. 0x002800D8 (64 bytes, 16 instructions)
 * Symbol   : `sub_280150`
 * Address  : 0x00280150
 * Extent   : 0x00280150 .. 0x002801F0 (160 bytes, 40 instructions)
 * Symbol   : `sub_2801F0`
 * Address  : 0x002801F0
 * Extent   : 0x002801F0 .. 0x002802A8 (184 bytes, 46 instructions)
 * Symbol   : `sub_280368`
 * Address  : 0x00280368
 * Extent   : 0x00280368 .. 0x002803C0 (88 bytes, 22 instructions)
 * Symbol   : `sub_2803C0`
 * Address  : 0x002803C0
 * Extent   : 0x002803C0 .. 0x00280404 (68 bytes, 17 instructions)
 * Symbol   : `sub_280408`
 * Address  : 0x00280408
 * Extent   : 0x00280408 .. 0x00280448 (64 bytes, 16 instructions)
 * Symbol   : `sub_280448`
 * Address  : 0x00280448
 * Extent   : 0x00280448 .. 0x00280498 (80 bytes, 20 instructions)
 * Symbol   : `sub_280498`
 * Address  : 0x00280498
 * Extent   : 0x00280498 .. 0x002804E8 (80 bytes, 20 instructions)
 * Symbol   : `sub_2807E0`
 * Address  : 0x002807E0
 * Extent   : 0x002807E0 .. 0x002808B4 (212 bytes, 53 instructions)
 * Symbol   : `sub_2808B8`
 * Address  : 0x002808B8
 * Extent   : 0x002808B8 .. 0x002808F8 (64 bytes, 16 instructions)
 * Symbol   : `sub_2808F8`
 * Address  : 0x002808F8
 * Extent   : 0x002808F8 .. 0x00280998 (160 bytes, 40 instructions)
 * Symbol   : `sub_280998`
 * Address  : 0x00280998
 * Extent   : 0x00280998 .. 0x00280A60 (200 bytes, 50 instructions)
 * Symbol   : `sub_280A60`
 * Address  : 0x00280A60
 * Extent   : 0x00280A60 .. 0x00280AA0 (64 bytes, 16 instructions)
 * Symbol   : `sub_280AA0`
 * Address  : 0x00280AA0
 * Extent   : 0x00280AA0 .. 0x00280AE0 (64 bytes, 16 instructions)
 * Symbol   : `sub_280AE0`
 * Address  : 0x00280AE0
 * Extent   : 0x00280AE0 .. 0x00280B58 (120 bytes, 30 instructions)
 * Symbol   : `sub_280B58`
 * Address  : 0x00280B58
 * Extent   : 0x00280B58 .. 0x00280BD0 (120 bytes, 30 instructions)
 * Symbol   : `sub_280E30`
 * Address  : 0x00280E30
 * Extent   : 0x00280E30 .. 0x00280E88 (88 bytes, 22 instructions)
 * Symbol   : `sub_280E88`
 * Address  : 0x00280E88
 * Extent   : 0x00280E88 .. 0x00280F18 (144 bytes, 36 instructions)
 * Symbol   : `sub_280F18`
 * Address  : 0x00280F18
 * Extent   : 0x00280F18 .. 0x00280F5C (68 bytes, 17 instructions)
 * Symbol   : `sub_280F60`
 * Address  : 0x00280F60
 * Extent   : 0x00280F60 .. 0x00281004 (164 bytes, 41 instructions)
 * Symbol   : `sub_2812F8`
 * Address  : 0x002812F8
 * Extent   : 0x002812F8 .. 0x00281340 (72 bytes, 18 instructions)
 * Symbol   : `sub_281340`
 * Address  : 0x00281340
 * Extent   : 0x00281340 .. 0x00281418 (216 bytes, 54 instructions)
 * Symbol   : `sub_281418`
 * Address  : 0x00281418
 * Extent   : 0x00281418 .. 0x00281498 (128 bytes, 32 instructions)
 * Symbol   : `sub_281498`
 * Address  : 0x00281498
 * Extent   : 0x00281498 .. 0x00281508 (112 bytes, 28 instructions)
 * Symbol   : `sub_281508`
 * Address  : 0x00281508
 * Extent   : 0x00281508 .. 0x002815B8 (176 bytes, 44 instructions)
 * Symbol   : `sub_2815B8`
 * Address  : 0x002815B8
 * Extent   : 0x002815B8 .. 0x00281620 (104 bytes, 26 instructions)
 * Symbol   : `sub_281620`
 * Address  : 0x00281620
 * Extent   : 0x00281620 .. 0x002816A0 (128 bytes, 32 instructions)
 * Symbol   : `sub_2816A0`
 * Address  : 0x002816A0
 * Extent   : 0x002816A0 .. 0x00281720 (128 bytes, 32 instructions)
 * Symbol   : `sub_281968`
 * Address  : 0x00281968
 * Extent   : 0x00281968 .. 0x00281A58 (240 bytes, 60 instructions)
 * Symbol   : `sub_281A58`
 * Address  : 0x00281A58
 * Extent   : 0x00281A58 .. 0x00281B08 (176 bytes, 44 instructions)
 * Symbol   : `sub_281DD0`
 * Address  : 0x00281DD0
 * Extent   : 0x00281DD0 .. 0x00281EB0 (224 bytes, 56 instructions)
 * Symbol   : `sub_281EB0`
 * Address  : 0x00281EB0
 * Extent   : 0x00281EB0 .. 0x00281F74 (196 bytes, 49 instructions)
 * Symbol   : `sub_281F78`
 * Address  : 0x00281F78
 * Extent   : 0x00281F78 .. 0x00282048 (208 bytes, 52 instructions)
 * Symbol   : `sub_282048`
 * Address  : 0x00282048
 * Extent   : 0x00282048 .. 0x00282118 (208 bytes, 52 instructions)
 * Symbol   : `sub_282118`
 * Address  : 0x00282118
 * Extent   : 0x00282118 .. 0x002821E8 (208 bytes, 52 instructions)
 * Symbol   : `sub_282AF8`
 * Address  : 0x00282AF8
 * Extent   : 0x00282AF8 .. 0x00282BCC (212 bytes, 53 instructions)
 * Symbol   : `sub_282BD0`
 * Address  : 0x00282BD0
 * Extent   : 0x00282BD0 .. 0x00282CB8 (232 bytes, 58 instructions)
 * Symbol   : `sub_282CB8`
 * Address  : 0x00282CB8
 * Extent   : 0x00282CB8 .. 0x00282DD8 (288 bytes, 72 instructions)
 * Symbol   : `sub_282DD8`
 * Address  : 0x00282DD8
 * Extent   : 0x00282DD8 .. 0x00282EBC (228 bytes, 57 instructions)
 * Symbol   : `sub_282EC0`
 * Address  : 0x00282EC0
 * Extent   : 0x00282EC0 .. 0x00282F84 (196 bytes, 49 instructions)
 * Symbol   : `sub_282F88`
 * Address  : 0x00282F88
 * Extent   : 0x00282F88 .. 0x0028305C (212 bytes, 53 instructions)
 * Symbol   : `sub_283060`
 * Address  : 0x00283060
 * Extent   : 0x00283060 .. 0x0028313C (220 bytes, 55 instructions)
 * Symbol   : `sub_283140`
 * Address  : 0x00283140
 * Extent   : 0x00283140 .. 0x00283238 (248 bytes, 62 instructions)
 * Symbol   : `sub_283238`
 * Address  : 0x00283238
 * Extent   : 0x00283238 .. 0x00283330 (248 bytes, 62 instructions)
 * Symbol   : `sub_283330`
 * Address  : 0x00283330
 * Extent   : 0x00283330 .. 0x002833F8 (200 bytes, 50 instructions)
 * Symbol   : `sub_2834B0`
 * Address  : 0x002834B0
 * Extent   : 0x002834B0 .. 0x00283578 (200 bytes, 50 instructions)
 * Symbol   : `sub_2836E0`
 * Address  : 0x002836E0
 * Extent   : 0x002836E0 .. 0x002837A4 (196 bytes, 49 instructions)
 * Symbol   : `sub_283910`
 * Address  : 0x00283910
 * Extent   : 0x00283910 .. 0x002839D4 (196 bytes, 49 instructions)
 * Symbol   : `sub_2839D8`
 * Address  : 0x002839D8
 * Extent   : 0x002839D8 .. 0x00283A60 (136 bytes, 34 instructions)
 * Symbol   : `sub_283A60`
 * Address  : 0x00283A60
 * Extent   : 0x00283A60 .. 0x00283AF8 (152 bytes, 38 instructions)
 * Symbol   : `sub_2849F8`
 * Address  : 0x002849F8
 * Extent   : 0x002849F8 .. 0x00284AC0 (200 bytes, 50 instructions)
 * Symbol   : `sub_284AC0`
 * Address  : 0x00284AC0
 * Extent   : 0x00284AC0 .. 0x00284B98 (216 bytes, 54 instructions)
 * Symbol   : `sub_284B98`
 * Address  : 0x00284B98
 * Extent   : 0x00284B98 .. 0x00284C60 (200 bytes, 50 instructions)
 * Symbol   : `sub_284C60`
 * Address  : 0x00284C60
 * Extent   : 0x00284C60 .. 0x00284D28 (200 bytes, 50 instructions)
 * Symbol   : `sub_284D28`
 * Address  : 0x00284D28
 * Extent   : 0x00284D28 .. 0x00284DF0 (200 bytes, 50 instructions)
 * Symbol   : `sub_285018`
 * Address  : 0x00285018
 * Extent   : 0x00285018 .. 0x00285100 (232 bytes, 58 instructions)
 * Symbol   : `sub_285228`
 * Address  : 0x00285228
 * Extent   : 0x00285228 .. 0x002852FC (212 bytes, 53 instructions)
 * Symbol   : `sub_285300`
 * Address  : 0x00285300
 * Extent   : 0x00285300 .. 0x00285400 (256 bytes, 64 instructions)
 * Symbol   : `sub_285400`
 * Address  : 0x00285400
 * Extent   : 0x00285400 .. 0x002854B4 (180 bytes, 45 instructions)
 * Symbol   : `sub_2854B8`
 * Address  : 0x002854B8
 * Extent   : 0x002854B8 .. 0x0028558C (212 bytes, 53 instructions)
 * Symbol   : `sub_285590`
 * Address  : 0x00285590
 * Extent   : 0x00285590 .. 0x002856A4 (276 bytes, 69 instructions)
 * Symbol   : `sub_2856A8`
 * Address  : 0x002856A8
 * Extent   : 0x002856A8 .. 0x00285740 (152 bytes, 38 instructions)
 * Symbol   : `sub_285740`
 * Address  : 0x00285740
 * Extent   : 0x00285740 .. 0x002857D8 (152 bytes, 38 instructions)
 * Symbol   : `sub_2857D8`
 * Address  : 0x002857D8
 * Extent   : 0x002857D8 .. 0x002858B0 (216 bytes, 54 instructions)
 * Symbol   : `sub_2859B8`
 * Address  : 0x002859B8
 * Extent   : 0x002859B8 .. 0x00285AA0 (232 bytes, 58 instructions)
 * Symbol   : `sub_285AA0`
 * Address  : 0x00285AA0
 * Extent   : 0x00285AA0 .. 0x00285BA8 (264 bytes, 66 instructions)
 * Symbol   : `sub_285DA0`
 * Address  : 0x00285DA0
 * Extent   : 0x00285DA0 .. 0x00285E68 (200 bytes, 50 instructions)
 * Symbol   : `sub_285E68`
 * Address  : 0x00285E68
 * Extent   : 0x00285E68 .. 0x00285F7C (276 bytes, 69 instructions)
 * Symbol   : `sub_285F80`
 * Address  : 0x00285F80
 * Extent   : 0x00285F80 .. 0x00286048 (200 bytes, 50 instructions)
 * Symbol   : `sub_286048`
 * Address  : 0x00286048
 * Extent   : 0x00286048 .. 0x0028615C (276 bytes, 69 instructions)
 * Symbol   : `sub_286160`
 * Address  : 0x00286160
 * Extent   : 0x00286160 .. 0x0028626C (268 bytes, 67 instructions)
 * Symbol   : `sub_286270`
 * Address  : 0x00286270
 * Extent   : 0x00286270 .. 0x0028637C (268 bytes, 67 instructions)
 * Symbol   : `sub_286380`
 * Address  : 0x00286380
 * Extent   : 0x00286380 .. 0x00286448 (200 bytes, 50 instructions)
 * Symbol   : `sub_286448`
 * Address  : 0x00286448
 * Extent   : 0x00286448 .. 0x00286510 (200 bytes, 50 instructions)
 * Symbol   : `sub_286510`
 * Address  : 0x00286510
 * Extent   : 0x00286510 .. 0x002865D8 (200 bytes, 50 instructions)
 * Symbol   : `sub_2865D8`
 * Address  : 0x002865D8
 * Extent   : 0x002865D8 .. 0x002866D0 (248 bytes, 62 instructions)
 * Symbol   : `sub_2866D0`
 * Address  : 0x002866D0
 * Extent   : 0x002866D0 .. 0x002867C0 (240 bytes, 60 instructions)
 * Symbol   : `sub_287550`
 * Address  : 0x00287550
 * Extent   : 0x00287550 .. 0x00287628 (216 bytes, 54 instructions)
 * Symbol   : `sub_287628`
 * Address  : 0x00287628
 * Extent   : 0x00287628 .. 0x00287700 (216 bytes, 54 instructions)
 * Symbol   : `sub_287700`
 * Address  : 0x00287700
 * Extent   : 0x00287700 .. 0x002877D0 (208 bytes, 52 instructions)
 * Symbol   : `sub_2877D0`
 * Address  : 0x002877D0
 * Extent   : 0x002877D0 .. 0x002878C0 (240 bytes, 60 instructions)
 * Symbol   : `sub_2878C0`
 * Address  : 0x002878C0
 * Extent   : 0x002878C0 .. 0x002879AC (236 bytes, 59 instructions)
 * Symbol   : `sub_2879B0`
 * Address  : 0x002879B0
 * Extent   : 0x002879B0 .. 0x00287A94 (228 bytes, 57 instructions)
 * Symbol   : `sub_287A98`
 * Address  : 0x00287A98
 * Extent   : 0x00287A98 .. 0x00287B7C (228 bytes, 57 instructions)
 * Symbol   : `sub_288170`
 * Address  : 0x00288170
 * Extent   : 0x00288170 .. 0x002882B8 (328 bytes, 82 instructions)
 * Symbol   : `sub_2883F0`
 * Address  : 0x002883F0
 * Extent   : 0x002883F0 .. 0x00288538 (328 bytes, 82 instructions)
 * Symbol   : `sub_288538`
 * Address  : 0x00288538
 * Extent   : 0x00288538 .. 0x00288638 (256 bytes, 64 instructions)
 * Symbol   : `sub_288888`
 * Address  : 0x00288888
 * Extent   : 0x00288888 .. 0x00288988 (256 bytes, 64 instructions)
 * Symbol   : `sub_288988`
 * Address  : 0x00288988
 * Extent   : 0x00288988 .. 0x00288A98 (272 bytes, 68 instructions)
 * Symbol   : `sub_288A98`
 * Address  : 0x00288A98
 * Extent   : 0x00288A98 .. 0x00288B80 (232 bytes, 58 instructions)
 * Symbol   : `sub_288B80`
 * Address  : 0x00288B80
 * Extent   : 0x00288B80 .. 0x00288C54 (212 bytes, 53 instructions)
 * Symbol   : `sub_288C58`
 * Address  : 0x00288C58
 * Extent   : 0x00288C58 .. 0x00288D40 (232 bytes, 58 instructions)
 * Symbol   : `sub_288D40`
 * Address  : 0x00288D40
 * Extent   : 0x00288D40 .. 0x00288E14 (212 bytes, 53 instructions)
 * Symbol   : `sub_288E18`
 * Address  : 0x00288E18
 * Extent   : 0x00288E18 .. 0x00288ED4 (188 bytes, 47 instructions)
 * Symbol   : `sub_288ED8`
 * Address  : 0x00288ED8
 * Extent   : 0x00288ED8 .. 0x00288FD0 (248 bytes, 62 instructions)
 * Symbol   : `sub_288FD0`
 * Address  : 0x00288FD0
 * Extent   : 0x00288FD0 .. 0x00289108 (312 bytes, 78 instructions)
 * Symbol   : `sub_289270`
 * Address  : 0x00289270
 * Extent   : 0x00289270 .. 0x00289358 (232 bytes, 58 instructions)
 * Symbol   : `sub_289358`
 * Address  : 0x00289358
 * Extent   : 0x00289358 .. 0x00289440 (232 bytes, 58 instructions)
 * Symbol   : `sub_28B858`
 * Address  : 0x0028B858
 * Extent   : 0x0028B858 .. 0x0028B93C (228 bytes, 57 instructions)
 * Symbol   : `sub_28B940`
 * Address  : 0x0028B940
 * Extent   : 0x0028B940 .. 0x0028BA04 (196 bytes, 49 instructions)
 * Symbol   : `sub_28BA08`
 * Address  : 0x0028BA08
 * Extent   : 0x0028BA08 .. 0x0028BB10 (264 bytes, 66 instructions)
 * Symbol   : `sub_28C3E8`
 * Address  : 0x0028C3E8
 * Extent   : 0x0028C3E8 .. 0x0028C488 (160 bytes, 40 instructions)
 * Symbol   : `sub_28C488`
 * Address  : 0x0028C488
 * Extent   : 0x0028C488 .. 0x0028C510 (136 bytes, 34 instructions)
 * Symbol   : `sub_28C610`
 * Address  : 0x0028C610
 * Extent   : 0x0028C610 .. 0x0028C6F0 (224 bytes, 56 instructions)
 * Symbol   : `sub_28C6F0`
 * Address  : 0x0028C6F0
 * Extent   : 0x0028C6F0 .. 0x0028C790 (160 bytes, 40 instructions)
 * Symbol   : `sub_28C8F0`
 * Address  : 0x0028C8F0
 * Extent   : 0x0028C8F0 .. 0x0028C9B4 (196 bytes, 49 instructions)
 * Symbol   : `sub_28C9B8`
 * Address  : 0x0028C9B8
 * Extent   : 0x0028C9B8 .. 0x0028CA94 (220 bytes, 55 instructions)
 * Symbol   : `sub_28CA98`
 * Address  : 0x0028CA98
 * Extent   : 0x0028CA98 .. 0x0028CB74 (220 bytes, 55 instructions)
 * Symbol   : `sub_28CB78`
 * Address  : 0x0028CB78
 * Extent   : 0x0028CB78 .. 0x0028CC3C (196 bytes, 49 instructions)
 * Symbol   : `sub_28CC40`
 * Address  : 0x0028CC40
 * Extent   : 0x0028CC40 .. 0x0028CD44 (260 bytes, 65 instructions)
 * Symbol   : `sub_28D760`
 * Address  : 0x0028D760
 * Extent   : 0x0028D760 .. 0x0028D824 (196 bytes, 49 instructions)
 * Symbol   : `sub_28DD50`
 * Address  : 0x0028DD50
 * Extent   : 0x0028DD50 .. 0x0028DE58 (264 bytes, 66 instructions)
 * Symbol   : `sub_28DE58`
 * Address  : 0x0028DE58
 * Extent   : 0x0028DE58 .. 0x0028DF30 (216 bytes, 54 instructions)
 * Symbol   : `sub_28E4D8`
 * Address  : 0x0028E4D8
 * Extent   : 0x0028E4D8 .. 0x0028E570 (152 bytes, 38 instructions)
 * Symbol   : `sub_28E570`
 * Address  : 0x0028E570
 * Extent   : 0x0028E570 .. 0x0028E678 (264 bytes, 66 instructions)
 * Symbol   : `sub_28E678`
 * Address  : 0x0028E678
 * Extent   : 0x0028E678 .. 0x0028E744 (204 bytes, 51 instructions)
 * Symbol   : `sub_28E748`
 * Address  : 0x0028E748
 * Extent   : 0x0028E748 .. 0x0028E84C (260 bytes, 65 instructions)
 * Symbol   : `sub_28E850`
 * Address  : 0x0028E850
 * Extent   : 0x0028E850 .. 0x0028E91C (204 bytes, 51 instructions)
 * Symbol   : `sub_28E920`
 * Address  : 0x0028E920
 * Extent   : 0x0028E920 .. 0x0028E9FC (220 bytes, 55 instructions)
 * Symbol   : `sub_28EA00`
 * Address  : 0x0028EA00
 * Extent   : 0x0028EA00 .. 0x0028EADC (220 bytes, 55 instructions)
 * Symbol   : `sub_28EAE0`
 * Address  : 0x0028EAE0
 * Extent   : 0x0028EAE0 .. 0x0028EBD0 (240 bytes, 60 instructions)
 * Symbol   : `sub_28EBD0`
 * Address  : 0x0028EBD0
 * Extent   : 0x0028EBD0 .. 0x0028EC8C (188 bytes, 47 instructions)
 * Symbol   : `sub_28EC90`
 * Address  : 0x0028EC90
 * Extent   : 0x0028EC90 .. 0x0028ED30 (160 bytes, 40 instructions)
 * Symbol   : `sub_28ED30`
 * Address  : 0x0028ED30
 * Extent   : 0x0028ED30 .. 0x0028EDD0 (160 bytes, 40 instructions)
 * Symbol   : `sub_28EDD0`
 * Address  : 0x0028EDD0
 * Extent   : 0x0028EDD0 .. 0x0028EF30 (352 bytes, 88 instructions)
 * Symbol   : `sub_28EF30`
 * Address  : 0x0028EF30
 * Extent   : 0x0028EF30 .. 0x0028F008 (216 bytes, 54 instructions)
 * Symbol   : `sub_28F1D0`
 * Address  : 0x0028F1D0
 * Extent   : 0x0028F1D0 .. 0x0028F258 (136 bytes, 34 instructions)
 * Symbol   : `sub_28F258`
 * Address  : 0x0028F258
 * Extent   : 0x0028F258 .. 0x0028F2E8 (144 bytes, 36 instructions)
 * Symbol   : `sub_28F2E8`
 * Address  : 0x0028F2E8
 * Extent   : 0x0028F2E8 .. 0x0028F378 (144 bytes, 36 instructions)
 * Symbol   : `sub_28F5B0`
 * Address  : 0x0028F5B0
 * Extent   : 0x0028F5B0 .. 0x0028F654 (164 bytes, 41 instructions)
 * Symbol   : `sub_28F658`
 * Address  : 0x0028F658
 * Extent   : 0x0028F658 .. 0x0028F6FC (164 bytes, 41 instructions)
 * Symbol   : `sub_28F700`
 * Address  : 0x0028F700
 * Extent   : 0x0028F700 .. 0x0028F828 (296 bytes, 74 instructions)
 * Symbol   : `sub_28F828`
 * Address  : 0x0028F828
 * Extent   : 0x0028F828 .. 0x0028F910 (232 bytes, 58 instructions)
 * Symbol   : `sub_28FB00`
 * Address  : 0x0028FB00
 * Extent   : 0x0028FB00 .. 0x0028FBE8 (232 bytes, 58 instructions)
 * Symbol   : `sub_290410`
 * Address  : 0x00290410
 * Extent   : 0x00290410 .. 0x002904B4 (164 bytes, 41 instructions)
 * Symbol   : `sub_2904B8`
 * Address  : 0x002904B8
 * Extent   : 0x002904B8 .. 0x00290588 (208 bytes, 52 instructions)
 * Symbol   : `sub_290770`
 * Address  : 0x00290770
 * Extent   : 0x00290770 .. 0x00290810 (160 bytes, 40 instructions)
 * Symbol   : `sub_290810`
 * Address  : 0x00290810
 * Extent   : 0x00290810 .. 0x002908F0 (224 bytes, 56 instructions)
 * Symbol   : `sub_290A18`
 * Address  : 0x00290A18
 * Extent   : 0x00290A18 .. 0x00290AF8 (224 bytes, 56 instructions)
 * Symbol   : `sub_290D58`
 * Address  : 0x00290D58
 * Extent   : 0x00290D58 .. 0x00290E20 (200 bytes, 50 instructions)
 * Symbol   : `sub_290E20`
 * Address  : 0x00290E20
 * Extent   : 0x00290E20 .. 0x00290EC4 (164 bytes, 41 instructions)
 * Symbol   : `sub_290EC8`
 * Address  : 0x00290EC8
 * Extent   : 0x00290EC8 .. 0x00290F60 (152 bytes, 38 instructions)
 * Symbol   : `sub_290F60`
 * Address  : 0x00290F60
 * Extent   : 0x00290F60 .. 0x00291000 (160 bytes, 40 instructions)
 * Symbol   : `sub_291000`
 * Address  : 0x00291000
 * Extent   : 0x00291000 .. 0x0029107C (124 bytes, 31 instructions)
 * Symbol   : `sub_291080`
 * Address  : 0x00291080
 * Extent   : 0x00291080 .. 0x002910FC (124 bytes, 31 instructions)
 * Symbol   : `sub_291100`
 * Address  : 0x00291100
 * Extent   : 0x00291100 .. 0x0029117C (124 bytes, 31 instructions)
 * Symbol   : `sub_291180`
 * Address  : 0x00291180
 * Extent   : 0x00291180 .. 0x00291224 (164 bytes, 41 instructions)
 * Symbol   : `sub_291898`
 * Address  : 0x00291898
 * Extent   : 0x00291898 .. 0x00291978 (224 bytes, 56 instructions)
 * Symbol   : `sub_291EA0`
 * Address  : 0x00291EA0
 * Extent   : 0x00291EA0 .. 0x00291F38 (152 bytes, 38 instructions)
 * Symbol   : `sub_291F38`
 * Address  : 0x00291F38
 * Extent   : 0x00291F38 .. 0x00291FD0 (152 bytes, 38 instructions)
 * Symbol   : `sub_292280`
 * Address  : 0x00292280
 * Extent   : 0x00292280 .. 0x00292320 (160 bytes, 40 instructions)
 * Symbol   : `sub_2925A0`
 * Address  : 0x002925A0
 * Extent   : 0x002925A0 .. 0x00292730 (400 bytes, 100 instructions)
 * Symbol   : `sub_292730`
 * Address  : 0x00292730
 * Extent   : 0x00292730 .. 0x00292808 (216 bytes, 54 instructions)
 * Symbol   : `sub_292808`
 * Address  : 0x00292808
 * Extent   : 0x00292808 .. 0x002928A0 (152 bytes, 38 instructions)
 * Symbol   : `sub_2928A0`
 * Address  : 0x002928A0
 * Extent   : 0x002928A0 .. 0x00292938 (152 bytes, 38 instructions)
 * Symbol   : `sub_292938`
 * Address  : 0x00292938
 * Extent   : 0x00292938 .. 0x00292A08 (208 bytes, 52 instructions)
 * Symbol   : `sub_292B30`
 * Address  : 0x00292B30
 * Extent   : 0x00292B30 .. 0x00292BF4 (196 bytes, 49 instructions)
 * Symbol   : `sub_292BF8`
 * Address  : 0x00292BF8
 * Extent   : 0x00292BF8 .. 0x00292CC0 (200 bytes, 50 instructions)
 * Symbol   : `sub_292CC0`
 * Address  : 0x00292CC0
 * Extent   : 0x00292CC0 .. 0x00292D84 (196 bytes, 49 instructions)
 * Symbol   : `sub_292ED0`
 * Address  : 0x00292ED0
 * Extent   : 0x00292ED0 .. 0x00292F94 (196 bytes, 49 instructions)
 * Symbol   : `sub_293230`
 * Address  : 0x00293230
 * Extent   : 0x00293230 .. 0x002932F8 (200 bytes, 50 instructions)
 * Symbol   : `sub_2932F8`
 * Address  : 0x002932F8
 * Extent   : 0x002932F8 .. 0x00293390 (152 bytes, 38 instructions)
 * Symbol   : `sub_293838`
 * Address  : 0x00293838
 * Extent   : 0x00293838 .. 0x00293900 (200 bytes, 50 instructions)
 * Symbol   : `sub_293900`
 * Address  : 0x00293900
 * Extent   : 0x00293900 .. 0x002939D8 (216 bytes, 54 instructions)
 * Callee   : `sub_24EC28`, at 0x0024EC28 (disc)
 * Callee   : `sub_24EED8`, at 0x0024EED8 (disc)
 * Callee   : `sub_24EF38`, at 0x0024EF38 (disc)
 * Callee   : `sub_24F058`, at 0x0024F058 (disc)
 * Callee   : `sub_24F088`, at 0x0024F088 (disc)
 * Callee   : `sub_24F098`, at 0x0024F098 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F1E8`, at 0x0024F1E8 (disc)
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_24F318`, at 0x0024F318 (disc)
 * Callee   : `sub_24F328`, at 0x0024F328 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_24F628`, at 0x0024F628 (disc)
 * Callee   : `sub_24F658`, at 0x0024F658 (disc)
 * Callee   : `sub_24F6D8`, at 0x0024F6D8 (disc)
 * Callee   : `sub_24F7B8`, at 0x0024F7B8 (disc)
 * Callee   : `sub_24F8A8`, at 0x0024F8A8 (disc)
 * Callee   : `sub_24F9D8`, at 0x0024F9D8 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_24FBA8`, at 0x0024FBA8 (disc)
 * Callee   : `sub_24FC58`, at 0x0024FC58 (disc)
 * Callee   : `sub_24FC78`, at 0x0024FC78 (disc)
 * Callee   : `sub_24FC88`, at 0x0024FC88 (disc)
 * Callee   : `sub_24FCF8`, at 0x0024FCF8 (disc)
 * Callee   : `sub_24FD18`, at 0x0024FD18 (disc)
 * Callee   : `sub_24FE88`, at 0x0024FE88 (disc)
 * Callee   : `sub_2500A8`, at 0x002500A8 (disc)
 * Callee   : `sub_250188`, at 0x00250188 (disc)
 * Callee   : `sub_2503E8`, at 0x002503E8 (disc)
 * Callee   : `sub_2503F8`, at 0x002503F8 (disc)
 * Callee   : `sub_2504D8`, at 0x002504D8 (disc)
 * Callee   : `sub_2507D8`, at 0x002507D8 (disc)
 * Callee   : `sub_250848`, at 0x00250848 (disc)
 * Callee   : `sub_250928`, at 0x00250928 (disc)
 * Callee   : `sub_250998`, at 0x00250998 (disc)
 * Callee   : `sub_2509B8`, at 0x002509B8 (disc)
 * Callee   : `sub_2509D8`, at 0x002509D8 (disc)
 * Callee   : `sub_2509F8`, at 0x002509F8 (disc)
 * Callee   : `sub_250B58`, at 0x00250B58 (disc)
 * Callee   : `sub_250BF8`, at 0x00250BF8 (disc)
 * Callee   : `sub_250CE8`, at 0x00250CE8 (disc)
 * Callee   : `sub_250D18`, at 0x00250D18 (disc)
 * Callee   : `sub_250D58`, at 0x00250D58 (disc)
 * Callee   : `sub_250E88`, at 0x00250E88 (disc)
 * Callee   : `sub_2510E8`, at 0x002510E8 (disc)
 * Callee   : `sub_251188`, at 0x00251188 (disc)
 * Callee   : `sub_251708`, at 0x00251708 (disc)
 * Callee   : `sub_251808`, at 0x00251808 (disc)
 * Callee   : `sub_251818`, at 0x00251818 (disc)
 * Callee   : `sub_251848`, at 0x00251848 (disc)
 * Callee   : `sub_2518D8`, at 0x002518D8 (disc)
 * Callee   : `sub_251A08`, at 0x00251A08 (disc)
 * Callee   : `sub_251A88`, at 0x00251A88 (disc)
 * Callee   : `sub_251AF8`, at 0x00251AF8 (disc)
 * Callee   : `sub_251C18`, at 0x00251C18 (disc)
 * Callee   : `sub_251C58`, at 0x00251C58 (disc)
 * Callee   : `sub_251CB8`, at 0x00251CB8 (disc)
 * Callee   : `sub_251E88`, at 0x00251E88 (disc)
 * Callee   : `sub_251F08`, at 0x00251F08 (disc)
 * Callee   : `sub_251F58`, at 0x00251F58 (disc)
 * Callee   : `sub_251F98`, at 0x00251F98 (disc)
 * Callee   : `sub_252278`, at 0x00252278 (disc)
 * Callee   : `sub_252618`, at 0x00252618 (disc)
 * Callee   : `sub_252B08`, at 0x00252B08 (disc)
 * Callee   : `sub_252BB8`, at 0x00252BB8 (disc)
 * Callee   : `sub_252BF8`, at 0x00252BF8 (disc)
 * Callee   : `sub_252CE8`, at 0x00252CE8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_252ED8`, at 0x00252ED8 (disc)
 * Callee   : `sub_252F78`, at 0x00252F78 (disc)
 * Callee   : `sub_253078`, at 0x00253078 (disc)
 * Callee   : `sub_2530C8`, at 0x002530C8 (disc)
 * Callee   : `sub_2DD588`, at 0x002DD588 (disc)
 * Callee   : `sub_2E6C08`, at 0x002E6C08 (disc)
 * Callee   : `sub_2FB828`, at 0x002FB828 (disc)
 * Callee   : `sub_2FB850`, at 0x002FB850 (disc)
 * Callee   : `sub_2FB878`, at 0x002FB878 (disc)
 * Callee   : `sub_2FE218`, at 0x002FE218 (disc)
 * Callee   : `sub_3662F0`, at 0x003662F0 (disc)
 * Callee   : `sub_3694C0`, at 0x003694C0 (disc)
 * Callee   : `sub_3698E0`, at 0x003698E0 (disc)
 * Callee   : `sub_374C28`, at 0x00374C28 (disc)
 * Callee   : `sub_3855C0`, at 0x003855C0 (disc)
 * Callee   : `sub_387498`, at 0x00387498 (disc)
 * Callee   : `sub_39DEA8`, at 0x0039DEA8 (disc)
 * Callee   : `sub_3A0518`, at 0x003A0518 (disc)
 * Callee   : `sub_3A1338`, at 0x003A1338 (disc)
 * Callee   : `sub_3A1A08`, at 0x003A1A08 (disc)
 * Callee   : `sub_3A2768`, at 0x003A2768 (disc)
 * Callee   : `sub_3B4F68`, at 0x003B4F68 (disc)
 * Callee   : `sub_3B5038`, at 0x003B5038 (disc)
 * Callee   : `sub_3B5BD0`, at 0x003B5BD0 (disc)
 * Callee   : `sub_3BAD48`, at 0x003BAD48 (disc)
 * Callee   : `sub_3BB9C0`, at 0x003BB9C0 (disc)
 * Callee   : `sub_3BBBC0`, at 0x003BBBC0 (disc)
 * Callee   : `sub_3BBCC0`, at 0x003BBCC0 (disc)
 * Callee   : `sub_3BC2B8`, at 0x003BC2B8 (disc)
 * Callee   : `sub_3BE988`, at 0x003BE988 (disc)
 * Callee   : `sub_3BEA00`, at 0x003BEA00 (disc)
 * Callee   : `sub_3C32C0`, at 0x003C32C0 (disc)
 * Callee   : `sub_4057A4`, at 0x004057A4 (disc)
 * Callee   : `sub_435A30`, at 0x00435A30 (disc)
 * Callee   : `sub_435C60`, at 0x00435C60 (disc)
 * Callee   : `sub_44DA08`, at 0x0044DA08 (disc)
 * Callee   : `sub_454920`, at 0x00454920 (disc)
 * Callee   : `sub_455708`, at 0x00455708 (disc)
 * Callee   : `sub_4557C0`, at 0x004557C0 (disc)
 * Callee   : `sub_4583B8`, at 0x004583B8 (disc)
 * Callee   : `sub_459228`, at 0x00459228 (disc)
 * Callee   : `sub_459DD0`, at 0x00459DD0 (disc)
 * Callee   : `sub_459DE0`, at 0x00459DE0 (disc)
 * Callee   : `sub_45A460`, at 0x0045A460 (disc)
 * Callee   : `sub_45A480`, at 0x0045A480 (disc)
 * Callee   : `sub_45A490`, at 0x0045A490 (disc)
 * Callee   : `sub_460750`, at 0x00460750 (disc)
 * Callee   : `sub_461110`, at 0x00461110 (disc)
 * Callee   : `sub_494208`, at 0x00494208 (disc)
 * Callee   : `sub_49DE38`, at 0x0049DE38 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * Callee   : `sub_4A7170`, at 0x004A7170 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00898F3C, 0x00898F40, 0x00898F44, 0x00898F74,
 *            0x00898FA0, 0x00898FC8, 0x00898FDC, 0x00898FFC,
 *            0x00899000, 0x00899004, 0x00899008, 0x0089900C,
 *            0x0089907C, 0x0089909C, 0x008990B8, 0x008990C0,
 *            0x008990C4, 0x008990C8, 0x008990CC, 0x008990D0,
 *            0x008990D4, 0x008990D8, 0x008990DC, 0x008990E0,
 *            0x008990E4, 0x008990F8, 0x0089911C, 0x00899130,
 *            0x00899134, 0x00899180, 0x00899184, 0x00899188,
 *            0x00899198, 0x0089919C, 0x008991A0, 0x008991A4,
 *            0x008991A8, 0x008991B0, 0x008991B4, 0x008991B8,
 *            0x008991BC, 0x008991C0, 0x008991C4, 0x008991C8,
 *            0x008991D0, 0x008991E0, 0x008991E4, 0x008991E8,
 *            0x008991EC, 0x008991F0, 0x008991F4, 0x008991F8,
 *            0x008991FC, 0x00899200, 0x00899204, 0x00899208,
 *            0x0089920C, 0x00899210, 0x00899214, 0x00899218,
 *            0x00899220, 0x00899224, 0x00899228, 0x0089922C,
 *            0x00899268, 0x0089926C, 0x00899270, 0x00899274,
 *            0x00899278, 0x00899280, 0x00899288, 0x00899290,
 *            0x00899294, 0x00899298, 0x0089929C, 0x008992A0,
 *            0x008992A4, 0x008992A8, 0x008992AC, 0x008992B0,
 *            0x008992B4, 0x008992B8, 0x008992BC, 0x008992C0,
 *            0x008992C4, 0x008992D0, 0x008992D4, 0x008992D8,
 *            0x008992DC, 0x008992E4, 0x008992EC, 0x008992F0,
 *            0x008992F4, 0x008992F8, 0x008992FC, 0x00899300,
 *            0x00899304, 0x00899308, 0x0089930C, 0x00899310,
 *            0x00899314, 0x0089933C, 0x00899344, 0x00899348,
 *            0x0089934C, 0x00899350, 0x00899354, 0x00899358,
 *            0x0089935C, 0x00899360, 0x00899378, 0x00899380,
 *            0x00899384, 0x00899388, 0x0089938C, 0x00899390,
 *            0x00899394, 0x00899398, 0x0089939C, 0x008993A0,
 *            0x008993A4, 0x008993AC, 0x008993B0, 0x0089940C,
 *            0x00899410, 0x00899414, 0x00899434, 0x00899438,
 *            0x0089943C, 0x00899444, 0x00899448, 0x0089944C,
 *            0x00899450, 0x00899454, 0x00899458, 0x0089945C,
 *            0x00899464, 0x00899468, 0x0089946C, 0x00899478,
 *            0x0089947C, 0x00899480, 0x00899484, 0x00899488,
 *            0x0089948C, 0x00899490, 0x00899494, 0x00899498,
 *            0x0089949C, 0x008994A0, 0x008994A4, 0x008994AC,
 *            0x008994BC, 0x008994C0, 0x008994C4, 0x008994C8,
 *            0x008994D4, 0x008994E8, 0x008994EC, 0x008994F8,
 *            0x008994FC, 0x00899508, 0x0089951C, 0x00899520,
 *            0x00899524, 0x0089952C, 0x00899538, 0x00899550,
 *            0x00899554, 0x00899558, 0x00899568, 0x0089956C,
 *            0x00899570, 0x00899574, 0x00899578, 0x00899580,
 *            0x00899584, 0x00899588, 0x00899590, 0x00899594,
 *            0x008995A0, 0x008995A4, 0x008995A8, 0x008995C0,
 *            0x008995C4 (disc),
 *            the slots of the 185 TOC entries the file reads
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Global   : `g_100632F8`, at 0x100632F8 (disc)
 * Global   : `g_101E8190`, at 0x101E8190 (disc)
 * Global   : `g_103698E0`, at 0x103698E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10675540`, at 0x10675540 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723ACC`, at 0x10723ACC (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 39288 bytes of
 *            the 212 functions are reproduced at their addresses, the
 *            linked TOC entries hold what the disc's hold at their slots
 *            and the linked strings are the disc's bytes at the addresses
 *            the entries hold.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_276D28.c
 *     disc: match: 32 bytes at 0x276D28, and its TOC entries at 0x898F3C,
 *       0x898F40, 0x898F44, 0x898F74, 0x898FA0, 0x898FC8, 0x898FDC, 0x898FFC,
 *       0x899000, 0x899004, 0x899008, 0x89900C, 0x89907C, 0x89909C, 0x8990B8,
 *       0x8990C0, 0x8990C4, 0x8990C8, 0x8990CC, 0x8990D0, 0x8990D4, 0x8990D8,
 *       0x8990DC, 0x8990E0, 0x8990E4, 0x8990F8, 0x89911C, 0x899130, 0x899134,
 *       0x899180, 0x899184, 0x899188, 0x899198, 0x89919C, 0x8991A0, 0x8991A4,
 *       0x8991A8, 0x8991B0, 0x8991B4, 0x8991B8, 0x8991BC, 0x8991C0, 0x8991C4,
 *       0x8991C8, 0x8991D0, 0x8991E0, 0x8991E4, 0x8991E8, 0x8991EC, 0x8991F0,
 *       0x8991F4, 0x8991F8, 0x8991FC, 0x899200, 0x899204, 0x899208, 0x89920C,
 *       0x899210, 0x899214, 0x899218, 0x899220, 0x899224, 0x899228, 0x89922C,
 *       0x899268, 0x89926C, 0x899270, 0x899274, 0x899278, 0x899280, 0x899288,
 *       0x899290, 0x899294, 0x899298, 0x89929C, 0x8992A0, 0x8992A4, 0x8992A8,
 *       0x8992AC, 0x8992B0, 0x8992B4, 0x8992B8, 0x8992BC, 0x8992C0, 0x8992C4,
 *       0x8992D0, 0x8992D4, 0x8992D8, 0x8992DC, 0x8992E4, 0x8992EC, 0x8992F0,
 *       0x8992F4, 0x8992F8, 0x8992FC, 0x899300, 0x899304, 0x899308, 0x89930C,
 *       0x899310, 0x899314, 0x89933C, 0x899344, 0x899348, 0x89934C, 0x899350,
 *       0x899354, 0x899358, 0x89935C, 0x899360, 0x899378, 0x899380, 0x899384,
 *       0x899388, 0x89938C, 0x899390, 0x899394, 0x899398, 0x89939C, 0x8993A0,
 *       0x8993A4, 0x8993AC, 0x8993B0, 0x89940C, 0x899410, 0x899414, 0x899434,
 *       0x899438, 0x89943C, 0x899444, 0x899448, 0x89944C, 0x899450, 0x899454,
 *       0x899458, 0x89945C, 0x899464, 0x899468, 0x89946C, 0x899478, 0x89947C,
 *       0x899480, 0x899484, 0x899488, 0x89948C, 0x899490, 0x899494, 0x899498,
 *       0x89949C, 0x8994A0, 0x8994A4, 0x8994AC, 0x8994BC, 0x8994C0, 0x8994C4,
 *       0x8994C8, 0x8994D4, 0x8994E8, 0x8994EC, 0x8994F8, 0x8994FC, 0x899508,
 *       0x89951C, 0x899520, 0x899524, 0x89952C, 0x899538, 0x899550, 0x899554,
 *       0x899558, 0x899568, 0x89956C, 0x899570, 0x899574, 0x899578, 0x899580,
 *       0x899584, 0x899588, 0x899590, 0x899594, 0x8995A0, 0x8995A4, 0x8995A8,
 *       0x8995C0, 0x8995C4, and its strings at 0x10019DE0, 0x10019E38,
 *       0x10019EB0, 0x1001A608, 0x1001A640, 0x1001A690, 0x1001A6E0,
 *       0x1001A720, 0x1001A7F0, 0x1001A820, 0x1001A838, 0x1001A860,
 *       0x1001A878, 0x1001A8A8, 0x1001A8C0, 0x1001A8E8, 0x1001AA88,
 *       0x1001AAB8, 0x1001AAE8, 0x1001AB10, 0x1001AB38, 0x1001AB60,
 *       0x1001AFF8, 0x1001B020, 0x1001B038, 0x1001B048, 0x1001B060,
 *       0x1001B078, 0x1001B090, 0x1001B0A8, 0x1001B0C0, 0x1001B1B8,
 *       0x1001B1E8, 0x1001B228, 0x1001B250, 0x1001B280, 0x1001B460,
 *       0x1001B618, 0x1001B630, 0x1001B670, 0x1001B688, 0x1001B7B0,
 *       0x1001B820, 0x1001B948
 *     disc: match: 84 bytes at 0x276D48, and its TOC entries at 0x898F3C,
 *       0x898F40, 0x898F44, 0x898F74, 0x898FA0, 0x898FC8, 0x898FDC, 0x898FFC,
 *       0x899000, 0x899004, 0x899008, 0x89900C, 0x89907C, 0x89909C, 0x8990B8,
 *       0x8990C0, 0x8990C4, 0x8990C8, 0x8990CC, 0x8990D0, 0x8990D4, 0x8990D8,
 *       0x8990DC, 0x8990E0, 0x8990E4, 0x8990F8, 0x89911C, 0x899130, 0x899134,
 *       0x899180, 0x899184, 0x899188, 0x899198, 0x89919C, 0x8991A0, 0x8991A4,
 *       0x8991A8, 0x8991B0, 0x8991B4, 0x8991B8, 0x8991BC, 0x8991C0, 0x8991C4,
 *       0x8991C8, 0x8991D0, 0x8991E0, 0x8991E4, 0x8991E8, 0x8991EC, 0x8991F0,
 *       0x8991F4, 0x8991F8, 0x8991FC, 0x899200, 0x899204, 0x899208, 0x89920C,
 *       0x899210, 0x899214, 0x899218, 0x899220, 0x899224, 0x899228, 0x89922C,
 *       0x899268, 0x89926C, 0x899270, 0x899274, 0x899278, 0x899280, 0x899288,
 *       0x899290, 0x899294, 0x899298, 0x89929C, 0x8992A0, 0x8992A4, 0x8992A8,
 *       0x8992AC, 0x8992B0, 0x8992B4, 0x8992B8, 0x8992BC, 0x8992C0, 0x8992C4,
 *       0x8992D0, 0x8992D4, 0x8992D8, 0x8992DC, 0x8992E4, 0x8992EC, 0x8992F0,
 *       0x8992F4, 0x8992F8, 0x8992FC, 0x899300, 0x899304, 0x899308, 0x89930C,
 *       0x899310, 0x899314, 0x89933C, 0x899344, 0x899348, 0x89934C, 0x899350,
 *       0x899354, 0x899358, 0x89935C, 0x899360, 0x899378, 0x899380, 0x899384,
 *       0x899388, 0x89938C, 0x899390, 0x899394, 0x899398, 0x89939C, 0x8993A0,
 *       0x8993A4, 0x8993AC, 0x8993B0, 0x89940C, 0x899410, 0x899414, 0x899434,
 *       0x899438, 0x89943C, 0x899444, 0x899448, 0x89944C, 0x899450, 0x899454,
 *       0x899458, 0x89945C, 0x899464, 0x899468, 0x89946C, 0x899478, 0x89947C,
 *       0x899480, 0x899484, 0x899488, 0x89948C, 0x899490, 0x899494, 0x899498,
 *       0x89949C, 0x8994A0, 0x8994A4, 0x8994AC, 0x8994BC, 0x8994C0, 0x8994C4,
 *       0x8994C8, 0x8994D4, 0x8994E8, 0x8994EC, 0x8994F8, 0x8994FC, 0x899508,
 *       0x89951C, 0x899520, 0x899524, 0x89952C, 0x899538, 0x899550, 0x899554,
 *       0x899558, 0x899568, 0x89956C, 0x899570, 0x899574, 0x899578, 0x899580,
 *       0x899584, 0x899588, 0x899590, 0x899594, 0x8995A0, 0x8995A4, 0x8995A8,
 *       0x8995C0, 0x8995C4, and its strings at 0x10019DE0, 0x10019E38,
 *       0x10019EB0, 0x1001A608, 0x1001A640, 0x1001A690, 0x1001A6E0,
 *       0x1001A720, 0x1001A7F0, 0x1001A820, 0x1001A838, 0x1001A860,
 *       0x1001A878, 0x1001A8A8, 0x1001A8C0, 0x1001A8E8, 0x1001AA88,
 *       0x1001AAB8, 0x1001AAE8, 0x1001AB10, 0x1001AB38, 0x1001AB60,
 *       0x1001AFF8, 0x1001B020, 0x1001B038, 0x1001B048, 0x1001B060,
 *       0x1001B078, 0x1001B090, 0x1001B0A8, 0x1001B0C0, 0x1001B1B8,
 *       0x1001B1E8, 0x1001B228, 0x1001B250, 0x1001B280, 0x1001B460,
 *       0x1001B618, 0x1001B630, 0x1001B670, 0x1001B688, 0x1001B7B0,
 *       0x1001B820, 0x1001B948
 *
 * and a line like these for each of the others.
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_276D28`.  It tests `(char *)(char *)p1 != 0`: when it holds, it
 *   writes one field; otherwise it writes one field.
 * * `sub_276D48`.  It tests `g_1064FC80->f_10 >= (*p0 & 0xFFFF)`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns a
 *   `void *`.
 * * `sub_276DE8`.  It tests `*(const unsigned int *)p0 != -1`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns an
 *   `unsigned int`.
 * * `sub_276E28`.  It tests `*(const unsigned int *)p0 != -1`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns a
 *   `void *`.
 * * `sub_277130`.
 * * `sub_277948`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F08`.
 * * `sub_277DA0`.
 * * `sub_277E28`.
 * * `sub_278150`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F8A8`.
 * * `sub_278198`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F6D8`.
 * * `sub_2781E0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_278878`.  It calls `sub_253078` and passes it the 16-bit field
 *   at 0x2 of its first argument. It returns a value computed from the
 *   result of the first call.
 * * `sub_2788B8`.  It calls `sub_250848` and passes it the 32-bit field
 *   at 0x0 of its first argument. It returns the result of the first
 *   call.
 * * `sub_279118`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3A1338`.
 * * `sub_279158`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3A1A08` and sets the result to `r1`; otherwise
 *   it sets the result to `0`. It returns a `char *`.
 * * `sub_2791A8`.
 * * `sub_279310`.
 * * `sub_2793C8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F208` and tests again.
 * * `sub_2794A0`.  It calls `sub_276DE8` and passes it the address of its
 *   first argument. It then calls `sub_250BF8` and passes it five
 *   arguments: 0; 0x48F; the address 0x30 bytes into the result of the
 *   first call; the address of the global `g_10675540`; and the float
 *   constant 1.0. It writes the result of the first call into the 32-bit
 *   field at 0x20 of the object pointed to by the pointer at 0x40 of the
 *   object the second call returns.
 * * `sub_279500`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls a function through a pointer and tests again.
 * * `sub_279578`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls a function through a pointer and tests again.
 * * `sub_279618`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it returns `b1`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_279678`.
 * * `sub_279700`.
 * * `sub_27AFD0`.
 * * `sub_27B010`.
 * * `sub_27B050`.
 * * `sub_27C358`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_2788B8` and writes
 *   one field. It tests `v0 != 0`: when it holds, it calls `sub_2DD588`.
 * * `sub_27C3F0`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27C6B8`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27C7C0`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27C928`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It runs a round `r1` times: each round, it tests again
 *   and moves its variable on.
 * * `sub_27CA28`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It runs a round `r1` times: each round, it tests again
 *   and moves its variable on.
 * * `sub_27CB20`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27CC90`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27CE18`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27CF20`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27D028`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It runs a round `r1` times: each round, it tests again
 *   and moves its variable on.
 * * `sub_27D278`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_2788B8`. It tests
 *   `v0 != 0`: when it holds, it returns `v1->f_1d`; otherwise it returns
 *   `1`. It returns an `int`.
 * * `sub_27D490`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It runs a round `r1` times: each round, it tests again
 *   and moves its variable on.
 * * `sub_27DFC8`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_27E3D0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251848` and `sub_24FB88` and `sub_24F658` and
 *   writes two fields.
 * * `sub_27F9C0`.
 * * `sub_27FA40`.
 * * `sub_27FF50`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_51F9E0` and writes one field.
 * * `sub_27FFA0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_51F9E0` and writes one field.
 * * `sub_27FFF0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it sets the result to `0`. It
 *   returns a `char *`.
 * * `sub_280050`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280098`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280150`.  It calls `sub_276D48`. It tests
 *   `r0 != 0 && r0->f_50 != 0xFFFF`: when it holds, it calls `sub_4A7170`
 *   and `sub_49DE38`.
 * * `sub_2801F0`.  It calls `sub_276D48`. It tests
 *   `r0 != 0 && r0->f_50 != 0xFFFF`: when it holds, it calls `sub_49E428`
 *   and tests again.
 * * `sub_280368`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_2803C0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280408`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280448`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24EC28`.
 * * `sub_280498`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F4F8`.
 * * `sub_2807E0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251C18` and `sub_250D58` and `sub_24F088`.
 * * `sub_2808B8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F58`.
 * * `sub_2808F8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls a function through a
 *   pointer and tests again.
 * * `sub_280998`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls a function through a
 *   pointer and tests again.
 * * `sub_280A60`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280AA0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280AE0`.  It calls `sub_278878`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_252CE8`.
 * * `sub_280B58`.  It calls `sub_278878`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_252618`.
 * * `sub_280E30`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_280E88`.  It calls `sub_276D48`. It tests
 *   `!sub_276D48_valid(&p0)`: when it holds, it returns `0`; otherwise it
 *   calls `sub_251F98` and tests again. It returns an `int`.
 * * `sub_280F18`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_280F60`.  It calls `sub_276E28`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_276E28` and `sub_251818` and
 *   returns `(unsigned char)r3`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_2812F8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_281340`.  It calls `sub_278878`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_251848` and `sub_24F658` and
 *   writes four fields.
 * * `sub_281418`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again. It returns a `float`.
 * * `sub_281498`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again. It returns a `float`.
 * * `sub_281508`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again.
 * * `sub_2815B8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again.
 * * `sub_281620`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again.
 * * `sub_2816A0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_251F98` and
 *   tests again.
 * * `sub_281968`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It calls `sub_24F208`. It tests `t0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p1)`: when it holds, it calls `sub_24F328`.
 * * `sub_281A58`.
 * * `sub_281DD0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x40D) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `v5 != 0`: when it holds, it sets the result to `1`; otherwise it
 *   sets the result to `v5`. It writes one field. It returns an `int`.
 * * `sub_281EB0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x16D) == 0`: when
 *   it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_459228`. It returns an `unsigned long long`.
 * * `sub_281F78`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x16D) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_4583B8`. It returns an `unsigned long long`.
 * * `sub_282048`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x16D) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_4583B8`. It returns an `unsigned long long`.
 * * `sub_282118`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_4583B8`.
 * * `sub_282AF8`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0xB9) == 0`: when
 *   it holds, it calls `sub_24F9D8`. It calls `sub_39DEA8` and
 *   `sub_276D48` and `sub_24F098`. It returns an `unsigned long long`.
 * * `sub_282BD0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x1D0) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and a
 *   function through a pointer. It returns an `unsigned long long`.
 * * `sub_282CB8`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and a function through a pointer.
 *   It tests `r5 >= 1.0f`: when it holds, it does nothing more. It
 *   returns an `int`.
 * * `sub_282DD8`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and a function through a pointer.
 *   It returns an `unsigned char`.
 * * `sub_282EC0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes one field.
 * * `sub_282F88`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x2D7) == 0`: when
 *   it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_3C32C0`. It returns an `unsigned long long`.
 * * `sub_283060`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48`. It tests `v0->f_20 == 0`: when
 *   it holds, it returns `1`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_283140`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x3C1) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and a
 *   function through a pointer. It returns an `unsigned long long`.
 * * `sub_283238`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and a function through a pointer.
 * * `sub_283330`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again. It returns an `int`.
 * * `sub_2834B0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again. It returns an `int`.
 * * `sub_2836E0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and a
 *   function through a pointer and tests again.
 * * `sub_283910`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and a
 *   function through a pointer and tests again.
 * * `sub_2839D8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_283A60`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_2849F8`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_251808`.
 * * `sub_284AC0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x73) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_250928`. It returns an `unsigned long long`.
 * * `sub_284B98`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2509F8`.
 * * `sub_284C60`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `v1 == 0 || sub_24F208(v1, 0x73) == 0`:
 *   when it holds, it calls `sub_24F9D8`. It calls `sub_276D48` and
 *   `sub_250D18`. It returns an `unsigned long long`.
 * * `sub_284D28`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_24F058`.
 * * `sub_285018`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and a function through a pointer.
 *   It returns an `unsigned char`.
 * * `sub_285228`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_250998`.
 * * `sub_285300`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It calls `sub_24F208`. It tests `t0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `!sub_276D48_valid(&p1)`: when it holds, it returns. It calls
 *   `sub_276D48` and `sub_24FCF8`.
 * * `sub_285400`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and a
 *   function through a pointer and tests again.
 * * `sub_2854B8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and a
 *   function through a pointer and tests again.
 * * `sub_285590`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and a
 *   function through a pointer and tests again.
 * * `sub_2856A8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_374C28` and tests again.
 * * `sub_285740`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_387498` and tests again.
 * * `sub_2857D8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3855C0` and tests again.
 * * `sub_2859B8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3694C0` and a function through a pointer and tests again.
 * * `sub_285AA0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3698E0` and a function through a pointer and tests again.
 * * `sub_285DA0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_285E68`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_285F80`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_286048`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_286160`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_286270`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_3662F0` and tests again.
 * * `sub_286380`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_24F318` and `sub_251CB8` and `sub_4057A4`, tests again and
 *   returns `(unsigned char)r6`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_286448`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_24F318` and `sub_251CB8` and `sub_4057A4`, tests again and
 *   returns `(unsigned char)r6`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_286510`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_24F318` and `sub_251CB8` and `sub_4057A4`, tests again and
 *   returns `(unsigned char)r6`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_2865D8`.  It calls `sub_276D48` and `sub_2788B8`. It tests a
 *   condition: when it holds, it calls `sub_24F208` and tests again;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_2866D0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_24F318` and `sub_251CB8` and `sub_4057A4` and tests again;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_287550`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_252BF8` and tests again.
 * * `sub_287628`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_2503F8` and tests again.
 * * `sub_287700`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BAD48`. It returns an
 *   `unsigned char`.
 * * `sub_2877D0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BC2B8`.
 * * `sub_2878C0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BB9C0`.
 * * `sub_2879B0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BBBC0`.
 * * `sub_287A98`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BBCC0`.
 * * `sub_288170`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48`. It tests `r3->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_2883F0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48`. It tests `r3->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_288538`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48`. It tests `r3->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again.
 * * `sub_288888`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48` and `sub_24F208`. It tests `r4 != 0`: when it
 *   holds, it calls `sub_252ED8`.
 * * `sub_288988`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48` and `sub_24F208`. It tests `r4 != 0`: when it
 *   holds, it calls `sub_252B08`.
 * * `sub_288A98`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2509B8`.
 * * `sub_288B80`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_24FC88`. It returns an
 *   `int`.
 * * `sub_288C58`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_252F78`.
 * * `sub_288D40`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_24F7B8`. It returns an
 *   `unsigned char`.
 * * `sub_288E18`.  It calls `sub_276D48`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `v1 == 0 || sub_24F208(v1, 0xB9) == 0`: when it holds, it calls
 *   `sub_24F9D8`. It writes one field.
 * * `sub_288ED8`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It calls `sub_24F208`. It tests `t0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_24F208`. It tests
 *   `r4 != 0`: when it holds, it writes one field.
 * * `sub_288FD0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It calls `sub_24F208`. It tests `t0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_24F208`. It tests
 *   `r4 != 0`: when it holds, it calls a function through a pointer and
 *   writes one field.
 * * `sub_289270`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48` and `sub_251F98`. It tests `r4 != 0`: when it
 *   holds, it writes one field.
 * * `sub_289358`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It calls `sub_24F208`. It tests `t0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48` and `sub_251F98`.
 *   It tests `r4 != 0`: when it holds, it returns `r4->f_4`; otherwise it
 *   returns `0.0f`. It returns a `float`.
 * * `sub_28B858`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and a function through a pointer.
 *   It returns an `unsigned char`.
 * * `sub_28B940`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3A2768`.
 * * `sub_28BA08`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48` and `sub_24EF38` and `sub_24EED8`. It tests
 *   `r5 != 0`: when it holds, it calls `sub_250B58` and `sub_252278`.
 * * `sub_28C3E8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_28C488`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_28C610`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests `r1->f_40 != 0`: when it holds, it calls
 *   `sub_24F208` and tests again; otherwise it calls `sub_24F9D8`. It
 *   calls `sub_276D48`. It tests `r3 != 0`: when it holds, it returns
 *   `v0->f_1c`; otherwise it returns `0`. It returns an `int`.
 * * `sub_28C6F0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_28C8F0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BEA00`.
 * * `sub_28C9B8`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48`. It tests `v0->f_24a != 0`: when
 *   it holds, it returns `1`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_28CA98`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48`. It tests `v0->f_642 != 0`: when
 *   it holds, it returns `1`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_28CB78`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2FE218`.
 * * `sub_28CC40`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3BE988`.
 * * `sub_28D760`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2503E8`.
 * * `sub_28DD50`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48`. It tests `v0->f_20 == 3`: when
 *   it holds, it does nothing more. It returns an `int`.
 * * `sub_28DE58`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes one field.
 * * `sub_28E4D8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_28E570`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48`. It tests `v0->f_20 == 6`: when
 *   it holds, it does nothing more. It returns an `int`.
 * * `sub_28E678`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes one field.
 * * `sub_28E748`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3B4F68`.
 * * `sub_28E850`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes one field.
 * * `sub_28E920`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes two fields.
 * * `sub_28EA00`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and writes two fields.
 * * `sub_28EAE0`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3B5038` and writes two
 *   fields.
 * * `sub_28EBD0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   two fields and tests again.
 * * `sub_28EC90`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_28ED30`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_28EDD0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_252E28` and `sub_24F0E8` and tests again.
 * * `sub_28EF30`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   two fields and tests again.
 * * `sub_28F1D0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_28F258`.
 * * `sub_28F2E8`.
 * * `sub_28F5B0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_28F658`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_28F700`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_276DE8` and `sub_2518D8` and a function through a pointer and
 *   `sub_2500A8` and tests again.
 * * `sub_28F828`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again.
 * * `sub_28FB00`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again.
 * * `sub_290410`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   two fields and tests again.
 * * `sub_2904B8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_290770`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_251AF8` and tests again.
 * * `sub_290810`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_278878` and
 *   `sub_276D48` and `sub_24FC58` and tests again.
 * * `sub_290A18`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_278878` and
 *   `sub_276D48` and `sub_2510E8` and tests again.
 * * `sub_290D58`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_290E20`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_2530C8`, tests again and returns `r4`; otherwise it returns `0`.
 *   It returns a `char *`.
 * * `sub_290EC8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_290F60`.  It tests `r0 != 0 && r0->f_40 != 0`: when it holds, it
 *   calls `sub_24F208` and tests again.
 * * `sub_291000`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_291080`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_291100`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again.
 * * `sub_291180`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again.
 * * `sub_291898`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_24FBA8` and `sub_24F318` and `sub_251CB8` and tests again.
 * * `sub_291EA0`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_291F38`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48`, writes
 *   one field and tests again.
 * * `sub_292280`.  It calls `sub_24F208`. It tests `c0`: when it holds,
 *   it tests again.
 * * `sub_2925A0`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It calls `sub_278878`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_24F9D8`. It calls
 *   `sub_2509D8`. It tests `r1 != 0`: when it holds, it loops.
 * * `sub_292730`.  It calls `sub_24F208`. It tests `c0`: when it holds,
 *   it calls `sub_251848` and `sub_24F658` and writes four fields.
 * * `sub_292808`.  It calls `sub_24F208`. It tests `c0`: when it holds,
 *   it writes one field.
 * * `sub_2928A0`.  It calls `sub_24F208`. It tests `c0`: when it holds,
 *   it writes one field.
 * * `sub_292938`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_454920`. It returns an
 *   `unsigned char`.
 * * `sub_292B30`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2FB850`. It returns an
 *   `unsigned char`.
 * * `sub_292BF8`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2FB828`.
 * * `sub_292CC0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_2FB878`. It returns an
 *   `unsigned char`.
 * * `sub_292ED0`.  It tests `r0 == 0`: when it holds, it calls
 *   `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_3A0518`.
 * * `sub_293230`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   tests again. It returns an `int`.
 * * `sub_2932F8`.  It calls `sub_276D48`. It tests
 *   `sub_276D48_valid(&p0)`: when it holds, it calls `sub_276D48` and
 *   `sub_252BB8` and tests again.
 * * `sub_293838`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_251A88`.
 * * `sub_293900`.  It tests `!sub_276D48_valid(&p0)`: when it holds, it
 *   calls `sub_24F9D8`. It tests a condition: when it holds, it calls
 *   `sub_24F9D8`. It calls `sub_276D48` and `sub_24FC78`.
 *
 * The TOC
 * -------
 * The functions read 185 entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (211 of its 212 functions differ).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (15 of its 212 functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_2877D0`, `sub_2878C0`, `sub_288A98` and
 *   `sub_288D40` hands unchanged to a routine of the file has the type of
 *   the routine's parameter: as an integer, the compiler would extend it
 *   at the call, which the disc does not do.  The functions view
 *   `g_101E8190` through two structs; one C file declares an object once,
 *   so its struct has the members of both, at their offsets.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_276D48_s0;
struct sub_2793C8_s0;
struct sub_279578_s0;
struct sub_279578_s1;
struct sub_279578_s2;
struct sub_279578_s3;
struct sub_279618_s0;
struct sub_279618_s1;
struct sub_27C358_s0;
struct sub_27C358_s1;
struct sub_27C3F0_s1;
struct sub_27C3F0_p0;
struct sub_27C6B8_p0;
struct sub_27C7C0_s0;
struct sub_27C7C0_s2;
struct sub_27C7C0_s3;
struct sub_27C7C0_s4;
struct sub_27C7C0_p0;
struct sub_27C928_s1;
struct sub_27C928_p0;
struct sub_27CA28_s1;
struct sub_27CA28_p0;
struct sub_27CB20_s1;
struct sub_27CB20_s2;
struct sub_27CB20_p0;
struct sub_27CC90_s1;
struct sub_27CC90_s2;
struct sub_27CC90_s3;
struct sub_27CC90_p0;
struct sub_27CE18_p0;
struct sub_27CF20_p0;
struct sub_27D028_s1;
struct sub_27D028_s2;
struct sub_27D028_p0;
struct sub_27D278_s0;
struct sub_27D278_s1;
struct sub_27D278_s2;
struct sub_27D490_s1;
struct sub_27D490_s2;
struct sub_27D490_p0;
struct sub_27DFC8_s0;
struct sub_27DFC8_s2;
struct sub_27DFC8_s3;
struct sub_27DFC8_s4;
struct sub_27DFC8_p0;
struct sub_27E3D0_s0;
struct sub_27E3D0_s1;
struct sub_27E3D0_s2;
struct sub_27E3D0_s3;
struct sub_27E3D0_s4;
struct sub_27E3D0_s5;
struct sub_27FF50_s0;
struct sub_27FFA0_s0;
struct sub_280050_s0;
struct sub_280098_s0;
struct sub_280150_s0;
struct sub_280150_s1;
struct sub_2801F0_s0;
struct sub_2801F0_s1;
struct sub_2801F0_s2;
struct sub_2803C0_s0;
struct sub_280408_s0;
struct sub_2808F8_s0;
struct sub_2808F8_s1;
struct sub_2808F8_s3;
struct sub_2808F8_s4;
struct sub_280998_s0;
struct sub_280998_s1;
struct sub_280998_s3;
struct sub_280998_s4;
struct sub_280AE0_p0;
struct sub_280B58_p0;
struct sub_280E88_s0;
struct sub_280E88_s1;
struct sub_281340_p1;
struct sub_281340_s0;
struct sub_281340_s1;
struct sub_281340_s3;
struct sub_281340_s4;
struct sub_281508_s0;
struct sub_281508_s1;
struct sub_281620_s0;
struct sub_281620_s1;
struct sub_2816A0_s0;
struct sub_2816A0_s1;
struct sub_281968_s0;
struct sub_281968_s1;
struct sub_281DD0_s0;
struct sub_281DD0_s1;
struct sub_281DD0_s3;
struct sub_281EB0_s0;
struct sub_281EB0_s1;
struct sub_281F78_s0;
struct sub_281F78_s1;
struct sub_282048_s0;
struct sub_282048_s1;
struct sub_282118_s0;
struct sub_282118_s1;
struct sub_282AF8_s0;
struct sub_282AF8_s1;
struct sub_282BD0_s0;
struct sub_282BD0_s1;
struct sub_282BD0_s3;
struct sub_282BD0_s4;
struct sub_282CB8_s0;
struct sub_282CB8_s1;
struct sub_282CB8_s3;
struct sub_282CB8_s4;
struct sub_282DD8_s0;
struct sub_282DD8_s1;
struct sub_282DD8_s3;
struct sub_282DD8_s4;
struct sub_282EC0_s0;
struct sub_282EC0_s1;
struct sub_282EC0_s3;
struct sub_282F88_s0;
struct sub_282F88_s1;
struct sub_283060_s0;
struct sub_283060_s1;
struct sub_283060_s3;
struct sub_283140_s0;
struct sub_283140_s1;
struct sub_283140_s3;
struct sub_283140_s4;
struct sub_283238_s0;
struct sub_283238_s1;
struct sub_283238_s3;
struct sub_283238_s4;
struct sub_283330_s0;
struct sub_283330_s1;
struct sub_283330_s3;
struct sub_2834B0_s0;
struct sub_2834B0_s1;
struct sub_2834B0_s3;
struct sub_2836E0_s0;
struct sub_2836E0_s1;
struct sub_2836E0_s3;
struct sub_2836E0_s4;
struct sub_283910_s0;
struct sub_283910_s1;
struct sub_283910_s3;
struct sub_283910_s4;
struct sub_2839D8_s0;
struct sub_283A60_s0;
struct sub_2849F8_s0;
struct sub_2849F8_s1;
struct sub_284AC0_s0;
struct sub_284AC0_s1;
struct sub_284B98_s0;
struct sub_284B98_s1;
struct sub_284C60_s0;
struct sub_284C60_s1;
struct sub_284D28_s0;
struct sub_284D28_s1;
struct sub_285018_s0;
struct sub_285018_s1;
struct sub_285018_s3;
struct sub_285018_s4;
struct sub_285228_s0;
struct sub_285300_s0;
struct sub_285400_s0;
struct sub_285400_s1;
struct sub_285400_s3;
struct sub_285400_s4;
struct sub_2854B8_s0;
struct sub_2854B8_s1;
struct sub_2854B8_s3;
struct sub_2854B8_s4;
struct sub_285590_s0;
struct sub_285590_s1;
struct sub_285590_s3;
struct sub_285590_s4;
struct sub_2856A8_s0;
struct sub_2856A8_s1;
struct sub_285740_s0;
struct sub_285740_s1;
struct sub_2857D8_s0;
struct sub_2857D8_s1;
struct sub_2859B8_s0;
struct sub_2859B8_s1;
struct sub_2859B8_s3;
struct sub_2859B8_s4;
struct sub_285AA0_s0;
struct sub_285AA0_s1;
struct sub_285AA0_s3;
struct sub_285AA0_s4;
struct sub_285DA0_s0;
struct sub_285DA0_s1;
struct sub_285E68_s0;
struct sub_285E68_s1;
struct sub_285F80_s0;
struct sub_285F80_s1;
struct sub_286048_s0;
struct sub_286048_s1;
struct sub_286160_s0;
struct sub_286160_s1;
struct sub_286270_s0;
struct sub_286270_s1;
struct sub_286380_s0;
struct sub_286380_s1;
struct sub_286448_s0;
struct sub_286448_s1;
struct sub_286510_s0;
struct sub_286510_s1;
struct sub_2865D8_s0;
struct sub_2865D8_s1;
struct sub_2866D0_s0;
struct sub_2866D0_s1;
struct sub_287550_s0;
struct sub_287550_s1;
struct sub_287628_s0;
struct sub_287628_s1;
struct sub_287700_s0;
struct sub_287700_s1;
struct sub_2877D0_s0;
struct sub_2877D0_s1;
struct sub_2878C0_s0;
struct sub_2878C0_s1;
struct sub_2879B0_s0;
struct sub_2879B0_s1;
struct sub_287A98_s0;
struct sub_287A98_s1;
struct sub_288170_s0;
struct sub_288170_s1;
struct sub_2883F0_s0;
struct sub_2883F0_s1;
struct sub_288538_s0;
struct sub_288538_s1;
struct sub_288538_s3;
struct sub_288888_s0;
struct sub_288888_s1;
struct sub_288988_s0;
struct sub_288988_s1;
struct sub_288A98_s0;
struct sub_288A98_s1;
struct sub_288B80_s0;
struct sub_288B80_s1;
struct sub_288C58_s0;
struct sub_288C58_s1;
struct sub_288D40_s0;
struct sub_288D40_s1;
struct sub_288E18_s0;
struct sub_288E18_s2;
struct sub_288ED8_s0;
struct sub_288ED8_s1;
struct sub_288ED8_s2;
struct sub_288ED8_s4;
struct sub_288FD0_s0;
struct sub_288FD0_s1;
struct sub_288FD0_s2;
struct sub_288FD0_s3;
struct sub_288FD0_s5;
struct sub_289270_s0;
struct sub_289270_s1;
struct sub_289270_s2;
struct sub_289358_s0;
struct sub_289358_s1;
struct sub_289358_s2;
struct sub_28B858_s0;
struct sub_28B858_s1;
struct sub_28B858_s3;
struct sub_28B858_s4;
struct sub_28B940_s0;
struct sub_28B940_s1;
struct sub_28BA08_s0;
struct sub_28BA08_s1;
struct sub_28C3E8_s0;
struct sub_28C488_s0;
struct sub_28C610_s0;
struct sub_28C610_s1;
struct sub_28C610_s3;
struct sub_28C6F0_s0;
struct sub_28C6F0_s1;
struct sub_28C6F0_s3;
struct sub_28C8F0_s0;
struct sub_28C8F0_s1;
struct sub_28C9B8_s0;
struct sub_28C9B8_s1;
struct sub_28C9B8_s3;
struct sub_28CA98_s0;
struct sub_28CA98_s1;
struct sub_28CA98_s3;
struct sub_28CB78_s0;
struct sub_28CB78_s1;
struct sub_28CC40_s0;
struct sub_28CC40_s1;
struct sub_28D760_s0;
struct sub_28D760_s1;
struct sub_28DD50_s0;
struct sub_28DD50_s1;
struct sub_28DD50_s3;
struct sub_28DE58_s0;
struct sub_28DE58_s1;
struct sub_28DE58_s3;
struct sub_28E4D8_s0;
struct sub_28E570_s0;
struct sub_28E570_s1;
struct sub_28E570_s3;
struct sub_28E678_s0;
struct sub_28E678_s1;
struct sub_28E678_s3;
struct sub_28E748_s0;
struct sub_28E748_s1;
struct sub_28E850_s0;
struct sub_28E850_s1;
struct sub_28E850_s3;
struct sub_28E920_s0;
struct sub_28E920_s1;
struct sub_28E920_s3;
struct sub_28EA00_s0;
struct sub_28EA00_s1;
struct sub_28EA00_s3;
struct sub_28EAE0_s0;
struct sub_28EAE0_s1;
struct sub_28EAE0_s3;
struct sub_28EBD0_s0;
struct sub_28EBD0_s1;
struct sub_28EBD0_s3;
struct sub_28EC90_s0;
struct sub_28EC90_s1;
struct sub_28EC90_s3;
struct sub_28ED30_s0;
struct sub_28ED30_s1;
struct sub_28ED30_s3;
struct sub_28EDD0_s0;
struct sub_28EDD0_s1;
struct sub_28EDD0_s10;
struct sub_28EDD0_s11;
struct sub_28EDD0_s12;
struct sub_28EDD0_s3;
struct sub_28EDD0_s4;
struct sub_28EDD0_s5;
struct sub_28EDD0_s6;
struct sub_28EDD0_s7;
struct sub_28EDD0_s8;
struct sub_28EDD0_s9;
struct sub_28EF30_s0;
struct sub_28EF30_s1;
struct sub_28EF30_s3;
struct sub_28F1D0_s0;
struct sub_28F258_s1;
struct sub_28F2E8_s1;
struct sub_28F5B0_s0;
struct sub_28F5B0_s1;
struct sub_28F5B0_s3;
struct sub_28F5B0_s4;
struct sub_28F658_s0;
struct sub_28F658_s1;
struct sub_28F658_s3;
struct sub_28F658_s4;
struct sub_28F700_s0;
struct sub_28F700_s1;
struct sub_28F700_s4;
struct sub_28F700_s5;
struct sub_28F828_s0;
struct sub_28F828_s1;
struct sub_28F828_s3;
struct sub_28F828_s4;
struct sub_28FB00_s0;
struct sub_28FB00_s1;
struct sub_28FB00_s3;
struct sub_28FB00_s4;
struct sub_290410_s0;
struct sub_290410_s1;
struct sub_290410_s2;
struct sub_2904B8_s0;
struct sub_2904B8_s1;
struct sub_2904B8_s3;
struct sub_2904B8_p1;
struct sub_290770_s0;
struct sub_290770_s1;
struct sub_290810_s0;
struct sub_290810_s1;
struct sub_290A18_s0;
struct sub_290A18_s1;
struct sub_290A18_p1;
struct sub_290D58_s0;
struct sub_290D58_s1;
struct sub_290D58_s3;
struct sub_290E20_s0;
struct sub_290E20_s1;
struct sub_290EC8_s0;
struct sub_290F60_s0;
struct sub_290F60_s1;
struct sub_291000_s0;
struct sub_291080_s0;
struct sub_291100_s0;
struct sub_291180_s0;
struct sub_291180_s1;
struct sub_291898_s0;
struct sub_291898_s1;
struct sub_291898_s2;
struct sub_291EA0_s0;
struct sub_291EA0_s1;
struct sub_291EA0_s3;
struct sub_291F38_s0;
struct sub_291F38_s1;
struct sub_291F38_s3;
struct sub_292280_s0;
struct sub_292280_s1;
struct sub_292280_s2;
struct sub_2925A0_s0;
struct sub_2925A0_s2;
struct sub_2925A0_s3;
struct sub_2925A0_s4;
struct sub_2925A0_p0;
struct sub_292730_s0;
struct sub_292730_s1;
struct sub_292730_s2;
struct sub_292730_s3;
struct sub_292730_s4;
struct sub_292808_s0;
struct sub_292808_s1;
struct sub_292808_s2;
struct sub_2928A0_s0;
struct sub_2928A0_s1;
struct sub_2928A0_s2;
struct sub_292938_s0;
struct sub_292938_s1;
struct sub_292B30_s0;
struct sub_292B30_s1;
struct sub_292BF8_s0;
struct sub_292BF8_s1;
struct sub_292CC0_s0;
struct sub_292CC0_s1;
struct sub_292ED0_s0;
struct sub_292ED0_s1;
struct sub_293230_s0;
struct sub_293230_s1;
struct sub_293230_s3;
struct sub_2932F8_s0;
struct sub_2932F8_s1;
struct sub_293838_s0;
struct sub_293838_s1;
struct sub_293900_s0;
struct sub_293900_s1;
struct sub_290810_p1;
extern char g_10723AC0[];
extern char g_10723AD4[];
extern void sub_251F08(unsigned int);
extern char *sub_24F1E8(int);
extern void sub_250E88(char *, int, void *, int, int, int, int, int, int, int);
extern void sub_24F8A8(char *, int);
extern void sub_24F6D8(char *, int);
extern unsigned char sub_251188(char *);
extern int sub_253078(unsigned short);
extern char *sub_250848(unsigned int);
extern void sub_3A1338(unsigned int);
extern char *sub_3A1A08(unsigned int);
extern unsigned char sub_24F208(char *, int);
extern void sub_251E88(void *);
extern void sub_250188(void *, int);
extern void sub_2504D8(void *);
extern void sub_24FE88(unsigned int, float);
extern void sub_2507D8(unsigned int, float);
extern char g_10675540[];
extern char *sub_250BF8(int, int, char *, char *, float);
extern void sub_44DA08(char *);
extern int sub_24F9D8(unsigned int, char *, ...);
extern void sub_251C58(char *);
extern void sub_24FBA8(char *, int, int);
extern unsigned long long sub_24F098(unsigned long long, int, int, int);
extern void sub_2DD588(unsigned int, int);
extern char *sub_2509D8(unsigned short, void *);
extern void sub_251F58(char *);
extern void sub_49DE38(unsigned int,
                       unsigned int,
                       unsigned int,
                       unsigned int,
                       char *,
                       char *,
                       float,
                       unsigned int);
extern void sub_4A7170(unsigned int, unsigned int, unsigned int);
extern void sub_49E428(char *, char *);
extern void sub_24F658(char *, char *);
extern char *sub_24FB88(void);
extern char *sub_251848(int);
extern void sub_455708(void *);
extern unsigned char sub_4557C0(void *);
extern void sub_51F9E0(char *);
extern char *sub_494208(char *);
extern char g_100292B4[];
extern void sub_24F628(char *, unsigned int, int);
extern void sub_24EC28(char *, int);
extern void sub_24F4F8(char *, int);
extern void sub_250D58(char *, float, int, int, int, float);
extern void sub_251C18(char *);
extern void sub_252CE8(unsigned short, unsigned int);
extern void sub_252618(unsigned short, unsigned int);
extern char *sub_251F98(unsigned int, int);
extern unsigned char sub_251818(char *, char *, int);
extern void sub_24F328(char *, int);
extern void sub_24F0E8(char *, void *);
extern void sub_252E28(void *, void *);
extern unsigned long long sub_459228(unsigned int);
extern unsigned long long sub_4583B8(unsigned int, int);
extern void sub_39DEA8(void);
extern unsigned long long sub_3C32C0(unsigned int, int);
extern void sub_435C60(unsigned int);
extern unsigned char sub_435A30(unsigned int);
extern unsigned long long sub_250928(unsigned int, int);
extern unsigned long long sub_250D18(unsigned int);
extern void sub_24FCF8(char *, char *, float, float);
extern void sub_374C28(unsigned int);
extern void sub_387498(unsigned int);
extern void sub_3855C0(unsigned int, float, float, float, float);
extern void sub_3694C0(char *, float, float);
extern void sub_3698E0(char *, float, float, float, float);
extern void sub_3662F0(unsigned int, void *);
extern float g_100632F8;
extern char *sub_24F318(char *);
extern int sub_251CB8(char *);
extern unsigned char sub_4057A4(int, int);
extern int sub_251708(char *, unsigned int);
extern unsigned char sub_24FD18(char *);
extern unsigned char sub_250CE8(char *);
extern void sub_252ED8(char *, int);
extern void sub_252B08(char *, int, int);
extern int sub_24FC88(unsigned int, char *);
extern void sub_252F78(unsigned int, char *, int);
extern void sub_3A2768(unsigned int);
extern void sub_460750(unsigned int, float);
extern void sub_461110(unsigned int);
extern void sub_3BEA00(unsigned int);
extern void sub_2FE218(unsigned int);
extern void sub_3BE988(unsigned int, char *, float, float, char *);
extern void sub_2503E8(unsigned int);
extern unsigned char sub_3B5BD0(unsigned int);
extern void sub_3B4F68(unsigned int, char *, char *, char *, char *);
extern void sub_3B5038(char *);
extern void sub_2E6C08(unsigned int);
extern void sub_2500A8(char *, int, int);
extern void sub_251AF8(char *);
extern void sub_2510E8(char *, int);
extern char *sub_2530C8(unsigned int);
extern unsigned char sub_45A460(unsigned int);
extern void sub_45A490(char *);
extern void sub_45A480(char *);
extern void sub_459DE0(char *);
extern void sub_459DD0(char *);
extern void sub_251A08(char *);
extern unsigned char sub_454920(unsigned int);
extern unsigned char sub_2FB850(unsigned int);
extern void sub_2FB828(unsigned int);
extern unsigned char sub_2FB878(unsigned int);
extern void sub_3A0518(unsigned int);
extern void sub_252BB8(unsigned int);
extern void sub_251A88(unsigned int);
extern void sub_24FC78(unsigned int, float);
void sub_276D28(void *p0, char *p1);
void *sub_276D48(unsigned int *p0);
unsigned int sub_276DE8(unsigned int *p0);
void *sub_276E28(void *p0);
void sub_277130(unsigned int p0, float f0);
void sub_277948(unsigned int p0);
void sub_277DA0(int p0, unsigned int p1);
void sub_277E28(int p0, unsigned int p1);
void sub_278150(unsigned int p0);
void sub_278198(unsigned int p0);
int sub_2781E0(unsigned int p0);
int sub_278878(void *p0);
char *sub_2788B8(unsigned int *p0);
void sub_279118(unsigned int p0);
char *sub_279158(unsigned int p0);
void sub_2791A8(unsigned int p0);
void sub_279310(unsigned int p0);
void sub_2793C8(unsigned int p0, float f0);
void sub_2794A0(unsigned int p0);
void sub_279500(unsigned int p0);
void sub_279578(unsigned int p0);
int sub_279618(unsigned int p0);
int sub_279678(unsigned int p0, unsigned char p1, unsigned char p2);
void sub_279700(unsigned int p0);
void sub_27AFD0(unsigned int p0);
void sub_27B010(unsigned int p0);
void sub_27B050(unsigned int p0);
void sub_27C358(unsigned int p0);
void sub_27C3F0(struct sub_27C3F0_p0 p0);
void sub_27C6B8(struct sub_27C6B8_p0 p0);
void sub_27C7C0(struct sub_27C7C0_p0 p0);
void sub_27C928(struct sub_27C928_p0 p0);
void sub_27CA28(struct sub_27CA28_p0 p0);
void sub_27CB20(struct sub_27CB20_p0 p0);
void sub_27CC90(struct sub_27CC90_p0 p0);
void sub_27CE18(struct sub_27CE18_p0 p0);
void sub_27CF20(struct sub_27CF20_p0 p0);
void sub_27D028(struct sub_27D028_p0 p0);
int sub_27D278(unsigned int p0);
void sub_27D490(struct sub_27D490_p0 p0);
void sub_27DFC8(struct sub_27DFC8_p0 p0);
void sub_27E3D0(unsigned int p0);
void sub_27F9C0(unsigned int p0);
int sub_27FA40(unsigned int p0);
void sub_27FF50(unsigned int p0);
void sub_27FFA0(unsigned int p0);
char *sub_27FFF0(unsigned int p0);
void sub_280050(unsigned int p0);
void sub_280098(unsigned int p0);
void sub_280150(unsigned int p0);
void sub_2801F0(unsigned int p0);
void sub_280368(unsigned int p0);
void sub_2803C0(unsigned int p0);
void sub_280408(unsigned int p0);
void sub_280448(unsigned int p0, unsigned char p1);
void sub_280498(unsigned int p0, unsigned char p1);
void sub_2807E0(unsigned int p0, float f0);
void sub_2808B8(unsigned int p0);
void sub_2808F8(unsigned int p0);
void sub_280998(unsigned int p0);
void sub_280A60(unsigned int p0);
void sub_280AA0(unsigned int p0);
void sub_280AE0(struct sub_280AE0_p0 p0, unsigned int p1);
void sub_280B58(struct sub_280B58_p0 p0, unsigned int p1);
int sub_280E30(unsigned int p0);
int sub_280E88(unsigned int p0);
int sub_280F18(unsigned int p0);
int sub_280F60(unsigned int p0, unsigned long long p1);
void sub_2812F8(unsigned int p0, float f0);
void sub_281340(unsigned int p0, struct sub_281340_p1 p1, unsigned int p2);
float sub_281418(unsigned int p0);
float sub_281498(unsigned int p0);
void sub_281508(unsigned int p0, int p1);
void sub_2815B8(unsigned int p0);
void sub_281620(unsigned int p0, int p1);
void sub_2816A0(unsigned int p0, int p1);
void sub_281968(unsigned int p0, unsigned int p1);
void sub_281A58(void *p0, unsigned int p1, unsigned int p2, unsigned short p3);
int sub_281DD0(unsigned int p0);
unsigned long long sub_281EB0(unsigned int p0);
unsigned long long sub_281F78(unsigned int p0);
unsigned long long sub_282048(unsigned int p0);
void sub_282118(unsigned int p0);
unsigned long long sub_282AF8(unsigned int p0);
unsigned long long sub_282BD0(unsigned int p0);
int sub_282CB8(unsigned int p0);
unsigned char sub_282DD8(unsigned int p0);
void sub_282EC0(unsigned int p0);
unsigned long long sub_282F88(unsigned int p0, int p1);
int sub_283060(unsigned int p0);
unsigned long long sub_283140(unsigned int p0, unsigned char p1);
void sub_283238(unsigned int p0, unsigned char p1);
int sub_283330(unsigned int p0);
int sub_2834B0(unsigned int p0);
void sub_2836E0(unsigned int p0, unsigned char p1);
void sub_283910(unsigned int p0, unsigned char p1);
void sub_2839D8(unsigned int p0);
int sub_283A60(unsigned int p0);
void sub_2849F8(unsigned int p0);
unsigned long long sub_284AC0(unsigned int p0, unsigned char p1);
void sub_284B98(unsigned int p0);
unsigned long long sub_284C60(unsigned int p0);
void sub_284D28(unsigned int p0);
unsigned char sub_285018(unsigned int p0);
void sub_285228(unsigned int p0, unsigned int p1);
void sub_285300(unsigned int p0, unsigned int p1, float f0);
void sub_285400(unsigned int p0);
void sub_2854B8(unsigned int p0, int p1, float f0);
void sub_285590(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4,
                float f5);
void sub_2856A8(unsigned int p0);
void sub_285740(unsigned int p0);
void sub_2857D8(unsigned int p0, float f0, float f1, float f2, float f3);
void sub_2859B8(unsigned int p0, float f0, float f1);
void sub_285AA0(unsigned int p0, float f0, float f1, float f2, float f3);
void sub_285DA0(unsigned int p0, float f0);
void sub_285E68(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4);
void sub_285F80(unsigned int p0, float f0);
void sub_286048(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4);
void sub_286160(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                unsigned int p5);
void sub_286270(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                unsigned int p5);
int sub_286380(unsigned int p0);
int sub_286448(unsigned int p0);
int sub_286510(unsigned int p0);
int sub_2865D8(unsigned int p0, unsigned int p1);
int sub_2866D0(unsigned int p0);
void sub_287550(unsigned int p0, char *p1);
void sub_287628(unsigned int p0, char *p1);
unsigned char sub_287700(unsigned int p0);
void sub_2877D0(unsigned int p0, char *p1, char *p2);
void sub_2878C0(unsigned int p0, char *p1, char *p2);
void sub_2879B0(unsigned int p0, unsigned char p1, unsigned char p2);
void sub_287A98(unsigned int p0, unsigned char p1, unsigned char p2);
int sub_288170(unsigned int p0);
int sub_2883F0(unsigned int p0);
void sub_288538(unsigned int p0, float f0);
void sub_288888(unsigned int p0, int p1);
void sub_288988(unsigned int p0, int p1, int p2);
void sub_288A98(unsigned int p0, char *p1, char *p2);
int sub_288B80(unsigned int p0, char *p1);
void sub_288C58(unsigned int p0, char *p1, int p2);
unsigned char sub_288D40(unsigned int p0, char *p1);
void sub_288E18(unsigned int p0, int p1);
void sub_288ED8(unsigned int p0);
void sub_288FD0(unsigned int p0, unsigned int p1);
void sub_289270(unsigned int p0);
float sub_289358(unsigned int p0);
unsigned char sub_28B858(unsigned int p0);
void sub_28B940(unsigned int p0);
void sub_28BA08(unsigned int p0);
void sub_28C3E8(unsigned int p0, float f0);
void sub_28C488(unsigned int p0);
int sub_28C610(unsigned int p0);
void sub_28C6F0(unsigned int p0, float f0);
void sub_28C8F0(unsigned int p0);
int sub_28C9B8(unsigned int p0);
int sub_28CA98(unsigned int p0);
void sub_28CB78(unsigned int p0);
void sub_28CC40(unsigned int p0, char *p1, float f0, float f1, char *p4);
void sub_28D760(unsigned int p0);
int sub_28DD50(unsigned int p0);
void sub_28DE58(unsigned int p0, int p1);
int sub_28E4D8(unsigned int p0);
int sub_28E570(unsigned int p0);
void sub_28E678(unsigned int p0, float f0);
void sub_28E748(unsigned int p0, char *p1, char *p2, char *p3, char *p4);
void sub_28E850(unsigned int p0, float f0);
void sub_28E920(unsigned int p0, float f0, float f1);
void sub_28EA00(unsigned int p0, unsigned int p1, unsigned int p2);
void sub_28EAE0(unsigned int p0, unsigned int p1, unsigned int p2);
void sub_28EBD0(unsigned int p0, float f0, float f1);
void sub_28EC90(unsigned int p0, float f0);
void sub_28ED30(unsigned int p0, unsigned char p1);
void sub_28EDD0(unsigned int p0);
void sub_28EF30(unsigned int p0, unsigned long long p1);
void sub_28F1D0(unsigned int p0);
int sub_28F258(unsigned int p0);
int sub_28F2E8(unsigned int p0);
void sub_28F5B0(unsigned int p0, float f0);
void sub_28F658(unsigned int p0, float f0);
void sub_28F700(unsigned int p0, unsigned int p1);
void sub_28F828(unsigned int p0, unsigned char p1);
void sub_28FB00(unsigned int p0, unsigned char p1);
void sub_290410(unsigned int p0);
void sub_2904B8(unsigned int p0, struct sub_2904B8_p1 p1);
void sub_290770(unsigned int p0);
void sub_290810(unsigned int p0, struct sub_290810_p1 p1);
void sub_290A18(unsigned int p0, struct sub_290A18_p1 p1);
void sub_290D58(unsigned int p0, unsigned int p1);
char *sub_290E20(unsigned int p0);
int sub_290EC8(unsigned int p0);
void sub_290F60(unsigned int p0);
void sub_291000(unsigned int p0);
void sub_291080(unsigned int p0);
void sub_291100(unsigned int p0);
void sub_291180(unsigned int p0);
void sub_291898(unsigned int p0, float f0);
void sub_291EA0(unsigned int p0);
void sub_291F38(unsigned int p0);
void sub_292280(unsigned int p0, unsigned int p1);
void sub_2925A0(struct sub_2925A0_p0 p0);
void sub_292730(unsigned int p0);
void sub_292808(unsigned int p0, int p1);
void sub_2928A0(unsigned int p0, int p1);
unsigned char sub_292938(unsigned int p0);
unsigned char sub_292B30(unsigned int p0);
void sub_292BF8(unsigned int p0);
unsigned char sub_292CC0(unsigned int p0);
void sub_292ED0(unsigned int p0);
int sub_293230(unsigned int p0);
void sub_2932F8(unsigned int p0);
void sub_293838(unsigned int p0);
void sub_293900(unsigned int p0, float f0);

static inline _Bool sub_276D48_valid(unsigned int *h)
{
    return sub_276D48(h) != 0;
}

static inline void *sub_276D48_get(unsigned int *h)
{
    return sub_276D48(h);
}

static inline _Bool sub_276E28_valid(void *h)
{
    return sub_276E28(h) != 0;
}

void sub_276D28(void *p0, char *p1)
{
    if ((char *)(char *)p1 != 0) {
        *(unsigned int *)p0 =
            *(const unsigned int *)((char *)(char *)p1 + 0x64);
    } else {
        *(unsigned int *)p0 = (char *)(char *)p1;
    }
}

struct sub_276D48_s0 {
    unsigned int f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
extern struct sub_276D48_s0 g_1064FC80[];

void *sub_276D48(unsigned int *p0)
{
    if (g_1064FC80->f_10 >= (*p0 & 0xFFFF)) {
        return (void *)(((((*p0 & 0xFFFF) * 0x180) + g_1064FC80->f_0)
                & (~((int)((*(const unsigned int *)((((*p0 & 0xFFFF)
                * 0x180) + g_1064FC80->f_0) + 0x64) - *p0)
                | (*p0
                - *(const unsigned int *)((((*p0 & 0xFFFF) * 0x180)
                + g_1064FC80->f_0) + 0x64))) >> 0x1F))));
    } else {
        return 0;
    }
}

unsigned int sub_276DE8(unsigned int *p0)
{
    if (*(const unsigned int *)p0 != -1) {
        return ((*(const unsigned int *)p0 * 0x90)
                + *(const unsigned int *)g_10723AC0);
    } else {
        return 0;
    }
}

void *sub_276E28(void *p0)
{
    if (*(const unsigned int *)p0 != -1) {
        return (void *)(((*(const unsigned int *)p0 << 4)
                + *(const unsigned int *)g_10723AD4));
    } else {
        return 0;
    }
}

struct RecordView {
    char prefix[0x40];
    void *object;
    char pad_44[4];
    unsigned long long value;
    char pad_50[16];
    float scale;
};

void sub_277130(unsigned int p0, float f0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    r0->scale = f0;
}

void sub_277948(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_251F08(*(const unsigned int *)(r0 + 0x40));
    }
}

void sub_277DA0(int p0, unsigned int p1)
{
    char *r0 = sub_24F1E8(0);
    void *r1 = sub_276D48(&p1);
    sub_250E88(r0, (int)p0, r1, 0, 0, 0, 0, 0, 0, 0xFF);
}

void sub_277E28(int p0, unsigned int p1)
{
    char *r0 = sub_24F1E8(1);
    void *r1 = sub_276D48(&p1);
    sub_250E88(r0, (int)p0, r1, 0, 0, 0, 0, 0, 0, 0xFF);
}

void sub_278150(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F8A8(r0, 0);
    }
}

void sub_278198(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F6D8(r0, 0);
    }
}

int sub_2781E0(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        _Bool t0 = 0;
        if (*(char *const *)(r0 + 0x40) != 0) {
            t0 = sub_251188(r0) == 0;
        }
        if (t0) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

int sub_278878(void *p0)
{
    int r0 = sub_253078(*(const unsigned short *)((char *)p0 + 0x2));
    return (_Bool)r0;
}

char *sub_2788B8(unsigned int *p0)
{
    char *r0 = sub_250848(*(const unsigned int *)p0);
    return r0;
}

void sub_279118(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_3A1338(*(const unsigned int *)(r0 + 0x40));
    }
}

char *sub_279158(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    char *rv0;
    if (r0 != 0) {
        char *r1 = sub_3A1A08(*(const unsigned int *)(r0 + 0x40));
        rv0 = r1;
    } else {
        rv0 = 0;
    }
    return rv0;
}

void sub_2791A8(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_24F208(r0->object, 0x3BF);
        if (r1 != 0) {
            sub_251E88(r0->object);
        }
    }
}

void sub_279310(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_24F208(r0->object, 0x3BF);
        if (r1 != 0) {
            sub_250188(r0->object, 0x415);
        } else {
            unsigned char r2 = sub_24F208(r0->object, 0x415);
            if (r2 != 0) {
                sub_2504D8(r0->object);
            }
        }
    }
}

struct sub_2793C8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};

void sub_2793C8(unsigned int p0, float f0)
{
    struct sub_2793C8_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_24F208(r0->f_40, 0x3BF);
        if (r1 != 0) {
            sub_2507D8(r0->f_40, f0);
        } else {
            unsigned char r2 = sub_24F208(r0->f_40, 0x415);
            if (r2 != 0) {
                sub_24FE88(r0->f_40, f0);
            }
        }
    }
}

void sub_2794A0(unsigned int p0)
{
    unsigned int r0 = sub_276DE8(&p0);
    char *q0 = r0 + 0x30;
    char *r1 = sub_250BF8(0, 0x48F, q0, g_10675540, 1.0f);
    char *v0 = *(char *const *)(r1 + 0x40);
    *(unsigned int *)(v0 + 0x20) = r0;
}

void sub_279500(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x24);
        char *r1 = ((char *(*)(char *, int))v2)(v0, 0x3E6);
        if (r1 != 0) {
            sub_44DA08(r1);
        }
    }
}

struct sub_279578_s0 {
    char pad_0[0x40];
    struct sub_279578_s3 *f_40;
};
struct sub_279578_s1 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_279578_s2 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_279578_s3 {
    struct sub_279578_s2 *f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_279578(unsigned int p0)
{
    struct sub_279578_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        struct sub_279578_s3 *v0 = r0->f_40;
        struct sub_279578_s2 *v1 = v0->f_0;
        char *v2 = v1->f_24;
        char *r1 = ((char *(*)(char *, int))v2)(v0, 0xDA);
        if (r1 != 0) {
            sub_251C58(r1);
        } else {
            sub_24F9D8(g_101E8190->f_4,
                       "move_2D_end: Given moby does not have a Mover.");
        }
    }
}

struct sub_279618_s0 {
    char pad_0[0x40];
    struct sub_279618_s1 *f_40;
};
struct sub_279618_s1 {
    char pad_0[0x20];
    unsigned int f_20;
};

int sub_279618(unsigned int p0)
{
    struct sub_279618_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        struct sub_279618_s1 *v0 = r0->f_40;
        unsigned char b1 = v0->f_20 == 1;
        return b1;
    } else {
        return 0;
    }
}

int sub_279678(unsigned int p0, unsigned char p1, unsigned char p2)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = r0->object;
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x48);
        unsigned char r1 = ((unsigned char (*)(char *, int, int))v2)(
            v0, (unsigned char)p1, (unsigned char)p2);
        return (unsigned char)r1;
    } else {
        return 0;
    }
}

void sub_279700(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F8A8((char *)r0, 0);
        void *v0 = r0->object;
        unsigned char r2 = sub_24F208(v0, 0xE9);
        if (r2 != 0) {
            sub_24FBA8(v0, 0x639, 1);
        }
    }
}

void sub_27AFD0(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 2, 0, 0);
}

void sub_27B010(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 4, 0, 0);
}

void sub_27B050(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 3, 0, 0);
}

extern struct sub_276D48_s0 g_1064FC80[];
struct sub_27C358_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27C358_table {
    struct sub_27C358_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27C358_s0 {
    char pad_0[0xC];
    unsigned char f_c;
    char pad_d[0x13];
    unsigned int f_20;
};
struct sub_27C358_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

static inline char *sub_27C358_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27C358_item *item;

    if (i > ((struct sub_27C358_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27C358_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27C358(unsigned int p0)
{
    struct sub_27C358_s0 *r0 = sub_2788B8(&p0);
    r0->f_c = 0;
    struct sub_27C358_s1 *v0 = sub_27C358_find(r0->f_20);
    if (v0 != 0) {
        sub_2DD588(v0->f_40, 0);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27C3F0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27C3F0_table {
    struct sub_27C3F0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27C3F0_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27C3F0_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27C3F0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27C3F0_item *item;

    if (i > ((struct sub_27C3F0_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27C3F0_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27C3F0(struct sub_27C3F0_p0 p0)
{
    unsigned int l0;
    unsigned int l1;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid pod handle.",
                   "GS_Enemy_Wakeup");
    }
    char *r1 = sub_2509D8(p0.f_2, &l1);
    if (r1 != 0) {
        int x25 = 0;
        do {
            struct sub_27C3F0_s1 *v0 =
                sub_27C3F0_find(*(const unsigned int *)(((x25 << 2) + l1)));
            if (v0 != 0 && v0->f_40 != 0) {
                sub_276D28(&l0, v0);
                sub_277948(l0);
            }
            x25++;
        } while (r1 != x25);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27C6B8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27C6B8_table {
    struct sub_27C6B8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27C6B8_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27C6B8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27C6B8_item *item;

    if (i > ((struct sub_27C6B8_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27C6B8_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27C6B8(struct sub_27C6B8_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "delete_pod");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x26 = 0;
        do {
            char *v0 =
                sub_27C6B8_find(*(const unsigned int *)(((x26 << 2) + l0)));
            if (v0 != 0) {
                sub_251F58(v0);
            }
            x26++;
        } while (r1 != x26);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27C7C0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27C7C0_table {
    struct sub_27C7C0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27C7C0_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27C7C0_s0 {
    unsigned char f_0;
};
struct sub_27C7C0_s2 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_27C7C0_s3 {
    char pad_0[0x40];
    struct sub_27C7C0_s4 *f_40;
};
struct sub_27C7C0_s4 {
    struct sub_27C7C0_s2 *f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27C7C0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27C7C0_item *item;

    if (i > ((struct sub_27C7C0_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27C7C0_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27C7C0(struct sub_27C7C0_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "trigger");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x27 = 0;
        do {
            struct sub_27C7C0_s3 *v0 =
                sub_27C7C0_find(*(const unsigned int *)(((x27 << 2) + l0)));
            if (v0 != 0) {
                struct sub_27C7C0_s4 *v1 = v0->f_40;
                struct sub_27C7C0_s2 *v2 = v1->f_0;
                char *v3 = v2->f_24;
                struct sub_27C7C0_s0 *r3 =
                    ((char *(*)(char *, int))v3)(v1, 0x300);
                if (r3 == 0) {
                    sub_24F9D8(g_101E8190->f_4,
                               "trigger: Given moby does not have trigger "
                               "capability.");
                } else {
                    r3->f_0 = 0;
                }
            }
            x27++;
        } while (r1 != x27);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27C928_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27C928_table {
    struct sub_27C928_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27C928_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27C928_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_27C928_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27C928_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27C928_item *item;

    if (i > ((struct sub_27C928_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27C928_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27C928(struct sub_27C928_p0 p0)
{
    struct sub_27C928_l0 l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "update_on");
    }
    unsigned int r1 = sub_2509D8(p0.f_2, &l0);
    int x4 = 0;
    unsigned int i0;
    for (i0 = 0; i0 < r1; i0++) {
        struct sub_27C928_s1 *v0 =
            sub_27C928_find(*(const unsigned int *)(((x4 << 2) + l0.f_0)));
        if (v0 != 0) {
            v0->f_68 = (v0->f_68 & 0xFFFFFFFD);
        }
        x4++;
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27CA28_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27CA28_table {
    struct sub_27CA28_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27CA28_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27CA28_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27CA28_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27CA28_item *item;

    if (i > ((struct sub_27CA28_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27CA28_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27CA28(struct sub_27CA28_p0 p0)
{
    struct sub_27C928_l0 l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "update_off");
    }
    unsigned int r1 = sub_2509D8(p0.f_2, &l0);
    int x4 = 0;
    unsigned int i0;
    for (i0 = 0; i0 < r1; i0++) {
        struct sub_27CA28_s1 *v0 =
            sub_27CA28_find(*(const unsigned int *)(((x4 << 2) + l0.f_0)));
        if (v0 != 0) {
            v0->f_68 = (v0->f_68 | 2);
        }
        x4++;
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27CB20_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27CB20_table {
    struct sub_27CB20_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27CB20_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27CB20_s1 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_27CB20_s2 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_27CB20_s2 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27CB20_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27CB20_item *item;

    if (i > ((struct sub_27CB20_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27CB20_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27CB20(struct sub_27CB20_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "coll_on");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x25 = 0;
        do {
            struct sub_27CB20_s1 *v0 =
                sub_27CB20_find(*(const unsigned int *)(((x25 << 2) + l0)));
            if (v0 != 0 && v0->f_50 != 0xFFFF) {
                sub_4A7170(v0->f_80, v0->f_84, v0->f_88);
                struct sub_27CB20_s2 *v1 = v0->f_54;
                char *q0 = (char *)v0 + 0x30;
                sub_49DE38(v0->f_80,
                           v1->f_48,
                           v0->f_88,
                           v1->f_4c,
                           v0,
                           q0,
                           v0->f_d0,
                           v0->f_98);
            }
            x25++;
        } while (r1 != x25);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27CC90_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27CC90_table {
    struct sub_27CC90_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27CC90_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27CC90_s1 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_27CC90_s2 *f_80;
    char pad_84[0x4];
    struct sub_27CC90_s3 *f_88;
};
struct sub_27CC90_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_27CC90_s3 {
    char pad_0[0x79];
    unsigned char f_79;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27CC90_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27CC90_item *item;

    if (i > ((struct sub_27CC90_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27CC90_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27CC90(struct sub_27CC90_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "coll_off");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x25 = 0;
        do {
            struct sub_27CC90_s1 *v0 =
                sub_27CC90_find(*(const unsigned int *)(((x25 << 2) + l0)));
            if (v0 != 0 && v0->f_50 != 0xFFFF) {
                struct sub_27CC90_s2 *v2 = v0->f_80;
                struct sub_27CC90_s3 *v1 = v0->f_88;
                sub_49E428(v2, v1);
                if (v2 != 0) {
                    v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
                }
                if (v1 != 0) {
                    v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
                }
            }
            x25++;
        } while (r1 != x25);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27CE18_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27CE18_table {
    struct sub_27CE18_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27CE18_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27CE18_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27CE18_item *item;

    if (i > ((struct sub_27CE18_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27CE18_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27CE18(struct sub_27CE18_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "unobviate");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x26 = 0;
        do {
            char *v0 =
                sub_27CE18_find(*(const unsigned int *)(((x26 << 2) + l0)));
            if (v0 != 0) {
                sub_24F8A8(v0, 0);
            }
            x26++;
        } while (r1 != x26);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27CF20_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27CF20_table {
    struct sub_27CF20_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27CF20_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27CF20_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27CF20_item *item;

    if (i > ((struct sub_27CF20_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27CF20_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27CF20(struct sub_27CF20_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "obviate");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x26 = 0;
        do {
            char *v0 =
                sub_27CF20_find(*(const unsigned int *)(((x26 << 2) + l0)));
            if (v0 != 0) {
                sub_24F6D8(v0, 0);
            }
            x26++;
        } while (r1 != x26);
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27D028_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27D028_table {
    struct sub_27D028_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27D028_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27D028_s1 {
    char pad_0[0x40];
    struct sub_27D028_s2 *f_40;
};
struct sub_27D028_s2 {
    char pad_0[0x1C];
    unsigned char f_1c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27D028_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27D028_item *item;

    if (i > ((struct sub_27D028_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27D028_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27D028(struct sub_27D028_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "deactivate");
    }
    unsigned int r1 = sub_2509D8(p0.f_2, &l0);
    int x3 = 0;
    unsigned int i0;
    for (i0 = 0; i0 < r1; i0++) {
        struct sub_27D028_s1 *v0 =
            sub_27D028_find(*(const unsigned int *)(((x3 << 2) + l0)));
        if (v0 != 0) {
            struct sub_27D028_s2 *v1 = v0->f_40;
            v1->f_1c = 0;
        }
        x3++;
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
struct sub_27D278_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27D278_table {
    struct sub_27D278_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27D278_s0 {
    char pad_0[0x20];
    unsigned int f_20;
};
struct sub_27D278_s1 {
    char pad_0[0x40];
    struct sub_27D278_s2 *f_40;
};
struct sub_27D278_s2 {
    char pad_0[0x1D];
    unsigned char f_1d;
};

static inline char *sub_27D278_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27D278_item *item;

    if (i > ((struct sub_27D278_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27D278_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

int sub_27D278(unsigned int p0)
{
    struct sub_27D278_s0 *r0 = sub_2788B8(&p0);
    struct sub_27D278_s1 *v0 = sub_27D278_find(r0->f_20);
    if (v0 != 0) {
        struct sub_27D278_s2 *v1 = v0->f_40;
        return v1->f_1d;
    } else {
        return 1;
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27D490_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27D490_table {
    struct sub_27D490_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27D490_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27D490_s1 {
    char pad_0[0x40];
    struct sub_27D490_s2 *f_40;
};
struct sub_27D490_s2 {
    char pad_0[0x1C];
    unsigned char f_1c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27D490_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27D490_item *item;

    if (i > ((struct sub_27D490_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27D490_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27D490(struct sub_27D490_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "activate");
    }
    unsigned int r1 = sub_2509D8(p0.f_2, &l0);
    int x3 = 0;
    unsigned int i0;
    for (i0 = 0; i0 < r1; i0++) {
        struct sub_27D490_s1 *v0 =
            sub_27D490_find(*(const unsigned int *)(((x3 << 2) + l0)));
        if (v0 != 0) {
            struct sub_27D490_s2 *v1 = v0->f_40;
            v1->f_1c = 1;
        }
        x3++;
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_27DFC8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_27DFC8_table {
    struct sub_27DFC8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_27DFC8_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_27DFC8_s0 {
    unsigned char f_0;
    char pad_1[0x3];
    char *f_4;
    unsigned int f_8;
};
struct sub_27DFC8_s2 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_27DFC8_s3 {
    char pad_0[0x40];
    struct sub_27DFC8_s4 *f_40;
};
struct sub_27DFC8_s4 {
    struct sub_27DFC8_s2 *f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_27DFC8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_27DFC8_item *item;

    if (i > ((struct sub_27DFC8_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_27DFC8_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_27DFC8(struct sub_27DFC8_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "trigger");
    }
    int r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x27 = 0;
        do {
            struct sub_27DFC8_s3 *v0 =
                sub_27DFC8_find(*(const unsigned int *)(((x27 << 2) + l0)));
            if (v0 != 0) {
                struct sub_27DFC8_s4 *v1 = v0->f_40;
                struct sub_27DFC8_s2 *v2 = v1->f_0;
                char *v3 = v2->f_24;
                struct sub_27DFC8_s0 *r3 =
                    ((char *(*)(char *, int))v3)(v1, 0x300);
                if (r3 == 0) {
                    sub_24F9D8(g_101E8190->f_4,
                               "trigger: Given moby does not have trigger "
                               "capability.");
                } else {
                    char *v4 = r3->f_4;
                    r3->f_0 = 1;
                    if (v4 != 0) {
                        ((void (*)(unsigned int))v4)(r3->f_8);
                    }
                }
            }
            x27++;
        } while (r1 != x27);
    }
}

struct sub_27E3D0_s0 {
    char pad_0[0x40];
    struct sub_27E3D0_s4 *f_40;
};
struct sub_27E3D0_s1 {
    char pad_0[0x10];
    unsigned long long f_10;
};
struct sub_27E3D0_s2 {
    char pad_0[0x14];
    struct sub_27E3D0_s3 *f_14;
};
struct sub_27E3D0_s3 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_27E3D0_s4 {
    char pad_0[0x14];
    struct sub_27E3D0_s5 *f_14;
};
struct sub_27E3D0_s5 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_27E3D0(unsigned int p0)
{
    struct sub_27E3D0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        struct sub_27E3D0_s4 *v0 = r0->f_40;
        struct sub_27E3D0_s1 *r1 = sub_251848(0x4EB);
        struct sub_27E3D0_s2 *r2 = sub_24FB88();
        struct sub_27E3D0_s3 *v1 = r2->f_14;
        char *q0 = (char *)v0 + 0x8;
        r1->f_10 = v1->f_48;
        struct sub_27E3D0_s5 *v2 = v0->f_14;
        v2->f_68 = (v2->f_68 | 0x4000000);
        sub_24F658(q0, r1);
    }
}

void sub_27F9C0(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        void *v0 = r0->object;
        unsigned char r1 = sub_24F208(v0, 0x655);
        if (r1 != 0) {
            sub_455708(v0);
        }
    }
}

int sub_27FA40(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        void *v0 = r0->object;
        unsigned char r1 = sub_24F208(v0, 0x655);
        if (r1 == 0) {
            return 0;
        } else {
            unsigned char r2 = sub_4557C0(v0);
            return (unsigned char)r2;
        }
    } else {
        return 0;
    }
}

struct sub_27FF50_s0 {
    char pad_0[0x118];
    unsigned long long f_118;
};

void sub_27FF50(unsigned int p0)
{
    struct sub_27FF50_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_118 = ((unsigned long long)r0->f_118 & 0xFFFFFFFFFFFFFFFEULL);
        sub_51F9E0(r0);
    }
}

struct sub_27FFA0_s0 {
    char pad_0[0x118];
    unsigned long long f_118;
};

void sub_27FFA0(unsigned int p0)
{
    struct sub_27FFA0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_118 = (r0->f_118 | 1);
        sub_51F9E0(r0);
    }
}

char *sub_27FFF0(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    char *rv0;
    if (r0 != 0) {
        if (*(char *const *)(r0 + 0x94) != 0) {
            char *r1 = sub_494208(r0);
            rv0 = r1;
        } else {
            rv0 = -1;
        }
    } else {
        rv0 = 0;
    }
    return rv0;
}

struct sub_280050_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280050(unsigned int p0)
{
    struct sub_280050_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 & 0xFFF7FFFF);
    }
}

struct sub_280098_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280098(unsigned int p0)
{
    struct sub_280098_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 | 0x80000);
    }
}

struct sub_280150_s0 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_280150_s1 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_280150_s1 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};

void sub_280150(unsigned int p0)
{
    struct sub_280150_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0 && r0->f_50 != 0xFFFF) {
        sub_4A7170(r0->f_80, r0->f_84, r0->f_88);
        struct sub_280150_s1 *v0 = r0->f_54;
        char *q0 = (char *)r0 + 0x30;
        sub_49DE38(r0->f_80,
                   v0->f_48,
                   r0->f_88,
                   v0->f_4c,
                   r0,
                   q0,
                   r0->f_d0,
                   r0->f_98);
    }
}

struct sub_2801F0_s0 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_2801F0_s1 *f_80;
    char pad_84[0x4];
    struct sub_2801F0_s2 *f_88;
};
struct sub_2801F0_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_2801F0_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};

void sub_2801F0(unsigned int p0)
{
    struct sub_2801F0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0 && r0->f_50 != 0xFFFF) {
        struct sub_2801F0_s1 *v1 = r0->f_80;
        struct sub_2801F0_s2 *v0 = r0->f_88;
        sub_49E428(v1, v0);
        if (v1 != 0) {
            v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
        }
        if (v0 != 0) {
            v0->f_79 = (v0->f_79 & 0xFFFFFFF7);
        }
    }
}

void sub_280368(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (*(char *const *)(r0 + 0xC8) != 0) {
            sub_24F628(*(char *const *)(r0 + 0xC8),
                       *(const unsigned int *)g_100292B4,
                       0);
        }
    }
}

struct sub_2803C0_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_2803C0(unsigned int p0)
{
    struct sub_2803C0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 & 0xFFFFFFFD);
    }
}

struct sub_280408_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280408(unsigned int p0)
{
    struct sub_280408_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 | 2);
    }
}

void sub_280448(unsigned int p0, unsigned char p1)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24EC28(r0, (unsigned char)p1);
    }
}

void sub_280498(unsigned int p0, unsigned char p1)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F4F8(r0, (unsigned char)p1);
    }
}

struct sub_2807E0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));
extern void sub_24F088(char *, char *, struct sub_2807E0_vec4, int);

static inline struct sub_2807E0_vec4 sub_2807E0_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_2807E0_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

void sub_2807E0(unsigned int p0, float f0)
{
    char l0[48];
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_251C18(l0);
        sub_250D58(l0, f0, 2, 0, 0, 0.0f);
        sub_24F088(r0, l0, sub_2807E0_vec4(0.0f, 0.0f, 0.0f, 0.0f), 0);
    }
}

void sub_2808B8(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_251F58(r0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2808F8_s0 {
    char pad_0[0x40];
    struct sub_2808F8_s4 *f_40;
};
struct sub_2808F8_s1 {
    unsigned char f_0;
};
struct sub_2808F8_s3 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_2808F8_s4 {
    struct sub_2808F8_s3 *f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2808F8(unsigned int p0)
{
    struct sub_2808F8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        struct sub_2808F8_s4 *v0 = r0->f_40;
        struct sub_2808F8_s3 *v1 = v0->f_0;
        char *v2 = v1->f_24;
        struct sub_2808F8_s1 *r1 = ((char *(*)(char *, int))v2)(v0, 0x300);
        if (r1 != 0) {
            r1->f_0 = 0;
            return;
        } else {
            sub_24F9D8(g_101E8190->f_4,
                       "trigger: Given moby does not have trigger "
                       "capability.");
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_280998_s0 {
    char pad_0[0x40];
    struct sub_280998_s4 *f_40;
};
struct sub_280998_s1 {
    unsigned char f_0;
    char pad_1[0x3];
    char *f_4;
    unsigned int f_8;
};
struct sub_280998_s3 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_280998_s4 {
    struct sub_280998_s3 *f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_280998(unsigned int p0)
{
    struct sub_280998_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        struct sub_280998_s4 *v0 = r0->f_40;
        struct sub_280998_s3 *v1 = v0->f_0;
        char *v2 = v1->f_24;
        struct sub_280998_s1 *r1 = ((char *(*)(char *, int))v2)(v0, 0x300);
        if (r1 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "trigger: Given moby does not have trigger "
                       "capability.");
        } else {
            char *v3 = r1->f_4;
            r1->f_0 = 1;
            if (v3 != 0) {
                ((void (*)(unsigned int))v3)(r1->f_8);
                return;
            }
        }
    }
}

void sub_280A60(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(unsigned char *)(v0 + 0x1C) = 0;
    }
}

void sub_280AA0(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(unsigned char *)(v0 + 0x1C) = 1;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_280AE0_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_280AE0(struct sub_280AE0_p0 p0, unsigned int p1)
{
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid pod handle.",
                   "remove_from_pod");
    }
    char *r1 = sub_276D48(&p1);
    if (r1 != 0) {
        sub_252CE8(p0.f_2, p1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_280B58_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_280B58(struct sub_280B58_p0 p0, unsigned int p1)
{
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid pod handle.", "add_to_pod");
    }
    char *r1 = sub_276D48(&p1);
    if (r1 != 0) {
        sub_252618(p0.f_2, p1);
    }
}

int sub_280E30(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (*(const unsigned char *)(r0 + 0x6E) != 0) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_280E88_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_280E88_s1 {
    unsigned char f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_280E88(unsigned int p0)
{
    struct sub_280E88_s0 *r0 = sub_276D48(&p0);
    if (!sub_276D48_valid(&p0)) {
        return 0;
    } else {
        struct sub_280E88_s1 *r1 = sub_251F98(r0->f_40, 0x300);
        if (r1 != 0) {
            return r1->f_0;
        } else {
            sub_24F9D8(g_101E8190->f_4,
                       "is_triggered: Given moby does not have trigger "
                       "capability.");
            return 0;
        }
    }
}

int sub_280F18(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        return *(const unsigned char *)(v0 + 0x1C);
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_280F60(unsigned int p0, unsigned long long p1)
{
    char *r0 = sub_276E28(&p1);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid area handle.", "is_in_area");
    }
    char *r1 = sub_276D48(&p0);
    char *q0 = r1 + 0x30;
    if (r1 != 0) {
        char *r2 = sub_276E28(&p1);
        unsigned char r3 = sub_251818(q0, r2, 0);
        return (unsigned char)r3;
    } else {
        return 0;
    }
}

void sub_2812F8(unsigned int p0, float f0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(float *)(v0 + 0xEC) = f0;
    }
}

struct sub_281340_p1 {
    unsigned int f_0;
    char pad_4[4];
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_281340_s0 {
    char pad_0[0x40];
    struct sub_281340_s3 *f_40;
};
struct sub_281340_s1 {
    char pad_0[0x10];
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_281340_s3 {
    char pad_0[0x14];
    struct sub_281340_s4 *f_14;
};
struct sub_281340_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_281340(unsigned int p0, struct sub_281340_p1 p1, unsigned int p2)
{
    unsigned char r0 = sub_278878(&p1);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid pod handle.",
                   "pirate_campfirestory");
    }
    struct sub_281340_s0 *r1 = sub_276D48(&p0);
    if (r1 != 0) {
        struct sub_281340_s1 *r2 = sub_251848(0x650);
        r2->f_14 = p2;
        r2->f_18 = 1;
        r2->f_10 = p1.f_0;
        struct sub_281340_s3 *v0 = r1->f_40;
        char *q0 = (char *)v0 + 0x8;
        struct sub_281340_s4 *v1 = v0->f_14;
        v1->f_68 = (v1->f_68 | 0x4000000);
        sub_24F658(q0, r2);
    }
}

float sub_281418(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        char *r1 = sub_251F98(*(const unsigned int *)(r0 + 0x40), 0x6C);
        if (r1 != 0) {
            return ((*(const float *)(r1 + 0x4)
                    * 100.0f) / *(const float *)(r1 + 0x8));
        }
    }
    return 0.0f;
}

float sub_281498(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        char *r1 = sub_251F98(*(const unsigned int *)(r0 + 0x40), 0x6C);
        if (r1 != 0) {
            return *(const float *)(r1 + 0x4);
        }
    }
    return 0.0f;
}

struct sub_281508_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281508_s1 {
    char pad_0[0x34];
    unsigned int f_34;
};

void sub_281508(unsigned int p0, int p1)
{
    struct sub_281508_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        struct sub_281508_s1 *r1 = sub_251F98(r0->f_40, 0x6C);
        if (r1 != 0) {
            if (p1 != 0) {
                r1->f_34 = (r1->f_34 | 4);
            } else {
                r1->f_34 = (r1->f_34 & 0xFFFFFFFB);
            }
        }
    }
}

void sub_2815B8(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        char *r1 = sub_251F98(*(const unsigned int *)(r0 + 0x40), 0x9D);
        if (r1 != 0) {
            *(unsigned int *)(r1 + 0x78) = 0;
        }
    }
}

struct sub_281620_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281620_s1 {
    char pad_0[0x78];
    unsigned int f_78;
};

void sub_281620(unsigned int p0, int p1)
{
    struct sub_281620_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        struct sub_281620_s1 *r1 = sub_251F98(r0->f_40, 0x9D);
        if (r1 != 0) {
            r1->f_78 = (r1->f_78 & (~p1));
        }
    }
}

struct sub_2816A0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2816A0_s1 {
    char pad_0[0x78];
    unsigned int f_78;
};

void sub_2816A0(unsigned int p0, int p1)
{
    struct sub_2816A0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        struct sub_2816A0_s1 *r1 = sub_251F98(r0->f_40, 0x9D);
        if (r1 != 0) {
            unsigned int t0 = p1;
            t0 |= r1->f_78;
            r1->f_78 = t0;
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_281968_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281968_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_281968(unsigned int p0, unsigned int p1)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "kboss_smash_grind_rail");
    }
    struct sub_281968_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    _Bool t0 = v1 == 0 || sub_24F208(v1, 0x73) == 0;
    if (t0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_smash_grind_rail");
    }
    struct sub_281968_s1 *r3 = sub_276D48(&p0);
    unsigned int v4 = r3->f_40;
    if (sub_276D48_valid(&p1)) {
        unsigned int v5 = p1;
        sub_24F328(v4, (int)v5);
    }
}

struct sub_281A58_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    char pad_60[4];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[6];
};

void sub_281A58(void *p0, unsigned int p1, unsigned int p2, unsigned short p3)
{
    char l0[16];
    struct sub_281A58_l1 l1;
    struct RecordView *r0 = sub_276D48(&p1);
    if (r0 != 0) {
        sub_252E28(&l1, p0);
        l1.f_5c = p2;
        l1.f_78 = p3;
        struct RecordView *r2 = sub_276D48(&p1);
        char *v0 = r2->object;
        unsigned int v1 = *(const unsigned int *)(v0 + 0x14);
        l1.f_64 = 1;
        l1.f_0 = v1;
        sub_24F0E8(l0, &l1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_281DD0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281DD0_s1 {
    char pad_0[0x40];
    struct sub_281DD0_s3 *f_40;
};
struct sub_281DD0_s3 {
    char pad_0[0xB0];
    unsigned char f_b0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_281DD0(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "has_teleported");
    }
    struct sub_281DD0_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x40D) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "has_teleported",
                   "PromptTeleporter_CLASS");
    }
    struct sub_281DD0_s1 *r4 = sub_276D48(&p0);
    struct sub_281DD0_s3 *v4 = r4->f_40;
    unsigned char v5 = v4->f_b0;
    unsigned char rv0;
    if (v5 != 0) {
        rv0 = 1;
    } else {
        rv0 = v5;
    }
    v4->f_b0 = 0;
    return rv0;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_281EB0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281EB0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_281EB0(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0,
                   "%s: Invalid moby handle.",
                   "pirate_barge_spawn_hunchback");
    }
    struct sub_281EB0_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x16D) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "pirate_barge_spawn_hunchback",
                   "PirateBarge_CLASS");
    }
    struct sub_281EB0_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_459228(v4);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_281F78_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_281F78_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_281F78(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0,
                   "%s: Invalid moby handle.",
                   "pirate_barge_spawn_hunchback");
    }
    struct sub_281F78_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x16D) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "pirate_barge_spawn_hunchback",
                   "PirateBarge_CLASS");
    }
    struct sub_281F78_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_4583B8(v4, 0xEA);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_282048_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282048_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_282048(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0,
                   "%s: Invalid moby handle.",
                   "pirate_barge_spawn_skinny_shooter");
    }
    struct sub_282048_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x16D) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "pirate_barge_spawn_skinny_shooter",
                   "PirateBarge_CLASS");
    }
    struct sub_282048_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_4583B8(v4, 0x1D3);
    return r5;
}

struct sub_282118_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282118_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_282118(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "pirate_barge_spawn_skinny_melee");
    }
    struct sub_282118_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x16D) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "pirate_barge_spawn_skinny_melee",
                   "PirateBarge_CLASS");
    }
    struct sub_282118_s1 *r4 = sub_276D48(&p0);
    sub_4583B8(r4->f_40, 0x1AD);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_282AF8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282AF8_s1 {
    char pad_0[0x48];
    unsigned long long f_48;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_282AF8(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "select_arena_challenge");
    }
    struct sub_282AF8_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0xB9) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        int r3 =
            sub_24F9D8(v2,
                       "%s: Moby is not a HERO.",
                       "select_arena_challenge");
    }
    sub_39DEA8();
    struct sub_282AF8_s1 *r5 = sub_276D48(&p0);
    unsigned long long v4 = r5->f_48;
    unsigned long long r6 = sub_24F098(v4, 5, 0, 0);
    return r6;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_282BD0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282BD0_s1 {
    char pad_0[0x40];
    struct sub_282BD0_s3 *f_40;
};
struct sub_282BD0_s3 {
    struct sub_282BD0_s4 *f_0;
};
struct sub_282BD0_s4 {
    char pad_0[0x54];
    char *f_54;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_282BD0(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "crank_set_complete");
    }
    struct sub_282BD0_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x1D0) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "crank_set_complete",
                   "BoltCrankBase_CLASS");
    }
    struct sub_282BD0_s1 *r4 = sub_276D48(&p0);
    struct sub_282BD0_s3 *v4 = r4->f_40;
    struct sub_282BD0_s4 *v5 = v4->f_0;
    char *v6 = v5->f_54;
    unsigned long long r5 = ((unsigned long long (*)(char *))v6)(v4);
    return r5;
}

struct sub_282CB8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282CB8_s1 {
    char pad_0[0x40];
    struct sub_282CB8_s3 *f_40;
};
struct sub_282CB8_s3 {
    struct sub_282CB8_s4 *f_0;
};
struct sub_282CB8_s4 {
    char pad_0[0x58];
    char *f_58;
};

extern struct sub_279578_s1 g_101E8190[];

int sub_282CB8(unsigned int p0)
{
    int z = 0;
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "crank_is_complete");
    }
    struct sub_282CB8_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x1D0) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "crank_is_complete",
                   "BoltCrankBase_CLASS");
    }
    struct sub_282CB8_s1 *r4 = sub_276D48(&p0);
    struct sub_282CB8_s3 *v0 = r4->f_40;
    struct sub_282CB8_s4 *v1 = v0->f_0;
    char *v2 = v1->f_58;
    float r5 = ((float (*)(char *))v2)(v0);
    if (r5 >= 1.0f) {
        z = 1;
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_282DD8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282DD8_s1 {
    char pad_0[0x40];
    struct sub_282DD8_s3 *f_40;
};
struct sub_282DD8_s3 {
    struct sub_282DD8_s4 *f_0;
};
struct sub_282DD8_s4 {
    char pad_0[0x4C];
    char *f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_282DD8(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "crank_is_in_use");
    }
    struct sub_282DD8_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x1D0) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "crank_is_in_use",
                   "BoltCrankBase_CLASS");
    }
    struct sub_282DD8_s1 *r4 = sub_276D48(&p0);
    struct sub_282DD8_s3 *v0 = r4->f_40;
    struct sub_282DD8_s4 *v1 = v0->f_0;
    char *v2 = v1->f_4c;
    unsigned char r5 = ((unsigned char (*)(char *))v2)(v0);
    return r5;
}

struct sub_282EC0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282EC0_s1 {
    char pad_0[0x40];
    struct sub_282EC0_s3 *f_40;
};
struct sub_282EC0_s3 {
    char pad_0[0xB0];
    unsigned char f_b0;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_282EC0(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "elevator_warp_to_node");
    }
    struct sub_282EC0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x5C2) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "elevator_warp_to_node",
                   "ElevatorCranked_CLASS");
    }
    struct sub_282EC0_s1 *r4 = sub_276D48(&p0);
    struct sub_282EC0_s3 *v0 = r4->f_40;
    v0->f_b0 = 0;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_282F88_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_282F88_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_282F88(unsigned int p0, int p1)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "elevator_warp_to_node");
    }
    struct sub_282F88_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x2D7) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "elevator_warp_to_node",
                   "SimpleElevator_CLASS");
    }
    struct sub_282F88_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_3C32C0(v4, (int)p1);
    return r5;
}

struct sub_283060_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_283060_s1 {
    char pad_0[0x40];
    struct sub_283060_s3 *f_40;
};
struct sub_283060_s3 {
    char pad_0[0x20];
    unsigned int f_20;
};

extern struct sub_279578_s1 g_101E8190[];

int sub_283060(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "bridge_is_extended");
    }
    struct sub_283060_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3C1) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "bridge_is_extended",
                   "BridgeBase_CLASS");
    }
    struct sub_283060_s1 *r4 = sub_276D48(&p0);
    struct sub_283060_s3 *v0 = r4->f_40;
    if (v0->f_20 == 0) {
        return 1;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_283140_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_283140_s1 {
    char pad_0[0x40];
    struct sub_283140_s3 *f_40;
};
struct sub_283140_s3 {
    struct sub_283140_s4 *f_0;
};
struct sub_283140_s4 {
    char pad_0[0x4C];
    char *f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_283140(unsigned int p0, unsigned char p1)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "bridge_retract");
    }
    struct sub_283140_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x3C1) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a %s.",
                   "bridge_retract",
                   "BridgeBase_CLASS");
    }
    struct sub_283140_s1 *r4 = sub_276D48(&p0);
    struct sub_283140_s3 *v4 = r4->f_40;
    struct sub_283140_s4 *v5 = v4->f_0;
    char *v6 = v5->f_4c;
    unsigned long long r5 =
        ((unsigned long long (*)(char *, int))v6)(v4, (unsigned char)p1);
    return r5;
}

struct sub_283238_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_283238_s1 {
    char pad_0[0x40];
    struct sub_283238_s3 *f_40;
};
struct sub_283238_s3 {
    struct sub_283238_s4 *f_0;
};
struct sub_283238_s4 {
    char pad_0[0x48];
    char *f_48;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_283238(unsigned int p0, unsigned char p1)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "bridge_extend");
    }
    struct sub_283238_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3C1) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "bridge_extend",
                   "BridgeBase_CLASS");
    }
    struct sub_283238_s1 *r4 = sub_276D48(&p0);
    struct sub_283238_s3 *v0 = r4->f_40;
    struct sub_283238_s4 *v1 = v0->f_0;
    char *v2 = v1->f_48;
    ((void (*)(char *, int))v2)(v0, (unsigned char)p1);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_283330_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_283330_s1 {
    char pad_0[0x40];
    struct sub_283330_s3 *f_40;
};
struct sub_283330_s3 {
    char pad_0[0x24];
    unsigned int f_24;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_283330(unsigned int p0)
{
    unsigned char z = 0;
    struct sub_283330_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x437) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "talking_head_finished",
                       "PromptTalkingSkull_CLASS");
        }
        struct sub_283330_s1 *r3 = sub_276D48(&p0);
        struct sub_283330_s3 *v0 = r3->f_40;
        if (v0->f_24 == 9) {
            z = 1;
        }
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2834B0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2834B0_s1 {
    char pad_0[0x40];
    struct sub_2834B0_s3 *f_40;
};
struct sub_2834B0_s3 {
    char pad_0[0x20];
    unsigned int f_20;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_2834B0(unsigned int p0)
{
    unsigned char z = 0;
    struct sub_2834B0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x335) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "door_is_open",
                       "DoorBase_CLASS");
        }
        struct sub_2834B0_s1 *r3 = sub_276D48(&p0);
        struct sub_2834B0_s3 *v0 = r3->f_40;
        if (v0->f_20 == 1) {
            z = 1;
        }
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2836E0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2836E0_s1 {
    char pad_0[0x40];
    struct sub_2836E0_s3 *f_40;
};
struct sub_2836E0_s3 {
    struct sub_2836E0_s4 *f_0;
};
struct sub_2836E0_s4 {
    char pad_0[0x50];
    char *f_50;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2836E0(unsigned int p0, unsigned char p1)
{
    struct sub_2836E0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x335) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "door_close",
                       "DoorBase_CLASS");
        }
        struct sub_2836E0_s1 *r3 = sub_276D48(&p0);
        struct sub_2836E0_s3 *v0 = r3->f_40;
        struct sub_2836E0_s4 *v1 = v0->f_0;
        char *v2 = v1->f_50;
        ((void (*)(char *, int))v2)(v0, (unsigned char)p1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_283910_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_283910_s1 {
    char pad_0[0x40];
    struct sub_283910_s3 *f_40;
};
struct sub_283910_s3 {
    struct sub_283910_s4 *f_0;
};
struct sub_283910_s4 {
    char pad_0[0x4C];
    char *f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_283910(unsigned int p0, unsigned char p1)
{
    struct sub_283910_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x335) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "door_open",
                       "DoorBase_CLASS");
        }
        struct sub_283910_s1 *r3 = sub_276D48(&p0);
        struct sub_283910_s3 *v0 = r3->f_40;
        struct sub_283910_s4 *v1 = v0->f_0;
        char *v2 = v1->f_4c;
        ((void (*)(char *, int))v2)(v0, (unsigned char)p1);
    }
}

struct sub_2839D8_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_2839D8(unsigned int p0)
{
    struct sub_2839D8_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x313);
            if (r1 != 0) {
                sub_435C60(r0->f_40);
            }
        }
    }
}

struct sub_283A60_s0 {
    char pad_0[0x40];
    char *f_40;
};

int sub_283A60(unsigned int p0)
{
    struct sub_283A60_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x313);
            if (r1 == 0) {
                return 0;
            } else {
                unsigned char r2 = sub_435A30(r0->f_40);
                return (unsigned char)r2;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_2849F8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2849F8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_251808(unsigned int);

void sub_2849F8(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "kboss_do_hover");
    }
    struct sub_2849F8_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x73) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_do_hover");
    }
    struct sub_2849F8_s1 *r4 = sub_276D48(&p0);
    sub_251808(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_284AC0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_284AC0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_284AC0(unsigned int p0, unsigned char p1)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0,
                   "%s: Invalid moby handle.",
                   "kboss_set_flying_damage_state");
    }
    struct sub_284AC0_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x73) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_set_flying_damage_state");
    }
    struct sub_284AC0_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_250928(v4, (unsigned char)p1);
    return r5;
}

struct sub_284B98_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_284B98_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_2509F8(unsigned int);

void sub_284B98(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "kboss_start_arena_fight");
    }
    struct sub_284B98_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x73) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_start_arena_fight");
    }
    struct sub_284B98_s1 *r4 = sub_276D48(&p0);
    sub_2509F8(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_284C60_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_284C60_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned long long sub_284C60(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "kboss_start_flight");
    }
    struct sub_284C60_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0x73) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_start_flight");
    }
    struct sub_284C60_s1 *r4 = sub_276D48(&p0);
    unsigned int v4 = r4->f_40;
    unsigned long long r5 = sub_250D18(v4);
    return r5;
}

struct sub_284D28_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_284D28_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_24F058(unsigned int);

void sub_284D28(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "kboss_do_intro");
    }
    struct sub_284D28_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x73) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_do_intro");
    }
    struct sub_284D28_s1 *r4 = sub_276D48(&p0);
    sub_24F058(r4->f_40);
}

struct sub_285018_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_285018_s1 {
    char pad_0[0x40];
    struct sub_285018_s3 *f_40;
};
struct sub_285018_s3 {
    struct sub_285018_s4 *f_0;
};
struct sub_285018_s4 {
    char pad_0[0x50];
    char *f_50;
};

extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_285018(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "boss_finished_path");
    }
    struct sub_285018_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x70) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a BOSS.",
                   "boss_finished_path");
    }
    struct sub_285018_s1 *r4 = sub_276D48(&p0);
    struct sub_285018_s3 *v0 = r4->f_40;
    struct sub_285018_s4 *v1 = v0->f_0;
    char *v2 = v1->f_50;
    unsigned char r5 = ((unsigned char (*)(char *))v2)(v0);
    return r5;
}

struct sub_285228_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_250998(char *, char *);

void sub_285228(unsigned int p0, unsigned int p1)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "boss_unregister_cam");
    }
    struct sub_285228_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "boss_unregister_cam");
    }
    char *r4 = sub_276D48(&p0);
    char *r5 = sub_276D48(&p1);
    sub_250998(r4, r5);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285300_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285300(unsigned int p0, unsigned int p1, float f0)
{
    if (!sub_276D48_valid(&p0)) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "boss_register_cam");
    }
    struct sub_285300_s0 *r1 = sub_276D48_get(&p0);
    unsigned int v1 = r1->f_40;
    _Bool t0 = v1 == 0 || sub_24F208(v1, 0xB9) == 0;
    if (t0) {
        unsigned int v3 = g_101E8190->f_4;
        sub_24F9D8(v3, "%s: Moby is not a HERO.", "boss_register_cam");
    }
    char *r3 = sub_276D48(&p1);
    if (!sub_276D48_valid(&p1)) {
        return;
    }
    char *r4 = sub_276D48(&p0);
    sub_24FCF8(r4, r3, f0, 2.5f);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285400_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285400_s1 {
    char pad_0[0x40];
    struct sub_285400_s3 *f_40;
};
struct sub_285400_s3 {
    struct sub_285400_s4 *f_0;
};
struct sub_285400_s4 {
    char pad_0[0x80];
    char *f_80;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285400(unsigned int p0)
{
    struct sub_285400_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4D1) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_set_command_stop_fire",
                       "SpaceShootingDestructible_CLASS");
        }
        struct sub_285400_s1 *r3 = sub_276D48(&p0);
        struct sub_285400_s3 *v0 = r3->f_40;
        struct sub_285400_s4 *v1 = v0->f_0;
        char *v2 = v1->f_80;
        ((void (*)(char *))v2)(v0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2854B8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2854B8_s1 {
    char pad_0[0x40];
    struct sub_2854B8_s3 *f_40;
};
struct sub_2854B8_s3 {
    struct sub_2854B8_s4 *f_0;
};
struct sub_2854B8_s4 {
    char pad_0[0x7C];
    char *f_7c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2854B8(unsigned int p0, int p1, float f0)
{
    struct sub_2854B8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4D1) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_set_command_start_fire",
                       "SpaceShootingDestructible_CLASS");
        }
        struct sub_2854B8_s1 *r3 = sub_276D48(&p0);
        struct sub_2854B8_s3 *v0 = r3->f_40;
        struct sub_2854B8_s4 *v1 = v0->f_0;
        char *v2 = v1->f_7c;
        ((void (*)(char *, char *, float))v2)(v0, p1, f0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285590_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285590_s1 {
    char pad_0[0x40];
    struct sub_285590_s3 *f_40;
};
struct sub_285590_s3 {
    struct sub_285590_s4 *f_0;
};
struct sub_285590_s4 {
    char pad_0[0x88];
    char *f_88;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285590(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4,
                float f5)
{
    struct sub_285590_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4C6) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_turret_fire",
                       "SpaceTurret_CLASS");
        }
        struct sub_285590_s1 *r3 = sub_276D48(&p0);
        struct sub_285590_s3 *v0 = r3->f_40;
        struct sub_285590_s4 *v1 = v0->f_0;
        char *v2 = v1->f_88;
        ((void (*)(char *, float, float, float, float, float, float))v2)(v0,
         f0,
         f1,
         f2,
         f3,
         f4,
         f5);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2856A8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2856A8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2856A8(unsigned int p0)
{
    struct sub_2856A8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x592) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_bs_turret_fire",
                       "SpaceBattleshipTurret_CLASS");
        }
        struct sub_2856A8_s1 *r3 = sub_276D48(&p0);
        sub_374C28(r3->f_40);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285740_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285740_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285740(unsigned int p0)
{
    struct sub_285740_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x596) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_sunsucker_fire",
                       "SpaceSolarSucker_CLASS");
        }
        struct sub_285740_s1 *r3 = sub_276D48(&p0);
        sub_387498(r3->f_40);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2857D8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2857D8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2857D8(unsigned int p0, float f0, float f1, float f2, float f3)
{
    struct sub_2857D8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4C5) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_satellite_fire",
                       "SpaceSatellite_CLASS");
        }
        struct sub_2857D8_s1 *r3 = sub_276D48(&p0);
        sub_3855C0(r3->f_40, f0, f1, f2, f3);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2859B8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2859B8_s1 {
    char pad_0[0x40];
    struct sub_2859B8_s3 *f_40;
};
struct sub_2859B8_s3 {
    struct sub_2859B8_s4 *f_0;
};
struct sub_2859B8_s4 {
    char pad_0[0x7C];
    char *f_7c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2859B8(unsigned int p0, float f0, float f1)
{
    struct sub_2859B8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4B7) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_enemy_set_snatcher_fire",
                       "EnemySpaceShipSnatcher_CLASS");
        }
        struct sub_2859B8_s1 *r3 = sub_276D48(&p0);
        struct sub_2859B8_s3 *v0 = r3->f_40;
        sub_3694C0(v0, f0, f1);
        struct sub_2859B8_s4 *v1 = v0->f_0;
        char *v2 = v1->f_7c;
        ((void (*)(char *, int, float))v2)(v0, 0, 0.0f);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285AA0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285AA0_s1 {
    char pad_0[0x40];
    struct sub_285AA0_s3 *f_40;
};
struct sub_285AA0_s3 {
    struct sub_285AA0_s4 *f_0;
};
struct sub_285AA0_s4 {
    char pad_0[0x7C];
    char *f_7c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285AA0(unsigned int p0, float f0, float f1, float f2, float f3)
{
    struct sub_285AA0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x4AF) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_enemy_set_stealth_fire",
                       "EnemySpaceShipStealth_CLASS");
        }
        struct sub_285AA0_s1 *r3 = sub_276D48(&p0);
        struct sub_285AA0_s3 *v0 = r3->f_40;
        sub_3698E0(v0, f0, f1, f2, f3);
        struct sub_285AA0_s4 *v1 = v0->f_0;
        char *v2 = v1->f_7c;
        ((void (*)(char *, int, float))v2)(v0, 0, 0.0f);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285DA0_l0 {
    char pad_0[16];
    unsigned int f_10;
    char pad_14[4];
    float f_18;
    unsigned short f_1c;
    unsigned short f_1e;
    unsigned int f_20;
};
struct sub_285DA0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285DA0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285DA0(unsigned int p0, float f0)
{
    struct sub_285DA0_l0 l0;
    struct sub_285DA0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_wait",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_18 = f0;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_20 = 0;
        l0.f_10 = 0x155;
        struct sub_285DA0_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285E68_l0 {
    float f_0;
    float f_4;
    float f_8;
    char pad_c[4];
    unsigned int f_10;
    float f_14;
    float f_18;
    unsigned short f_1c;
    unsigned short f_1e;
    unsigned int f_20;
};
struct sub_285E68_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285E68_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285E68(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4)
{
    struct sub_285E68_l0 l0;
    struct sub_285E68_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_hold_offset",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_0 = f0;
        l0.f_4 = f1;
        l0.f_8 = f2;
        l0.f_18 = f4;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_20 = 0;
        l0.f_10 = 0x195;
        l0.f_14 = (g_100632F8 * f3);
        struct sub_285E68_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_285F80_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_285F80_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_285F80(unsigned int p0, float f0)
{
    struct sub_285DA0_l0 l0;
    struct sub_285F80_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_hold",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_18 = f0;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_20 = 0;
        l0.f_10 = 0x40E;
        struct sub_285F80_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286048_l0 {
    float f_0;
    float f_4;
    float f_8;
    char pad_c[4];
    unsigned int f_10;
    float f_14;
    float f_18;
    unsigned short f_1c;
    unsigned short f_1e;
    unsigned int f_20;
};
struct sub_286048_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286048_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_286048(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                float f4)
{
    struct sub_286048_l0 l0;
    struct sub_286048_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_move_heading_offset",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_0 = f0;
        l0.f_4 = f1;
        l0.f_8 = f2;
        l0.f_18 = f4;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_20 = 0;
        l0.f_10 = 0x429;
        l0.f_14 = (g_100632F8 * f3);
        struct sub_286048_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286160_l0 {
    float f_0;
    float f_4;
    float f_8;
    char pad_c[4];
    unsigned int f_10;
    float f_14;
    char pad_18[4];
    unsigned short f_1c;
    unsigned short f_1e;
    unsigned int f_20;
};
struct sub_286160_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286160_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_286160(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                unsigned int p5)
{
    struct sub_286160_l0 l0;
    struct sub_286160_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_go_to_offset",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_0 = f0;
        l0.f_4 = f1;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_8 = f2;
        l0.f_20 = p5;
        l0.f_10 = 0x194;
        l0.f_14 = (g_100632F8 * f3);
        struct sub_286160_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286270_l0 {
    float f_0;
    float f_4;
    float f_8;
    char pad_c[4];
    unsigned int f_10;
    float f_14;
    char pad_18[4];
    unsigned short f_1c;
    unsigned short f_1e;
    unsigned int f_20;
};
struct sub_286270_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286270_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_286270(unsigned int p0,
                float f0,
                float f1,
                float f2,
                float f3,
                unsigned int p5)
{
    struct sub_286270_l0 l0;
    struct sub_286270_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x18D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "space_combat_add_command_go_to_point",
                       "EnemySpaceShip_CLASS");
        }
        l0.f_0 = f0;
        l0.f_4 = f1;
        l0.f_1c = 0;
        l0.f_1e = 0;
        l0.f_8 = f2;
        l0.f_20 = p5;
        l0.f_10 = 0x217;
        l0.f_14 = (g_100632F8 * f3);
        struct sub_286270_s1 *r3 = sub_276D48(&p0);
        sub_3662F0(r3->f_40, &l0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286380_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286380_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_286380(unsigned int p0)
{
    struct sub_286380_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x211) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "is_zipping",
                       "HERO_Ratchet_CLASS");
        }
        struct sub_286380_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        char *q0 = v0 + 0x14B0;
        char *r4 = sub_24F318(q0);
        int r5 = sub_251CB8(r4);
        unsigned char r6 = sub_4057A4((int)r5, 0x15A);
        return (unsigned char)r6;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286448_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286448_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_286448(unsigned int p0)
{
    struct sub_286448_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x211) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "is_charging",
                       "HERO_Ratchet_CLASS");
        }
        struct sub_286448_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        char *q0 = v0 + 0x14B0;
        char *r4 = sub_24F318(q0);
        int r5 = sub_251CB8(r4);
        unsigned char r6 = sub_4057A4((int)r5, 0x1E4);
        return (unsigned char)r6;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_286510_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_286510_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_286510(unsigned int p0)
{
    struct sub_286510_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x211) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "is_flying",
                       "HERO_Ratchet_CLASS");
        }
        struct sub_286510_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        char *q0 = v0 + 0x14B0;
        char *r4 = sub_24F318(q0);
        int r5 = sub_251CB8(r4);
        unsigned char r6 = sub_4057A4((int)r5, 0x2C8);
        return (unsigned char)r6;
    } else {
        return 0;
    }
}

struct sub_2865D8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2865D8_s1 {
    unsigned int f_0;
    unsigned int f_4;
};

int sub_2865D8(unsigned int p0, unsigned int p1)
{
    struct sub_2865D8_s0 *r0 = sub_276D48(&p0);
    struct sub_2865D8_s1 *r1 = sub_2788B8(&p1);
    if (r0 != 0 && r1 != 0 && r1->f_4 == 0x5D8 && r0->f_40 != 0) {
        unsigned char r2 = sub_24F208(r0->f_40, 0x211);
        if (r2 != 0) {
            char *v0 = r0->f_40;
            char *q0 = v0 + 0x14B0;
            char *r3 = sub_24F318(q0);
            int r4 = sub_251CB8(r3);
            char *q1 = (char *)r0 + 0x30;
            if (r4 == 0x3CD) {
                int r5 = sub_251708(q1, r1->f_0);
                return (_Bool)r5;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2866D0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2866D0_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_2866D0(unsigned int p0)
{
    struct sub_2866D0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x211) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "is_grinding",
                       "HERO_Ratchet_CLASS");
        }
        struct sub_2866D0_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        char *q0 = v0 + 0x14B0;
        char *r4 = sub_24F318(q0);
        int r5 = sub_251CB8(r4);
        unsigned char r6 = sub_4057A4((int)r5, 0x1BB);
        if (r6 == 0) {
            unsigned char r7 = sub_4057A4((int)r5, 0x219);
            return (unsigned char)r7;
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}

struct sub_287550_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_287550_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_252BF8(unsigned int, char *);

void sub_287550(unsigned int p0, char *p1)
{
    struct sub_287550_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x465) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cbot_set_patrol_mode",
                       "EnemyConsumerBot_CLASS");
        }
        if (p1 > 2) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Number is out of valid range (%d-%d).",
                       "cbot_set_patrol_mode",
                       0,
                       2);
        }
        struct sub_287550_s1 *r3 = sub_276D48(&p0);
        sub_252BF8(r3->f_40, p1);
    }
}

struct sub_287628_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_287628_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_2503F8(unsigned int, char *);

void sub_287628(unsigned int p0, char *p1)
{
    struct sub_287628_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x465) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cbot_set_mode",
                       "EnemyConsumerBot_CLASS");
        }
        if (p1 > 3) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Number is out of valid range (%d-%d).",
                       "cbot_set_mode",
                       0,
                       3);
        }
        struct sub_287628_s1 *r3 = sub_276D48(&p0);
        sub_2503F8(r3->f_40, p1);
    }
}

struct sub_287700_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_287700_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern unsigned char sub_3BAD48(unsigned int);

unsigned char sub_287700(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "is_hero_ship_introing");
    }
    struct sub_287700_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3E9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "is_hero_ship_introing",
                   "PromptSpaceShip_CLASS");
    }
    struct sub_287700_s1 *r4 = sub_276D48(&p0);
    unsigned char r5 = sub_3BAD48(r4->f_40);
    return r5;
}

struct sub_2877D0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2877D0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_3BC2B8(unsigned int, char *, char *, int);

void sub_2877D0(unsigned int p0, char *p1, char *p2)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_ship_set_fmv");
    }
    struct sub_2877D0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3E9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hero_ship_set_fmv",
                   "PromptSpaceShip_CLASS");
    }
    struct sub_2877D0_s1 *r4 = sub_276D48(&p0);
    sub_3BC2B8(r4->f_40, p1, p2, 0);
}

struct sub_2878C0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2878C0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_3BB9C0(unsigned int, char *, char *, int, int);

void sub_2878C0(unsigned int p0, char *p1, char *p2)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_ship_set_cinematic");
    }
    struct sub_2878C0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3E9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hero_ship_set_cinematic",
                   "PromptSpaceShip_CLASS");
    }
    struct sub_2878C0_s1 *r4 = sub_276D48(&p0);
    sub_3BB9C0(r4->f_40, p1, p2, 0, 0);
}

struct sub_2879B0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2879B0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_3BBBC0(unsigned int, int, int);

void sub_2879B0(unsigned int p0, unsigned char p1, unsigned char p2)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_ship_flyout");
    }
    struct sub_2879B0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3E9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hero_ship_flyout",
                   "PromptSpaceShip_CLASS");
    }
    struct sub_2879B0_s1 *r4 = sub_276D48(&p0);
    sub_3BBBC0(r4->f_40, (unsigned char)p1, (unsigned char)p2);
}

struct sub_287A98_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_287A98_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_3BBCC0(unsigned int, int, int);

void sub_287A98(unsigned int p0, unsigned char p1, unsigned char p2)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_ship_flyin");
    }
    struct sub_287A98_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x3E9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hero_ship_flyin",
                   "PromptSpaceShip_CLASS");
    }
    struct sub_287A98_s1 *r4 = sub_276D48(&p0);
    sub_3BBCC0(r4->f_40, (unsigned char)p1, (unsigned char)p2);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288170_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288170_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_288170(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "space_teleporter_hero_is_flying");
    }
    struct sub_288170_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "space_teleporter_hero_is_flying");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "space_teleporter_hero_is_flying");
    }
    struct sub_288170_s1 *r3 = sub_276D48(&p0);
    if (r3->f_40 != 0) {
        unsigned char r4 = sub_24F208(r3->f_40, 0x211);
        if (r4 == 0) {
            return 0;
        } else {
            char *v0 = r3->f_40;
            char *q0 = v0 + 0x14B0;
            char *r5 = sub_24F318(q0);
            int r6 = sub_251CB8(r5);
            if (r6 == 0x3AA) {
                char *r7 = sub_24F318(q0);
                unsigned char r8 = sub_24FD18(r7);
                return (unsigned char)r8;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2883F0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_2883F0_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_2883F0(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_play_space_teleporter_dialog");
    }
    struct sub_2883F0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "hero_play_space_teleporter_dialog");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_play_space_teleporter_dialog");
    }
    struct sub_2883F0_s1 *r3 = sub_276D48(&p0);
    if (r3->f_40 != 0) {
        unsigned char r4 = sub_24F208(r3->f_40, 0x211);
        if (r4 == 0) {
            return 0;
        } else {
            char *v0 = r3->f_40;
            char *q0 = v0 + 0x14B0;
            char *r5 = sub_24F318(q0);
            int r6 = sub_251CB8(r5);
            if (r6 == 0x3AA) {
                char *r7 = sub_24F318(q0);
                unsigned char r8 = sub_250CE8(r7);
                return (unsigned char)r8;
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

struct sub_288538_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288538_s1 {
    char pad_0[0x40];
    struct sub_288538_s3 *f_40;
};
struct sub_288538_s3 {
    char pad_0[0x216C];
    float f_216c;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_288538(unsigned int p0, float f0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_lockout_control");
    }
    struct sub_288538_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "hero_lockout_control");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_lockout_control");
    }
    struct sub_288538_s1 *r3 = sub_276D48(&p0);
    if (r3->f_40 != 0) {
        unsigned char r4 = sub_24F208(r3->f_40, 0x211);
        if (r4 != 0) {
            struct sub_288538_s3 *v0 = r3->f_40;
            v0->f_216c = f0;
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288888_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288888_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_288888(unsigned int p0, int p1)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_add_quick_select");
    }
    struct sub_288888_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "hero_add_quick_select");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_add_quick_select");
    }
    struct sub_288888_s1 *r3 = sub_276D48(&p0);
    char *v0 = r3->f_40;
    unsigned char r4 = sub_24F208(v0, 0x211);
    if (r4 != 0) {
        sub_252ED8(v0, (int)p1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288988_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288988_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_288988(unsigned int p0, int p1, int p2)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_add_quick_select");
    }
    struct sub_288988_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "hero_add_quick_select");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_add_quick_select");
    }
    struct sub_288988_s1 *r3 = sub_276D48(&p0);
    char *v0 = r3->f_40;
    unsigned char r4 = sub_24F208(v0, 0x211);
    if (r4 != 0) {
        sub_252B08(v0, (int)p1, (int)p2);
    }
}

struct sub_288A98_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288A98_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_2509B8(unsigned int, char *, char *);

void sub_288A98(unsigned int p0, char *p1, char *p2)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_set_num_objects");
    }
    struct sub_288A98_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_set_num_objects");
    }
    struct sub_288A98_s1 *r4 = sub_276D48(&p0);
    sub_2509B8(r4->f_40, p1, p2);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288B80_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288B80_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_288B80(unsigned int p0, char *p1)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_get_num_objects");
    }
    struct sub_288B80_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_get_num_objects");
    }
    struct sub_288B80_s1 *r4 = sub_276D48(&p0);
    int r5 = sub_24FC88(r4->f_40, p1);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288C58_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288C58_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_288C58(unsigned int p0, char *p1, int p2)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_add_object");
    }
    struct sub_288C58_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_add_object");
    }
    struct sub_288C58_s1 *r4 = sub_276D48(&p0);
    sub_252F78(r4->f_40, p1, (int)p2);
}

struct sub_288D40_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288D40_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern unsigned char sub_24F7B8(unsigned int, char *);

unsigned char sub_288D40(unsigned int p0, char *p1)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_has_object");
    }
    struct sub_288D40_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_has_object");
    }
    struct sub_288D40_s1 *r4 = sub_276D48(&p0);
    unsigned char r5 = sub_24F7B8(r4->f_40, p1);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_288E18_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288E18_s2 {
    unsigned int f_0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_288E18_s2 g_103698E0[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_288E18(unsigned int p0, int p1)
{
    char *r0 = sub_276D48(&p0);
    if (r0 == 0) {
        unsigned int v0 = g_101E8190->f_4;
        sub_24F9D8(v0, "%s: Invalid moby handle.", "hero_set_infinite_ammo");
    }
    struct sub_288E18_s0 *r1 = sub_276D48(&p0);
    unsigned int v1 = r1->f_40;
    if (v1 == 0 || sub_24F208(v1, 0xB9) == 0) {
        unsigned int v2 = g_101E8190->f_4;
        sub_24F9D8(v2, "%s: Moby is not a HERO.", "hero_set_infinite_ammo");
    }
    g_103698E0->f_0 = (p1 & 0xFF);
}

struct sub_288ED8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288ED8_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_288ED8_s2 {
    char pad_0[0x40];
    struct sub_288ED8_s4 *f_40;
};
struct sub_288ED8_s4 {
    char pad_0[0x1F60];
    unsigned int f_1f60;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_288ED8(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_lock_equip");
    }
    struct sub_288ED8_s0 *r1 = sub_276D48_get(&p0);
    _Bool t0 = r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0;
    if (t0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_lock_equip");
    }
    struct sub_288ED8_s1 *r3 = sub_276D48_get(&p0);
    char *v0 = r3->f_40;
    unsigned char r4 = sub_24F208(v0, 0x211);
    if (r4 != 0) {
        struct sub_288ED8_s2 *r5 = sub_276D48_get(&p0);
        struct sub_288ED8_s4 *v1 = r5->f_40;
        v1->f_1f60 = -1;
    }
}

struct sub_288FD0_s0 {
    struct sub_288FD0_s5 *f_0;
    char pad_4[0x15C];
    unsigned int f_160;
};
struct sub_288FD0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_288FD0_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_288FD0_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_288FD0_s5 {
    char pad_0[0x1C];
    char *f_1c;
};

extern struct sub_279578_s1 g_101E8190[];

void sub_288FD0(unsigned int p0, unsigned int p1)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_lock_equip");
    }
    struct sub_288FD0_s1 *r1 = sub_276D48_get(&p0);
    _Bool t0 = r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0;
    if (t0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_lock_equip");
    }
    struct sub_288FD0_s2 *r3 = sub_276D48_get(&p0);
    char *v0 = r3->f_40;
    unsigned char r4 = sub_24F208(v0, 0x211);
    if (r4 != 0) {
        struct sub_288FD0_s3 *r5 = sub_276D48_get(&p0);
        char *v1 = r5->f_40;
        struct sub_288FD0_s0 *q0 = (struct sub_288FD0_s0 *)(v1 + 0x1E00);
        struct sub_288FD0_s5 *v2 = q0->f_0;
        char *v3 = v2->f_1c;
        ((void (*)(char *, int, int))v3)(q0, (int)p1, 0);
        q0->f_160 = p1;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_289270_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_289270_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_289270_s2 {
    char pad_0[0x4];
    float f_4;
    float f_8;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_289270(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid moby handle.", "hero_heal");
    }
    struct sub_289270_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "hero_heal");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4, "%s: Moby is not a HERO.", "hero_heal");
    }
    struct sub_289270_s1 *r3 = sub_276D48(&p0);
    struct sub_289270_s2 *r4 = sub_251F98(r3->f_40, 0x6C);
    if (r4 != 0) {
        r4->f_4 = r4->f_8;
    }
}

struct sub_289358_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_289358_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_289358_s2 {
    char pad_0[0x4];
    float f_4;
};

extern struct sub_279578_s1 g_101E8190[];

float sub_289358(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hero_get_health");
    }
    struct sub_289358_s0 *r1 = sub_276D48_get(&p0);
    _Bool t0 = r1->f_40 == 0 || sub_24F208(r1->f_40, 0xB9) == 0;
    if (t0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "hero_get_health");
    }
    struct sub_289358_s1 *r3 = sub_276D48(&p0);
    struct sub_289358_s2 *r4 = sub_251F98(r3->f_40, 0x6C);
    if (r4 != 0) {
        return r4->f_4;
    } else {
        return 0.0f;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28B858_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28B858_s1 {
    char pad_0[0x40];
    struct sub_28B858_s3 *f_40;
};
struct sub_28B858_s3 {
    struct sub_28B858_s4 *f_0;
};
struct sub_28B858_s4 {
    char pad_0[0x48];
    char *f_48;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_28B858(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "hookup_is_in_use");
    }
    struct sub_28B858_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x348) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hookup_is_in_use",
                   "WeaponHookupBase_CLASS");
    }
    struct sub_28B858_s1 *r4 = sub_276D48(&p0);
    struct sub_28B858_s3 *v0 = r4->f_40;
    struct sub_28B858_s4 *v1 = v0->f_0;
    char *v2 = v1->f_48;
    unsigned char r5 = ((unsigned char (*)(char *))v2)(v0);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28B940_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28B940_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28B940(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "crank_set_complete");
    }
    struct sub_28B940_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x1D0) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "crank_set_complete",
                   "BoltCrankBase_CLASS");
    }
    struct sub_28B940_s1 *r4 = sub_276D48(&p0);
    sub_3A2768(r4->f_40);
}

struct sub_28BA08_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28BA08_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern char *sub_24EED8(char *);
extern char *sub_24EF38(unsigned int);
extern char *sub_250B58(char *);
extern void sub_252278(char *, char *, char *);

void sub_28BA08(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "default_follow_cam_pos");
    }
    struct sub_28BA08_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0xB9);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a HERO.",
                       "default_follow_cam_pos");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a HERO.",
                   "default_follow_cam_pos");
    }
    struct sub_28BA08_s1 *r3 = sub_276D48(&p0);
    char *r4 = sub_24EF38(r3->f_40);
    char *r5 = sub_24EED8(r4);
    if (r5 != 0) {
        char *r6 = sub_250B58(r4);
        sub_252278(r5, r4, r6);
    }
}

struct sub_28C3E8_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_28C3E8(unsigned int p0, float f0)
{
    struct sub_28C3E8_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x490);
            if (r1 != 0) {
                sub_460750(r0->f_40, f0);
            }
        }
    }
}

struct sub_28C488_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_28C488(unsigned int p0)
{
    struct sub_28C488_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x490);
            if (r1 != 0) {
                sub_461110(r0->f_40);
            }
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28C610_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28C610_s1 {
    char pad_0[0x40];
    struct sub_28C610_s3 *f_40;
};
struct sub_28C610_s3 {
    char pad_0[0x1C];
    unsigned char f_1c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_28C610(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid moby handle.", "hero");
    }
    struct sub_28C610_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 != 0) {
        unsigned char r2 = sub_24F208(r1->f_40, 0x416);
        if (r2 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "hero",
                       "HERO_HeroCharacter_CLASS");
        }
    } else {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "hero",
                   "HERO_HeroCharacter_CLASS");
    }
    struct sub_28C610_s1 *r3 = sub_276D48(&p0);
    if (r3 != 0) {
        struct sub_28C610_s3 *v0 = r3->f_40;
        return v0->f_1c;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28C6F0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28C6F0_s1 {
    char pad_0[0x40];
    struct sub_28C6F0_s3 *f_40;
};
struct sub_28C6F0_s3 {
    char pad_0[0x30];
    float f_30;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28C6F0(unsigned int p0, float f0)
{
    struct sub_28C6F0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x32D) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "simplemotion_set_speed",
                       "SimpleMotion_CLASS");
        }
        struct sub_28C6F0_s1 *r3 = sub_276D48(&p0);
        struct sub_28C6F0_s3 *v0 = r3->f_40;
        v0->f_30 = f0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28C8F0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28C8F0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28C8F0(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "has_lost_game");
    }
    struct sub_28C8F0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x437) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "has_lost_game",
                   "PromptTalkingSkull_CLASS");
    }
    struct sub_28C8F0_s1 *r4 = sub_276D48(&p0);
    sub_3BEA00(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28C9B8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28C9B8_s1 {
    char pad_0[0x40];
    struct sub_28C9B8_s3 *f_40;
};
struct sub_28C9B8_s3 {
    char pad_0[0x24A];
    unsigned char f_24a;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_28C9B8(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "has_lost_game");
    }
    struct sub_28C9B8_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x437) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "has_lost_game",
                   "PromptTalkingSkull_CLASS");
    }
    struct sub_28C9B8_s1 *r4 = sub_276D48(&p0);
    struct sub_28C9B8_s3 *v0 = r4->f_40;
    if (v0->f_24a != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28CA98_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28CA98_s1 {
    char pad_0[0x40];
    struct sub_28CA98_s3 *f_40;
};
struct sub_28CA98_s3 {
    char pad_0[0x642];
    unsigned char f_642;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_28CA98(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "ratchet_checked");
    }
    struct sub_28CA98_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x66A) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "ratchet_checked",
                   "NPCSkull_CLASS");
    }
    struct sub_28CA98_s1 *r4 = sub_276D48(&p0);
    struct sub_28CA98_s3 *v0 = r4->f_40;
    if (v0->f_642 != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28CB78_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28CB78_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28CB78(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "start_dance_game");
    }
    struct sub_28CB78_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x66A) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "start_dance_game",
                   "NPCSkull_CLASS");
    }
    struct sub_28CB78_s1 *r4 = sub_276D48(&p0);
    sub_2FE218(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28CC40_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28CC40_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28CC40(unsigned int p0, char *p1, float f0, float f1, char *p4)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "add_dance_move");
    }
    struct sub_28CC40_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x437) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "add_dance_move",
                   "PromptTalkingSkull_CLASS");
    }
    struct sub_28CC40_s1 *r4 = sub_276D48(&p0);
    sub_3BE988(r4->f_40, p1, f0, f1, p4);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28D760_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28D760_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28D760(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "switch_to_clank");
    }
    struct sub_28D760_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x44D) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "switch_to_clank",
                   "HERO_HeroClank_CLASS");
    }
    struct sub_28D760_s1 *r4 = sub_276D48(&p0);
    sub_2503E8(r4->f_40);
}

struct sub_28DD50_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28DD50_s1 {
    char pad_0[0x40];
    struct sub_28DD50_s3 *f_40;
};
struct sub_28DD50_s3 {
    char pad_0[0x20];
    unsigned int f_20;
};

extern struct sub_279578_s1 g_101E8190[];

int sub_28DD50(unsigned int p0)
{
    int z = 0;
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "switch_from_pirate");
    }
    struct sub_28DD50_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x4CE) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "switch_from_pirate",
                   "ClankIRIS_CLASS");
    }
    struct sub_28DD50_s1 *r4 = sub_276D48(&p0);
    struct sub_28DD50_s3 *v0 = r4->f_40;
    if (v0->f_20 == 3) {
        z = 1;
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28DE58_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28DE58_s1 {
    char pad_0[0x40];
    struct sub_28DE58_s3 *f_40;
};
struct sub_28DE58_s3 {
    char pad_0[0x1FB5];
    unsigned char f_1fb5;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28DE58(unsigned int p0, int p1)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "restrict_pirate_guise");
    }
    struct sub_28DE58_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x211) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "restrict_pirate_guise",
                   "HERO_Ratchet_CLASS");
    }
    struct sub_28DE58_s1 *r4 = sub_276D48(&p0);
    struct sub_28DE58_s3 *v0 = r4->f_40;
    v0->f_1fb5 = (p1 ^ 1);
}

struct sub_28E4D8_s0 {
    char pad_0[0x40];
    char *f_40;
};

int sub_28E4D8(unsigned int p0)
{
    struct sub_28E4D8_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x471);
            if (r1 == 0) {
                return 0;
            } else {
                unsigned char r2 = sub_3B5BD0(r0->f_40);
                return (unsigned char)r2;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_28E570_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28E570_s1 {
    char pad_0[0x40];
    struct sub_28E570_s3 *f_40;
};
struct sub_28E570_s3 {
    char pad_0[0x20];
    unsigned int f_20;
};

extern struct sub_279578_s1 g_101E8190[];

int sub_28E570(unsigned int p0)
{
    int z = 0;
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_spark_speed");
    }
    struct sub_28E570_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_spark_speed",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28E570_s1 *r4 = sub_276D48(&p0);
    struct sub_28E570_s3 *v0 = r4->f_40;
    if (v0->f_20 == 6) {
        z = 1;
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28E678_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28E678_s1 {
    char pad_0[0x40];
    struct sub_28E678_s3 *f_40;
};
struct sub_28E678_s3 {
    char pad_0[0x51DC];
    float f_51dc;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28E678(unsigned int p0, float f0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_spark_speed");
    }
    struct sub_28E678_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_spark_speed",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28E678_s1 *r4 = sub_276D48(&p0);
    struct sub_28E678_s3 *v0 = r4->f_40;
    v0->f_51dc = f0;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28E748_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28E748_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28E748(unsigned int p0, char *p1, char *p2, char *p3, char *p4)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4, "%s: Invalid moby handle.", "dc_set_tile");
    }
    struct sub_28E748_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_tile",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28E748_s1 *r4 = sub_276D48(&p0);
    sub_3B4F68(r4->f_40, p1, p2, p3, p4);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28E850_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28E850_s1 {
    char pad_0[0x40];
    struct sub_28E850_s3 *f_40;
};
struct sub_28E850_s3 {
    char pad_0[0x51C8];
    float f_51c8;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28E850(unsigned int p0, float f0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_ball_size");
    }
    struct sub_28E850_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_ball_size",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28E850_s1 *r4 = sub_276D48(&p0);
    struct sub_28E850_s3 *v0 = r4->f_40;
    v0->f_51c8 = f0;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28E920_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28E920_s1 {
    char pad_0[0x40];
    struct sub_28E920_s3 *f_40;
};
struct sub_28E920_s3 {
    char pad_0[0x51CC];
    float f_51cc;
    float f_51d0;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28E920(unsigned int p0, float f0, float f1)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_ball_speed");
    }
    struct sub_28E920_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_ball_speed",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28E920_s1 *r4 = sub_276D48(&p0);
    struct sub_28E920_s3 *v0 = r4->f_40;
    v0->f_51cc = f0;
    v0->f_51d0 = f1;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EA00_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28EA00_s1 {
    char pad_0[0x40];
    struct sub_28EA00_s3 *f_40;
};
struct sub_28EA00_s3 {
    char pad_0[0x51C0];
    unsigned int f_51c0;
    unsigned int f_51c4;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EA00(unsigned int p0, unsigned int p1, unsigned int p2)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_ball_start");
    }
    struct sub_28EA00_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_ball_start",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28EA00_s1 *r4 = sub_276D48(&p0);
    struct sub_28EA00_s3 *v0 = r4->f_40;
    v0->f_51c0 = p1;
    v0->f_51c4 = p2;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EAE0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_28EAE0_s1 {
    char pad_0[0x40];
    struct sub_28EAE0_s3 *f_40;
};
struct sub_28EAE0_s3 {
    char pad_0[0x51B8];
    unsigned int f_51b8;
    unsigned int f_51bc;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EAE0(unsigned int p0, unsigned int p1, unsigned int p2)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "dc_set_grid_size");
    }
    struct sub_28EAE0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x471) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "dc_set_grid_size",
                   "PromptDecryptor_CLASS");
    }
    struct sub_28EAE0_s1 *r4 = sub_276D48(&p0);
    struct sub_28EAE0_s3 *v0 = r4->f_40;
    v0->f_51b8 = p1;
    v0->f_51bc = p2;
    sub_3B5038(v0);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EBD0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28EBD0_s1 {
    char pad_0[0x40];
    struct sub_28EBD0_s3 *f_40;
};
struct sub_28EBD0_s3 {
    char pad_0[0xAC];
    float f_ac;
    char pad_b0[0x8];
    float f_b8;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EBD0(unsigned int p0, float f0, float f1)
{
    struct sub_28EBD0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x5BE) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cragmiteturret_setspeed",
                       "CragmiteTurret_CLASS");
        }
        struct sub_28EBD0_s1 *r3 = sub_276D48(&p0);
        struct sub_28EBD0_s3 *v0 = r3->f_40;
        v0->f_ac = (f0 * 0.017453292f);
        v0->f_b8 = (f1 * 0.017453292f);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EC90_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28EC90_s1 {
    char pad_0[0x40];
    struct sub_28EC90_s3 *f_40;
};
struct sub_28EC90_s3 {
    char pad_0[0xA4];
    float f_a4;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EC90(unsigned int p0, float f0)
{
    struct sub_28EC90_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x5BE) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cragmiteturret_setaggressive",
                       "CragmiteTurret_CLASS");
        }
        struct sub_28EC90_s1 *r3 = sub_276D48(&p0);
        struct sub_28EC90_s3 *v0 = r3->f_40;
        v0->f_a4 = f0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28ED30_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28ED30_s1 {
    char pad_0[0x40];
    struct sub_28ED30_s3 *f_40;
};
struct sub_28ED30_s3 {
    char pad_0[0xC3];
    unsigned char f_c3;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28ED30(unsigned int p0, unsigned char p1)
{
    struct sub_28ED30_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x5BE) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cragmiteturret_setaggressive",
                       "CragmiteTurret_CLASS");
        }
        struct sub_28ED30_s1 *r3 = sub_276D48(&p0);
        struct sub_28ED30_s3 *v0 = r3->f_40;
        v0->f_c3 = p1;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EDD0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};
struct sub_28EDD0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28EDD0_s1 {
    char pad_0[0x40];
    struct sub_28EDD0_s3 *f_40;
};
struct sub_28EDD0_s10 {
    unsigned char f_0;
    unsigned char f_1;
};
struct sub_28EDD0_s11 {
    char pad_0[0x1];
    unsigned char f_1;
};
struct sub_28EDD0_s12 {
    unsigned char f_0;
};
struct sub_28EDD0_s3 {
    char pad_0[0x14];
    struct sub_28EDD0_s6 *f_14;
};
struct sub_28EDD0_s4 {
    char pad_0[0x54];
    struct sub_28EDD0_s7 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_28EDD0_s5 {
    char pad_0[0x54];
    struct sub_28EDD0_s8 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_28EDD0_s6 {
    char pad_0[0x54];
    struct sub_28EDD0_s9 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_28EDD0_s7 {
    char pad_0[0x6C];
    struct sub_28EDD0_s10 *f_6c;
};
struct sub_28EDD0_s8 {
    char pad_0[0x6C];
    struct sub_28EDD0_s11 *f_6c;
};
struct sub_28EDD0_s9 {
    char pad_0[0x6C];
    struct sub_28EDD0_s12 *f_6c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EDD0(unsigned int p0)
{
    char l0[16];
    struct sub_28EDD0_l1 l1;
    struct sub_28EDD0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x5BE) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cragmiteturret_switchlights",
                       "CragmiteTurret_CLASS");
        }
        struct sub_28EDD0_s1 *r3 = sub_276D48(&p0);
        struct sub_28EDD0_s3 *v0 = r3->f_40;
        struct sub_28EDD0_s4 *v1 = v0->f_14;
        struct sub_28EDD0_s7 *v2 = v1->f_54;
        struct sub_28EDD0_s10 *v3 = v2->f_6c;
        if (((v1->f_118 >> v3->f_0) & 1) != 0) {
            v1->f_118 = (v1->f_118 & (~((unsigned long long)1 << v3->f_0)));
            struct sub_28EDD0_s5 *v4 = v0->f_14;
            struct sub_28EDD0_s8 *v5 = v4->f_54;
            struct sub_28EDD0_s11 *v6 = v5->f_6c;
            v4->f_118 = (v4->f_118 | ((unsigned long long)1 << v6->f_1));
        } else {
            v1->f_118 = (v1->f_118 & (~((unsigned long long)1 << v3->f_1)));
            struct sub_28EDD0_s6 *v7 = v0->f_14;
            struct sub_28EDD0_s9 *v8 = v7->f_54;
            struct sub_28EDD0_s12 *v9 = v8->f_6c;
            v7->f_118 = (v7->f_118 | ((unsigned long long)1 << v9->f_0));
        }
        sub_252E28(&l1, 0x17);
        l1.f_0 = v0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(l0, &l1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28EF30_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28EF30_s1 {
    char pad_0[0x40];
    struct sub_28EF30_s3 *f_40;
};
struct sub_28EF30_s3 {
    char pad_0[0x3C];
    unsigned int f_3c;
    char pad_40[0x82];
    unsigned char f_c2;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28EF30(unsigned int p0, unsigned long long p1)
{
    struct sub_28EF30_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x5BE) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "cragmiteturret_settarget",
                       "CragmiteTurret_CLASS");
        }
        if (!sub_276E28_valid(&p1)) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Invalid area handle.",
                       "cragmiteturret_settarget");
        }
        struct sub_28EF30_s1 *r4 = sub_276D48(&p0);
        struct sub_28EF30_s3 *v0 = r4->f_40;
        v0->f_3c = p0;
        v0->f_c2 = 3;
    }
}

struct sub_28F1D0_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_28F1D0(unsigned int p0)
{
    struct sub_28F1D0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x21F);
            if (r1 != 0) {
                sub_2E6C08(r0->f_40);
            }
        }
    }
}

struct sub_28F258_s1 {
    char pad_0[0x51];
    unsigned char f_51;
};

int sub_28F258(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    _Bool c0 = !(r0 != 0 && r0->object != 0) ||
               sub_24F208(r0->object, 0x2B0) == 0;
    if (c0)
        goto e0;
    {
        struct sub_28F258_s1 *v0 = r0->object;
        return v0->f_51;
    }
e0:
    return 0;
}

struct sub_28F2E8_s1 {
    char pad_0[0x9B];
    unsigned char f_9b;
};

int sub_28F2E8(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    _Bool c0 = !(r0 != 0 && r0->object != 0) ||
               sub_24F208(r0->object, 0x31D) == 0;
    if (c0)
        goto e0;
    {
        struct sub_28F2E8_s1 *v0 = r0->object;
        return v0->f_9b;
    }
e0:
    return 0;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28F5B0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28F5B0_s1 {
    char pad_0[0x40];
    struct sub_28F5B0_s3 *f_40;
};
struct sub_28F5B0_s3 {
    char pad_0[0xFC];
    struct sub_28F5B0_s4 *f_fc;
};
struct sub_28F5B0_s4 {
    char pad_0[0x30];
    float f_30;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28F5B0(unsigned int p0, float f0)
{
    struct sub_28F5B0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_setaccuracy",
                       "AllyBase_CLASS");
        }
        struct sub_28F5B0_s1 *r3 = sub_276D48(&p0);
        struct sub_28F5B0_s3 *v0 = r3->f_40;
        struct sub_28F5B0_s4 *v1 = v0->f_fc;
        v1->f_30 = f0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28F658_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28F658_s1 {
    char pad_0[0x40];
    struct sub_28F658_s3 *f_40;
};
struct sub_28F658_s3 {
    char pad_0[0xFC];
    struct sub_28F658_s4 *f_fc;
};
struct sub_28F658_s4 {
    char pad_0[0x4];
    float f_4;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28F658(unsigned int p0, float f0)
{
    struct sub_28F658_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_setdamageamount",
                       "AllyBase_CLASS");
        }
        struct sub_28F658_s1 *r3 = sub_276D48(&p0);
        struct sub_28F658_s3 *v0 = r3->f_40;
        struct sub_28F658_s4 *v1 = v0->f_fc;
        v1->f_4 = f0;
    }
}

struct sub_28F700_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28F700_s1 {
    char pad_0[0x40];
    struct sub_28F700_s4 *f_40;
};
struct sub_28F700_s4 {
    struct sub_28F700_s5 *f_0;
};
struct sub_28F700_s5 {
    char pad_0[0x4C];
    char *f_4c;
};

extern struct sub_279578_s1 g_101E8190[];
extern unsigned int g_10723ACC;
extern void sub_2518D8(char *, char *, char *);

void sub_28F700(unsigned int p0, unsigned int p1)
{
    struct sub_28F700_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (0 != r0->f_40) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_warp",
                       "AllyBase_CLASS");
        }
        if (p1 >= g_10723ACC) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Invalid volume handle.",
                       "ally_warp");
        }
        struct sub_28F700_s1 *r3 = sub_276D48(&p0);
        struct sub_28F700_s4 *v0 = r3->f_40;
        char *r4 = sub_276DE8(&p1);
        char *q0 = r4 + 0x30;
        sub_2518D8(v0, q0, r4);
        struct sub_28F700_s5 *v1 = v0->f_0;
        char *v2 = v1->f_4c;
        int r6 = ((int (*)(char *, int))v2)(v0, 1);
        sub_2500A8(v0, (int)r6, 1);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28F828_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28F828_s1 {
    char pad_0[0x40];
    struct sub_28F828_s3 *f_40;
};
struct sub_28F828_s3 {
    struct sub_28F828_s4 *f_0;
    char pad_4[0x390];
    unsigned char f_394;
};
struct sub_28F828_s4 {
    char pad_0[0x4C];
    char *f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28F828(unsigned int p0, unsigned char p1)
{
    struct sub_28F828_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_specialidle",
                       "AllyBase_CLASS");
        }
        struct sub_28F828_s1 *r3 = sub_276D48(&p0);
        struct sub_28F828_s3 *v0 = r3->f_40;
        if (v0->f_394 != 0) {
            struct sub_28F828_s4 *v1 = v0->f_0;
            char *v2 = v1->f_4c;
            int r4 = ((int (*)(char *, int))v2)(v0, 0xE);
            sub_2500A8(v0, (int)r4, 1);
            v0->f_394 = p1;
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_28FB00_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_28FB00_s1 {
    char pad_0[0x40];
    struct sub_28FB00_s3 *f_40;
};
struct sub_28FB00_s3 {
    struct sub_28FB00_s4 *f_0;
    char pad_4[0x390];
    unsigned char f_394;
};
struct sub_28FB00_s4 {
    char pad_0[0x4C];
    char *f_4c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_28FB00(unsigned int p0, unsigned char p1)
{
    struct sub_28FB00_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_hackconsole",
                       "AllyBase_CLASS");
        }
        struct sub_28FB00_s1 *r3 = sub_276D48(&p0);
        struct sub_28FB00_s3 *v0 = r3->f_40;
        if (v0->f_394 != 0) {
            struct sub_28FB00_s4 *v1 = v0->f_0;
            char *v2 = v1->f_4c;
            int r4 = ((int (*)(char *, int))v2)(v0, 0xC);
            sub_2500A8(v0, (int)r4, 1);
            v0->f_394 = p1;
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_290410_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_290410_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290410_s2 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_290410(unsigned int p0)
{
    struct sub_290410_s1 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_clearfirepoints",
                       "AllyBase_CLASS");
        }
        struct sub_290410_s2 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        struct sub_290410_s0 *q0 = (struct sub_290410_s0 *)(v0 + 0x90);
        q0->f_0 = -1;
        q0->f_4 = -1;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2904B8_p1 {
    unsigned int f_0;
    char pad_4[4];
};
struct sub_2904B8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2904B8_s1 {
    char pad_0[0x40];
    struct sub_2904B8_s3 *f_40;
};
struct sub_2904B8_s3 {
    char pad_0[0x90];
    unsigned int f_90;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2904B8(unsigned int p0, struct sub_2904B8_p1 p1)
{
    struct sub_2904B8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_setfirepoints",
                       "AllyBase_CLASS");
        }
        if (!sub_276E28_valid(&p1)) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Invalid area handle.",
                       "ally_setfirepoints");
        }
        struct sub_2904B8_s1 *r4 = sub_276D48(&p0);
        struct sub_2904B8_s3 *v0 = r4->f_40;
        v0->f_90 = p1.f_0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_290770_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290770_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_290770(unsigned int p0)
{
    struct sub_290770_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_cleartargets",
                       "AllyBase_CLASS");
        }
        struct sub_290770_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        char *q0 = v0 + 0x70;
        sub_251AF8(q0);
    }
}

struct sub_290810_p1 {
    unsigned int f_0;
    char pad_4[4];
};

struct sub_290810_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290810_s1 {
    char pad_0[0x40];
    char *f_40;
};

extern struct sub_279578_s1 g_101E8190[];
extern void sub_24FC58(char *, int);

void sub_290810(unsigned int p0, struct sub_290810_p1 p1)
{
    struct sub_290810_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_removetarget",
                       "AllyBase_CLASS");
        }
        unsigned char r3 = sub_278878(&p1);
        if (r3 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Invalid pod handle.",
                       "ally_removetarget");
        }
        struct sub_290810_s1 *r4 = sub_276D48(&p0);
        char *v0 = r4->f_40;
        char *q0 = v0 + 0x70;
        sub_24FC58(q0, (int)p1.f_0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_290A18_p1 {
    unsigned int f_0;
    char pad_4[4];
};
struct sub_290A18_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290A18_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_290A18(unsigned int p0, struct sub_290A18_p1 p1)
{
    struct sub_290A18_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_addtarget",
                       "AllyBase_CLASS");
        }
        unsigned char r3 = sub_278878(&p1);
        if (r3 == 0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Invalid pod handle.",
                       "ally_addtarget");
        }
        struct sub_290A18_s1 *r4 = sub_276D48(&p0);
        char *v0 = r4->f_40;
        char *q0 = v0 + 0x70;
        sub_2510E8(q0, (int)p1.f_0);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_290D58_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290D58_s1 {
    char pad_0[0x40];
    struct sub_290D58_s3 *f_40;
};
struct sub_290D58_s3 {
    char pad_0[0x38C];
    unsigned int f_38c;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_290D58(unsigned int p0, unsigned int p1)
{
    struct sub_290D58_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_setattitude",
                       "AllyBase_CLASS");
        }
        if (p1 > 1) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Number is out of valid range (%d-%d).",
                       "ally_setattitude",
                       0,
                       1);
        }
        struct sub_290D58_s1 *r4 = sub_276D48(&p0);
        struct sub_290D58_s3 *v0 = r4->f_40;
        v0->f_38c = p1;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_290E20_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290E20_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

char *sub_290E20(unsigned int p0)
{
    struct sub_290E20_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x461) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "ally_setattitude",
                       "AllyBase_CLASS");
        }
        struct sub_290E20_s1 *r3 = sub_276D48(&p0);
        char *r4 = sub_2530C8(r3->f_40);
        return r4;
    } else {
        return 0;
    }
}

struct sub_290EC8_s0 {
    char pad_0[0x40];
    char *f_40;
};

int sub_290EC8(unsigned int p0)
{
    struct sub_290EC8_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x547);
            if (r1 == 0) {
                return 0;
            } else {
                unsigned char r2 = sub_45A460(r0->f_40);
                return (unsigned char)r2;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_290F60_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_290F60_s1 {
    char pad_0[0x40];
    char *f_40;
};

void sub_290F60(unsigned int p0)
{
    struct sub_290F60_s0 *r0 = sub_276D48_get(&p0);
    if (r0 != 0 && r0->f_40 != 0) {
        unsigned char r1 = sub_24F208(r0->f_40, 0x547);
        if (r1 != 0) {
            struct sub_290F60_s1 *r2 = sub_276D48_get(&p0);
            if (r2->f_40 != 0) {
                sub_45A490(r2->f_40);
            }
        }
    }
}

struct sub_291000_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_291000(unsigned int p0)
{
    struct sub_291000_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x547);
            if (r1 != 0) {
                if (r0->f_40 != 0) {
                    sub_45A480(r0->f_40);
                }
            }
        }
    }
}

struct sub_291080_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_291080(unsigned int p0)
{
    struct sub_291080_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x538);
            if (r1 != 0) {
                if (r0->f_40 != 0) {
                    sub_459DE0(r0->f_40);
                }
            }
        }
    }
}

struct sub_291100_s0 {
    char pad_0[0x40];
    char *f_40;
};

void sub_291100(unsigned int p0)
{
    struct sub_291100_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (r0->f_40 != 0) {
            unsigned char r1 = sub_24F208(r0->f_40, 0x538);
            if (r1 != 0) {
                if (r0->f_40 != 0) {
                    sub_459DD0(r0->f_40);
                }
            }
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_291180_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_291180_s1 {
    char pad_0[0x40];
    char *f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_291180(unsigned int p0)
{
    struct sub_291180_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x2E5) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "shingle_pirate_jump_to_ceiling",
                       "EnemyShinglePirate_CLASS");
        }
        struct sub_291180_s1 *r3 = sub_276D48(&p0);
        if (r3->f_40 != 0) {
            sub_251A08(r3->f_40);
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_291898_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_291898_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_291898_s2 {
    char pad_0[0x58];
    float f_58;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_291898(unsigned int p0, float f0)
{
    struct sub_291898_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x309) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "walker_setambient",
                       "EnemyTachyonWalker_CLASS");
        }
        struct sub_291898_s1 *r3 = sub_276D48(&p0);
        char *v0 = r3->f_40;
        sub_24FBA8(v0, 0x4A4, 1);
        char *q0 = v0 + 0x54;
        struct sub_291898_s2 *r5 = sub_24F318(q0);
        int r6 = sub_251CB8(r5);
        if (r6 == 0x4A4) {
            r5->f_58 = f0;
        }
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_291EA0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_291EA0_s1 {
    char pad_0[0x40];
    struct sub_291EA0_s3 *f_40;
};
struct sub_291EA0_s3 {
    char pad_0[0x640];
    unsigned int f_640;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_291EA0(unsigned int p0)
{
    struct sub_291EA0_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x452) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "baseturret_close",
                       "EnemyBaseTurret_CLASS");
        }
        struct sub_291EA0_s1 *r3 = sub_276D48(&p0);
        struct sub_291EA0_s3 *v0 = r3->f_40;
        v0->f_640 = 2;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_291F38_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_291F38_s1 {
    char pad_0[0x40];
    struct sub_291F38_s3 *f_40;
};
struct sub_291F38_s3 {
    char pad_0[0x640];
    unsigned int f_640;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_291F38(unsigned int p0)
{
    struct sub_291F38_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x452) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "baseturret_open",
                       "EnemyBaseTurret_CLASS");
        }
        struct sub_291F38_s1 *r3 = sub_276D48(&p0);
        struct sub_291F38_s3 *v0 = r3->f_40;
        v0->f_640 = 1;
    }
}

struct sub_292280_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_292280_s1 {
    char pad_0[0x40];
    struct sub_292280_s2 *f_40;
};
struct sub_292280_s2 {
    char pad_0[0x4F4];
    unsigned int f_4f4;
};

void sub_292280(unsigned int p0, unsigned int p1)
{
    struct sub_292280_s0 *r0 = sub_276D48_get(&p0);
    _Bool c0 =
        sub_276D48_valid(&p0) && r0->f_40 != 0
                && sub_24F208(r0->f_40, 0xE9) != 0;
    if (c0) {
        struct sub_292280_s1 *r2 = sub_276D48_get(&p0);
        struct sub_292280_s2 *v0 = r2->f_40;
        if (v0 != 0) {
            v0->f_4f4 = p1;
        }
    }
}

extern struct sub_276D48_s0 g_1064FC80[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2925A0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};
struct sub_2925A0_table {
    struct sub_2925A0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_2925A0_p0 {
    char pad_0[2];
    unsigned short f_2;
    char pad_4[4];
};
struct sub_2925A0_s0 {
    char pad_0[0x10];
    unsigned int f_10;
    char pad_14[0xC];
    float f_20;
    float f_24;
};
struct sub_2925A0_s2 {
    char pad_0[0x40];
    struct sub_2925A0_s3 *f_40;
};
struct sub_2925A0_s3 {
    char pad_0[0x14];
    struct sub_2925A0_s4 *f_14;
};
struct sub_2925A0_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

static inline char *sub_2925A0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_2925A0_item *item;

    if (i > ((struct sub_2925A0_table *)g_1064FC80)->f_10) {
        return 0;
    }
    item = ((struct sub_2925A0_table *)g_1064FC80)->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_2925A0(struct sub_2925A0_p0 p0)
{
    unsigned int l0;
    unsigned char r0 = sub_278878(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid pod handle.",
                   "enemy_sendmsg_jump");
    }
    char *r1 = sub_2509D8(p0.f_2, &l0);
    if (r1 != 0) {
        int x27 = 0;
        do {
            struct sub_2925A0_s2 *v0 =
                sub_2925A0_find(*(const unsigned int *)(((x27 << 2) + l0)));
            _Bool c0 =
                v0 != 0 && v0->f_40 != 0 && sub_24F208(v0->f_40, 0xE9) != 0;
            if (c0) {
                struct sub_2925A0_s0 *r4 = sub_251848(0x2DB);
                r4->f_20 = 5.0f;
                r4->f_24 = 12.0f;
                r4->f_10 = 1;
                struct sub_2925A0_s3 *v1 = v0->f_40;
                char *q0 = (char *)v1 + 0x8;
                struct sub_2925A0_s4 *v2 = v1->f_14;
                v2->f_68 = (v2->f_68 | 0x4000000);
                sub_24F658(q0, r4);
            }
            x27++;
        } while (r1 != x27);
    }
}

struct sub_292730_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_292730_s1 {
    char pad_0[0x10];
    unsigned int f_10;
    char pad_14[0xC];
    float f_20;
    float f_24;
};
struct sub_292730_s2 {
    char pad_0[0x40];
    struct sub_292730_s3 *f_40;
};
struct sub_292730_s3 {
    char pad_0[0x14];
    struct sub_292730_s4 *f_14;
};
struct sub_292730_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_292730(unsigned int p0)
{
    struct sub_292730_s0 *r0 = sub_276D48_get(&p0);
    _Bool c0 =
        sub_276D48_valid(&p0) && r0->f_40 != 0
                && sub_24F208(r0->f_40, 0xE9) != 0;
    if (c0) {
        struct sub_292730_s1 *r2 = sub_251848(0x2DB);
        r2->f_10 = 1;
        r2->f_20 = 5.0f;
        r2->f_24 = 12.0f;
        struct sub_292730_s2 *r3 = sub_276D48_get(&p0);
        struct sub_292730_s3 *v0 = r3->f_40;
        char *q0 = (char *)v0 + 0x8;
        struct sub_292730_s4 *v1 = v0->f_14;
        v1->f_68 = (v1->f_68 | 0x4000000);
        sub_24F658(q0, r2);
    }
}

struct sub_292808_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_292808_s1 {
    char pad_0[0x40];
    struct sub_292808_s2 *f_40;
};
struct sub_292808_s2 {
    char pad_0[0xB4];
    unsigned int f_b4;
};

void sub_292808(unsigned int p0, int p1)
{
    struct sub_292808_s0 *r0 = sub_276D48_get(&p0);
    _Bool c0 =
        sub_276D48_valid(&p0) && r0->f_40 != 0
                && sub_24F208(r0->f_40, 0xE9) != 0;
    if (c0) {
        struct sub_292808_s1 *r2 = sub_276D48_get(&p0);
        struct sub_292808_s2 *v0 = r2->f_40;
        v0->f_b4 = (v0->f_b4 & (~p1));
    }
}

struct sub_2928A0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2928A0_s1 {
    char pad_0[0x40];
    struct sub_2928A0_s2 *f_40;
};
struct sub_2928A0_s2 {
    char pad_0[0xB4];
    unsigned int f_b4;
};

void sub_2928A0(unsigned int p0, int p1)
{
    struct sub_2928A0_s0 *r0 = sub_276D48_get(&p0);
    _Bool c0 =
        sub_276D48_valid(&p0) && r0->f_40 != 0
                && sub_24F208(r0->f_40, 0xE9) != 0;
    if (c0) {
        struct sub_2928A0_s1 *r2 = sub_276D48_get(&p0);
        struct sub_2928A0_s2 *v0 = r2->f_40;
        unsigned int t0 = p1;
        t0 |= v0->f_b4;
        v0->f_b4 = t0;
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_292938_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_292938_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_292938(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "tachyon_is_speaking");
    }
    struct sub_292938_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x5EE) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "tachyon_is_speaking",
                   "MonitorTachyon_CLASS");
    }
    struct sub_292938_s1 *r4 = sub_276D48(&p0);
    unsigned char r5 = sub_454920(r4->f_40);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_292B30_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_292B30_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_292B30(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "npc_is_speaking");
    }
    struct sub_292B30_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x27B) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not an NPC.",
                   "npc_is_speaking");
    }
    struct sub_292B30_s1 *r4 = sub_276D48(&p0);
    unsigned char r5 = sub_2FB850(r4->f_40);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_292BF8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_292BF8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_292BF8(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "npc_show_responses");
    }
    struct sub_292BF8_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x27B) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not an NPC.",
                   "npc_show_responses");
    }
    struct sub_292BF8_s1 *r4 = sub_276D48(&p0);
    sub_2FB828(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_292CC0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_292CC0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

unsigned char sub_292CC0(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "npc_is_speaking");
    }
    struct sub_292CC0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x27B) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not an NPC.",
                   "npc_is_speaking");
    }
    struct sub_292CC0_s1 *r4 = sub_276D48(&p0);
    unsigned char r5 = sub_2FB878(r4->f_40);
    return r5;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_292ED0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_292ED0_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_292ED0(unsigned int p0)
{
    char *r0 = sub_276D48_get(&p0);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "detonator_start");
    }
    struct sub_292ED0_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x67F) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a %s.",
                   "detonator_start",
                   "ArenaDetonator_CLASS");
    }
    struct sub_292ED0_s1 *r4 = sub_276D48(&p0);
    sub_3A0518(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_293230_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_293230_s1 {
    char pad_0[0x40];
    struct sub_293230_s3 *f_40;
};
struct sub_293230_s3 {
    char pad_0[0xA8];
    unsigned int f_a8;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

int sub_293230(unsigned int p0)
{
    unsigned char z = 0;
    struct sub_293230_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x524) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "captainslag_getstate",
                       "BossCaptainSlag_CLASS");
        }
        struct sub_293230_s1 *r3 = sub_276D48(&p0);
        struct sub_293230_s3 *v0 = r3->f_40;
        if (v0->f_a8 == 0xD) {
            z = 1;
        }
    }
    return z;
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_2932F8_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_2932F8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_2932F8(unsigned int p0)
{
    struct sub_2932F8_s0 *r0 = sub_276D48(&p0);
    if (sub_276D48_valid(&p0)) {
        _Bool t0 = 0;
        if (r0->f_40 != 0) {
            t0 = sub_24F208(r0->f_40, 0x524) != 0;
        }
        if (!t0) {
            sub_24F9D8(g_101E8190->f_4,
                       "%s: Moby is not a %s.",
                       "captainslag_wakeup",
                       "BossCaptainSlag_CLASS");
        }
        struct sub_2932F8_s1 *r3 = sub_276D48(&p0);
        sub_252BB8(r3->f_40);
    }
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_293838_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_293838_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];

void sub_293838(unsigned int p0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "kboss_stop_sidewinders");
    }
    struct sub_293838_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x73) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_stop_sidewinders");
    }
    struct sub_293838_s1 *r4 = sub_276D48(&p0);
    sub_251A88(r4->f_40);
}

extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
extern struct sub_279578_s1 g_101E8190[];
struct sub_293900_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_293900_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
extern struct sub_279578_s1 g_101E8190[];

void sub_293900(unsigned int p0, float f0)
{
    if (!sub_276D48_valid(&p0)) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid moby handle.",
                   "kboss_start_sidewinders");
    }
    struct sub_293900_s0 *r1 = sub_276D48_get(&p0);
    if (r1->f_40 == 0 || sub_24F208(r1->f_40, 0x73) == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Moby is not a KERCHUU BOSS.",
                   "kboss_start_sidewinders");
    }
    struct sub_293900_s1 *r4 = sub_276D48(&p0);
    sub_24FC78(r4->f_40, f0);
}
