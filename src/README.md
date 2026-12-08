# src

The accepted authored C/C++ definitions, one per function.

A function reaches this directory after the body gate and the placement
gate pass, and it carries the proof of its own claim: the target, the
address, the extent, the compiler, the flags, the exact commands that
reproduce the comparison, and what is still a hypothesis.
[`tools/verify_bodies.py`](../tools/verify_bodies.py) runs every claim
again, on each build it names (see [docs/GATES.md](../docs/GATES.md)).

| File | Function | Disc (the target) | Package | Bytes | Result |
|---|---|---|---|---|---|
| [`text/module_init.c`](text/module_init.c) | the engine's initialisation | `0x10210` | `0x10210` | 44 | **byte-exact on both** |
| [`text/float_to_short_6f0250.c`](text/float_to_short_6f0250.c) | a floating point conversion | `0x6CB290` | `0x6F0250` | 80 | **byte-exact on both** |
| [`text/sub_7049B4.c`](text/sub_7049B4.c) | a wrapper | `0x6D9344` | `0x7049B4` | 36 | **byte-exact on both** |
| [`text/sub_7049D8.c`](text/sub_7049D8.c) | a wrapper | `0x6D9368` | `0x7049D8` | 36 | **byte-exact on both** |
| [`text/sub_7049FC.c`](text/sub_7049FC.c) | a wrapper | `0x6D938C` | `0x7049FC` | 36 | **byte-exact on both** |
| [`text/sub_709AB8.c`](text/sub_709AB8.c) | a wrapper | `0x6DE448` | `0x709AB8` | 36 | **byte-exact on both** |
| [`text/sub_70BAD4.c`](text/sub_70BAD4.c) | a wrapper | `0x6E0464` | `0x70BAD4` | 36 | **byte-exact on both** |
| [`text/sub_70BAF8.c`](text/sub_70BAF8.c) | a wrapper | `0x6E0488` | `0x70BAF8` | 36 | **byte-exact on both** |
| [`text/sub_70BB1C.c`](text/sub_70BB1C.c) | a wrapper | `0x6E04AC` | `0x70BB1C` | 36 | **byte-exact on both** |
| [`text/sub_70BF74.c`](text/sub_70BF74.c) | a wrapper | `0x6E0904` | `0x70BF74` | 36 | **byte-exact on both** |
| [`text/sub_735B40.c`](text/sub_735B40.c) | a wrapper | `0x70A4D0` | `0x735B40` | 36 | **byte-exact on both** |
| [`text/sub_735BC0.c`](text/sub_735BC0.c) | a wrapper | `0x70A550` | `0x735BC0` | 36 | **byte-exact on both** |
| [`text/sub_770698.c`](text/sub_770698.c) | a wrapper | `0x74525C` | `0x770698` | 36 | **byte-exact on both** |
| [`text/sub_7706BC.c`](text/sub_7706BC.c) | a wrapper | `0x745280` | `0x7706BC` | 36 | **byte-exact on both** |
| [`text/sub_7706E0.c`](text/sub_7706E0.c) | a wrapper | `0x7452A4` | `0x7706E0` | 36 | **byte-exact on both** |
| [`text/sub_770704.c`](text/sub_770704.c) | a wrapper | `0x7452C8` | `0x770704` | 36 | **byte-exact on both** |
| [`text/sub_7734D8.c`](text/sub_7734D8.c) | a wrapper | `0x74809C` | `0x7734D8` | 36 | **byte-exact on both** |
| [`text/sub_7734FC.c`](text/sub_7734FC.c) | a wrapper | `0x7480C0` | `0x7734FC` | 36 | **byte-exact on both** |
| [`text/sub_773520.c`](text/sub_773520.c) | a wrapper | `0x7480E4` | `0x773520` | 36 | **byte-exact on both** |
| [`text/sub_773544.c`](text/sub_773544.c) | a wrapper | `0x748108` | `0x773544` | 36 | **byte-exact on both** |
| [`text/sub_787570.c`](text/sub_787570.c) | a wrapper | `0x75C134` | `0x787570` | 36 | **byte-exact on both** |
| [`text/sub_787594.c`](text/sub_787594.c) | a wrapper | `0x75C158` | `0x787594` | 36 | **byte-exact on both** |
| [`text/sub_7875B8.c`](text/sub_7875B8.c) | a wrapper | `0x75C17C` | `0x7875B8` | 36 | **byte-exact on both** |
| [`text/sub_7875DC.c`](text/sub_7875DC.c) | a wrapper | `0x75C1A0` | `0x7875DC` | 36 | **byte-exact on both** |
| [`text/sub_787600.c`](text/sub_787600.c) | a wrapper | `0x75C1C4` | `0x787600` | 36 | **byte-exact on both** |
| [`text/sub_787624.c`](text/sub_787624.c) | a wrapper | `0x75C1E8` | `0x787624` | 36 | **byte-exact on both** |
| [`text/sub_787648.c`](text/sub_787648.c) | a wrapper | `0x75C20C` | `0x787648` | 36 | **byte-exact on both** |
| [`text/sub_79F654.c`](text/sub_79F654.c) | a wrapper | `0x774218` | `0x79F654` | 36 | **byte-exact on both** |
| [`text/sub_79F678.c`](text/sub_79F678.c) | a wrapper | `0x77423C` | `0x79F678` | 36 | **byte-exact on both** |
| [`text/sub_79F69C.c`](text/sub_79F69C.c) | a wrapper | `0x774260` | `0x79F69C` | 36 | **byte-exact on both** |
| [`text/sub_79F6C0.c`](text/sub_79F6C0.c) | a wrapper | `0x774284` | `0x79F6C0` | 36 | **byte-exact on both** |
| [`text/sub_7C581C.c`](text/sub_7C581C.c) | a wrapper | `0x79A3E0` | `0x7C581C` | 36 | **byte-exact on both** |
| [`text/sub_7D1A7C.c`](text/sub_7D1A7C.c) | a wrapper | `0x7A6640` | `0x7D1A7C` | 36 | **byte-exact on both** |
| [`text/sub_813788.c`](text/sub_813788.c) | a wrapper | `0x7E8350` | `0x813788` | 36 | **byte-exact on both** |
| [`text/sub_24B88.c`](text/sub_24B88.c) | returns a constant | `0x24B88` | `0x25FD0` | 8 | **byte-exact on both** |
| [`text/sub_F6498.c`](text/sub_F6498.c) | an accessor: a 32-bit field | `0xF6498` | `0xFF3C0` | 8 | **byte-exact on both** |
| [`text/sub_16F368.c`](text/sub_16F368.c) | a setter: a 32-bit field | `0x16F368` | `0x17D918` | 8 | **byte-exact on both** |
| [`text/sub_17CE88.c`](text/sub_17CE88.c) | returns a constant | `0x17CE88` | `0x18C16C` | 8 | **byte-exact on both** |
| [`text/sub_18AB40.c`](text/sub_18AB40.c) | returns a constant | `0x18AB40` | `0x19AA90` | 8 | **byte-exact on both** |
| [`text/sub_18DB88.c`](text/sub_18DB88.c) | returns a constant | `0x18DB88` | `0x19DF00` | 8 | **byte-exact on both** |
| [`text/sub_1A24E0.c`](text/sub_1A24E0.c) | a setter: a 32-bit field | `0x1A24E0` | `0x1B4750` | 8 | **byte-exact on both** |
| [`text/sub_1ADD78.c`](text/sub_1ADD78.c) | returns a constant | `0x1ADD78` | `0x1C1118` | 8 | **byte-exact on both** |
| [`text/sub_1BEBE8.c`](text/sub_1BEBE8.c) | returns a constant | `0x1BEBE8` | `0x1D32A4` | 8 | **byte-exact on both** |
| [`text/sub_1E2138.c`](text/sub_1E2138.c) | an accessor: a float field | `0x1E2138` | `0x1F7F70` | 8 | **byte-exact on both** |
| [`text/sub_1EF360.c`](text/sub_1EF360.c) | a setter: a float field | `0x1EF360` | `0x2059BC` | 8 | **byte-exact on both** |
| [`text/sub_261538.c`](text/sub_261538.c) | a setter: a float field | `0x261538` | `0x27BC14` | 8 | **byte-exact on both** |
| [`text/sub_263DD8.c`](text/sub_263DD8.c) | an accessor: a float field | `0x263DD8` | `0x27E470` | 8 | **byte-exact on both** |
| [`text/sub_466D38.c`](text/sub_466D38.c) | a setter: a 32-bit field | `0x466D38` | `0x49B7DC` | 8 | **byte-exact on both** |
| [`text/sub_46A640.c`](text/sub_46A640.c) | a setter: a float field | `0x46A640` | `0x49F368` | 8 | **byte-exact on both** |
| [`text/sub_48F4A0.c`](text/sub_48F4A0.c) | an accessor: a float field | `0x48F4A0` | `0x4C8948` | 8 | **byte-exact on both** |
| [`text/sub_48F4B8.c`](text/sub_48F4B8.c) | an accessor: a 32-bit field | `0x48F4B8` | `0x4C8960` | 8 | **byte-exact on both** |
| [`text/sub_48F4E8.c`](text/sub_48F4E8.c) | a setter: a float field | `0x48F4E8` | `0x4C89E8` | 8 | **byte-exact on both** |
| [`text/sub_48F510.c`](text/sub_48F510.c) | a setter: a 32-bit field | `0x48F510` | `0x4C8A14` | 8 | **byte-exact on both** |
| [`text/sub_48F628.c`](text/sub_48F628.c) | an accessor: a float field | `0x48F628` | `0x4C8C8C` | 8 | **byte-exact on both** |
| [`text/sub_48F630.c`](text/sub_48F630.c) | a setter: a float field | `0x48F630` | `0x4C8CF4` | 8 | **byte-exact on both** |
| [`text/sub_491E50.c`](text/sub_491E50.c) | an accessor: a float field | `0x491E50` | `0x4CAF9C` | 8 | **byte-exact on both** |
| [`text/sub_491E58.c`](text/sub_491E58.c) | a setter: a float field | `0x491E58` | `0x4CAFA4` | 8 | **byte-exact on both** |
| [`text/sub_491EA0.c`](text/sub_491EA0.c) | an accessor: a 32-bit field | `0x491EA0` | `0x4CAFE4` | 8 | **byte-exact on both** |
| [`text/sub_494ED8.c`](text/sub_494ED8.c) | an accessor: a 32-bit field | `0x494ED8` | `0x4CDC88` | 8 | **byte-exact on both** |
| [`text/sub_5BB2D0.c`](text/sub_5BB2D0.c) | a setter: a float field | `0x5BB2D0` | `0x5E3EB4` | 8 | **byte-exact on both** |
| [`text/sub_5BB2E0.c`](text/sub_5BB2E0.c) | an accessor: a float field | `0x5BB2E0` | `0x5E3EC4` | 8 | **byte-exact on both** |
| [`text/sub_602C90.c`](text/sub_602C90.c) | an accessor: a 32-bit field | `0x602C90` | `0x629664` | 8 | **byte-exact on both** |
| [`text/sub_605010.c`](text/sub_605010.c) | a setter: a 32-bit field | `0x605010` | `0x62B5B8` | 8 | **byte-exact on both** |
| [`text/sub_6050F8.c`](text/sub_6050F8.c) | an accessor: a 32-bit field | `0x6050F8` | `0x62B89C` | 8 | **byte-exact on both** |
| [`text/sub_6068F0.c`](text/sub_6068F0.c) | a setter: a 32-bit field | `0x6068F0` | `0x62CE44` | 8 | **byte-exact on both** |
| [`text/sub_613358.c`](text/sub_613358.c) | returns a constant | `0x613358` | `0x6394DC` | 8 | **byte-exact on both** |
| [`text/sub_626F40.c`](text/sub_626F40.c) | a setter: a 32-bit field | `0x626F40` | `0x64F0E4` | 8 | **byte-exact on both** |
| [`text/sub_661F18.c`](text/sub_661F18.c) | a setter: a float field | `0x661F18` | `0x68AA70` | 8 | **byte-exact on both** |
| [`text/sub_662C80.c`](text/sub_662C80.c) | an accessor: a float field | `0x662C80` | `0x68B90C` | 8 | **byte-exact on both** |
| [`text/sub_662C90.c`](text/sub_662C90.c) | an accessor: a float field | `0x662C90` | `0x68B91C` | 8 | **byte-exact on both** |
| [`text/sub_6700C8.c`](text/sub_6700C8.c) | an accessor: a 32-bit field | `0x6700C8` | `0x69873C` | 8 | **byte-exact on both** |
| [`text/sub_69BA20.c`](text/sub_69BA20.c) | a setter: a 32-bit field | `0x69BA20` | `0x6C2F6C` | 8 | **byte-exact on both** |
| [`text/sub_6D933C.c`](text/sub_6D933C.c) | returns a constant | `0x6D933C` | `0x7049AC` | 8 | **byte-exact on both** |
| [`text/sub_70FC20.c`](text/sub_70FC20.c) | an accessor: a signed 32-bit field | `0x70FC20` | `0x73B290` | 12 | **byte-exact on both** |
| [`text/sub_71480C.c`](text/sub_71480C.c) | a setter: a constant byte | `0x71480C` | `0x73FE7C` | 12 | **byte-exact on both** |
| [`text/sub_720A70.c`](text/sub_720A70.c) | an accessor, through a pointer | `0x720A70` | `0x74C0E0` | 12 | **byte-exact on both** |
| [`text/sub_732920.c`](text/sub_732920.c) | an accessor: a member's address | `0x732920` | `0x75DD5C` | 12 | **byte-exact on both** |
| [`text/sub_73292C.c`](text/sub_73292C.c) | an accessor: a signed 32-bit field | `0x73292C` | `0x75DD68` | 12 | **byte-exact on both** |
| [`text/sub_732938.c`](text/sub_732938.c) | an accessor: a member's address | `0x732938` | `0x75DD74` | 12 | **byte-exact on both** |
| [`text/sub_732944.c`](text/sub_732944.c) | an accessor: a signed 32-bit field | `0x732944` | `0x75DD80` | 12 | **byte-exact on both** |
| [`text/sub_7340EC.c`](text/sub_7340EC.c) | an accessor: a signed 32-bit field | `0x7340EC` | `0x75F528` | 12 | **byte-exact on both** |
| [`text/sub_734AAC.c`](text/sub_734AAC.c) | an accessor, through a pointer | `0x734AAC` | `0x75FEE8` | 12 | **byte-exact on both** |
| [`text/sub_734AD0.c`](text/sub_734AD0.c) | an accessor: a signed 32-bit field | `0x734AD0` | `0x75FF0C` | 12 | **byte-exact on both** |
| [`text/sub_742FD8.c`](text/sub_742FD8.c) | an accessor: a member's address | `0x742FD8` | `0x76E414` | 12 | **byte-exact on both** |
| [`text/sub_745328.c`](text/sub_745328.c) | an accessor: a signed 32-bit field | `0x745328` | `0x770764` | 12 | **byte-exact on both** |
| [`text/sub_74582C.c`](text/sub_74582C.c) | an accessor, through a pointer | `0x74582C` | `0x770C68` | 12 | **byte-exact on both** |
| [`text/sub_747CB4.c`](text/sub_747CB4.c) | a setter: a constant, 32 bits | `0x747CB4` | `0x7730F0` | 12 | **byte-exact on both** |
| [`text/sub_75875C.c`](text/sub_75875C.c) | a setter: a constant, 32 bits | `0x75875C` | `0x783B98` | 12 | **byte-exact on both** |
| [`text/sub_758768.c`](text/sub_758768.c) | a setter: a constant, 32 bits | `0x758768` | `0x783BA4` | 12 | **byte-exact on both** |
| [`text/sub_761C34.c`](text/sub_761C34.c) | an accessor: a member's address | `0x761C34` | `0x78D070` | 12 | **byte-exact on both** |
| [`text/sub_769C74.c`](text/sub_769C74.c) | an accessor: a member's address | `0x769C74` | `0x7950B0` | 12 | **byte-exact on both** |
| [`text/sub_76F17C.c`](text/sub_76F17C.c) | an accessor: a member's address | `0x76F17C` | `0x79A5B8` | 12 | **byte-exact on both** |
| [`text/sub_76F538.c`](text/sub_76F538.c) | an accessor: a 32-bit field | `0x76F538` | `0x79A974` | 8 | **byte-exact on both** |
| [`text/sub_773FCC.c`](text/sub_773FCC.c) | an accessor: a member's address | `0x773FCC` | `0x79F408` | 12 | **byte-exact on both** |
| [`text/sub_773FD8.c`](text/sub_773FD8.c) | an accessor: a member's address | `0x773FD8` | `0x79F414` | 12 | **byte-exact on both** |
| [`text/sub_775BFC.c`](text/sub_775BFC.c) | an accessor: a member's address | `0x775BFC` | `0x7A1038` | 12 | **byte-exact on both** |
| [`text/sub_7ABDF0.c`](text/sub_7ABDF0.c) | an accessor, through a pointer | `0x7ABDF0` | `0x7D722C` | 12 | **byte-exact on both** |
| [`text/sub_7CE4B8.c`](text/sub_7CE4B8.c) | an accessor: a member's address | `0x7CE4B8` | `0x7F98F4` | 12 | **byte-exact on both** |
| [`text/sub_7D6AF0.c`](text/sub_7D6AF0.c) | an accessor, through a pointer | `0x7D6AF0` | `0x801F2C` | 12 | **byte-exact on both** |
| [`text/sub_7D6AFC.c`](text/sub_7D6AFC.c) | an accessor, through a pointer | `0x7D6AFC` | `0x801F38` | 12 | **byte-exact on both** |
| [`text/sub_14740.c`](text/sub_14740.c) | returns a constant | `0x14740` | - | 8 | **byte-exact on the disc** |
| [`text/sub_186F8.c`](text/sub_186F8.c) | returns a constant | `0x186F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1A108.c`](text/sub_1A108.c) | returns a constant | `0x1A108` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1DB40.c`](text/sub_1DB40.c) | returns a constant | `0x1DB40` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1EC80.c`](text/sub_1EC80.c) | returns a constant | `0x1EC80` | - | 8 | **byte-exact on the disc** |
| [`text/sub_236E0.c`](text/sub_236E0.c) | returns a constant | `0x236E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_24BE0.c`](text/sub_24BE0.c) | returns a constant | `0x24BE0` | `0x26008` | 8 | **byte-exact on both** |
| [`text/sub_24C48.c`](text/sub_24C48.c) | returns a constant | `0x24C48` | `0x266B0` | 8 | **byte-exact on both** |
| [`text/sub_24C90.c`](text/sub_24C90.c) | returns a constant | `0x24C90` | - | 8 | **byte-exact on the disc** |
| [`text/sub_24C98.c`](text/sub_24C98.c) | returns a constant | `0x24C98` | - | 8 | **byte-exact on the disc** |
| [`text/sub_36C50.c`](text/sub_36C50.c) | returns a constant | `0x36C50` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3A718.c`](text/sub_3A718.c) | returns a constant | `0x3A718` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3DDA0.c`](text/sub_3DDA0.c) | returns a constant | `0x3DDA0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5C1F0.c`](text/sub_5C1F0.c) | returns a constant | `0x5C1F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE128.c`](text/sub_BE128.c) | returns a constant | `0xBE128` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE130.c`](text/sub_BE130.c) | returns a constant | `0xBE130` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE288.c`](text/sub_BE288.c) | returns a constant | `0xBE288` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE4B8.c`](text/sub_BE4B8.c) | returns a constant | `0xBE4B8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE4C0.c`](text/sub_BE4C0.c) | returns a constant | `0xBE4C0` | `0xC3EDC` | 8 | **byte-exact on both** |
| [`text/sub_EBBD8.c`](text/sub_EBBD8.c) | returns a constant | `0xEBBD8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_F2DC0.c`](text/sub_F2DC0.c) | an accessor: a 32-bit field | `0xF2DC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_F5A80.c`](text/sub_F5A80.c) | an accessor: a 32-bit field | `0xF5A80` | - | 8 | **byte-exact on the disc** |
| [`text/sub_F6DB0.c`](text/sub_F6DB0.c) | an accessor: a 32-bit field | `0xF6DB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_F8308.c`](text/sub_F8308.c) | an accessor: a 32-bit field | `0xF8308` | - | 8 | **byte-exact on the disc** |
| [`text/sub_FE398.c`](text/sub_FE398.c) | an accessor: a 32-bit field | `0xFE398` | - | 8 | **byte-exact on the disc** |
| [`text/sub_FF600.c`](text/sub_FF600.c) | an accessor: a 32-bit field | `0xFF600` | `0x108C5C` | 8 | **byte-exact on both** |
| [`text/sub_FFA00.c`](text/sub_FFA00.c) | returns a constant | `0xFFA00` | - | 8 | **byte-exact on the disc** |
| [`text/sub_FFA08.c`](text/sub_FFA08.c) | an accessor: a 32-bit field | `0xFFA08` | - | 8 | **byte-exact on the disc** |
| [`text/sub_FFB48.c`](text/sub_FFB48.c) | an accessor: a 32-bit field | `0xFFB48` | - | 8 | **byte-exact on the disc** |
| [`text/sub_FFDC0.c`](text/sub_FFDC0.c) | an accessor: a 32-bit field | `0xFFDC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_100210.c`](text/sub_100210.c) | an accessor: a 32-bit field | `0x100210` | - | 8 | **byte-exact on the disc** |
| [`text/sub_101420.c`](text/sub_101420.c) | an accessor: a 32-bit field | `0x101420` | - | 8 | **byte-exact on the disc** |
| [`text/sub_103148.c`](text/sub_103148.c) | an accessor: a 32-bit field | `0x103148` | - | 8 | **byte-exact on the disc** |
| [`text/sub_105BC8.c`](text/sub_105BC8.c) | an accessor: a 32-bit field | `0x105BC8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_109B40.c`](text/sub_109B40.c) | an accessor: a 32-bit field | `0x109B40` | - | 8 | **byte-exact on the disc** |
| [`text/sub_10DF20.c`](text/sub_10DF20.c) | returns a constant | `0x10DF20` | - | 8 | **byte-exact on the disc** |
| [`text/sub_10DFB0.c`](text/sub_10DFB0.c) | returns a constant | `0x10DFB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_110988.c`](text/sub_110988.c) | returns a constant | `0x110988` | - | 8 | **byte-exact on the disc** |
| [`text/sub_111788.c`](text/sub_111788.c) | returns a constant | `0x111788` | - | 8 | **byte-exact on the disc** |
| [`text/sub_116FF0.c`](text/sub_116FF0.c) | an accessor: a 32-bit field | `0x116FF0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_117AE0.c`](text/sub_117AE0.c) | an accessor: a 32-bit field | `0x117AE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_118350.c`](text/sub_118350.c) | an accessor: a 32-bit field | `0x118350` | `0x1221A4` | 8 | **byte-exact on both** |
| [`text/sub_11AA80.c`](text/sub_11AA80.c) | an accessor: a 32-bit field | `0x11AA80` | - | 8 | **byte-exact on the disc** |
| [`text/sub_11F758.c`](text/sub_11F758.c) | an accessor: a 32-bit field | `0x11F758` | - | 8 | **byte-exact on the disc** |
| [`text/sub_12BE38.c`](text/sub_12BE38.c) | returns a constant | `0x12BE38` | - | 8 | **byte-exact on the disc** |
| [`text/sub_130378.c`](text/sub_130378.c) | returns a constant | `0x130378` | - | 8 | **byte-exact on the disc** |
| [`text/sub_136540.c`](text/sub_136540.c) | returns a constant | `0x136540` | `0x141F64` | 8 | **byte-exact on both** |
| [`text/sub_136548.c`](text/sub_136548.c) | an accessor: a 32-bit field | `0x136548` | - | 8 | **byte-exact on the disc** |
| [`text/sub_136E78.c`](text/sub_136E78.c) | an accessor: a 32-bit field | `0x136E78` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13A088.c`](text/sub_13A088.c) | an accessor: a 32-bit field | `0x13A088` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13AAE8.c`](text/sub_13AAE8.c) | an accessor: a 32-bit field | `0x13AAE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13C660.c`](text/sub_13C660.c) | an accessor: a 32-bit field | `0x13C660` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13C6E8.c`](text/sub_13C6E8.c) | an accessor: a 32-bit field | `0x13C6E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13C770.c`](text/sub_13C770.c) | an accessor: a 32-bit field | `0x13C770` | `0x1480C4` | 8 | **byte-exact on both** |
| [`text/sub_13CC60.c`](text/sub_13CC60.c) | an accessor: a 32-bit field | `0x13CC60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_13F1F0.c`](text/sub_13F1F0.c) | returns a constant | `0x13F1F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1406A0.c`](text/sub_1406A0.c) | returns a constant | `0x1406A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_142190.c`](text/sub_142190.c) | an accessor: a 32-bit field | `0x142190` | - | 8 | **byte-exact on the disc** |
| [`text/sub_142A40.c`](text/sub_142A40.c) | an accessor: a 32-bit field | `0x142A40` | `0x14E8D0` | 8 | **byte-exact on both** |
| [`text/sub_144C68.c`](text/sub_144C68.c) | an accessor: a 32-bit field | `0x144C68` | - | 8 | **byte-exact on the disc** |
| [`text/sub_147D40.c`](text/sub_147D40.c) | an accessor: a 32-bit field | `0x147D40` | `0x154280` | 8 | **byte-exact on both** |
| [`text/sub_149BC0.c`](text/sub_149BC0.c) | an accessor: a 32-bit field | `0x149BC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_14E780.c`](text/sub_14E780.c) | an accessor: a 32-bit field | `0x14E780` | - | 8 | **byte-exact on the disc** |
| [`text/sub_153CA8.c`](text/sub_153CA8.c) | an accessor: a 32-bit field | `0x153CA8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_156600.c`](text/sub_156600.c) | an accessor: a 32-bit field | `0x156600` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1581E8.c`](text/sub_1581E8.c) | an accessor: a 32-bit field | `0x1581E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_159400.c`](text/sub_159400.c) | an accessor: a 32-bit field | `0x159400` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15BE78.c`](text/sub_15BE78.c) | an accessor: a 32-bit field | `0x15BE78` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15D130.c`](text/sub_15D130.c) | returns a constant | `0x15D130` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15D138.c`](text/sub_15D138.c) | an accessor: a 32-bit field | `0x15D138` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15F990.c`](text/sub_15F990.c) | an accessor: a 32-bit field | `0x15F990` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1607B8.c`](text/sub_1607B8.c) | an accessor: a 32-bit field | `0x1607B8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_163018.c`](text/sub_163018.c) | an accessor: a 32-bit field | `0x163018` | - | 8 | **byte-exact on the disc** |
| [`text/sub_164EA0.c`](text/sub_164EA0.c) | an accessor: a 32-bit field | `0x164EA0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1685A0.c`](text/sub_1685A0.c) | an accessor: a 32-bit field | `0x1685A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_169DB8.c`](text/sub_169DB8.c) | an accessor: a 32-bit field | `0x169DB8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16AFC0.c`](text/sub_16AFC0.c) | an accessor: a 32-bit field | `0x16AFC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16E040.c`](text/sub_16E040.c) | an accessor: a 32-bit field | `0x16E040` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16F378.c`](text/sub_16F378.c) | an accessor: a 32-bit field | `0x16F378` | - | 8 | **byte-exact on the disc** |
| [`text/sub_170E18.c`](text/sub_170E18.c) | an accessor: a 32-bit field | `0x170E18` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1723F0.c`](text/sub_1723F0.c) | an accessor: a 32-bit field | `0x1723F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1724A0.c`](text/sub_1724A0.c) | an accessor: a 32-bit field | `0x1724A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1740B0.c`](text/sub_1740B0.c) | an accessor: a 32-bit field | `0x1740B0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_174A00.c`](text/sub_174A00.c) | an accessor: a 32-bit field | `0x174A00` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1756C8.c`](text/sub_1756C8.c) | an accessor: a 32-bit field | `0x1756C8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_176938.c`](text/sub_176938.c) | an accessor: a 32-bit field | `0x176938` | `0x1855D8` | 8 | **byte-exact on both** |
| [`text/sub_1791E0.c`](text/sub_1791E0.c) | an accessor: a 32-bit field | `0x1791E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_17DBE0.c`](text/sub_17DBE0.c) | returns a constant | `0x17DBE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_181608.c`](text/sub_181608.c) | returns a constant | `0x181608` | `0x190AC0` | 8 | **byte-exact on both** |
| [`text/sub_184240.c`](text/sub_184240.c) | returns a constant | `0x184240` | `0x193850` | 8 | **byte-exact on both** |
| [`text/sub_1865C8.c`](text/sub_1865C8.c) | returns a constant | `0x1865C8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_186EE0.c`](text/sub_186EE0.c) | a setter: a 32-bit field | `0x186EE0` | `0x196788` | 8 | **byte-exact on both** |
| [`text/sub_188D28.c`](text/sub_188D28.c) | returns a constant | `0x188D28` | `0x1989C0` | 8 | **byte-exact on both** |
| [`text/sub_188D30.c`](text/sub_188D30.c) | returns a constant | `0x188D30` | `0x1989C8` | 8 | **byte-exact on both** |
| [`text/sub_188D38.c`](text/sub_188D38.c) | returns a constant | `0x188D38` | `0x1989D0` | 8 | **byte-exact on both** |
| [`text/sub_18AB30.c`](text/sub_18AB30.c) | returns a constant | `0x18AB30` | `0x19AA80` | 8 | **byte-exact on both** |
| [`text/sub_18AB38.c`](text/sub_18AB38.c) | returns a constant | `0x18AB38` | `0x19AA88` | 8 | **byte-exact on both** |
| [`text/sub_18AB48.c`](text/sub_18AB48.c) | returns a constant | `0x18AB48` | `0x19AA98` | 8 | **byte-exact on both** |
| [`text/sub_18AB50.c`](text/sub_18AB50.c) | returns a constant | `0x18AB50` | `0x19AAA0` | 8 | **byte-exact on both** |
| [`text/sub_18C108.c`](text/sub_18C108.c) | returns a constant | `0x18C108` | `0x19C114` | 8 | **byte-exact on both** |
| [`text/sub_18DB78.c`](text/sub_18DB78.c) | returns a constant | `0x18DB78` | `0x19DEF0` | 8 | **byte-exact on both** |
| [`text/sub_18DB80.c`](text/sub_18DB80.c) | returns a constant | `0x18DB80` | `0x19DEF8` | 8 | **byte-exact on both** |
| [`text/sub_1938E0.c`](text/sub_1938E0.c) | returns a constant | `0x1938E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_193F88.c`](text/sub_193F88.c) | returns a constant | `0x193F88` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1942A0.c`](text/sub_1942A0.c) | returns a constant | `0x1942A0` | `0x1A4E18` | 8 | **byte-exact on both** |
| [`text/sub_198F40.c`](text/sub_198F40.c) | returns a constant | `0x198F40` | `0x1AA028` | 8 | **byte-exact on both** |
| [`text/sub_199AC8.c`](text/sub_199AC8.c) | returns a constant | `0x199AC8` | `0x1AABA8` | 8 | **byte-exact on both** |
| [`text/sub_19BD68.c`](text/sub_19BD68.c) | returns a constant | `0x19BD68` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1A1D80.c`](text/sub_1A1D80.c) | returns a constant | `0x1A1D80` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1A23E0.c`](text/sub_1A23E0.c) | returns a constant | `0x1A23E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1A6BF0.c`](text/sub_1A6BF0.c) | returns a constant | `0x1A6BF0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1A9070.c`](text/sub_1A9070.c) | returns a constant | `0x1A9070` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1AB0C0.c`](text/sub_1AB0C0.c) | returns a constant | `0x1AB0C0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1ACFD8.c`](text/sub_1ACFD8.c) | returns a constant | `0x1ACFD8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1AD0E0.c`](text/sub_1AD0E0.c) | returns a constant | `0x1AD0E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1B2758.c`](text/sub_1B2758.c) | returns a constant | `0x1B2758` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1B2838.c`](text/sub_1B2838.c) | returns a constant | `0x1B2838` | `0x1C61E0` | 8 | **byte-exact on both** |
| [`text/sub_1B38F0.c`](text/sub_1B38F0.c) | returns a constant | `0x1B38F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1B38F8.c`](text/sub_1B38F8.c) | returns a constant | `0x1B38F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1B3A60.c`](text/sub_1B3A60.c) | returns a constant | `0x1B3A60` | `0x1C75D8` | 8 | **byte-exact on both** |
| [`text/sub_1BEA70.c`](text/sub_1BEA70.c) | returns a constant | `0x1BEA70` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1BEBD8.c`](text/sub_1BEBD8.c) | returns a constant | `0x1BEBD8` | `0x1D3208` | 8 | **byte-exact on both** |
| [`text/sub_1BEBE0.c`](text/sub_1BEBE0.c) | returns a constant | `0x1BEBE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1C3658.c`](text/sub_1C3658.c) | returns a constant | `0x1C3658` | `0x1D7E2C` | 8 | **byte-exact on both** |
| [`text/sub_1E1300.c`](text/sub_1E1300.c) | an accessor: a 32-bit field | `0x1E1300` | `0x1F6B84` | 8 | **byte-exact on both** |
| [`text/sub_1E2130.c`](text/sub_1E2130.c) | an accessor: a 32-bit field | `0x1E2130` | `0x1F7960` | 8 | **byte-exact on both** |
| [`text/sub_1E23C8.c`](text/sub_1E23C8.c) | an accessor: a 32-bit field | `0x1E23C8` | `0x1F83F0` | 8 | **byte-exact on both** |
| [`text/sub_232F28.c`](text/sub_232F28.c) | returns a constant | `0x232F28` | - | 8 | **byte-exact on the disc** |
| [`text/sub_2330F0.c`](text/sub_2330F0.c) | returns a constant | `0x2330F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_233158.c`](text/sub_233158.c) | returns a constant | `0x233158` | - | 8 | **byte-exact on the disc** |
| [`text/sub_235FC8.c`](text/sub_235FC8.c) | a setter: a 32-bit field | `0x235FC8` | `0x25030C` | 8 | **byte-exact on both** |
| [`text/sub_261530.c`](text/sub_261530.c) | an accessor: a float field | `0x261530` | `0x27BB30` | 8 | **byte-exact on both** |
| [`text/sub_273F38.c`](text/sub_273F38.c) | a setter: a float field | `0x273F38` | `0x28EC38` | 8 | **byte-exact on both** |
| [`text/sub_276DD8.c`](text/sub_276DD8.c) | a setter: a 32-bit field | `0x276DD8` | `0x2918C4` | 8 | **byte-exact on both** |
| [`text/sub_276DE0.c`](text/sub_276DE0.c) | a setter: a 32-bit field | `0x276DE0` | `0x2918CC` | 8 | **byte-exact on both** |
| [`text/sub_276E18.c`](text/sub_276E18.c) | a setter: a 32-bit field | `0x276E18` | `0x291974` | 8 | **byte-exact on both** |
| [`text/sub_276E20.c`](text/sub_276E20.c) | a setter: a 32-bit field | `0x276E20` | `0x2919B0` | 8 | **byte-exact on both** |
| [`text/sub_276F90.c`](text/sub_276F90.c) | a setter: a 32-bit field | `0x276F90` | `0x2919B8` | 8 | **byte-exact on both** |
| [`text/sub_276F98.c`](text/sub_276F98.c) | a setter: a 32-bit field | `0x276F98` | `0x291AFC` | 8 | **byte-exact on both** |
| [`text/sub_276FE0.c`](text/sub_276FE0.c) | a setter: a 32-bit field | `0x276FE0` | `0x291B04` | 8 | **byte-exact on both** |
| [`text/sub_276FE8.c`](text/sub_276FE8.c) | a setter: a 32-bit field | `0x276FE8` | `0x291B0C` | 8 | **byte-exact on both** |
| [`text/sub_276FF0.c`](text/sub_276FF0.c) | a setter: a 32-bit field | `0x276FF0` | `0x291B50` | 8 | **byte-exact on both** |
| [`text/sub_276FF8.c`](text/sub_276FF8.c) | a setter: a 32-bit field | `0x276FF8` | `0x291B58` | 8 | **byte-exact on both** |
| [`text/sub_277000.c`](text/sub_277000.c) | returns a constant | `0x277000` | - | 8 | **byte-exact on the disc** |
| [`text/sub_277008.c`](text/sub_277008.c) | a setter: a 32-bit field | `0x277008` | `0x291B88` | 8 | **byte-exact on both** |
| [`text/sub_277010.c`](text/sub_277010.c) | a setter: a 32-bit field | `0x277010` | `0x291B90` | 8 | **byte-exact on both** |
| [`text/sub_3021C8.c`](text/sub_3021C8.c) | returns a constant | `0x3021C8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_319268.c`](text/sub_319268.c) | returns a constant | `0x319268` | - | 8 | **byte-exact on the disc** |
| [`text/sub_33EA28.c`](text/sub_33EA28.c) | returns a constant | `0x33EA28` | `0x3647B0` | 8 | **byte-exact on both** |
| [`text/sub_366CE8.c`](text/sub_366CE8.c) | returns a constant | `0x366CE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_384FA0.c`](text/sub_384FA0.c) | returns a constant | `0x384FA0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_386938.c`](text/sub_386938.c) | returns a constant | `0x386938` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3884A0.c`](text/sub_3884A0.c) | returns a constant | `0x3884A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_393DF8.c`](text/sub_393DF8.c) | returns a constant | `0x393DF8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_393E00.c`](text/sub_393E00.c) | returns a constant | `0x393E00` | - | 8 | **byte-exact on the disc** |
| [`text/sub_393E08.c`](text/sub_393E08.c) | returns a constant | `0x393E08` | `0x3C18EC` | 8 | **byte-exact on both** |
| [`text/sub_393E10.c`](text/sub_393E10.c) | returns a constant | `0x393E10` | `0x3C18F4` | 8 | **byte-exact on both** |
| [`text/sub_393E18.c`](text/sub_393E18.c) | returns a constant | `0x393E18` | `0x3C18FC` | 8 | **byte-exact on both** |
| [`text/sub_393E48.c`](text/sub_393E48.c) | returns a constant | `0x393E48` | `0x3C16FC` | 8 | **byte-exact on both** |
| [`text/sub_39B6F8.c`](text/sub_39B6F8.c) | returns a constant | `0x39B6F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3D4328.c`](text/sub_3D4328.c) | returns a constant | `0x3D4328` | - | 8 | **byte-exact on the disc** |
| [`text/sub_4413A8.c`](text/sub_4413A8.c) | returns a constant | `0x4413A8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_460700.c`](text/sub_460700.c) | returns a constant | `0x460700` | - | 8 | **byte-exact on the disc** |
| [`text/sub_48F470.c`](text/sub_48F470.c) | an accessor: a 32-bit field | `0x48F470` | `0x4C891C` | 8 | **byte-exact on both** |
| [`text/sub_48F478.c`](text/sub_48F478.c) | a setter: a 32-bit field | `0x48F478` | `0x4C8924` | 8 | **byte-exact on both** |
| [`text/sub_48F480.c`](text/sub_48F480.c) | an accessor: a float field | `0x48F480` | `0x4C892C` | 8 | **byte-exact on both** |
| [`text/sub_48F498.c`](text/sub_48F498.c) | a setter: a float field | `0x48F498` | `0x4C8940` | 8 | **byte-exact on both** |
| [`text/sub_48F4A8.c`](text/sub_48F4A8.c) | an accessor: a 32-bit field | `0x48F4A8` | `0x4C8950` | 8 | **byte-exact on both** |
| [`text/sub_48F4B0.c`](text/sub_48F4B0.c) | a setter: a 32-bit field | `0x48F4B0` | `0x4C8958` | 8 | **byte-exact on both** |
| [`text/sub_48F4D8.c`](text/sub_48F4D8.c) | an accessor: a 32-bit field | `0x48F4D8` | `0x4C89D8` | 8 | **byte-exact on both** |
| [`text/sub_48F4E0.c`](text/sub_48F4E0.c) | an accessor: a float field | `0x48F4E0` | `0x4C89E0` | 8 | **byte-exact on both** |
| [`text/sub_48F4F0.c`](text/sub_48F4F0.c) | an accessor: a 32-bit field | `0x48F4F0` | `0x4C89F0` | 8 | **byte-exact on both** |
| [`text/sub_48F4F8.c`](text/sub_48F4F8.c) | a setter: a 32-bit field | `0x48F4F8` | `0x4C8A00` | 8 | **byte-exact on both** |
| [`text/sub_48F610.c`](text/sub_48F610.c) | an accessor: a 32-bit field | `0x48F610` | `0x4C8CE4` | 8 | **byte-exact on both** |
| [`text/sub_48F618.c`](text/sub_48F618.c) | an accessor: a 32-bit field | `0x48F618` | `0x4C8CEC` | 8 | **byte-exact on both** |
| [`text/sub_48F620.c`](text/sub_48F620.c) | a setter: a float field | `0x48F620` | `0x4C89F8` | 8 | **byte-exact on both** |
| [`text/sub_48F638.c`](text/sub_48F638.c) | an accessor: a float field | `0x48F638` | `0x4C8CFC` | 8 | **byte-exact on both** |
| [`text/sub_4919F0.c`](text/sub_4919F0.c) | an accessor: a 32-bit field | `0x4919F0` | `0x4CAAB8` | 8 | **byte-exact on both** |
| [`text/sub_4919F8.c`](text/sub_4919F8.c) | an accessor: a 32-bit field | `0x4919F8` | `0x4CAAC0` | 8 | **byte-exact on both** |
| [`text/sub_491C00.c`](text/sub_491C00.c) | an accessor: a float field | `0x491C00` | `0x4CACCC` | 8 | **byte-exact on both** |
| [`text/sub_491CD8.c`](text/sub_491CD8.c) | an accessor: a float field | `0x491CD8` | `0x4CADC4` | 8 | **byte-exact on both** |
| [`text/sub_491E38.c`](text/sub_491E38.c) | an accessor: a 32-bit field | `0x491E38` | `0x4CAF88` | 8 | **byte-exact on both** |
| [`text/sub_491ED8.c`](text/sub_491ED8.c) | an accessor: a 32-bit field | `0x491ED8` | `0x4CB004` | 8 | **byte-exact on both** |
| [`text/sub_491EE0.c`](text/sub_491EE0.c) | an accessor: a 32-bit field | `0x491EE0` | `0x4CB00C` | 8 | **byte-exact on both** |
| [`text/sub_492078.c`](text/sub_492078.c) | an accessor: a 32-bit field | `0x492078` | `0x4CB17C` | 8 | **byte-exact on both** |
| [`text/sub_494ED0.c`](text/sub_494ED0.c) | an accessor: a 32-bit field | `0x494ED0` | `0x4CDC80` | 8 | **byte-exact on both** |
| [`text/sub_495118.c`](text/sub_495118.c) | an accessor: a 32-bit field | `0x495118` | `0x4CE08C` | 8 | **byte-exact on both** |
| [`text/sub_495228.c`](text/sub_495228.c) | an accessor: a 32-bit field | `0x495228` | `0x4CE224` | 8 | **byte-exact on both** |
| [`text/sub_49BE88.c`](text/sub_49BE88.c) | a setter: a float field | `0x49BE88` | `0x4D40C8` | 8 | **byte-exact on both** |
| [`text/sub_49BE90.c`](text/sub_49BE90.c) | an accessor: a float field | `0x49BE90` | `0x4D40D0` | 8 | **byte-exact on both** |
| [`text/sub_49C740.c`](text/sub_49C740.c) | a setter: a float field | `0x49C740` | `0x4D4958` | 8 | **byte-exact on both** |
| [`text/sub_49C748.c`](text/sub_49C748.c) | an accessor: a float field | `0x49C748` | `0x4D4960` | 8 | **byte-exact on both** |
| [`text/sub_4BDF60.c`](text/sub_4BDF60.c) | a setter: a 32-bit field | `0x4BDF60` | `0x4F50B4` | 8 | **byte-exact on both** |
| [`text/sub_4BDF68.c`](text/sub_4BDF68.c) | a setter: a 32-bit field | `0x4BDF68` | `0x4F50BC` | 8 | **byte-exact on both** |
| [`text/sub_5A64C0.c`](text/sub_5A64C0.c) | returns a constant | `0x5A64C0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5A8B78.c`](text/sub_5A8B78.c) | returns a constant | `0x5A8B78` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5AD600.c`](text/sub_5AD600.c) | returns a constant | `0x5AD600` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5AD608.c`](text/sub_5AD608.c) | returns a constant | `0x5AD608` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5AD610.c`](text/sub_5AD610.c) | returns a constant | `0x5AD610` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B18B0.c`](text/sub_5B18B0.c) | returns a constant | `0x5B18B0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B18B8.c`](text/sub_5B18B8.c) | returns a constant | `0x5B18B8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B31E8.c`](text/sub_5B31E8.c) | returns a constant | `0x5B31E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B31F0.c`](text/sub_5B31F0.c) | returns a constant | `0x5B31F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B31F8.c`](text/sub_5B31F8.c) | returns a constant | `0x5B31F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B3D60.c`](text/sub_5B3D60.c) | returns a constant | `0x5B3D60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B3D68.c`](text/sub_5B3D68.c) | returns a constant | `0x5B3D68` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B4960.c`](text/sub_5B4960.c) | returns a constant | `0x5B4960` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B4968.c`](text/sub_5B4968.c) | returns a constant | `0x5B4968` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B4978.c`](text/sub_5B4978.c) | returns a constant | `0x5B4978` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B4980.c`](text/sub_5B4980.c) | returns a constant | `0x5B4980` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B5260.c`](text/sub_5B5260.c) | returns a constant | `0x5B5260` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B7B98.c`](text/sub_5B7B98.c) | returns a constant | `0x5B7B98` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B7BA8.c`](text/sub_5B7BA8.c) | returns a constant | `0x5B7BA8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B7BB0.c`](text/sub_5B7BB0.c) | returns a constant | `0x5B7BB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B7BB8.c`](text/sub_5B7BB8.c) | returns a constant | `0x5B7BB8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B9388.c`](text/sub_5B9388.c) | returns a constant | `0x5B9388` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BA9D0.c`](text/sub_5BA9D0.c) | returns a constant | `0x5BA9D0` | `0x5E396C` | 8 | **byte-exact on both** |
| [`text/sub_5BB220.c`](text/sub_5BB220.c) | returns a constant | `0x5BB220` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BB280.c`](text/sub_5BB280.c) | a setter: a 32-bit field | `0x5BB280` | `0x5E3E60` | 8 | **byte-exact on both** |
| [`text/sub_5BB288.c`](text/sub_5BB288.c) | a setter: a float field | `0x5BB288` | `0x5E3E68` | 8 | **byte-exact on both** |
| [`text/sub_5BB470.c`](text/sub_5BB470.c) | returns a constant | `0x5BB470` | `0x5E41D0` | 8 | **byte-exact on both** |
| [`text/sub_5BB478.c`](text/sub_5BB478.c) | returns a constant | `0x5BB478` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BB488.c`](text/sub_5BB488.c) | returns a constant | `0x5BB488` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BB490.c`](text/sub_5BB490.c) | returns a constant | `0x5BB490` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BE0D8.c`](text/sub_5BE0D8.c) | returns a constant | `0x5BE0D8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5C3A00.c`](text/sub_5C3A00.c) | returns a constant | `0x5C3A00` | `0x5EBF04` | 8 | **byte-exact on both** |
| [`text/sub_5C3A98.c`](text/sub_5C3A98.c) | returns a constant | `0x5C3A98` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5CE010.c`](text/sub_5CE010.c) | returns a constant | `0x5CE010` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5F5778.c`](text/sub_5F5778.c) | returns a constant | `0x5F5778` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5F6988.c`](text/sub_5F6988.c) | a setter: a 32-bit field | `0x5F6988` | `0x61DBC8` | 8 | **byte-exact on both** |
| [`text/sub_5F6990.c`](text/sub_5F6990.c) | a setter: a 32-bit field | `0x5F6990` | `0x61DBD0` | 8 | **byte-exact on both** |
| [`text/sub_5F6A28.c`](text/sub_5F6A28.c) | an accessor: a 32-bit field | `0x5F6A28` | `0x61DC50` | 8 | **byte-exact on both** |
| [`text/sub_5F7088.c`](text/sub_5F7088.c) | a setter: a 32-bit field | `0x5F7088` | `0x61E20C` | 8 | **byte-exact on both** |
| [`text/sub_5F7090.c`](text/sub_5F7090.c) | a setter: a 32-bit field | `0x5F7090` | `0x61E214` | 8 | **byte-exact on both** |
| [`text/sub_5F8710.c`](text/sub_5F8710.c) | returns a constant | `0x5F8710` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5F8CB0.c`](text/sub_5F8CB0.c) | returns a constant | `0x5F8CB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5FA658.c`](text/sub_5FA658.c) | returns a constant | `0x5FA658` | `0x621804` | 8 | **byte-exact on both** |
| [`text/sub_5FA718.c`](text/sub_5FA718.c) | an accessor: a 32-bit field | `0x5FA718` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5FA720.c`](text/sub_5FA720.c) | an accessor: a 32-bit field | `0x5FA720` | `0x621968` | 8 | **byte-exact on both** |
| [`text/sub_5FBE60.c`](text/sub_5FBE60.c) | a setter: a 32-bit field | `0x5FBE60` | `0x622EB0` | 8 | **byte-exact on both** |
| [`text/sub_5FD148.c`](text/sub_5FD148.c) | an accessor: a 32-bit field | `0x5FD148` | `0x6241D0` | 8 | **byte-exact on both** |
| [`text/sub_5FD168.c`](text/sub_5FD168.c) | an accessor: a 32-bit field | `0x5FD168` | `0x6241EC` | 8 | **byte-exact on both** |
| [`text/sub_602CB0.c`](text/sub_602CB0.c) | an accessor: a 32-bit field | `0x602CB0` | `0x629678` | 8 | **byte-exact on both** |
| [`text/sub_602FD8.c`](text/sub_602FD8.c) | an accessor: a 32-bit field | `0x602FD8` | `0x629778` | 8 | **byte-exact on both** |
| [`text/sub_603138.c`](text/sub_603138.c) | an accessor: a 32-bit field | `0x603138` | `0x6297FC` | 8 | **byte-exact on both** |
| [`text/sub_605040.c`](text/sub_605040.c) | an accessor: a 32-bit field | `0x605040` | `0x62B5B0` | 8 | **byte-exact on both** |
| [`text/sub_605048.c`](text/sub_605048.c) | an accessor: a 32-bit field | `0x605048` | `0x62B614` | 8 | **byte-exact on both** |
| [`text/sub_605068.c`](text/sub_605068.c) | returns a constant | `0x605068` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6050E0.c`](text/sub_6050E0.c) | returns a constant | `0x6050E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6050F0.c`](text/sub_6050F0.c) | a setter: a 32-bit field | `0x6050F0` | `0x62B894` | 8 | **byte-exact on both** |
| [`text/sub_613378.c`](text/sub_613378.c) | returns a constant | `0x613378` | `0x6394FC` | 8 | **byte-exact on both** |
| [`text/sub_61B708.c`](text/sub_61B708.c) | returns a constant | `0x61B708` | `0x641528` | 8 | **byte-exact on both** |
| [`text/sub_61B728.c`](text/sub_61B728.c) | an accessor: a float field | `0x61B728` | `0x641540` | 8 | **byte-exact on both** |
| [`text/sub_6263B0.c`](text/sub_6263B0.c) | an accessor: a 32-bit field | `0x6263B0` | `0x64E27C` | 8 | **byte-exact on both** |
| [`text/sub_6263B8.c`](text/sub_6263B8.c) | a setter: a 32-bit field | `0x6263B8` | `0x64E284` | 8 | **byte-exact on both** |
| [`text/sub_626F30.c`](text/sub_626F30.c) | a setter: a 32-bit field | `0x626F30` | `0x64F0D4` | 8 | **byte-exact on both** |
| [`text/sub_626F38.c`](text/sub_626F38.c) | a setter: a 32-bit field | `0x626F38` | `0x64F0DC` | 8 | **byte-exact on both** |
| [`text/sub_627578.c`](text/sub_627578.c) | an accessor: a 32-bit field | `0x627578` | `0x64F118` | 8 | **byte-exact on both** |
| [`text/sub_627580.c`](text/sub_627580.c) | an accessor: a 32-bit field | `0x627580` | `0x64F120` | 8 | **byte-exact on both** |
| [`text/sub_627640.c`](text/sub_627640.c) | a setter: a float field | `0x627640` | `0x64F268` | 8 | **byte-exact on both** |
| [`text/sub_62C158.c`](text/sub_62C158.c) | a setter: a 32-bit field | `0x62C158` | `0x653C00` | 8 | **byte-exact on both** |
| [`text/sub_62C180.c`](text/sub_62C180.c) | an accessor: a 32-bit field | `0x62C180` | `0x653F3C` | 8 | **byte-exact on both** |
| [`text/sub_62DD30.c`](text/sub_62DD30.c) | returns a constant | `0x62DD30` | `0x6556B8` | 8 | **byte-exact on both** |
| [`text/sub_632738.c`](text/sub_632738.c) | returns a constant | `0x632738` | `0x65A2B4` | 8 | **byte-exact on both** |
| [`text/sub_6336D8.c`](text/sub_6336D8.c) | returns a constant | `0x6336D8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6336F0.c`](text/sub_6336F0.c) | returns a constant | `0x6336F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_641928.c`](text/sub_641928.c) | returns a constant | `0x641928` | `0x66784C` | 8 | **byte-exact on both** |
| [`text/sub_644168.c`](text/sub_644168.c) | returns a constant | `0x644168` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6441A8.c`](text/sub_6441A8.c) | returns a constant | `0x6441A8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6590E8.c`](text/sub_6590E8.c) | an accessor: a 32-bit field | `0x6590E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_65C888.c`](text/sub_65C888.c) | returns a constant | `0x65C888` | - | 8 | **byte-exact on the disc** |
| [`text/sub_65C890.c`](text/sub_65C890.c) | returns a constant | `0x65C890` | - | 8 | **byte-exact on the disc** |
| [`text/sub_65E868.c`](text/sub_65E868.c) | returns a constant | `0x65E868` | - | 8 | **byte-exact on the disc** |
| [`text/sub_65E890.c`](text/sub_65E890.c) | returns a constant | `0x65E890` | - | 8 | **byte-exact on the disc** |
| [`text/sub_661F20.c`](text/sub_661F20.c) | a setter: a float field | `0x661F20` | `0x68AA78` | 8 | **byte-exact on both** |
| [`text/sub_661F28.c`](text/sub_661F28.c) | a setter: a 32-bit field | `0x661F28` | `0x68AA80` | 8 | **byte-exact on both** |
| [`text/sub_661F60.c`](text/sub_661F60.c) | an accessor: a float field | `0x661F60` | `0x68AAB8` | 8 | **byte-exact on both** |
| [`text/sub_662C88.c`](text/sub_662C88.c) | an accessor: a float field | `0x662C88` | `0x68B914` | 8 | **byte-exact on both** |
| [`text/sub_662C98.c`](text/sub_662C98.c) | an accessor: a float field | `0x662C98` | `0x68B898` | 8 | **byte-exact on both** |
| [`text/sub_667320.c`](text/sub_667320.c) | returns a constant | `0x667320` | - | 8 | **byte-exact on the disc** |
| [`text/sub_67E5E0.c`](text/sub_67E5E0.c) | returns a constant | `0x67E5E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_68FFE8.c`](text/sub_68FFE8.c) | returns a constant | `0x68FFE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_68FFF8.c`](text/sub_68FFF8.c) | returns a constant | `0x68FFF8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6907A0.c`](text/sub_6907A0.c) | returns a constant | `0x6907A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_694720.c`](text/sub_694720.c) | an accessor: a float field | `0x694720` | `0x6BB59C` | 8 | **byte-exact on both** |
| [`text/sub_694728.c`](text/sub_694728.c) | an accessor: a float field | `0x694728` | `0x6BB5A4` | 8 | **byte-exact on both** |
| [`text/sub_694730.c`](text/sub_694730.c) | an accessor: a float field | `0x694730` | `0x6BB5AC` | 8 | **byte-exact on both** |
| [`text/sub_694738.c`](text/sub_694738.c) | an accessor: a float field | `0x694738` | `0x6BB5B4` | 8 | **byte-exact on both** |
| [`text/sub_694740.c`](text/sub_694740.c) | an accessor: a float field | `0x694740` | `0x6BB5BC` | 8 | **byte-exact on both** |
| [`text/sub_694758.c`](text/sub_694758.c) | an accessor: a float field | `0x694758` | `0x6BB5D4` | 8 | **byte-exact on both** |
| [`text/sub_694770.c`](text/sub_694770.c) | an accessor: a 32-bit field | `0x694770` | - | 8 | **byte-exact on the disc** |
| [`text/sub_694A60.c`](text/sub_694A60.c) | returns a constant | `0x694A60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6BF600.c`](text/sub_6BF600.c) | a setter: a 32-bit field | `0x6BF600` | `0x6E5AE8` | 8 | **byte-exact on both** |
| [`text/sub_6BF608.c`](text/sub_6BF608.c) | a setter: a 32-bit field | `0x6BF608` | `0x6E5AF0` | 8 | **byte-exact on both** |
| [`text/sub_6D97B0.c`](text/sub_6D97B0.c) | returns a constant | `0x6D97B0` | `0x704E20` | 8 | **byte-exact on both** |
| [`text/sub_6E45F4.c`](text/sub_6E45F4.c) | returns a constant | `0x6E45F4` | `0x70FC64` | 8 | **byte-exact on both** |
| [`text/sub_6E4BE8.c`](text/sub_6E4BE8.c) | returns a constant | `0x6E4BE8` | `0x710258` | 8 | **byte-exact on both** |
| [`text/sub_6E4BF0.c`](text/sub_6E4BF0.c) | returns a constant | `0x6E4BF0` | `0x710260` | 8 | **byte-exact on both** |
| [`text/sub_6E4BF8.c`](text/sub_6E4BF8.c) | returns a constant | `0x6E4BF8` | `0x710268` | 8 | **byte-exact on both** |
| [`text/sub_6E4C00.c`](text/sub_6E4C00.c) | returns a constant | `0x6E4C00` | `0x710270` | 8 | **byte-exact on both** |
| [`text/sub_6E70C8.c`](text/sub_6E70C8.c) | returns a constant | `0x6E70C8` | `0x712738` | 8 | **byte-exact on both** |
| [`text/sub_6E7804.c`](text/sub_6E7804.c) | returns a constant | `0x6E7804` | `0x712E74` | 8 | **byte-exact on both** |
| [`text/sub_6E780C.c`](text/sub_6E780C.c) | returns a constant | `0x6E780C` | `0x712E7C` | 8 | **byte-exact on both** |
| [`text/sub_6E7960.c`](text/sub_6E7960.c) | returns a constant | `0x6E7960` | `0x712FD0` | 8 | **byte-exact on both** |
| [`text/sub_6E7968.c`](text/sub_6E7968.c) | returns a constant | `0x6E7968` | `0x712FD8` | 8 | **byte-exact on both** |
| [`text/sub_6E7B64.c`](text/sub_6E7B64.c) | returns a constant | `0x6E7B64` | `0x7131D4` | 8 | **byte-exact on both** |
| [`text/sub_6E86CC.c`](text/sub_6E86CC.c) | returns a constant | `0x6E86CC` | `0x713D3C` | 8 | **byte-exact on both** |
| [`text/sub_6EA390.c`](text/sub_6EA390.c) | returns a constant | `0x6EA390` | `0x715A00` | 8 | **byte-exact on both** |
| [`text/sub_6F1318.c`](text/sub_6F1318.c) | returns a constant | `0x6F1318` | `0x71C988` | 8 | **byte-exact on both** |
| [`text/sub_6F7A80.c`](text/sub_6F7A80.c) | an accessor: a 32-bit field | `0x6F7A80` | `0x7230F0` | 8 | **byte-exact on both** |
| [`text/sub_6F98D0.c`](text/sub_6F98D0.c) | returns a constant | `0x6F98D0` | `0x724F40` | 8 | **byte-exact on both** |
| [`text/sub_6FE0C4.c`](text/sub_6FE0C4.c) | returns a constant | `0x6FE0C4` | `0x729734` | 8 | **byte-exact on both** |
| [`text/sub_6FE0CC.c`](text/sub_6FE0CC.c) | returns a constant | `0x6FE0CC` | `0x72973C` | 8 | **byte-exact on both** |
| [`text/sub_6FE150.c`](text/sub_6FE150.c) | returns a constant | `0x6FE150` | `0x7297C0` | 8 | **byte-exact on both** |
| [`text/sub_6FE2C0.c`](text/sub_6FE2C0.c) | returns a constant | `0x6FE2C0` | `0x729930` | 8 | **byte-exact on both** |
| [`text/sub_6FE2EC.c`](text/sub_6FE2EC.c) | returns a constant | `0x6FE2EC` | `0x72995C` | 8 | **byte-exact on both** |
| [`text/sub_6FE2F4.c`](text/sub_6FE2F4.c) | returns a constant | `0x6FE2F4` | `0x729964` | 8 | **byte-exact on both** |
| [`text/sub_6FE2FC.c`](text/sub_6FE2FC.c) | returns a constant | `0x6FE2FC` | `0x72996C` | 8 | **byte-exact on both** |
| [`text/sub_6FE368.c`](text/sub_6FE368.c) | returns a constant | `0x6FE368` | `0x7299D8` | 8 | **byte-exact on both** |
| [`text/sub_6FE478.c`](text/sub_6FE478.c) | returns a constant | `0x6FE478` | `0x729AE8` | 8 | **byte-exact on both** |
| [`text/sub_6FE4C0.c`](text/sub_6FE4C0.c) | returns a constant | `0x6FE4C0` | `0x729B30` | 8 | **byte-exact on both** |
| [`text/sub_712D54.c`](text/sub_712D54.c) | a setter: a 32-bit field | `0x712D54` | `0x73E3C4` | 8 | **byte-exact on both** |
| [`text/sub_712D5C.c`](text/sub_712D5C.c) | a setter: a 32-bit field | `0x712D5C` | `0x73E3CC` | 8 | **byte-exact on both** |
| [`text/sub_714690.c`](text/sub_714690.c) | a setter: a 32-bit field | `0x714690` | `0x73FD00` | 8 | **byte-exact on both** |
| [`text/sub_71F794.c`](text/sub_71F794.c) | returns a constant | `0x71F794` | `0x74AE04` | 8 | **byte-exact on both** |
| [`text/sub_720A68.c`](text/sub_720A68.c) | an accessor: a 32-bit field | `0x720A68` | `0x74C0D8` | 8 | **byte-exact on both** |
| [`text/sub_7340F8.c`](text/sub_7340F8.c) | an accessor: a 32-bit field | `0x7340F8` | `0x75F534` | 8 | **byte-exact on both** |
| [`text/sub_743178.c`](text/sub_743178.c) | a setter: a 32-bit field | `0x743178` | `0x76E5B4` | 8 | **byte-exact on both** |
| [`text/sub_743180.c`](text/sub_743180.c) | an accessor: a 32-bit field | `0x743180` | `0x76E5BC` | 8 | **byte-exact on both** |
| [`text/sub_769C6C.c`](text/sub_769C6C.c) | an accessor: a 32-bit field | `0x769C6C` | `0x7950A8` | 8 | **byte-exact on both** |
| [`text/sub_769DF8.c`](text/sub_769DF8.c) | an accessor: a 32-bit field | `0x769DF8` | `0x795234` | 8 | **byte-exact on both** |
| [`text/sub_769E00.c`](text/sub_769E00.c) | an accessor: a 32-bit field | `0x769E00` | `0x79523C` | 8 | **byte-exact on both** |
| [`text/sub_76F188.c`](text/sub_76F188.c) | an accessor: a 32-bit field | `0x76F188` | `0x79A5C4` | 8 | **byte-exact on both** |
| [`text/sub_76F190.c`](text/sub_76F190.c) | an accessor: a 32-bit field | `0x76F190` | `0x79A5CC` | 8 | **byte-exact on both** |
| [`text/sub_76F540.c`](text/sub_76F540.c) | an accessor: a 32-bit field | `0x76F540` | `0x79A97C` | 8 | **byte-exact on both** |
| [`text/sub_76F548.c`](text/sub_76F548.c) | an accessor: a 32-bit field | `0x76F548` | `0x79A984` | 8 | **byte-exact on both** |
| [`text/sub_797364.c`](text/sub_797364.c) | returns a constant | `0x797364` | `0x7C27A0` | 8 | **byte-exact on both** |
| [`text/sub_79736C.c`](text/sub_79736C.c) | returns a constant | `0x79736C` | `0x7C27A8` | 8 | **byte-exact on both** |
| [`text/sub_797374.c`](text/sub_797374.c) | returns a constant | `0x797374` | `0x7C27B0` | 8 | **byte-exact on both** |
| [`text/sub_7D3FB4.c`](text/sub_7D3FB4.c) | an accessor: a 32-bit field | `0x7D3FB4` | `0x7FF3F0` | 8 | **byte-exact on both** |
| [`text/sub_7D69B4.c`](text/sub_7D69B4.c) | an accessor: a 32-bit field | `0x7D69B4` | `0x801DF0` | 8 | **byte-exact on both** |
| [`text/sub_7E1E68.c`](text/sub_7E1E68.c) | returns a constant | `0x7E1E68` | `0x80D2A4` | 8 | **byte-exact on both** |
| [`text/sub_7E3EA0.c`](text/sub_7E3EA0.c) | returns a constant | `0x7E3EA0` | `0x80F2D8` | 8 | **byte-exact on both** |
| [`text/sub_7EBEA0.c`](text/sub_7EBEA0.c) | returns a constant | `0x7EBEA0` | `0x8172D8` | 8 | **byte-exact on both** |
| [`text/sub_7EBEA8.c`](text/sub_7EBEA8.c) | returns a constant | `0x7EBEA8` | `0x8172E0` | 8 | **byte-exact on both** |
| [`text/sub_7F9F88.c`](text/sub_7F9F88.c) | returns a constant | `0x7F9F88` | `0x8253C0` | 8 | **byte-exact on both** |
| [`text/sub_7F9F90.c`](text/sub_7F9F90.c) | an accessor: a 32-bit field | `0x7F9F90` | `0x8253C8` | 8 | **byte-exact on both** |
| [`text/sub_828E88.c`](text/sub_828E88.c) | returns a constant | `0x828E88` | `0x854388` | 8 | **byte-exact on both** |
| [`text/sub_8327A0.c`](text/sub_8327A0.c) | returns a constant | `0x8327A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_8327A8.c`](text/sub_8327A8.c) | returns a constant | `0x8327A8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_8345A0.c`](text/sub_8345A0.c) | an accessor: a 32-bit field | `0x8345A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_8345A8.c`](text/sub_8345A8.c) | an accessor: a 32-bit field | `0x8345A8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_8345B0.c`](text/sub_8345B0.c) | a setter: a 32-bit field | `0x8345B0` | `0x85FC18` | 8 | **byte-exact on both** |
| [`text/sub_8345B8.c`](text/sub_8345B8.c) | an accessor: a 32-bit field | `0x8345B8` | `0x85FC20` | 8 | **byte-exact on both** |
| [`text/sub_8345C0.c`](text/sub_8345C0.c) | an accessor: a 32-bit field | `0x8345C0` | `0x85F794` | 8 | **byte-exact on both** |
| [`text/sub_8345C8.c`](text/sub_8345C8.c) | an accessor: a 32-bit field | `0x8345C8` | `0x85F78C` | 8 | **byte-exact on both** |
| [`text/sub_8345D0.c`](text/sub_8345D0.c) | an accessor: a 32-bit field | `0x8345D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_249E0.c`](text/sub_249E0.c) | returns a constant | `0x249E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5F258.c`](text/sub_5F258.c) | returns a constant | `0x5F258` | - | 8 | **byte-exact on the disc** |
| [`text/sub_69888.c`](text/sub_69888.c) | returns a float constant, from the TOC | `0x69888` | - | 8 | **byte-exact on the disc** |
| [`text/sub_69890.c`](text/sub_69890.c) | returns a float constant, from the TOC | `0x69890` | - | 8 | **byte-exact on the disc** |
| [`text/sub_7AC90.c`](text/sub_7AC90.c) | returns a constant | `0x7AC90` | - | 8 | **byte-exact on the disc** |
| [`text/sub_7B350.c`](text/sub_7B350.c) | an accessor: a global's address | `0x7B350` | - | 8 | **byte-exact on the disc** |
| [`text/sub_7FC28.c`](text/sub_7FC28.c) | an accessor: a global's address | `0x7FC28` | - | 8 | **byte-exact on the disc** |
| [`text/sub_BE258.c`](text/sub_BE258.c) | returns a float constant, from the TOC | `0xBE258` | - | 8 | **byte-exact on the disc** |
| [`text/sub_E0960.c`](text/sub_E0960.c) | returns a float constant, from the TOC | `0xE0960` | - | 8 | **byte-exact on the disc** |
| [`text/sub_E0968.c`](text/sub_E0968.c) | returns a float constant, from the TOC | `0xE0968` | - | 8 | **byte-exact on the disc** |
| [`text/sub_E0970.c`](text/sub_E0970.c) | returns a float constant, from the TOC | `0xE0970` | - | 8 | **byte-exact on the disc** |
| [`text/sub_E0978.c`](text/sub_E0978.c) | returns a float constant, from the TOC | `0xE0978` | - | 8 | **byte-exact on the disc** |
| [`text/sub_E4F20.c`](text/sub_E4F20.c) | returns a float constant, from the TOC | `0xE4F20` | - | 8 | **byte-exact on the disc** |
| [`text/sub_126CC8.c`](text/sub_126CC8.c) | returns a constant | `0x126CC8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_12F2E8.c`](text/sub_12F2E8.c) | returns a constant | `0x12F2E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1393D0.c`](text/sub_1393D0.c) | an accessor: a 32-bit field | `0x1393D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_139A28.c`](text/sub_139A28.c) | returns a float constant, from the TOC | `0x139A28` | - | 8 | **byte-exact on the disc** |
| [`text/sub_139AE0.c`](text/sub_139AE0.c) | an accessor: a 32-bit field | `0x139AE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_170E10.c`](text/sub_170E10.c) | returns a constant | `0x170E10` | - | 8 | **byte-exact on the disc** |
| [`text/sub_173FE8.c`](text/sub_173FE8.c) | returns a float constant, from the TOC | `0x173FE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_173FF0.c`](text/sub_173FF0.c) | returns a float constant, from the TOC | `0x173FF0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_173FF8.c`](text/sub_173FF8.c) | returns a float constant, from the TOC | `0x173FF8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1756D0.c`](text/sub_1756D0.c) | returns a float constant, from the TOC | `0x1756D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_17CF88.c`](text/sub_17CF88.c) | returns a float constant, from the TOC | `0x17CF88` | - | 8 | **byte-exact on the disc** |
| [`text/sub_17E580.c`](text/sub_17E580.c) | returns a constant | `0x17E580` | - | 8 | **byte-exact on the disc** |
| [`text/sub_17E588.c`](text/sub_17E588.c) | returns a constant | `0x17E588` | - | 8 | **byte-exact on the disc** |
| [`text/sub_181F00.c`](text/sub_181F00.c) | returns a float constant, from the TOC | `0x181F00` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1ACFE0.c`](text/sub_1ACFE0.c) | returns a float constant, from the TOC | `0x1ACFE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1D1B30.c`](text/sub_1D1B30.c) | returns a constant | `0x1D1B30` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1FE138.c`](text/sub_1FE138.c) | returns a constant | `0x1FE138` | - | 8 | **byte-exact on the disc** |
| [`text/sub_20A2F8.c`](text/sub_20A2F8.c) | returns a constant | `0x20A2F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_219CB0.c`](text/sub_219CB0.c) | returns a constant | `0x219CB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_235390.c`](text/sub_235390.c) | returns a constant | `0x235390` | - | 8 | **byte-exact on the disc** |
| [`text/sub_2398A0.c`](text/sub_2398A0.c) | returns a constant | `0x2398A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_246570.c`](text/sub_246570.c) | returns a constant | `0x246570` | - | 8 | **byte-exact on the disc** |
| [`text/sub_246580.c`](text/sub_246580.c) | returns a constant | `0x246580` | - | 8 | **byte-exact on the disc** |
| [`text/sub_2CDBF8.c`](text/sub_2CDBF8.c) | an accessor: a global's address | `0x2CDBF8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_305F60.c`](text/sub_305F60.c) | a setter: a 32-bit field | `0x305F60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3411F0.c`](text/sub_3411F0.c) | a setter: a 32-bit field | `0x3411F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_364F60.c`](text/sub_364F60.c) | returns a constant | `0x364F60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_39B740.c`](text/sub_39B740.c) | returns a constant | `0x39B740` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3D20F8.c`](text/sub_3D20F8.c) | returns a constant | `0x3D20F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_429624.c`](text/sub_429624.c) | an empty function | `0x429624` | - | 4 | **byte-exact on the disc** |
| [`text/sub_429628.c`](text/sub_429628.c) | an empty function | `0x429628` | - | 4 | **byte-exact on the disc** |
| [`text/sub_42962C.c`](text/sub_42962C.c) | returns a constant | `0x42962C` | - | 8 | **byte-exact on the disc** |
| [`text/sub_429634.c`](text/sub_429634.c) | an empty function | `0x429634` | - | 4 | **byte-exact on the disc** |
| [`text/sub_429638.c`](text/sub_429638.c) | an empty function | `0x429638` | - | 4 | **byte-exact on the disc** |
| [`text/sub_42963C.c`](text/sub_42963C.c) | an empty function | `0x42963C` | - | 4 | **byte-exact on the disc** |
| [`text/sub_429640.c`](text/sub_429640.c) | an empty function | `0x429640` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4400C0.c`](text/sub_4400C0.c) | an accessor: a 32-bit field | `0x4400C0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_456268.c`](text/sub_456268.c) | returns a constant | `0x456268` | - | 8 | **byte-exact on the disc** |
| [`text/sub_48A020.c`](text/sub_48A020.c) | returns a constant | `0x48A020` | - | 8 | **byte-exact on the disc** |
| [`text/sub_48A9B0.c`](text/sub_48A9B0.c) | an accessor: a global's address | `0x48A9B0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_4919C0.c`](text/sub_4919C0.c) | a setter: two constants | `0x4919C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_4919D0.c`](text/sub_4919D0.c) | a setter: two constants | `0x4919D0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_4919E0.c`](text/sub_4919E0.c) | a setter: a 32-bit field | `0x4919E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_4919E8.c`](text/sub_4919E8.c) | a setter: a 32-bit field | `0x4919E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_491BE8.c`](text/sub_491BE8.c) | an accessor: a 32-bit field | `0x491BE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_501840.c`](text/sub_501840.c) | returns a constant | `0x501840` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B48E8.c`](text/sub_5B48E8.c) | returns a float constant, from the TOC | `0x5B48E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B48F0.c`](text/sub_5B48F0.c) | returns a float constant, from the TOC | `0x5B48F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B48F8.c`](text/sub_5B48F8.c) | returns a float constant, from the TOC | `0x5B48F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B4970.c`](text/sub_5B4970.c) | returns a float constant, from the TOC | `0x5B4970` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5B9380.c`](text/sub_5B9380.c) | returns a float constant, from the TOC | `0x5B9380` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BBB28.c`](text/sub_5BBB28.c) | returns a constant | `0x5BBB28` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5BBB38.c`](text/sub_5BBB38.c) | returns a constant | `0x5BBB38` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5D01A0.c`](text/sub_5D01A0.c) | an accessor: a 16-bit field | `0x5D01A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5D0380.c`](text/sub_5D0380.c) | an accessor: a 16-bit field | `0x5D0380` | - | 8 | **byte-exact on the disc** |
| [`text/sub_61B7B8.c`](text/sub_61B7B8.c) | a setter: two constants | `0x61B7B8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_626F28.c`](text/sub_626F28.c) | an accessor: a global's address | `0x626F28` | - | 8 | **byte-exact on the disc** |
| [`text/sub_62B958.c`](text/sub_62B958.c) | an accessor: a global's address | `0x62B958` | - | 8 | **byte-exact on the disc** |
| [`text/sub_637AF8.c`](text/sub_637AF8.c) | a setter: two constants | `0x637AF8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_637B08.c`](text/sub_637B08.c) | a setter: two constants | `0x637B08` | - | 16 | **byte-exact on the disc** |
| [`text/sub_637B18.c`](text/sub_637B18.c) | a setter: two constants | `0x637B18` | - | 16 | **byte-exact on the disc** |
| [`text/sub_63BD98.c`](text/sub_63BD98.c) | an accessor: a 32-bit field | `0x63BD98` | - | 8 | **byte-exact on the disc** |
| [`text/sub_63BF08.c`](text/sub_63BF08.c) | an accessor: a 32-bit field | `0x63BF08` | - | 8 | **byte-exact on the disc** |
| [`text/sub_63DAC0.c`](text/sub_63DAC0.c) | an accessor: a global's address | `0x63DAC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6426D0.c`](text/sub_6426D0.c) | an accessor: a 32-bit field | `0x6426D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_642AE8.c`](text/sub_642AE8.c) | an accessor: a 32-bit field | `0x642AE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_64D6E8.c`](text/sub_64D6E8.c) | an accessor: a 32-bit field | `0x64D6E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_65C858.c`](text/sub_65C858.c) | a setter: two constants | `0x65C858` | - | 16 | **byte-exact on the disc** |
| [`text/sub_65E818.c`](text/sub_65E818.c) | a setter: two constants | `0x65E818` | - | 16 | **byte-exact on the disc** |
| [`text/sub_65E828.c`](text/sub_65E828.c) | a setter: two constants | `0x65E828` | - | 16 | **byte-exact on the disc** |
| [`text/sub_693F48.c`](text/sub_693F48.c) | an accessor: a 32-bit field | `0x693F48` | - | 8 | **byte-exact on the disc** |
| [`text/sub_693F50.c`](text/sub_693F50.c) | an accessor: a 32-bit field | `0x693F50` | - | 8 | **byte-exact on the disc** |
| [`text/sub_694A68.c`](text/sub_694A68.c) | returns a constant | `0x694A68` | - | 8 | **byte-exact on the disc** |
| [`text/sub_696528.c`](text/sub_696528.c) | returns a float constant, from the TOC | `0x696528` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6A0728.c`](text/sub_6A0728.c) | a setter: two constants | `0x6A0728` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6A0738.c`](text/sub_6A0738.c) | a setter: two constants | `0x6A0738` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6D8F98.c`](text/sub_6D8F98.c) | an accessor: a float global | `0x6D8F98` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6DA164.c`](text/sub_6DA164.c) | an empty function | `0x6DA164` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6EFF80.c`](text/sub_6EFF80.c) | an empty function | `0x6EFF80` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6F162C.c`](text/sub_6F162C.c) | returns a constant | `0x6F162C` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6F5078.c`](text/sub_6F5078.c) | returns a constant | `0x6F5078` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6F5B58.c`](text/sub_6F5B58.c) | an empty function | `0x6F5B58` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6F5B5C.c`](text/sub_6F5B5C.c) | an empty function | `0x6F5B5C` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6F6194.c`](text/sub_6F6194.c) | returns a constant | `0x6F6194` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6F9248.c`](text/sub_6F9248.c) | an empty function | `0x6F9248` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6F9484.c`](text/sub_6F9484.c) | an accessor: a global's address | `0x6F9484` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6F98D8.c`](text/sub_6F98D8.c) | an empty function | `0x6F98D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_704FAC.c`](text/sub_704FAC.c) | a wrapper | `0x704FAC` | - | 40 | **byte-exact on the disc** |
| [`text/sub_712EB0.c`](text/sub_712EB0.c) | an empty function | `0x712EB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_714140.c`](text/sub_714140.c) | an empty function | `0x714140` | - | 4 | **byte-exact on the disc** |
| [`text/sub_714144.c`](text/sub_714144.c) | an empty function | `0x714144` | - | 4 | **byte-exact on the disc** |
| [`text/sub_757CFC.c`](text/sub_757CFC.c) | an empty function | `0x757CFC` | - | 4 | **byte-exact on the disc** |
| [`text/sub_757F04.c`](text/sub_757F04.c) | an empty function | `0x757F04` | - | 4 | **byte-exact on the disc** |
| [`text/sub_75885C.c`](text/sub_75885C.c) | an empty function | `0x75885C` | - | 4 | **byte-exact on the disc** |
| [`text/sub_758860.c`](text/sub_758860.c) | an empty function | `0x758860` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7603C0.c`](text/sub_7603C0.c) | an empty function | `0x7603C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7603C4.c`](text/sub_7603C4.c) | an empty function | `0x7603C4` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7603C8.c`](text/sub_7603C8.c) | an empty function | `0x7603C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7603CC.c`](text/sub_7603CC.c) | an empty function | `0x7603CC` | - | 4 | **byte-exact on the disc** |
| [`text/sub_765640.c`](text/sub_765640.c) | an empty function | `0x765640` | - | 4 | **byte-exact on the disc** |
| [`text/sub_773FB0.c`](text/sub_773FB0.c) | a copy: a 32-bit field | `0x773FB0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_773FBC.c`](text/sub_773FBC.c) | an empty function | `0x773FBC` | - | 4 | **byte-exact on the disc** |
| [`text/sub_774210.c`](text/sub_774210.c) | an empty function | `0x774210` | - | 4 | **byte-exact on the disc** |
| [`text/sub_774214.c`](text/sub_774214.c) | an empty function | `0x774214` | - | 4 | **byte-exact on the disc** |
| [`text/sub_775B04.c`](text/sub_775B04.c) | an accessor: a 32-bit field | `0x775B04` | - | 8 | **byte-exact on the disc** |
| [`text/sub_775B0C.c`](text/sub_775B0C.c) | its argument, plus a constant | `0x775B0C` | - | 12 | **byte-exact on the disc** |
| [`text/sub_79B2F4.c`](text/sub_79B2F4.c) | an accessor: a 32-bit field | `0x79B2F4` | - | 8 | **byte-exact on the disc** |
| [`text/sub_7ADB9C.c`](text/sub_7ADB9C.c) | its argument, plus a constant | `0x7ADB9C` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7ADE88.c`](text/sub_7ADE88.c) | an empty function | `0x7ADE88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7B4F24.c`](text/sub_7B4F24.c) | an empty function | `0x7B4F24` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7B4F28.c`](text/sub_7B4F28.c) | an empty function | `0x7B4F28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7E6EB0.c`](text/sub_7E6EB0.c) | a setter: two constants | `0x7E6EB0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7E6EC0.c`](text/sub_7E6EC0.c) | a setter: two constants | `0x7E6EC0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7EDC40.c`](text/sub_7EDC40.c) | an accessor: a global's address | `0x7EDC40` | - | 8 | **byte-exact on the disc** |
| [`text/sub_828660.c`](text/sub_828660.c) | an accessor: a global's address | `0x828660` | - | 8 | **byte-exact on the disc** |
| [`text/sub_828838.c`](text/sub_828838.c) | an accessor: a global's address | `0x828838` | - | 8 | **byte-exact on the disc** |
| [`text/sub_832798.c`](text/sub_832798.c) | returns a constant | `0x832798` | - | 8 | **byte-exact on the disc** |
| [`text/sub_8388A8.c`](text/sub_8388A8.c) | a wrapper | `0x8388A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_226E0.c`](text/sub_226E0.c) | a wrapper | `0x226E0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_36D10.c`](text/sub_36D10.c) | a wrapper | `0x36D10` | - | 36 | **byte-exact on the disc** |
| [`text/sub_37438.c`](text/sub_37438.c) | a wrapper | `0x37438` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A268.c`](text/sub_3A268.c) | a wrapper | `0x3A268` | - | 36 | **byte-exact on the disc** |
| [`text/sub_64AC8.c`](text/sub_64AC8.c) | a wrapper | `0x64AC8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_110A68.c`](text/sub_110A68.c) | a wrapper | `0x110A68` | - | 36 | **byte-exact on the disc** |
| [`text/sub_111C98.c`](text/sub_111C98.c) | a wrapper | `0x111C98` | - | 36 | **byte-exact on the disc** |
| [`text/sub_111CC0.c`](text/sub_111CC0.c) | a wrapper | `0x111CC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_11E890.c`](text/sub_11E890.c) | a wrapper | `0x11E890` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1281F8.c`](text/sub_1281F8.c) | a wrapper | `0x1281F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_132008.c`](text/sub_132008.c) | a wrapper | `0x132008` | - | 36 | **byte-exact on the disc** |
| [`text/sub_13C668.c`](text/sub_13C668.c) | a wrapper | `0x13C668` | - | 36 | **byte-exact on the disc** |
| [`text/sub_13F170.c`](text/sub_13F170.c) | a wrapper | `0x13F170` | - | 36 | **byte-exact on the disc** |
| [`text/sub_141858.c`](text/sub_141858.c) | a wrapper | `0x141858` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1723F8.c`](text/sub_1723F8.c) | a wrapper | `0x1723F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_172420.c`](text/sub_172420.c) | a wrapper | `0x172420` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1759D0.c`](text/sub_1759D0.c) | a wrapper | `0x1759D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_17A298.c`](text/sub_17A298.c) | a wrapper | `0x17A298` | - | 36 | **byte-exact on the disc** |
| [`text/sub_17E3A8.c`](text/sub_17E3A8.c) | a wrapper | `0x17E3A8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_180020.c`](text/sub_180020.c) | a wrapper | `0x180020` | - | 36 | **byte-exact on the disc** |
| [`text/sub_180728.c`](text/sub_180728.c) | a wrapper | `0x180728` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1819D8.c`](text/sub_1819D8.c) | a wrapper | `0x1819D8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1820E8.c`](text/sub_1820E8.c) | a wrapper | `0x1820E8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_186A90.c`](text/sub_186A90.c) | a wrapper | `0x186A90` | - | 36 | **byte-exact on the disc** |
| [`text/sub_189058.c`](text/sub_189058.c) | a wrapper | `0x189058` | - | 36 | **byte-exact on the disc** |
| [`text/sub_198548.c`](text/sub_198548.c) | a wrapper | `0x198548` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1AE350.c`](text/sub_1AE350.c) | a wrapper | `0x1AE350` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1B2A30.c`](text/sub_1B2A30.c) | a wrapper | `0x1B2A30` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1BDF98.c`](text/sub_1BDF98.c) | a wrapper | `0x1BDF98` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1BEBF0.c`](text/sub_1BEBF0.c) | a wrapper | `0x1BEBF0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2095B0.c`](text/sub_2095B0.c) | a wrapper | `0x2095B0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_219A48.c`](text/sub_219A48.c) | a wrapper | `0x219A48` | - | 36 | **byte-exact on the disc** |
| [`text/sub_235210.c`](text/sub_235210.c) | a wrapper | `0x235210` | - | 36 | **byte-exact on the disc** |
| [`text/sub_277548.c`](text/sub_277548.c) | a wrapper | `0x277548` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2776B0.c`](text/sub_2776B0.c) | a wrapper | `0x2776B0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2776D8.c`](text/sub_2776D8.c) | a wrapper | `0x2776D8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2779F8.c`](text/sub_2779F8.c) | a wrapper | `0x2779F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_277AD0.c`](text/sub_277AD0.c) | a wrapper | `0x277AD0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_277C28.c`](text/sub_277C28.c) | a wrapper | `0x277C28` | - | 36 | **byte-exact on the disc** |
| [`text/sub_277CE0.c`](text/sub_277CE0.c) | a wrapper | `0x277CE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_278368.c`](text/sub_278368.c) | a wrapper | `0x278368` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2E3BA0.c`](text/sub_2E3BA0.c) | a wrapper | `0x2E3BA0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2E3C78.c`](text/sub_2E3C78.c) | a wrapper | `0x2E3C78` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2E5530.c`](text/sub_2E5530.c) | a wrapper | `0x2E5530` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2EA6D0.c`](text/sub_2EA6D0.c) | a wrapper | `0x2EA6D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_308680.c`](text/sub_308680.c) | a wrapper | `0x308680` | - | 36 | **byte-exact on the disc** |
| [`text/sub_331528.c`](text/sub_331528.c) | a wrapper | `0x331528` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3424D0.c`](text/sub_3424D0.c) | a wrapper | `0x3424D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_365060.c`](text/sub_365060.c) | a wrapper | `0x365060` | - | 36 | **byte-exact on the disc** |
| [`text/sub_368F68.c`](text/sub_368F68.c) | a wrapper | `0x368F68` | - | 36 | **byte-exact on the disc** |
| [`text/sub_369160.c`](text/sub_369160.c) | a wrapper | `0x369160` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3696C8.c`](text/sub_3696C8.c) | a wrapper | `0x3696C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_37EA90.c`](text/sub_37EA90.c) | a wrapper | `0x37EA90` | - | 36 | **byte-exact on the disc** |
| [`text/sub_384BC0.c`](text/sub_384BC0.c) | a wrapper | `0x384BC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_384FA8.c`](text/sub_384FA8.c) | a wrapper | `0x384FA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_385148.c`](text/sub_385148.c) | a wrapper | `0x385148` | - | 36 | **byte-exact on the disc** |
| [`text/sub_387578.c`](text/sub_387578.c) | a wrapper | `0x387578` | - | 36 | **byte-exact on the disc** |
| [`text/sub_388188.c`](text/sub_388188.c) | a wrapper | `0x388188` | - | 36 | **byte-exact on the disc** |
| [`text/sub_393340.c`](text/sub_393340.c) | a wrapper | `0x393340` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A2AD0.c`](text/sub_3A2AD0.c) | a wrapper | `0x3A2AD0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A2AF8.c`](text/sub_3A2AF8.c) | a wrapper | `0x3A2AF8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_436AC0.c`](text/sub_436AC0.c) | a wrapper | `0x436AC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_436B40.c`](text/sub_436B40.c) | a wrapper | `0x436B40` | - | 36 | **byte-exact on the disc** |
| [`text/sub_436BC0.c`](text/sub_436BC0.c) | a wrapper | `0x436BC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_439C10.c`](text/sub_439C10.c) | a wrapper | `0x439C10` | - | 36 | **byte-exact on the disc** |
| [`text/sub_43BB90.c`](text/sub_43BB90.c) | a wrapper | `0x43BB90` | - | 36 | **byte-exact on the disc** |
| [`text/sub_43C7B0.c`](text/sub_43C7B0.c) | a wrapper | `0x43C7B0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_4418A8.c`](text/sub_4418A8.c) | a wrapper | `0x4418A8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_446CB0.c`](text/sub_446CB0.c) | a wrapper | `0x446CB0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_447B08.c`](text/sub_447B08.c) | a wrapper | `0x447B08` | - | 36 | **byte-exact on the disc** |
| [`text/sub_454888.c`](text/sub_454888.c) | a wrapper | `0x454888` | - | 36 | **byte-exact on the disc** |
| [`text/sub_46FC78.c`](text/sub_46FC78.c) | a wrapper | `0x46FC78` | - | 36 | **byte-exact on the disc** |
| [`text/sub_470510.c`](text/sub_470510.c) | a wrapper | `0x470510` | - | 36 | **byte-exact on the disc** |
| [`text/sub_4747D0.c`](text/sub_4747D0.c) | a wrapper | `0x4747D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_475E58.c`](text/sub_475E58.c) | a wrapper | `0x475E58` | - | 36 | **byte-exact on the disc** |
| [`text/sub_47D4E0.c`](text/sub_47D4E0.c) | a wrapper | `0x47D4E0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_47D508.c`](text/sub_47D508.c) | a wrapper | `0x47D508` | - | 36 | **byte-exact on the disc** |
| [`text/sub_47DF58.c`](text/sub_47DF58.c) | a wrapper | `0x47DF58` | - | 36 | **byte-exact on the disc** |
| [`text/sub_47E920.c`](text/sub_47E920.c) | a wrapper | `0x47E920` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5A6600.c`](text/sub_5A6600.c) | a wrapper | `0x5A6600` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5A6628.c`](text/sub_5A6628.c) | a wrapper | `0x5A6628` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5A6650.c`](text/sub_5A6650.c) | a wrapper | `0x5A6650` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5A6678.c`](text/sub_5A6678.c) | a wrapper | `0x5A6678` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5A7210.c`](text/sub_5A7210.c) | a wrapper | `0x5A7210` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BAAF0.c`](text/sub_5BAAF0.c) | a wrapper | `0x5BAAF0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BABF8.c`](text/sub_5BABF8.c) | a wrapper | `0x5BABF8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BB5C0.c`](text/sub_5BB5C0.c) | a wrapper | `0x5BB5C0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5D1078.c`](text/sub_5D1078.c) | a wrapper | `0x5D1078` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5D1178.c`](text/sub_5D1178.c) | a wrapper | `0x5D1178` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5D11A0.c`](text/sub_5D11A0.c) | a wrapper | `0x5D11A0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5D11C8.c`](text/sub_5D11C8.c) | a wrapper | `0x5D11C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5F5CA8.c`](text/sub_5F5CA8.c) | a wrapper | `0x5F5CA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_61B6A8.c`](text/sub_61B6A8.c) | a wrapper | `0x61B6A8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_632740.c`](text/sub_632740.c) | a wrapper | `0x632740` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6329D0.c`](text/sub_6329D0.c) | a wrapper | `0x6329D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6393C8.c`](text/sub_6393C8.c) | a wrapper | `0x6393C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_659960.c`](text/sub_659960.c) | a wrapper | `0x659960` | - | 36 | **byte-exact on the disc** |
| [`text/sub_67E698.c`](text/sub_67E698.c) | a wrapper | `0x67E698` | - | 36 | **byte-exact on the disc** |
| [`text/sub_696198.c`](text/sub_696198.c) | a wrapper | `0x696198` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6A8E18.c`](text/sub_6A8E18.c) | a wrapper | `0x6A8E18` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6A8EE0.c`](text/sub_6A8EE0.c) | a wrapper | `0x6A8EE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6A8FA8.c`](text/sub_6A8FA8.c) | a wrapper | `0x6A8FA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6B5A00.c`](text/sub_6B5A00.c) | a wrapper | `0x6B5A00` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6B5A28.c`](text/sub_6B5A28.c) | a wrapper | `0x6B5A28` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6B5A50.c`](text/sub_6B5A50.c) | a wrapper | `0x6B5A50` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7EFDE8.c`](text/sub_7EFDE8.c) | a wrapper | `0x7EFDE8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7F12C8.c`](text/sub_7F12C8.c) | a wrapper | `0x7F12C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7F83B8.c`](text/sub_7F83B8.c) | a wrapper | `0x7F83B8` | - | 36 | **byte-exact on the disc** |

