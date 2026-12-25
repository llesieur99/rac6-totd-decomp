# European build, FPU-assisted bodies (`BCES00052`)

**63 byte-exact functions** (**37,424 bytes**, 63 source files and 5 headers) that reach the retail bytes of `BCES00052` v01.00 only with inline assembly.

These are **not pure C evidence** (AGENTS.md rule 8). They earn no C credit and are not part of the counts of [the European C sources](../README.md).

The assembly is confined to [FPU.h](FPU.h): one scalar floating-point instruction per function (`fsqrt`, `fsel`, `fsub`, `fneg`, `fabs`). No other instruction is written by hand and no register is bound. What header the original used is not known.

## Verification

```sh
python3 tools/verify_bodies.py --cell work/compiler/cell \
    --disc work/eu/EBOOT.elf --disc-only --src src/eu/fpu
```

Shared headers are the ones of [`../text`](../text). Names, types and helper boundaries are provisional.

## Functions

| Address | Extent | Bytes | Symbol / Name | File |
|---|---|---:|---|---|
| `0x000153F8` | `0x000153F8 .. 0x00015610` | 536 | `sub_153F8` | [sub_153F8.c](sub_153F8.c) |
| `0x00016020` | `0x00016020 .. 0x00016128` | 264 | `sub_16020` | [sub_16020.c](sub_16020.c) |
| `0x00017280` | `0x00017280 .. 0x000174A0` | 544 | `sub_17280` | [sub_17280.c](sub_17280.c) |
| `0x00017578` | `0x00017578 .. 0x000176D4` | 348 | `sub_17578` | [sub_17578.c](sub_17578.c) |
| `0x0001A680` | `0x0001A680 .. 0x0001AA10` | 912 | `sub_1A680` | [sub_1A680.c](sub_1A680.c) |
| `0x0001CBB8` | `0x0001CBB8 .. 0x0001CD18` | 352 | `sub_1CBB8` | [sub_1CBB8.c](sub_1CBB8.c) |
| `0x0001CD18` | `0x0001CD18 .. 0x0001D240` | 1320 | `sub_1CD18` | [sub_1CD18.c](sub_1CD18.c) |
| `0x0001DB48` | `0x0001DB48 .. 0x0001DBC8` | 128 | `sub_1DB48` | [sub_1DB48.c](sub_1DB48.c) |
| `0x0001E440` | `0x0001E440 .. 0x0001E938` | 1272 | `sub_1E440` | [sub_1E440.cpp](sub_1E440.cpp) |
| `0x0001E938` | `0x0001E938 .. 0x0001EA88` | 336 | `sub_1E938` | [sub_1E938.c](sub_1E938.c) |
| `0x00024E90` | `0x00024E90 .. 0x00024ED8` | 72 | `sub_24E90` | [sub_24E90.c](sub_24E90.c) |
| `0x00026730` | `0x00026730 .. 0x000267D0` | 160 | `sub_26730` | [sub_26730.c](sub_26730.c) |
| `0x00027678` | `0x00027678 .. 0x000276A0` | 40 | `sub_27678` | [sub_27678.c](sub_27678.c) |
| `0x000276A0` | `0x000276A0 .. 0x000276E8` | 72 | `sub_276A0` | [sub_276A0.c](sub_276A0.c) |
| `0x000276E8` | `0x000276E8 .. 0x00027730` | 72 | `sub_276E8` | [sub_276E8.c](sub_276E8.c) |
| `0x00041D38` | `0x00041D38 .. 0x00042098` | 864 | `sub_41D38` | [sub_41D38.cpp](sub_41D38.cpp) |
| `0x000444A8` | `0x000444A8 .. 0x000445A0` | 248 | `sub_444A8` | [sub_444A8.cpp](sub_444A8.cpp) |
| `0x0004EBC8` | `0x0004EBC8 .. 0x0004EEE8` | 800 | `sub_4EBC8` | [sub_4EBC8.c](sub_4EBC8.c) |
| `0x000C09B8` | `0x000C09B8 .. 0x000C0CC0` | 776 | `sub_C09B8` | [sub_C09B8.cpp](sub_C09B8.cpp) |
| `0x000C2A28` | `0x000C2A28 .. 0x000C2D2C` | 772 | `sub_C2A28` | [sub_C2A28.cpp](sub_C2A28.cpp) |
| `0x000C37D0` | `0x000C37D0 .. 0x000C3A08` | 568 | `sub_C37D0` | [sub_C37D0.c](sub_C37D0.c) |
| `0x000C3A08` | `0x000C3A08 .. 0x000C3C2C` | 548 | `sub_C3A08` | [sub_C3A08.cpp](sub_C3A08.cpp) |
| `0x000C41B8` | `0x000C41B8 .. 0x000C44A8` | 752 | `sub_C41B8` | [sub_C41B8.cpp](sub_C41B8.cpp) |
| `0x000C45E8` | `0x000C45E8 .. 0x000C4674` | 140 | `sub_C45E8` | [sub_C45E8.cpp](sub_C45E8.cpp) |
| `0x000C7890` | `0x000C7890 .. 0x000C7A70` | 480 | `sub_C7890` | [sub_C7890.cpp](sub_C7890.cpp) |
| `0x000C7C60` | `0x000C7C60 .. 0x000C8050` | 1008 | `sub_C7C60` | [sub_C7C60.cpp](sub_C7C60.cpp) |
| `0x000C8050` | `0x000C8050 .. 0x000C80F4` | 164 | `sub_C8050` | [sub_C8050.cpp](sub_C8050.cpp) |
| `0x000C8BE8` | `0x000C8BE8 .. 0x000C8DFC` | 532 | `sub_C8BE8` | [sub_C8BE8.cpp](sub_C8BE8.cpp) |
| `0x000C9C30` | `0x000C9C30 .. 0x000C9D78` | 328 | `sub_C9C30` | [sub_C9C30.cpp](sub_C9C30.cpp) |
| `0x000C9E50` | `0x000C9E50 .. 0x000C9F78` | 296 | `sub_C9E50` | [sub_C9E50.cpp](sub_C9E50.cpp) |
| `0x000CA718` | `0x000CA718 .. 0x000CAAE0` | 968 | `sub_CA718` | [sub_CA718.cpp](sub_CA718.cpp) |
| `0x000CAC10` | `0x000CAC10 .. 0x000CACE8` | 216 | `sub_CAC10` | [sub_CAC10.cpp](sub_CAC10.cpp) |
| `0x000CC1C8` | `0x000CC1C8 .. 0x000CC3C8` | 512 | `sub_CC1C8` | [sub_CC1C8.cpp](sub_CC1C8.cpp) |
| `0x000CCBC8` | `0x000CCBC8 .. 0x000CCDE0` | 536 | `sub_CCBC8` | [sub_CCBC8.c](sub_CCBC8.c) |
| `0x000CDC88` | `0x000CDC88 .. 0x000CE5B4` | 2348 | `sub_CDC88` | [sub_CDC88.cpp](sub_CDC88.cpp) |
| `0x000CE650` | `0x000CE650 .. 0x000CEF20` | 2256 | `sub_CE650` | [sub_CE650.cpp](sub_CE650.cpp) |
| `0x000CF158` | `0x000CF158 .. 0x000CF184` | 44 | `sub_CF158` | [sub_CF158.c](sub_CF158.c) |
| `0x000CF1B0` | `0x000CF1B0 .. 0x000CF438` | 648 | `sub_CF1B0` | [sub_CF1B0.c](sub_CF1B0.c) |
| `0x000CF618` | `0x000CF618 .. 0x000CF710` | 248 | `sub_CF618` | [sub_CF618.c](sub_CF618.c) |
| `0x000CF710` | `0x000CF710 .. 0x000CF980` | 624 | `sub_CF710` | [sub_CF710.c](sub_CF710.c) |
| `0x000CF9A0` | `0x000CF9A0 .. 0x000CFA78` | 216 | `sub_CF9A0` | [sub_CF9A0.c](sub_CF9A0.c) |
| `0x000D0B78` | `0x000D0B78 .. 0x000D0E38` | 704 | `sub_D0B78` | [sub_D0B78.c](sub_D0B78.c) |
| `0x000D1A48` | `0x000D1A48 .. 0x000D1BAC` | 356 | `sub_D1A48` | [sub_D1A48.c](sub_D1A48.c) |
| `0x000D1FA8` | `0x000D1FA8 .. 0x000D2080` | 216 | `sub_D1FA8` | [sub_D1FA8.c](sub_D1FA8.c) |
| `0x000D2818` | `0x000D2818 .. 0x000D2ABC` | 676 | `sub_D2818` | [sub_D2818.cpp](sub_D2818.cpp) |
| `0x000D3A88` | `0x000D3A88 .. 0x000D3CB0` | 552 | `sub_D3A88` | [sub_D3A88.cpp](sub_D3A88.cpp) |
| `0x000D5050` | `0x000D5050 .. 0x000D519C` | 332 | `sub_D5050` | [sub_D5050.c](sub_D5050.c) |
| `0x000D6B38` | `0x000D6B38 .. 0x000D6E80` | 840 | `sub_D6B38` | [sub_D6B38.c](sub_D6B38.c) |
| `0x000DA988` | `0x000DA988 .. 0x000DADB0` | 1064 | `sub_DA988` | [sub_DA988.cpp](sub_DA988.cpp) |
| `0x000DCB10` | `0x000DCB10 .. 0x000DCD28` | 536 | `sub_DCB10` | [sub_DCB10.c](sub_DCB10.c) |
| `0x000DF6D0` | `0x000DF6D0 .. 0x000DF7A8` | 216 | `sub_DF6D0` | [sub_DF6D0.c](sub_DF6D0.c) |
| `0x000EA788` | `0x000EA788 .. 0x000EAA18` | 656 | `sub_EA788` | [sub_EA788.c](sub_EA788.c) |
| `0x000EBFD0` | `0x000EBFD0 .. 0x000EC1B8` | 488 | `sub_EBFD0` | [sub_EBFD0.c](sub_EBFD0.c) |
| `0x000EDFA8` | `0x000EDFA8 .. 0x000EE150` | 424 | `sub_EDFA8` | [sub_EDFA8.c](sub_EDFA8.c) |
| `0x000EE150` | `0x000EE150 .. 0x000EE3C8` | 632 | `sub_EE150` | [sub_EE150.c](sub_EE150.c) |
| `0x000EE8F0` | `0x000EE8F0 .. 0x000EEBB8` | 712 | `sub_EE8F0` | [sub_EE8F0.c](sub_EE8F0.c) |
| `0x000EEEB0` | `0x000EEEB0 .. 0x000EF2B8` | 1032 | `sub_EEEB0` | [sub_EEEB0.c](sub_EEEB0.c) |
| `0x000F19D8` | `0x000F19D8 .. 0x000F1BD0` | 504 | `sub_F19D8` | [sub_F19D8.c](sub_F19D8.c) |
| `0x000F3070` | `0x000F3070 .. 0x000F3308` | 664 | `sub_F3070` | [sub_F3070.c](sub_F3070.c) |
| `0x000F7588` | `0x000F7588 .. 0x000F7A58` | 1232 | `sub_F7588` | [sub_F7588.cpp](sub_F7588.cpp) |
| `0x000FB4E8` | `0x000FB4E8 .. 0x000FB6B4` | 460 | `sub_FB4E8` | [sub_FB4E8.c](sub_FB4E8.c) |
| `0x000FC3B0` | `0x000FC3B0 .. 0x000FC540` | 400 | `sub_FC3B0` | [sub_FC3B0.c](sub_FC3B0.c) |
| `0x000FEBC8` | `0x000FEBC8 .. 0x000FF148` | 1408 | `sub_FEBC8` | [sub_FEBC8.cpp](sub_FEBC8.cpp) |