**696 byte-exact bodies on the disc, the target; 291 of them matched in
the package too.**  Since 2026-12-08 the target is the disc's build
(`BCUS98127` v02.00).  The first 100 bodies are matched at their address
in each of the two builds, the package's (`NPUA80965` v01.00) included,
with the same source and the same flags (see
[docs/TARGET.md](../docs/TARGET.md)); so are 191 of the fifth wave.  The
other 405 are claimed on the disc only: the column *Package* says `-`.
The aliases of the first 34 keep the package address they were coined
on; [`config/package-to-disc.tsv`](../config/package-to-disc.tsv) gives
every alias its disc address.

**The fourth wave** (2026-12-08) is the first one run on the disc, and
it took the **leaf** functions: no frame, no call, so no link step - an
accessor that returns a field, a setter that stores one, a function that
returns a constant.  Ten shapes were written as ten source forms, read
from the instruction words themselves, and **every** leaf of those shapes
whose extent the module descriptor bounds on both sides - 423 of them -
came out byte for byte on the disc, at `-O2` and at `-O1` alike.  Sixty-six
were promoted, chosen across the ten shapes and the address range, all of
them carried by the package too and matched there with the same source.
Their aliases take the disc address.

What the leaves teach is the types: the code shows them, and a wrong one
fails.  A field returned as it is loaded is unsigned (`lwz`); a signed one
carries the `extsw` the compiler writes for an `int` (`lwz`, `extsw`); a
float is `lfs`, not `lfd`; the address of a member is a 32-bit pointer
(`addi`, `clrldi`).  The gate was checked against those cases: the same
source with the offset moved, the constant changed, `int` for `unsigned
int`, `double` for `float` or a 64-bit integer for the pointer fails.
What the leaves do not show is the level of their file.

**The fifth wave** (2026-12-08) promoted the other **357** leaves of those
shapes - every one of the 423 is now a file - with the same ten forms and
the same header.  It adds nothing to what the leaves teach; it is the
count.  **191** of them are placed in the package by the pairing of the
two builds and match there with the same source.  The other **166** are
claimed on the **disc only**: 163 have bytes that begin from 7 to 118
bounded functions in each build (a `return 0` begins 116 on the disc and
118 in the package), and the pairing places none of those copies; three
are unique on the disc and not placed either.  Each of their headers says so,
and gives the disc's proof alone.  The same negative controls fail on
them: a constant moved by one, an offset by four, `int` for `unsigned
int`.

**The sixth wave** (2026-12-08) took **131** more, all on the disc
only, in two lots.

* **34 read the TOC.**  The first functions that read a global: 22 return
  a float constant the TOC holds (`lfs f1, d(r2)`), 11 return the address
  of a global (`lwz r3, d(r2)`), one returns a float global.  The gate
  links them with their TOC entry at the slot the code reads, and the TOC
  base the module descriptor gives the function; the code and the entry
  are both compared.  The header says so with two lines, `TOC` and
  `Slot`, and each global is placed like a callee, with a `Global` line.
  The same source with the constant changed, the global moved by four,
  the TOC base moved, or no slot given to the link fails.
* **97 come from the sibling project**
  ([`rac8-act-decomp`](https://github.com/llesieur99/rac8-act-decomp),
  GPL-3.0 like this one).  Its accepted sources were compiled with this
  target's compiler, and every one whose code is the bytes of a function
  of the disc - bounded on both sides by the module descriptor, and not
  yet claimed - was taken, renamed to this target's alias: 30 constants,
  30 empty functions, 13 accessors, 13 functions that store two
  constants, 4 setters, and 7 others, two of them wrappers.  The
  sibling's proof is its own; this target's gate is the proof here.  A
  `Source` line in the header names the sibling's file and commit, and a
  section says what was taken and what was changed.

**The seventh wave** (2026-12-08) took **108** wrappers, on the disc
only, whose prologue keeps the link register in `r3`, `r4`, `r5` or `r7`
instead of `r0`.  The cause is a flag of their file,
`-frename-registers`: the register-renaming pass moves the prologue's
copy to the first register the arguments leave free, so the register
says how many arguments the wrapper hands on - none, one, two or four -
and the source is written with them.  The same sources without the flag,
or with one argument more, fail on all 108; the compiler is the
unpatched one.  How the flag was found and shown to be a property of the
file is in [docs/COMPILER.md](../docs/COMPILER.md#the-link-register).

The nine wrappers of the first wave
came from one recipe: the compiler of the right family, the optimisation
level of the file, the link rule and `-falign-functions=4`.  The second
wave added **twenty-three** more, and measured the two rules the first
wave had only guessed at:

* the size of the frame is the number of the callee's arguments - `0x70`
  for up to eight, `0x80` for nine, whose last argument is floating
  point;
* the order of the epilogue is the level of the file - the stack pointer
  first at `-O2`, the link register first at `-O1`.

The prototypes are inferences, and they say so: the number of arguments
is read from the frame of the caller, and the types from the body of the
routine that is called - the registers it reads are the arguments it
uses.

When a file lands here it holds:

* one function, and nothing else;
* the behaviour of the retail function, including its bugs;
* the types and the names the evidence supports, with the alias marked as
  an alias;
* no assembly, no inline assembly, no fixed-register bindings, no raw
  instruction words.

The layout follows the executable's own structure: the area a function
belongs to becomes a directory, and the file is named after the function.
