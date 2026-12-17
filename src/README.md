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
| [`text/sub_109B40.c`](text/sub_109B40.c) | an accessor: a 32-bit field | `0x109B40` | - | 8 | **byte-exact on the disc** |
| [`text/sub_10DF20.c`](text/sub_10DF20.c) | returns a constant | `0x10DF20` | - | 8 | **byte-exact on the disc** |
| [`text/sub_10DFB0.c`](text/sub_10DFB0.c) | returns a constant | `0x10DFB0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_110988.c`](text/sub_110988.c) | returns a constant | `0x110988` | - | 8 | **byte-exact on the disc** |
| [`text/sub_111788.c`](text/sub_111788.c) | returns a constant | `0x111788` | - | 8 | **byte-exact on the disc** |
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
| [`text/sub_142A40.c`](text/sub_142A40.c) | an accessor: a 32-bit field | `0x142A40` | `0x14E8D0` | 8 | **byte-exact on both** |
| [`text/sub_147D40.c`](text/sub_147D40.c) | an accessor: a 32-bit field | `0x147D40` | `0x154280` | 8 | **byte-exact on both** |
| [`text/sub_149BC0.c`](text/sub_149BC0.c) | an accessor: a 32-bit field | `0x149BC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_14E780.c`](text/sub_14E780.c) | an accessor: a 32-bit field | `0x14E780` | - | 8 | **byte-exact on the disc** |
| [`text/sub_153CA8.c`](text/sub_153CA8.c) | an accessor: a 32-bit field | `0x153CA8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_156600.c`](text/sub_156600.c) | an accessor: a 32-bit field | `0x156600` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1581E8.c`](text/sub_1581E8.c) | an accessor: a 32-bit field | `0x1581E8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_159400.c`](text/sub_159400.c) | an accessor: a 32-bit field | `0x159400` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15BE78.c`](text/sub_15BE78.c) | an accessor: a 32-bit field | `0x15BE78` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15D130.c`](text/sub_15D130.c) | returns a constant | `0x15D130` | - | 8 | **byte-exact on the disc** |
| [`text/sub_15F990.c`](text/sub_15F990.c) | an accessor: a 32-bit field | `0x15F990` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1607B8.c`](text/sub_1607B8.c) | an accessor: a 32-bit field | `0x1607B8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_163018.c`](text/sub_163018.c) | an accessor: a 32-bit field | `0x163018` | - | 8 | **byte-exact on the disc** |
| [`text/sub_164EA0.c`](text/sub_164EA0.c) | an accessor: a 32-bit field | `0x164EA0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1685A0.c`](text/sub_1685A0.c) | an accessor: a 32-bit field | `0x1685A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_169DB8.c`](text/sub_169DB8.c) | an accessor: a 32-bit field | `0x169DB8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16AFC0.c`](text/sub_16AFC0.c) | an accessor: a 32-bit field | `0x16AFC0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16E040.c`](text/sub_16E040.c) | an accessor: a 32-bit field | `0x16E040` | - | 8 | **byte-exact on the disc** |
| [`text/sub_16F378.c`](text/sub_16F378.c) | an accessor: a 32-bit field | `0x16F378` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1723F0.c`](text/sub_1723F0.c) | an accessor: a 32-bit field | `0x1723F0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1724A0.c`](text/sub_1724A0.c) | an accessor: a 32-bit field | `0x1724A0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1740B0.c`](text/sub_1740B0.c) | an accessor: a 32-bit field | `0x1740B0` | - | 8 | **byte-exact on the disc** |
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
| [`text/sub_148E0.c`](text/sub_148E0.c) | a setter | `0x148E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_148F0.c`](text/sub_148F0.c) | a setter | `0x148F0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_149A0.c`](text/sub_149A0.c) | a routine of two calls | `0x149A0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_157C8.c`](text/sub_157C8.c) | a setter | `0x157C8` | `0x15710` | 16 | **byte-exact on both** |
| [`text/sub_15890.c`](text/sub_15890.c) | a setter | `0x15890` | `0x15844` | 16 | **byte-exact on both** |
| [`text/sub_158A0.c`](text/sub_158A0.c) | a wrapper | `0x158A0` | `0x15854` | 40 | **byte-exact on both** |
| [`text/sub_15910.c`](text/sub_15910.c) | a wrapper | `0x15910` | `0x157A4` | 44 | **byte-exact on both** |
| [`text/sub_159F8.c`](text/sub_159F8.c) | a wrapper | `0x159F8` | `0x157D0` | 44 | **byte-exact on both** |
| [`text/sub_161C8.c`](text/sub_161C8.c) | a wrapper | `0x161C8` | `0x1617C` | 40 | **byte-exact on both** |
| [`text/sub_161F0.c`](text/sub_161F0.c) | a wrapper | `0x161F0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_16518.c`](text/sub_16518.c) | a routine of two calls | `0x16518` | - | 68 | **byte-exact on the disc** |
| [`text/sub_16940.c`](text/sub_16940.c) | a routine of two calls | `0x16940` | - | 68 | **byte-exact on the disc** |
| [`text/sub_16C90.c`](text/sub_16C90.c) | a routine of two calls | `0x16C90` | - | 68 | **byte-exact on the disc** |
| [`text/sub_17828.c`](text/sub_17828.c) | a lookup | `0x17828` | - | 40 | **byte-exact on the disc** |
| [`text/sub_17D58.c`](text/sub_17D58.c) | a lookup | `0x17D58` | - | 40 | **byte-exact on the disc** |
| [`text/sub_17E58.c`](text/sub_17E58.c) | a wrapper | `0x17E58` | `0x17D3C` | 44 | **byte-exact on both** |
| [`text/sub_17E88.c`](text/sub_17E88.c) | a wrapper | `0x17E88` | `0x17D68` | 44 | **byte-exact on both** |
| [`text/sub_18110.c`](text/sub_18110.c) | a wrapper | `0x18110` | `0x17FDC` | 44 | **byte-exact on both** |
| [`text/sub_18140.c`](text/sub_18140.c) | a wrapper | `0x18140` | `0x18008` | 44 | **byte-exact on both** |
| [`text/sub_183C8.c`](text/sub_183C8.c) | a lookup | `0x183C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_184C8.c`](text/sub_184C8.c) | a wrapper | `0x184C8` | `0x18374` | 44 | **byte-exact on both** |
| [`text/sub_184F8.c`](text/sub_184F8.c) | a wrapper | `0x184F8` | `0x183A0` | 44 | **byte-exact on both** |
| [`text/sub_19208.c`](text/sub_19208.c) | a lookup | `0x19208` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1A110.c`](text/sub_1A110.c) | a setter | `0x1A110` | `0x1A22C` | 20 | **byte-exact on both** |
| [`text/sub_1A200.c`](text/sub_1A200.c) | a setter | `0x1A200` | `0x1A278` | 12 | **byte-exact on both** |
| [`text/sub_1A448.c`](text/sub_1A448.c) | a setter | `0x1A448` | `0x1A474` | 16 | **byte-exact on both** |
| [`text/sub_1B6B8.c`](text/sub_1B6B8.c) | a wrapper | `0x1B6B8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1C8D0.c`](text/sub_1C8D0.c) | a wrapper | `0x1C8D0` | `0x1C5E0` | 44 | **byte-exact on both** |
| [`text/sub_1F5D8.c`](text/sub_1F5D8.c) | a lookup | `0x1F5D8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_24D38.c`](text/sub_24D38.c) | a wrapper | `0x24D38` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25378.c`](text/sub_25378.c) | a wrapper | `0x25378` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25A78.c`](text/sub_25A78.c) | a wrapper | `0x25A78` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25AA0.c`](text/sub_25AA0.c) | a wrapper | `0x25AA0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25AC8.c`](text/sub_25AC8.c) | a wrapper | `0x25AC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25AF0.c`](text/sub_25AF0.c) | a wrapper | `0x25AF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25B18.c`](text/sub_25B18.c) | a wrapper | `0x25B18` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25B40.c`](text/sub_25B40.c) | a wrapper | `0x25B40` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25B68.c`](text/sub_25B68.c) | a wrapper | `0x25B68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25B90.c`](text/sub_25B90.c) | a wrapper | `0x25B90` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25BB8.c`](text/sub_25BB8.c) | a wrapper | `0x25BB8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25BE0.c`](text/sub_25BE0.c) | a wrapper | `0x25BE0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25C08.c`](text/sub_25C08.c) | a wrapper | `0x25C08` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25EC8.c`](text/sub_25EC8.c) | a routine of two calls | `0x25EC8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_25F48.c`](text/sub_25F48.c) | a wrapper | `0x25F48` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25F70.c`](text/sub_25F70.c) | a wrapper | `0x25F70` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25F98.c`](text/sub_25F98.c) | a wrapper | `0x25F98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25FC0.c`](text/sub_25FC0.c) | a wrapper | `0x25FC0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25FE8.c`](text/sub_25FE8.c) | a wrapper | `0x25FE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26010.c`](text/sub_26010.c) | a routine of three calls | `0x26010` | `0x259E0` | 56 | **byte-exact on both** |
| [`text/sub_26220.c`](text/sub_26220.c) | a wrapper | `0x26220` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26248.c`](text/sub_26248.c) | a wrapper | `0x26248` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26270.c`](text/sub_26270.c) | a wrapper | `0x26270` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26298.c`](text/sub_26298.c) | a wrapper | `0x26298` | - | 40 | **byte-exact on the disc** |
| [`text/sub_262C0.c`](text/sub_262C0.c) | a wrapper | `0x262C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_262E8.c`](text/sub_262E8.c) | a wrapper | `0x262E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26310.c`](text/sub_26310.c) | a wrapper | `0x26310` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26338.c`](text/sub_26338.c) | a wrapper | `0x26338` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26360.c`](text/sub_26360.c) | a wrapper | `0x26360` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26388.c`](text/sub_26388.c) | a wrapper | `0x26388` | - | 40 | **byte-exact on the disc** |
| [`text/sub_263B0.c`](text/sub_263B0.c) | a wrapper | `0x263B0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_263D8.c`](text/sub_263D8.c) | a wrapper | `0x263D8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_26400.c`](text/sub_26400.c) | a wrapper | `0x26400` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26430.c`](text/sub_26430.c) | a wrapper | `0x26430` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26460.c`](text/sub_26460.c) | a wrapper | `0x26460` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26490.c`](text/sub_26490.c) | a wrapper | `0x26490` | - | 40 | **byte-exact on the disc** |
| [`text/sub_264B8.c`](text/sub_264B8.c) | a wrapper | `0x264B8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_264E8.c`](text/sub_264E8.c) | a wrapper | `0x264E8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26518.c`](text/sub_26518.c) | a wrapper | `0x26518` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26548.c`](text/sub_26548.c) | a wrapper | `0x26548` | - | 44 | **byte-exact on the disc** |
| [`text/sub_26578.c`](text/sub_26578.c) | a wrapper | `0x26578` | - | 40 | **byte-exact on the disc** |
| [`text/sub_265A0.c`](text/sub_265A0.c) | a wrapper | `0x265A0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_269A8.c`](text/sub_269A8.c) | a wrapper | `0x269A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_269D0.c`](text/sub_269D0.c) | a wrapper | `0x269D0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_36CE8.c`](text/sub_36CE8.c) | a wrapper | `0x36CE8` | `0x367B0` | 40 | **byte-exact on both** |
| [`text/sub_36D38.c`](text/sub_36D38.c) | a wrapper | `0x36D38` | `0x36754` | 52 | **byte-exact on both** |
| [`text/sub_36D70.c`](text/sub_36D70.c) | a wrapper | `0x36D70` | `0x36720` | 52 | **byte-exact on both** |
| [`text/sub_36DA8.c`](text/sub_36DA8.c) | a wrapper | `0x36DA8` | `0x366EC` | 52 | **byte-exact on both** |
| [`text/sub_37118.c`](text/sub_37118.c) | a wrapper | `0x37118` | - | 40 | **byte-exact on the disc** |
| [`text/sub_37140.c`](text/sub_37140.c) | a wrapper | `0x37140` | - | 40 | **byte-exact on the disc** |
| [`text/sub_39EC0.c`](text/sub_39EC0.c) | a wrapper | `0x39EC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3AB08.c`](text/sub_3AB08.c) | a wrapper | `0x3AB08` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3BD70.c`](text/sub_3BD70.c) | a routine of two calls | `0x3BD70` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3DD90.c`](text/sub_3DD90.c) | a setter | `0x3DD90` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3DDE8.c`](text/sub_3DDE8.c) | a setter | `0x3DDE8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3E640.c`](text/sub_3E640.c) | a routine of two calls | `0x3E640` | - | 68 | **byte-exact on the disc** |
| [`text/sub_44160.c`](text/sub_44160.c) | a setter | `0x44160` | - | 12 | **byte-exact on the disc** |
| [`text/sub_44B48.c`](text/sub_44B48.c) | a routine of two calls | `0x44B48` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4DB48.c`](text/sub_4DB48.c) | a wrapper | `0x4DB48` | `0x4DB38` | 48 | **byte-exact on both** |
| [`text/sub_582E8.c`](text/sub_582E8.c) | a lookup | `0x582E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_59B08.c`](text/sub_59B08.c) | a lookup | `0x59B08` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5AD38.c`](text/sub_5AD38.c) | a lookup | `0x5AD38` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5C998.c`](text/sub_5C998.c) | a lookup | `0x5C998` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5E9A8.c`](text/sub_5E9A8.c) | a lookup | `0x5E9A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5EB98.c`](text/sub_5EB98.c) | a wrapper | `0x5EB98` | `0x6029C` | 44 | **byte-exact on both** |
| [`text/sub_5EBC8.c`](text/sub_5EBC8.c) | a wrapper | `0x5EBC8` | `0x602C8` | 44 | **byte-exact on both** |
| [`text/sub_5EE38.c`](text/sub_5EE38.c) | a lookup | `0x5EE38` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5F058.c`](text/sub_5F058.c) | a setter | `0x5F058` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5F070.c`](text/sub_5F070.c) | a lookup | `0x5F070` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5F260.c`](text/sub_5F260.c) | a setter | `0x5F260` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5F278.c`](text/sub_5F278.c) | a lookup | `0x5F278` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5FAE8.c`](text/sub_5FAE8.c) | a wrapper | `0x5FAE8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_68428.c`](text/sub_68428.c) | an accessor | `0x68428` | `0x6A250` | 12 | **byte-exact on both** |
| [`text/sub_69910.c`](text/sub_69910.c) | an accessor | `0x69910` | `0x6B604` | 12 | **byte-exact on both** |
| [`text/sub_69B38.c`](text/sub_69B38.c) | a routine of two calls | `0x69B38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6EC40.c`](text/sub_6EC40.c) | a wrapper | `0x6EC40` | - | 44 | **byte-exact on the disc** |
| [`text/sub_729C8.c`](text/sub_729C8.c) | a wrapper | `0x729C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_73C38.c`](text/sub_73C38.c) | a wrapper | `0x73C38` | - | 40 | **byte-exact on the disc** |
| [`text/sub_75A08.c`](text/sub_75A08.c) | a wrapper | `0x75A08` | - | 44 | **byte-exact on the disc** |
| [`text/sub_765A0.c`](text/sub_765A0.c) | a wrapper | `0x765A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_77050.c`](text/sub_77050.c) | a routine of two calls | `0x77050` | - | 68 | **byte-exact on the disc** |
| [`text/sub_78810.c`](text/sub_78810.c) | a wrapper | `0x78810` | - | 44 | **byte-exact on the disc** |
| [`text/sub_79D28.c`](text/sub_79D28.c) | a wrapper | `0x79D28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_79EE8.c`](text/sub_79EE8.c) | a wrapper | `0x79EE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7A920.c`](text/sub_7A920.c) | an accessor | `0x7A920` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7A930.c`](text/sub_7A930.c) | an accessor | `0x7A930` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AC80.c`](text/sub_7AC80.c) | a setter | `0x7AC80` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AD38.c`](text/sub_7AD38.c) | a setter | `0x7AD38` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7ADA0.c`](text/sub_7ADA0.c) | a setter | `0x7ADA0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AE08.c`](text/sub_7AE08.c) | a setter | `0x7AE08` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AE70.c`](text/sub_7AE70.c) | a setter | `0x7AE70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AED8.c`](text/sub_7AED8.c) | a setter | `0x7AED8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7AFC0.c`](text/sub_7AFC0.c) | a setter | `0x7AFC0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7B0A8.c`](text/sub_7B0A8.c) | a setter | `0x7B0A8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7B110.c`](text/sub_7B110.c) | a setter | `0x7B110` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7B178.c`](text/sub_7B178.c) | a setter | `0x7B178` | - | 20 | **byte-exact on the disc** |
| [`text/sub_7B1E8.c`](text/sub_7B1E8.c) | a setter | `0x7B1E8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7B2D0.c`](text/sub_7B2D0.c) | a setter | `0x7B2D0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_7EA88.c`](text/sub_7EA88.c) | a routine of two calls | `0x7EA88` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7FFB0.c`](text/sub_7FFB0.c) | a wrapper | `0x7FFB0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7FFD8.c`](text/sub_7FFD8.c) | a routine of two calls | `0x7FFD8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_80018.c`](text/sub_80018.c) | a wrapper | `0x80018` | - | 36 | **byte-exact on the disc** |
| [`text/sub_BB9D8.c`](text/sub_BB9D8.c) | an initialiser | `0xBB9D8` | `0xC0D4C` | 24 | **byte-exact on both** |
| [`text/sub_BEB88.c`](text/sub_BEB88.c) | a wrapper | `0xBEB88` | `0xC3BB0` | 48 | **byte-exact on both** |
| [`text/sub_BEFD0.c`](text/sub_BEFD0.c) | a routine of two calls | `0xBEFD0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_C0240.c`](text/sub_C0240.c) | a setter | `0xC0240` | - | 20 | **byte-exact on the disc** |
| [`text/sub_C2750.c`](text/sub_C2750.c) | a setter | `0xC2750` | `0xC8354` | 16 | **byte-exact on both** |
| [`text/sub_C2F08.c`](text/sub_C2F08.c) | a setter | `0xC2F08` | `0xC7E1C` | 24 | **byte-exact on both** |
| [`text/sub_C3588.c`](text/sub_C3588.c) | a routine of two calls | `0xC3588` | - | 80 | **byte-exact on the disc** |
| [`text/sub_C6788.c`](text/sub_C6788.c) | a setter | `0xC6788` | `0xCD920` | 20 | **byte-exact on both** |
| [`text/sub_C7548.c`](text/sub_C7548.c) | a setter | `0xC7548` | `0xCE69C` | 12 | **byte-exact on both** |
| [`text/sub_CB548.c`](text/sub_CB548.c) | an accessor | `0xCB548` | `0xD2A60` | 12 | **byte-exact on both** |
| [`text/sub_CC450.c`](text/sub_CC450.c) | a setter | `0xCC450` | - | 12 | **byte-exact on the disc** |
| [`text/sub_D4830.c`](text/sub_D4830.c) | a routine of two calls | `0xD4830` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D4C08.c`](text/sub_D4C08.c) | a routine of two calls | `0xD4C08` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D4FE0.c`](text/sub_D4FE0.c) | a routine of two calls | `0xD4FE0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D5BD8.c`](text/sub_D5BD8.c) | a routine of two calls | `0xD5BD8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D63E0.c`](text/sub_D63E0.c) | a wrapper | `0xD63E0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_D6408.c`](text/sub_D6408.c) | a routine of two calls | `0xD6408` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D79D0.c`](text/sub_D79D0.c) | a routine of two calls | `0xD79D0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_D7D10.c`](text/sub_D7D10.c) | a routine of two calls | `0xD7D10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_E0C40.c`](text/sub_E0C40.c) | a wrapper | `0xE0C40` | `0xE8D7C` | 44 | **byte-exact on both** |
| [`text/sub_E2978.c`](text/sub_E2978.c) | a setter | `0xE2978` | `0xEAECC` | 20 | **byte-exact on both** |
| [`text/sub_E3C00.c`](text/sub_E3C00.c) | a wrapper | `0xE3C00` | `0xEC054` | 44 | **byte-exact on both** |
| [`text/sub_E3C30.c`](text/sub_E3C30.c) | a wrapper | `0xE3C30` | `0xEC080` | 44 | **byte-exact on both** |
| [`text/sub_E4FD8.c`](text/sub_E4FD8.c) | a wrapper | `0xE4FD8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E51A0.c`](text/sub_E51A0.c) | a wrapper | `0xE51A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E51D0.c`](text/sub_E51D0.c) | a wrapper | `0xE51D0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E5698.c`](text/sub_E5698.c) | a wrapper | `0xE5698` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E5860.c`](text/sub_E5860.c) | a wrapper | `0xE5860` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E5890.c`](text/sub_E5890.c) | a wrapper | `0xE5890` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E7888.c`](text/sub_E7888.c) | a wrapper | `0xE7888` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E7C00.c`](text/sub_E7C00.c) | a wrapper | `0xE7C00` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E8900.c`](text/sub_E8900.c) | a wrapper | `0xE8900` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E8988.c`](text/sub_E8988.c) | a wrapper | `0xE8988` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E89B8.c`](text/sub_E89B8.c) | a wrapper | `0xE89B8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_E8F98.c`](text/sub_E8F98.c) | a lookup | `0xE8F98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_E8FC0.c`](text/sub_E8FC0.c) | a wrapper | `0xE8FC0` | `0xF18E0` | 44 | **byte-exact on both** |
| [`text/sub_E99B8.c`](text/sub_E99B8.c) | a lookup | `0xE99B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_EA500.c`](text/sub_EA500.c) | a lookup | `0xEA500` | - | 40 | **byte-exact on the disc** |
| [`text/sub_EA7A0.c`](text/sub_EA7A0.c) | a setter | `0xEA7A0` | `0xF2F20` | 20 | **byte-exact on both** |
| [`text/sub_ED208.c`](text/sub_ED208.c) | a routine of two calls | `0xED208` | - | 64 | **byte-exact on the disc** |
| [`text/sub_ED8E8.c`](text/sub_ED8E8.c) | a wrapper | `0xED8E8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_EDFB0.c`](text/sub_EDFB0.c) | a wrapper | `0xEDFB0` | `0xF694C` | 40 | **byte-exact on both** |
| [`text/sub_F1970.c`](text/sub_F1970.c) | a wrapper | `0xF1970` | - | 60 | **byte-exact on the disc** |
| [`text/sub_F8310.c`](text/sub_F8310.c) | a lookup | `0xF8310` | - | 40 | **byte-exact on the disc** |
| [`text/sub_F8FE8.c`](text/sub_F8FE8.c) | a lookup | `0xF8FE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_F9BE8.c`](text/sub_F9BE8.c) | a wrapper | `0xF9BE8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_FAB68.c`](text/sub_FAB68.c) | a wrapper | `0xFAB68` | `0x10372C` | 48 | **byte-exact on both** |
| [`text/sub_FD770.c`](text/sub_FD770.c) | a wrapper | `0xFD770` | - | 44 | **byte-exact on the disc** |
| [`text/sub_100B10.c`](text/sub_100B10.c) | a lookup | `0x100B10` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1028E0.c`](text/sub_1028E0.c) | a lookup | `0x1028E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_102AC8.c`](text/sub_102AC8.c) | a wrapper | `0x102AC8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_102AF8.c`](text/sub_102AF8.c) | a wrapper | `0x102AF8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_102D20.c`](text/sub_102D20.c) | a lookup | `0x102D20` | - | 40 | **byte-exact on the disc** |
| [`text/sub_102E00.c`](text/sub_102E00.c) | a wrapper | `0x102E00` | `0x10C3FC` | 44 | **byte-exact on both** |
| [`text/sub_102E30.c`](text/sub_102E30.c) | a wrapper | `0x102E30` | `0x10C428` | 44 | **byte-exact on both** |
| [`text/sub_103120.c`](text/sub_103120.c) | a lookup | `0x103120` | - | 40 | **byte-exact on the disc** |
| [`text/sub_104C48.c`](text/sub_104C48.c) | a lookup | `0x104C48` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1057B8.c`](text/sub_1057B8.c) | a lookup | `0x1057B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1059A0.c`](text/sub_1059A0.c) | a wrapper | `0x1059A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_106C68.c`](text/sub_106C68.c) | a lookup | `0x106C68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_107798.c`](text/sub_107798.c) | a routine of two calls | `0x107798` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1077E8.c`](text/sub_1077E8.c) | a wrapper | `0x1077E8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1084E8.c`](text/sub_1084E8.c) | a wrapper | `0x1084E8` | `0x111CEC` | 48 | **byte-exact on both** |
| [`text/sub_108AE0.c`](text/sub_108AE0.c) | a lookup | `0x108AE0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_10A0E8.c`](text/sub_10A0E8.c) | a wrapper | `0x10A0E8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_10AB38.c`](text/sub_10AB38.c) | a wrapper | `0x10AB38` | `0x11456C` | 44 | **byte-exact on both** |
| [`text/sub_10AB68.c`](text/sub_10AB68.c) | a wrapper | `0x10AB68` | `0x114598` | 44 | **byte-exact on both** |
| [`text/sub_10BCD8.c`](text/sub_10BCD8.c) | a setter | `0x10BCD8` | `0x1157EC` | 16 | **byte-exact on both** |
| [`text/sub_10CE08.c`](text/sub_10CE08.c) | a wrapper | `0x10CE08` | - | 44 | **byte-exact on the disc** |
| [`text/sub_10D428.c`](text/sub_10D428.c) | a lookup | `0x10D428` | - | 40 | **byte-exact on the disc** |
| [`text/sub_10FC58.c`](text/sub_10FC58.c) | a lookup | `0x10FC58` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1109D8.c`](text/sub_1109D8.c) | a routine of two calls | `0x1109D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_110A20.c`](text/sub_110A20.c) | a routine of two calls | `0x110A20` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1113C8.c`](text/sub_1113C8.c) | a wrapper | `0x1113C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_111C20.c`](text/sub_111C20.c) | a wrapper | `0x111C20` | - | 36 | **byte-exact on the disc** |
| [`text/sub_112510.c`](text/sub_112510.c) | a wrapper | `0x112510` | `0x11C07C` | 40 | **byte-exact on both** |
| [`text/sub_112820.c`](text/sub_112820.c) | a wrapper | `0x112820` | - | 44 | **byte-exact on the disc** |
| [`text/sub_114EB0.c`](text/sub_114EB0.c) | a wrapper | `0x114EB0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_116890.c`](text/sub_116890.c) | a lookup | `0x116890` | - | 40 | **byte-exact on the disc** |
| [`text/sub_116FC8.c`](text/sub_116FC8.c) | a lookup | `0x116FC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_117AE8.c`](text/sub_117AE8.c) | a lookup | `0x117AE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_118328.c`](text/sub_118328.c) | a lookup | `0x118328` | - | 40 | **byte-exact on the disc** |
| [`text/sub_118768.c`](text/sub_118768.c) | a wrapper | `0x118768` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1190C8.c`](text/sub_1190C8.c) | a lookup | `0x1190C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_119CC8.c`](text/sub_119CC8.c) | a lookup | `0x119CC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_119CF0.c`](text/sub_119CF0.c) | a wrapper | `0x119CF0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_119DD8.c`](text/sub_119DD8.c) | a wrapper | `0x119DD8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_11AA58.c`](text/sub_11AA58.c) | a lookup | `0x11AA58` | - | 40 | **byte-exact on the disc** |
| [`text/sub_11D678.c`](text/sub_11D678.c) | a wrapper | `0x11D678` | - | 44 | **byte-exact on the disc** |
| [`text/sub_11D6A8.c`](text/sub_11D6A8.c) | a wrapper | `0x11D6A8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_125E48.c`](text/sub_125E48.c) | a wrapper | `0x125E48` | - | 36 | **byte-exact on the disc** |
| [`text/sub_127488.c`](text/sub_127488.c) | a wrapper | `0x127488` | - | 36 | **byte-exact on the disc** |
| [`text/sub_128C58.c`](text/sub_128C58.c) | a wrapper | `0x128C58` | - | 44 | **byte-exact on the disc** |
| [`text/sub_128C88.c`](text/sub_128C88.c) | a wrapper | `0x128C88` | - | 44 | **byte-exact on the disc** |
| [`text/sub_129300.c`](text/sub_129300.c) | a wrapper | `0x129300` | - | 44 | **byte-exact on the disc** |
| [`text/sub_129330.c`](text/sub_129330.c) | a wrapper | `0x129330` | - | 44 | **byte-exact on the disc** |
| [`text/sub_12B858.c`](text/sub_12B858.c) | a wrapper | `0x12B858` | `0x1361B8` | 44 | **byte-exact on both** |
| [`text/sub_12BE40.c`](text/sub_12BE40.c) | a wrapper | `0x12BE40` | - | 44 | **byte-exact on the disc** |
| [`text/sub_12E838.c`](text/sub_12E838.c) | a routine of two calls | `0x12E838` | - | 64 | **byte-exact on the disc** |
| [`text/sub_133798.c`](text/sub_133798.c) | a lookup | `0x133798` | - | 40 | **byte-exact on the disc** |
| [`text/sub_133EC0.c`](text/sub_133EC0.c) | a lookup | `0x133EC0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1353E8.c`](text/sub_1353E8.c) | a setter | `0x1353E8` | `0x140904` | 20 | **byte-exact on both** |
| [`text/sub_135CD8.c`](text/sub_135CD8.c) | a lookup | `0x135CD8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_136650.c`](text/sub_136650.c) | a setter | `0x136650` | `0x141B38` | 40 | **byte-exact on both** |
| [`text/sub_136E80.c`](text/sub_136E80.c) | a lookup | `0x136E80` | - | 40 | **byte-exact on the disc** |
| [`text/sub_137B60.c`](text/sub_137B60.c) | a lookup | `0x137B60` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1389F8.c`](text/sub_1389F8.c) | a setter | `0x1389F8` | `0x144048` | 12 | **byte-exact on both** |
| [`text/sub_138A08.c`](text/sub_138A08.c) | a wrapper | `0x138A08` | - | 44 | **byte-exact on the disc** |
| [`text/sub_138B70.c`](text/sub_138B70.c) | a wrapper | `0x138B70` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1393C0.c`](text/sub_1393C0.c) | a setter | `0x1393C0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_13BE08.c`](text/sub_13BE08.c) | a setter | `0x13BE08` | `0x1477BC` | 12 | **byte-exact on both** |
| [`text/sub_13BE18.c`](text/sub_13BE18.c) | a wrapper | `0x13BE18` | - | 44 | **byte-exact on the disc** |
| [`text/sub_13BF80.c`](text/sub_13BF80.c) | a wrapper | `0x13BF80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_13C6F0.c`](text/sub_13C6F0.c) | a wrapper | `0x13C6F0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_13E018.c`](text/sub_13E018.c) | a wrapper | `0x13E018` | - | 60 | **byte-exact on the disc** |
| [`text/sub_1406A8.c`](text/sub_1406A8.c) | a wrapper | `0x1406A8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1406D0.c`](text/sub_1406D0.c) | a wrapper | `0x1406D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_141960.c`](text/sub_141960.c) | a lookup | `0x141960` | - | 40 | **byte-exact on the disc** |
| [`text/sub_142168.c`](text/sub_142168.c) | a lookup | `0x142168` | - | 40 | **byte-exact on the disc** |
| [`text/sub_142A18.c`](text/sub_142A18.c) | a lookup | `0x142A18` | - | 40 | **byte-exact on the disc** |
| [`text/sub_144B28.c`](text/sub_144B28.c) | a lookup | `0x144B28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_147D18.c`](text/sub_147D18.c) | a lookup | `0x147D18` | - | 40 | **byte-exact on the disc** |
| [`text/sub_147EA0.c`](text/sub_147EA0.c) | a wrapper | `0x147EA0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_148C40.c`](text/sub_148C40.c) | a lookup | `0x148C40` | - | 40 | **byte-exact on the disc** |
| [`text/sub_149B98.c`](text/sub_149B98.c) | a lookup | `0x149B98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_14B140.c`](text/sub_14B140.c) | a routine of two calls | `0x14B140` | - | 72 | **byte-exact on the disc** |
| [`text/sub_14C3F8.c`](text/sub_14C3F8.c) | a setter | `0x14C3F8` | `0x158CB4` | 12 | **byte-exact on both** |
| [`text/sub_14C408.c`](text/sub_14C408.c) | a lookup | `0x14C408` | - | 40 | **byte-exact on the disc** |
| [`text/sub_14E758.c`](text/sub_14E758.c) | a lookup | `0x14E758` | - | 40 | **byte-exact on the disc** |
| [`text/sub_150718.c`](text/sub_150718.c) | a wrapper | `0x150718` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1524C8.c`](text/sub_1524C8.c) | a wrapper | `0x1524C8` | `0x15F2CC` | 44 | **byte-exact on both** |
| [`text/sub_1524F8.c`](text/sub_1524F8.c) | a wrapper | `0x1524F8` | `0x15F2F8` | 44 | **byte-exact on both** |
| [`text/sub_152928.c`](text/sub_152928.c) | a setter | `0x152928` | `0x15FA7C` | 20 | **byte-exact on both** |
| [`text/sub_152940.c`](text/sub_152940.c) | a lookup | `0x152940` | - | 40 | **byte-exact on the disc** |
| [`text/sub_153558.c`](text/sub_153558.c) | a lookup | `0x153558` | - | 40 | **byte-exact on the disc** |
| [`text/sub_153C80.c`](text/sub_153C80.c) | a lookup | `0x153C80` | - | 40 | **byte-exact on the disc** |
| [`text/sub_154550.c`](text/sub_154550.c) | a wrapper | `0x154550` | `0x160BF0` | 48 | **byte-exact on both** |
| [`text/sub_1565D8.c`](text/sub_1565D8.c) | a lookup | `0x1565D8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_157040.c`](text/sub_157040.c) | a wrapper | `0x157040` | `0x164488` | 48 | **byte-exact on both** |
| [`text/sub_157AF8.c`](text/sub_157AF8.c) | a lookup | `0x157AF8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1581C0.c`](text/sub_1581C0.c) | a lookup | `0x1581C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_159408.c`](text/sub_159408.c) | a lookup | `0x159408` | - | 40 | **byte-exact on the disc** |
| [`text/sub_15B4E8.c`](text/sub_15B4E8.c) | a lookup | `0x15B4E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_15D140.c`](text/sub_15D140.c) | a lookup | `0x15D140` | - | 40 | **byte-exact on the disc** |
| [`text/sub_15F998.c`](text/sub_15F998.c) | a lookup | `0x15F998` | - | 40 | **byte-exact on the disc** |
| [`text/sub_15FA78.c`](text/sub_15FA78.c) | a setter | `0x15FA78` | - | 16 | **byte-exact on the disc** |
| [`text/sub_160790.c`](text/sub_160790.c) | a lookup | `0x160790` | - | 40 | **byte-exact on the disc** |
| [`text/sub_161FD8.c`](text/sub_161FD8.c) | a lookup | `0x161FD8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1627E0.c`](text/sub_1627E0.c) | a lookup | `0x1627E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_162FF0.c`](text/sub_162FF0.c) | a lookup | `0x162FF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_164E78.c`](text/sub_164E78.c) | a lookup | `0x164E78` | - | 40 | **byte-exact on the disc** |
| [`text/sub_166878.c`](text/sub_166878.c) | a lookup | `0x166878` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1669C8.c`](text/sub_1669C8.c) | a wrapper | `0x1669C8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_167638.c`](text/sub_167638.c) | a lookup | `0x167638` | - | 40 | **byte-exact on the disc** |
| [`text/sub_168578.c`](text/sub_168578.c) | a lookup | `0x168578` | - | 40 | **byte-exact on the disc** |
| [`text/sub_16AF98.c`](text/sub_16AF98.c) | a lookup | `0x16AF98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_16B310.c`](text/sub_16B310.c) | a wrapper | `0x16B310` | `0x179080` | 44 | **byte-exact on both** |
| [`text/sub_16CF28.c`](text/sub_16CF28.c) | a lookup | `0x16CF28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_16D858.c`](text/sub_16D858.c) | a lookup | `0x16D858` | - | 40 | **byte-exact on the disc** |
| [`text/sub_16D880.c`](text/sub_16D880.c) | a routine of two calls | `0x16D880` | - | 76 | **byte-exact on the disc** |
| [`text/sub_16D970.c`](text/sub_16D970.c) | a wrapper | `0x16D970` | `0x17BC5C` | 44 | **byte-exact on both** |
| [`text/sub_16D9A0.c`](text/sub_16D9A0.c) | a wrapper | `0x16D9A0` | `0x17BC88` | 44 | **byte-exact on both** |
| [`text/sub_16E018.c`](text/sub_16E018.c) | a lookup | `0x16E018` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1780A0.c`](text/sub_1780A0.c) | a setter | `0x1780A0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_1797E0.c`](text/sub_1797E0.c) | a setter | `0x1797E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1797F0.c`](text/sub_1797F0.c) | a setter | `0x1797F0` | `0x18833C` | 12 | **byte-exact on both** |
| [`text/sub_179830.c`](text/sub_179830.c) | a setter | `0x179830` | `0x188348` | 16 | **byte-exact on both** |
| [`text/sub_17A510.c`](text/sub_17A510.c) | a wrapper | `0x17A510` | `0x188434` | 48 | **byte-exact on both** |
| [`text/sub_17DCE0.c`](text/sub_17DCE0.c) | a setter | `0x17DCE0` | `0x18D044` | 12 | **byte-exact on both** |
| [`text/sub_17DD48.c`](text/sub_17DD48.c) | a setter | `0x17DD48` | `0x18D078` | 32 | **byte-exact on both** |
| [`text/sub_17DD78.c`](text/sub_17DD78.c) | a wrapper | `0x17DD78` | - | 44 | **byte-exact on the disc** |
| [`text/sub_17E590.c`](text/sub_17E590.c) | a wrapper | `0x17E590` | `0x18D944` | 48 | **byte-exact on both** |
| [`text/sub_17FFE0.c`](text/sub_17FFE0.c) | a routine of two calls | `0x17FFE0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1807B8.c`](text/sub_1807B8.c) | a wrapper | `0x1807B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_181748.c`](text/sub_181748.c) | a routine of two calls | `0x181748` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1866C8.c`](text/sub_1866C8.c) | a setter | `0x1866C8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_1866D0.c`](text/sub_1866D0.c) | a setter | `0x1866D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_187138.c`](text/sub_187138.c) | a wrapper | `0x187138` | - | 40 | **byte-exact on the disc** |
| [`text/sub_187160.c`](text/sub_187160.c) | a wrapper | `0x187160` | - | 40 | **byte-exact on the disc** |
| [`text/sub_188E38.c`](text/sub_188E38.c) | a setter | `0x188E38` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1891A0.c`](text/sub_1891A0.c) | a wrapper | `0x1891A0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_18C208.c`](text/sub_18C208.c) | a setter | `0x18C208` | - | 12 | **byte-exact on the disc** |
| [`text/sub_18C400.c`](text/sub_18C400.c) | a wrapper | `0x18C400` | - | 40 | **byte-exact on the disc** |
| [`text/sub_18EE20.c`](text/sub_18EE20.c) | a setter | `0x18EE20` | - | 12 | **byte-exact on the disc** |
| [`text/sub_18EE30.c`](text/sub_18EE30.c) | a setter | `0x18EE30` | `0x19F510` | 12 | **byte-exact on both** |
| [`text/sub_18F670.c`](text/sub_18F670.c) | a wrapper | `0x18F670` | - | 40 | **byte-exact on the disc** |
| [`text/sub_194288.c`](text/sub_194288.c) | a setter | `0x194288` | `0x1A4D14` | 24 | **byte-exact on both** |
| [`text/sub_194310.c`](text/sub_194310.c) | a wrapper | `0x194310` | `0x1A4DBC` | 48 | **byte-exact on both** |
| [`text/sub_194340.c`](text/sub_194340.c) | a wrapper | `0x194340` | `0x1A4DEC` | 44 | **byte-exact on both** |
| [`text/sub_198438.c`](text/sub_198438.c) | a setter | `0x198438` | `0x1A9660` | 12 | **byte-exact on both** |
| [`text/sub_1985F0.c`](text/sub_1985F0.c) | a wrapper | `0x1985F0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_199630.c`](text/sub_199630.c) | a routine of two calls | `0x199630` | - | 68 | **byte-exact on the disc** |
| [`text/sub_199678.c`](text/sub_199678.c) | a routine of two calls | `0x199678` | - | 68 | **byte-exact on the disc** |
| [`text/sub_19B420.c`](text/sub_19B420.c) | a routine of two calls | `0x19B420` | - | 68 | **byte-exact on the disc** |
| [`text/sub_19BED8.c`](text/sub_19BED8.c) | a setter | `0x19BED8` | `0x1AD3C8` | 16 | **byte-exact on both** |
| [`text/sub_19C1A8.c`](text/sub_19C1A8.c) | a setter | `0x19C1A8` | `0x1AD47C` | 16 | **byte-exact on both** |
| [`text/sub_19C1D8.c`](text/sub_19C1D8.c) | a setter | `0x19C1D8` | `0x1AD628` | 16 | **byte-exact on both** |
| [`text/sub_19C1E8.c`](text/sub_19C1E8.c) | a setter | `0x19C1E8` | `0x1AD638` | 12 | **byte-exact on both** |
| [`text/sub_19C778.c`](text/sub_19C778.c) | a wrapper | `0x19C778` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1A1E00.c`](text/sub_1A1E00.c) | a setter | `0x1A1E00` | - | 16 | **byte-exact on the disc** |
| [`text/sub_1A24E8.c`](text/sub_1A24E8.c) | a test | `0x1A24E8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1A2680.c`](text/sub_1A2680.c) | a setter | `0x1A2680` | - | 16 | **byte-exact on the disc** |
| [`text/sub_1A6DB0.c`](text/sub_1A6DB0.c) | a wrapper | `0x1A6DB0` | `0x1B92CC` | 48 | **byte-exact on both** |
| [`text/sub_1A9170.c`](text/sub_1A9170.c) | a setter | `0x1A9170` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1AA150.c`](text/sub_1AA150.c) | a wrapper | `0x1AA150` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1ABAE8.c`](text/sub_1ABAE8.c) | a wrapper | `0x1ABAE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1AD1A0.c`](text/sub_1AD1A0.c) | a routine of three calls | `0x1AD1A0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_1ADE78.c`](text/sub_1ADE78.c) | a test | `0x1ADE78` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1ADF90.c`](text/sub_1ADF90.c) | a setter | `0x1ADF90` | `0x1C1404` | 12 | **byte-exact on both** |
| [`text/sub_1B28A8.c`](text/sub_1B28A8.c) | a routine of four calls | `0x1B28A8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_1B2DF0.c`](text/sub_1B2DF0.c) | a routine of three calls | `0x1B2DF0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1B3A48.c`](text/sub_1B3A48.c) | a setter | `0x1B3A48` | `0x1C7408` | 24 | **byte-exact on both** |
| [`text/sub_1BE040.c`](text/sub_1BE040.c) | a wrapper | `0x1BE040` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1BEC88.c`](text/sub_1BEC88.c) | a wrapper | `0x1BEC88` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1BED08.c`](text/sub_1BED08.c) | a wrapper | `0x1BED08` | `0x1D3558` | 44 | **byte-exact on both** |
| [`text/sub_1BED38.c`](text/sub_1BED38.c) | a wrapper | `0x1BED38` | `0x1D3424` | 48 | **byte-exact on both** |
| [`text/sub_1C00C0.c`](text/sub_1C00C0.c) | a wrapper | `0x1C00C0` | `0x1D4674` | 48 | **byte-exact on both** |
| [`text/sub_1C38B0.c`](text/sub_1C38B0.c) | a routine of two calls | `0x1C38B0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1C7400.c`](text/sub_1C7400.c) | a routine of three calls | `0x1C7400` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1C7598.c`](text/sub_1C7598.c) | a routine of two calls | `0x1C7598` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1CCAA0.c`](text/sub_1CCAA0.c) | a wrapper | `0x1CCAA0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1CCD38.c`](text/sub_1CCD38.c) | a wrapper | `0x1CCD38` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1CCD60.c`](text/sub_1CCD60.c) | a routine of two calls | `0x1CCD60` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1CD488.c`](text/sub_1CD488.c) | a setter | `0x1CD488` | `0x1E262C` | 16 | **byte-exact on both** |
| [`text/sub_1D13C0.c`](text/sub_1D13C0.c) | a routine of two calls | `0x1D13C0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1D1BE8.c`](text/sub_1D1BE8.c) | a wrapper | `0x1D1BE8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D1C10.c`](text/sub_1D1C10.c) | a wrapper | `0x1D1C10` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D1C38.c`](text/sub_1D1C38.c) | a wrapper | `0x1D1C38` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D30F0.c`](text/sub_1D30F0.c) | a wrapper | `0x1D30F0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D35D0.c`](text/sub_1D35D0.c) | a wrapper | `0x1D35D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D35F8.c`](text/sub_1D35F8.c) | a wrapper | `0x1D35F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D3620.c`](text/sub_1D3620.c) | a wrapper | `0x1D3620` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D3648.c`](text/sub_1D3648.c) | a wrapper | `0x1D3648` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1D3670.c`](text/sub_1D3670.c) | a wrapper | `0x1D3670` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D3698.c`](text/sub_1D3698.c) | a wrapper | `0x1D3698` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D36C0.c`](text/sub_1D36C0.c) | a wrapper | `0x1D36C0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1D38E0.c`](text/sub_1D38E0.c) | a setter | `0x1D38E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1D6AA0.c`](text/sub_1D6AA0.c) | a wrapper | `0x1D6AA0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D7078.c`](text/sub_1D7078.c) | a wrapper | `0x1D7078` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D7518.c`](text/sub_1D7518.c) | a routine of two calls | `0x1D7518` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1D7560.c`](text/sub_1D7560.c) | a test | `0x1D7560` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1D8D48.c`](text/sub_1D8D48.c) | a wrapper | `0x1D8D48` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1D8D70.c`](text/sub_1D8D70.c) | a wrapper | `0x1D8D70` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1DB490.c`](text/sub_1DB490.c) | a setter | `0x1DB490` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1E0DE8.c`](text/sub_1E0DE8.c) | a wrapper | `0x1E0DE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1E0E10.c`](text/sub_1E0E10.c) | a wrapper | `0x1E0E10` | - | 60 | **byte-exact on the disc** |
| [`text/sub_1E0EB0.c`](text/sub_1E0EB0.c) | a wrapper | `0x1E0EB0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1E20C8.c`](text/sub_1E20C8.c) | a setter | `0x1E20C8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1E20D8.c`](text/sub_1E20D8.c) | a setter | `0x1E20D8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1E20E8.c`](text/sub_1E20E8.c) | a setter | `0x1E20E8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_1E2120.c`](text/sub_1E2120.c) | a setter | `0x1E2120` | `0x1F7968` | 12 | **byte-exact on both** |
| [`text/sub_1E2140.c`](text/sub_1E2140.c) | an accessor | `0x1E2140` | `0x1F7900` | 12 | **byte-exact on both** |
| [`text/sub_1E21A0.c`](text/sub_1E21A0.c) | an accessor | `0x1E21A0` | `0x1F7B50` | 12 | **byte-exact on both** |
| [`text/sub_1E2288.c`](text/sub_1E2288.c) | an accessor | `0x1E2288` | `0x1F8140` | 12 | **byte-exact on both** |
| [`text/sub_1E2298.c`](text/sub_1E2298.c) | an accessor | `0x1E2298` | `0x1F814C` | 12 | **byte-exact on both** |
| [`text/sub_1E3338.c`](text/sub_1E3338.c) | a routine of two calls | `0x1E3338` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1E85E0.c`](text/sub_1E85E0.c) | a setter | `0x1E85E0` | `0x1FDCF8` | 16 | **byte-exact on both** |
| [`text/sub_1E8948.c`](text/sub_1E8948.c) | a wrapper | `0x1E8948` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1EF368.c`](text/sub_1EF368.c) | a setter | `0x1EF368` | `0x2059C4` | 12 | **byte-exact on both** |
| [`text/sub_1F5B40.c`](text/sub_1F5B40.c) | a wrapper | `0x1F5B40` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1F5B68.c`](text/sub_1F5B68.c) | a wrapper | `0x1F5B68` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1FA708.c`](text/sub_1FA708.c) | a wrapper | `0x1FA708` | - | 60 | **byte-exact on the disc** |
| [`text/sub_1FD520.c`](text/sub_1FD520.c) | a setter | `0x1FD520` | `0x2145CC` | 16 | **byte-exact on both** |
| [`text/sub_204810.c`](text/sub_204810.c) | a wrapper | `0x204810` | - | 40 | **byte-exact on the disc** |
| [`text/sub_206688.c`](text/sub_206688.c) | a wrapper | `0x206688` | - | 40 | **byte-exact on the disc** |
| [`text/sub_20BB20.c`](text/sub_20BB20.c) | a wrapper | `0x20BB20` | - | 48 | **byte-exact on the disc** |
| [`text/sub_20C658.c`](text/sub_20C658.c) | a wrapper | `0x20C658` | - | 40 | **byte-exact on the disc** |
| [`text/sub_20F1B8.c`](text/sub_20F1B8.c) | a wrapper | `0x20F1B8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_211718.c`](text/sub_211718.c) | a wrapper | `0x211718` | - | 36 | **byte-exact on the disc** |
| [`text/sub_211FE0.c`](text/sub_211FE0.c) | a routine of two calls | `0x211FE0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_218778.c`](text/sub_218778.c) | an initialiser | `0x218778` | `0x231738` | 24 | **byte-exact on both** |
| [`text/sub_218790.c`](text/sub_218790.c) | an initialiser | `0x218790` | - | 28 | **byte-exact on the disc** |
| [`text/sub_2187B0.c`](text/sub_2187B0.c) | an initialiser | `0x2187B0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_2187D0.c`](text/sub_2187D0.c) | a setter | `0x2187D0` | `0x23178C` | 24 | **byte-exact on both** |
| [`text/sub_2187E8.c`](text/sub_2187E8.c) | a setter | `0x2187E8` | `0x2317A4` | 20 | **byte-exact on both** |
| [`text/sub_218800.c`](text/sub_218800.c) | a setter | `0x218800` | `0x2317B8` | 12 | **byte-exact on both** |
| [`text/sub_222FA8.c`](text/sub_222FA8.c) | a test | `0x222FA8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_222FC8.c`](text/sub_222FC8.c) | a setter | `0x222FC8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2259D0.c`](text/sub_2259D0.c) | a wrapper | `0x2259D0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_22A2A8.c`](text/sub_22A2A8.c) | a routine of two calls | `0x22A2A8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_22B398.c`](text/sub_22B398.c) | a routine of two calls | `0x22B398` | - | 84 | **byte-exact on the disc** |
| [`text/sub_22C3C8.c`](text/sub_22C3C8.c) | a routine of two calls | `0x22C3C8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_22EAA0.c`](text/sub_22EAA0.c) | a wrapper | `0x22EAA0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_233188.c`](text/sub_233188.c) | an accessor | `0x233188` | - | 12 | **byte-exact on the disc** |
| [`text/sub_234D60.c`](text/sub_234D60.c) | a wrapper | `0x234D60` | - | 40 | **byte-exact on the disc** |
| [`text/sub_236280.c`](text/sub_236280.c) | a setter | `0x236280` | - | 24 | **byte-exact on the disc** |
| [`text/sub_239888.c`](text/sub_239888.c) | a setter | `0x239888` | - | 16 | **byte-exact on the disc** |
| [`text/sub_23B170.c`](text/sub_23B170.c) | a setter | `0x23B170` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2414C0.c`](text/sub_2414C0.c) | an initialiser | `0x2414C0` | `0x25BCA0` | 28 | **byte-exact on both** |
| [`text/sub_2414E0.c`](text/sub_2414E0.c) | a setter | `0x2414E0` | `0x25BCBC` | 20 | **byte-exact on both** |
| [`text/sub_242A48.c`](text/sub_242A48.c) | a wrapper | `0x242A48` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2467B0.c`](text/sub_2467B0.c) | a setter | `0x2467B0` | `0x260864` | 12 | **byte-exact on both** |
| [`text/sub_2467C0.c`](text/sub_2467C0.c) | a setter | `0x2467C0` | `0x260870` | 12 | **byte-exact on both** |
| [`text/sub_24CBF0.c`](text/sub_24CBF0.c) | a routine of two calls | `0x24CBF0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_253DB0.c`](text/sub_253DB0.c) | a setter | `0x253DB0` | `0x26DF5C` | 12 | **byte-exact on both** |
| [`text/sub_257378.c`](text/sub_257378.c) | a setter | `0x257378` | - | 12 | **byte-exact on the disc** |
| [`text/sub_259470.c`](text/sub_259470.c) | a setter | `0x259470` | `0x27391C` | 12 | **byte-exact on both** |
| [`text/sub_25FDF0.c`](text/sub_25FDF0.c) | an accessor | `0x25FDF0` | `0x27A4BC` | 12 | **byte-exact on both** |
| [`text/sub_263CA0.c`](text/sub_263CA0.c) | a setter | `0x263CA0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_263DB8.c`](text/sub_263DB8.c) | an accessor | `0x263DB8` | `0x27E458` | 12 | **byte-exact on both** |
| [`text/sub_263DC8.c`](text/sub_263DC8.c) | an accessor | `0x263DC8` | `0x27E464` | 12 | **byte-exact on both** |
| [`text/sub_265440.c`](text/sub_265440.c) | an accessor | `0x265440` | `0x27F9D8` | 8 | **byte-exact on both** |
| [`text/sub_268580.c`](text/sub_268580.c) | a test | `0x268580` | - | 28 | **byte-exact on the disc** |
| [`text/sub_276DB8.c`](text/sub_276DB8.c) | a setter | `0x276DB8` | `0x291934` | 12 | **byte-exact on both** |
| [`text/sub_276DC8.c`](text/sub_276DC8.c) | a setter | `0x276DC8` | `0x291940` | 12 | **byte-exact on both** |
| [`text/sub_2779D0.c`](text/sub_2779D0.c) | a wrapper | `0x2779D0` | `0x292414` | 40 | **byte-exact on both** |
| [`text/sub_278250.c`](text/sub_278250.c) | a wrapper | `0x278250` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2782B0.c`](text/sub_2782B0.c) | a routine of two calls | `0x2782B0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_278390.c`](text/sub_278390.c) | a wrapper | `0x278390` | `0x291D90` | 40 | **byte-exact on both** |
| [`text/sub_2784B8.c`](text/sub_2784B8.c) | a wrapper | `0x2784B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D1D40.c`](text/sub_2D1D40.c) | a wrapper | `0x2D1D40` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D1D68.c`](text/sub_2D1D68.c) | a wrapper | `0x2D1D68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D3800.c`](text/sub_2D3800.c) | an initialiser | `0x2D3800` | - | 32 | **byte-exact on the disc** |
| [`text/sub_2DB218.c`](text/sub_2DB218.c) | a setter | `0x2DB218` | `0x2F53B4` | 20 | **byte-exact on both** |
| [`text/sub_2E9218.c`](text/sub_2E9218.c) | a setter | `0x2E9218` | `0x303CE0` | 20 | **byte-exact on both** |
| [`text/sub_2FDA30.c`](text/sub_2FDA30.c) | a wrapper | `0x2FDA30` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FFD40.c`](text/sub_2FFD40.c) | a setter | `0x2FFD40` | `0x31B858` | 12 | **byte-exact on both** |
| [`text/sub_2FFD50.c`](text/sub_2FFD50.c) | a setter | `0x2FFD50` | `0x31B878` | 20 | **byte-exact on both** |
| [`text/sub_3073F0.c`](text/sub_3073F0.c) | a wrapper | `0x3073F0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_30D3B0.c`](text/sub_30D3B0.c) | a setter | `0x30D3B0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_30E470.c`](text/sub_30E470.c) | a setter | `0x30E470` | - | 16 | **byte-exact on the disc** |
| [`text/sub_3153C0.c`](text/sub_3153C0.c) | a setter | `0x3153C0` | `0x334200` | 12 | **byte-exact on both** |
| [`text/sub_3153D0.c`](text/sub_3153D0.c) | a setter | `0x3153D0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3192D8.c`](text/sub_3192D8.c) | a setter | `0x3192D8` | `0x338A2C` | 12 | **byte-exact on both** |
| [`text/sub_31A810.c`](text/sub_31A810.c) | an accessor | `0x31A810` | `0x339F30` | 8 | **byte-exact on both** |
| [`text/sub_323588.c`](text/sub_323588.c) | a setter | `0x323588` | `0x3440F0` | 16 | **byte-exact on both** |
| [`text/sub_323598.c`](text/sub_323598.c) | a setter | `0x323598` | `0x344100` | 12 | **byte-exact on both** |
| [`text/sub_327980.c`](text/sub_327980.c) | a setter | `0x327980` | - | 16 | **byte-exact on the disc** |
| [`text/sub_328970.c`](text/sub_328970.c) | a setter | `0x328970` | - | 16 | **byte-exact on the disc** |
| [`text/sub_33CBF8.c`](text/sub_33CBF8.c) | a setter | `0x33CBF8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_361120.c`](text/sub_361120.c) | a setter | `0x361120` | `0x38BA28` | 12 | **byte-exact on both** |
| [`text/sub_361938.c`](text/sub_361938.c) | a setter | `0x361938` | `0x38C310` | 12 | **byte-exact on both** |
| [`text/sub_361D60.c`](text/sub_361D60.c) | a setter | `0x361D60` | `0x38C700` | 20 | **byte-exact on both** |
| [`text/sub_361D78.c`](text/sub_361D78.c) | a setter | `0x361D78` | - | 20 | **byte-exact on the disc** |
| [`text/sub_361DA8.c`](text/sub_361DA8.c) | a setter | `0x361DA8` | `0x38C72C` | 16 | **byte-exact on both** |
| [`text/sub_361DB8.c`](text/sub_361DB8.c) | a setter | `0x361DB8` | `0x38C73C` | 16 | **byte-exact on both** |
| [`text/sub_361DC8.c`](text/sub_361DC8.c) | a setter | `0x361DC8` | `0x38C74C` | 16 | **byte-exact on both** |
| [`text/sub_361DD8.c`](text/sub_361DD8.c) | a setter | `0x361DD8` | `0x38C75C` | 16 | **byte-exact on both** |
| [`text/sub_361DE8.c`](text/sub_361DE8.c) | a setter | `0x361DE8` | `0x38C76C` | 16 | **byte-exact on both** |
| [`text/sub_361DF8.c`](text/sub_361DF8.c) | a setter | `0x361DF8` | `0x38C77C` | 12 | **byte-exact on both** |
| [`text/sub_361E08.c`](text/sub_361E08.c) | a setter | `0x361E08` | `0x38C788` | 16 | **byte-exact on both** |
| [`text/sub_361E18.c`](text/sub_361E18.c) | a setter | `0x361E18` | `0x38C798` | 16 | **byte-exact on both** |
| [`text/sub_361E40.c`](text/sub_361E40.c) | a setter | `0x361E40` | `0x38C7C0` | 12 | **byte-exact on both** |
| [`text/sub_361EF0.c`](text/sub_361EF0.c) | a wrapper | `0x361EF0` | `0x38C69C` | 48 | **byte-exact on both** |
| [`text/sub_3645E0.c`](text/sub_3645E0.c) | a setter | `0x3645E0` | `0x38F240` | 12 | **byte-exact on both** |
| [`text/sub_3645F0.c`](text/sub_3645F0.c) | a setter | `0x3645F0` | `0x38F384` | 20 | **byte-exact on both** |
| [`text/sub_3691C8.c`](text/sub_3691C8.c) | a routine of two calls | `0x3691C8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_369780.c`](text/sub_369780.c) | a routine of two calls | `0x369780` | - | 68 | **byte-exact on the disc** |
| [`text/sub_369AD0.c`](text/sub_369AD0.c) | a setter | `0x369AD0` | `0x394858` | 8 | **byte-exact on both** |
| [`text/sub_376C48.c`](text/sub_376C48.c) | a wrapper | `0x376C48` | `0x3A2D50` | 44 | **byte-exact on both** |
| [`text/sub_385468.c`](text/sub_385468.c) | a routine of two calls | `0x385468` | - | 68 | **byte-exact on the disc** |
| [`text/sub_385800.c`](text/sub_385800.c) | an accessor | `0x385800` | `0x3B23A0` | 8 | **byte-exact on both** |
| [`text/sub_385808.c`](text/sub_385808.c) | a setter | `0x385808` | `0x3B23A8` | 12 | **byte-exact on both** |
| [`text/sub_385818.c`](text/sub_385818.c) | a setter | `0x385818` | `0x3B23B4` | 12 | **byte-exact on both** |
| [`text/sub_388490.c`](text/sub_388490.c) | a setter | `0x388490` | `0x3B52E8` | 12 | **byte-exact on both** |
| [`text/sub_389908.c`](text/sub_389908.c) | a setter | `0x389908` | - | 12 | **byte-exact on the disc** |
| [`text/sub_38C178.c`](text/sub_38C178.c) | a setter | `0x38C178` | `0x3B92D4` | 12 | **byte-exact on both** |
| [`text/sub_393018.c`](text/sub_393018.c) | a setter | `0x393018` | `0x3C02F8` | 8 | **byte-exact on both** |
| [`text/sub_39B8A8.c`](text/sub_39B8A8.c) | a wrapper | `0x39B8A8` | `0x3C8A3C` | 44 | **byte-exact on both** |
| [`text/sub_39DE30.c`](text/sub_39DE30.c) | an initialiser | `0x39DE30` | - | 32 | **byte-exact on the disc** |
| [`text/sub_3A3740.c`](text/sub_3A3740.c) | a setter | `0x3A3740` | `0x3D0F24` | 12 | **byte-exact on both** |
| [`text/sub_3A47B0.c`](text/sub_3A47B0.c) | a setter | `0x3A47B0` | `0x3D20AC` | 12 | **byte-exact on both** |
| [`text/sub_3A47C0.c`](text/sub_3A47C0.c) | a setter | `0x3A47C0` | `0x3D20B8` | 12 | **byte-exact on both** |
| [`text/sub_3A47D0.c`](text/sub_3A47D0.c) | an accessor | `0x3A47D0` | `0x3D20C4` | 12 | **byte-exact on both** |
| [`text/sub_3BE8F8.c`](text/sub_3BE8F8.c) | an accessor | `0x3BE8F8` | `0x3EFD20` | 8 | **byte-exact on both** |
| [`text/sub_3C2F78.c`](text/sub_3C2F78.c) | a setter | `0x3C2F78` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3C2F90.c`](text/sub_3C2F90.c) | a setter | `0x3C2F90` | `0x3F43FC` | 12 | **byte-exact on both** |
| [`text/sub_3C2FA0.c`](text/sub_3C2FA0.c) | a setter | `0x3C2FA0` | `0x3F4484` | 12 | **byte-exact on both** |
| [`text/sub_3C4F70.c`](text/sub_3C4F70.c) | a setter | `0x3C4F70` | `0x3F6524` | 12 | **byte-exact on both** |
| [`text/sub_3CFA98.c`](text/sub_3CFA98.c) | a setter | `0x3CFA98` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3D4688.c`](text/sub_3D4688.c) | a setter | `0x3D4688` | `0x407080` | 20 | **byte-exact on both** |
| [`text/sub_4418D0.c`](text/sub_4418D0.c) | a wrapper | `0x4418D0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_44E278.c`](text/sub_44E278.c) | a setter | `0x44E278` | `0x4813EC` | 8 | **byte-exact on both** |
| [`text/sub_459960.c`](text/sub_459960.c) | a wrapper | `0x459960` | `0x48D184` | 44 | **byte-exact on both** |
| [`text/sub_459990.c`](text/sub_459990.c) | a wrapper | `0x459990` | `0x48D1B0` | 44 | **byte-exact on both** |
| [`text/sub_459DD0.c`](text/sub_459DD0.c) | a setter | `0x459DD0` | `0x48DA40` | 12 | **byte-exact on both** |
| [`text/sub_45A460.c`](text/sub_45A460.c) | a test | `0x45A460` | - | 28 | **byte-exact on the disc** |
| [`text/sub_45A480.c`](text/sub_45A480.c) | a setter | `0x45A480` | `0x48E1C8` | 12 | **byte-exact on both** |
| [`text/sub_45B4E0.c`](text/sub_45B4E0.c) | a setter | `0x45B4E0` | `0x48F72C` | 12 | **byte-exact on both** |
| [`text/sub_466D40.c`](text/sub_466D40.c) | a setter | `0x466D40` | `0x49B7E4` | 20 | **byte-exact on both** |
| [`text/sub_466D68.c`](text/sub_466D68.c) | a test | `0x466D68` | - | 28 | **byte-exact on the disc** |
| [`text/sub_466D88.c`](text/sub_466D88.c) | a test | `0x466D88` | - | 28 | **byte-exact on the disc** |
| [`text/sub_466DA8.c`](text/sub_466DA8.c) | a test | `0x466DA8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_46A4A0.c`](text/sub_46A4A0.c) | an accessor | `0x46A4A0` | `0x49F240` | 12 | **byte-exact on both** |
| [`text/sub_46A4B0.c`](text/sub_46A4B0.c) | an accessor | `0x46A4B0` | `0x49F24C` | 12 | **byte-exact on both** |
| [`text/sub_482380.c`](text/sub_482380.c) | a wrapper | `0x482380` | - | 40 | **byte-exact on the disc** |
| [`text/sub_48BBB8.c`](text/sub_48BBB8.c) | a routine of two calls | `0x48BBB8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_48F4C0.c`](text/sub_48F4C0.c) | an accessor | `0x48F4C0` | `0x4C89C8` | 12 | **byte-exact on both** |
| [`text/sub_48F640.c`](text/sub_48F640.c) | a wrapper | `0x48F640` | `0x4C8CBC` | 40 | **byte-exact on both** |
| [`text/sub_48FCA8.c`](text/sub_48FCA8.c) | a wrapper | `0x48FCA8` | `0x4C8C94` | 40 | **byte-exact on both** |
| [`text/sub_491E40.c`](text/sub_491E40.c) | an accessor | `0x491E40` | `0x4CAF90` | 12 | **byte-exact on both** |
| [`text/sub_491E70.c`](text/sub_491E70.c) | a setter | `0x491E70` | `0x4CAFAC` | 12 | **byte-exact on both** |
| [`text/sub_491EA8.c`](text/sub_491EA8.c) | a setter | `0x491EA8` | `0x4CAFEC` | 24 | **byte-exact on both** |
| [`text/sub_491EC0.c`](text/sub_491EC0.c) | a setter | `0x491EC0` | `0x4CB8EC` | 24 | **byte-exact on both** |
| [`text/sub_492820.c`](text/sub_492820.c) | a setter | `0x492820` | `0x4CB660` | 12 | **byte-exact on both** |
| [`text/sub_492830.c`](text/sub_492830.c) | a setter | `0x492830` | `0x4CB66C` | 12 | **byte-exact on both** |
| [`text/sub_492B10.c`](text/sub_492B10.c) | a setter | `0x492B10` | `0x4CB904` | 24 | **byte-exact on both** |
| [`text/sub_4931F8.c`](text/sub_4931F8.c) | a wrapper | `0x4931F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_493228.c`](text/sub_493228.c) | a wrapper | `0x493228` | - | 44 | **byte-exact on the disc** |
| [`text/sub_4932D8.c`](text/sub_4932D8.c) | a wrapper | `0x4932D8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_4933E0.c`](text/sub_4933E0.c) | a wrapper | `0x4933E0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_493468.c`](text/sub_493468.c) | a wrapper | `0x493468` | `0x4CC1F0` | 40 | **byte-exact on both** |
| [`text/sub_4A9408.c`](text/sub_4A9408.c) | an initialiser | `0x4A9408` | `0x4E1368` | 28 | **byte-exact on both** |
| [`text/sub_4A9428.c`](text/sub_4A9428.c) | an initialiser | `0x4A9428` | `0x4E1384` | 28 | **byte-exact on both** |
| [`text/sub_4F41D8.c`](text/sub_4F41D8.c) | an accessor | `0x4F41D8` | `0x52A368` | 8 | **byte-exact on both** |
| [`text/sub_4F41F8.c`](text/sub_4F41F8.c) | an accessor | `0x4F41F8` | `0x52A388` | 12 | **byte-exact on both** |
| [`text/sub_501E68.c`](text/sub_501E68.c) | a routine of two calls | `0x501E68` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7580BC.c`](text/sub_7580BC.c) | a floating-point comparison | `0x7580BC` | `0x7834F8` | 24 | **byte-exact on both** |
| [`text/sub_79B2DC.c`](text/sub_79B2DC.c) | a signed word comparison | `0x79B2DC` | `0x7C6718` | 24 | **byte-exact on both** |
| [`text/sub_7E7008.c`](text/sub_7E7008.c) | pack four 16-bit fields | `0x7E7008` | `0x812440` | 60 | **byte-exact on both** |
| [`text/sub_510B90.c`](text/sub_510B90.c) | Pack the 6-bit tag, 26-bit middle field and 32-bit low field | `0x510B90` | `0x5454E8` | 28 | **byte-exact on both** |
| [`text/sub_510BB0.c`](text/sub_510BB0.c) | Combine the tag with the low 58 bits of the payload | `0x510BB0` | `0x5454D4` | 20 | **byte-exact on both** |
| [`text/sub_510BC8.c`](text/sub_510BC8.c) | Replace bits 32 through 57 and preserve the rest of the word | `0x510BC8` | `0x545504` | 28 | **byte-exact on both** |
| [`text/sub_510BE8.c`](text/sub_510BE8.c) | Replace the low 32 bits and preserve the high 32 bits | `0x510BE8` | `0x545520` | 24 | **byte-exact on both** |
| [`text/sub_510C00.c`](text/sub_510C00.c) | Replace the low 58 bits and preserve the six-bit tag | `0x510C00` | `0x545538` | 24 | **byte-exact on both** |
| [`text/sub_510C30.c`](text/sub_510C30.c) | Store the tag with all 58 payload bits set | `0x510C30` | `0x545590` | 24 | **byte-exact on both** |
| [`text/sub_510C48.c`](text/sub_510C48.c) | Store the tag with all 58 payload bits set | `0x510C48` | `0x545578` | 24 | **byte-exact on both** |
| [`text/sub_510C70.c`](text/sub_510C70.c) | Pack the 6-bit tag, 26-bit middle field and 32-bit low field | `0x510C70` | `0x5455C4` | 28 | **byte-exact on both** |
| [`text/sub_510C90.c`](text/sub_510C90.c) | Pack the 6-bit tag, 26-bit middle field and 32-bit low field | `0x510C90` | `0x5455A8` | 28 | **byte-exact on both** |
| [`text/sub_510C18.c`](text/sub_510C18.c) | a setter | `0x510C18` | `0x545550` | 8 | **byte-exact on both** |
| [`text/sub_510C20.c`](text/sub_510C20.c) | a setter | `0x510C20` | `0x545558` | 16 | **byte-exact on both** |
| [`text/sub_510C60.c`](text/sub_510C60.c) | a setter | `0x510C60` | `0x545568` | 16 | **byte-exact on both** |
| [`text/sub_536890.c`](text/sub_536890.c) | a setter | `0x536890` | `0x569C60` | 16 | **byte-exact on both** |
| [`text/sub_5A66A0.c`](text/sub_5A66A0.c) | a wrapper | `0x5A66A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5A66D0.c`](text/sub_5A66D0.c) | a wrapper | `0x5A66D0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5A6700.c`](text/sub_5A6700.c) | a wrapper | `0x5A6700` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5A6730.c`](text/sub_5A6730.c) | a wrapper | `0x5A6730` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5A7428.c`](text/sub_5A7428.c) | a setter | `0x5A7428` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5A7448.c`](text/sub_5A7448.c) | a setter | `0x5A7448` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5A7468.c`](text/sub_5A7468.c) | a setter | `0x5A7468` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5A7488.c`](text/sub_5A7488.c) | a setter | `0x5A7488` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5ABD10.c`](text/sub_5ABD10.c) | a routine of four calls | `0x5ABD10` | `0x5D5558` | 60 | **byte-exact on both** |
| [`text/sub_5B3170.c`](text/sub_5B3170.c) | a setter | `0x5B3170` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5B3180.c`](text/sub_5B3180.c) | a setter | `0x5B3180` | `0x5DCA60` | 12 | **byte-exact on both** |
| [`text/sub_5B4988.c`](text/sub_5B4988.c) | a wrapper | `0x5B4988` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5B9158.c`](text/sub_5B9158.c) | a setter | `0x5B9158` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5BAB18.c`](text/sub_5BAB18.c) | a wrapper | `0x5BAB18` | `0x5E39D0` | 40 | **byte-exact on both** |
| [`text/sub_5BABA0.c`](text/sub_5BABA0.c) | a wrapper | `0x5BABA0` | `0x5E3944` | 40 | **byte-exact on both** |
| [`text/sub_5BABC8.c`](text/sub_5BABC8.c) | a wrapper | `0x5BABC8` | `0x5E3918` | 44 | **byte-exact on both** |
| [`text/sub_5BAD48.c`](text/sub_5BAD48.c) | a wrapper | `0x5BAD48` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5BAD70.c`](text/sub_5BAD70.c) | a wrapper | `0x5BAD70` | `0x5E3768` | 40 | **byte-exact on both** |
| [`text/sub_5BAD98.c`](text/sub_5BAD98.c) | a wrapper | `0x5BAD98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5BB260.c`](text/sub_5BB260.c) | a setter | `0x5BB260` | `0x5E3E44` | 8 | **byte-exact on both** |
| [`text/sub_5BB2D8.c`](text/sub_5BB2D8.c) | a setter | `0x5BB2D8` | `0x5E3EBC` | 8 | **byte-exact on both** |
| [`text/sub_5BB5E8.c`](text/sub_5BB5E8.c) | a routine of two calls | `0x5BB5E8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5BB618.c`](text/sub_5BB618.c) | a wrapper | `0x5BB618` | `0x5E4170` | 44 | **byte-exact on both** |
| [`text/sub_5C0568.c`](text/sub_5C0568.c) | a leaf | `0x5C0568` | `0x5E888C` | 12 | **byte-exact on both** |
| [`text/sub_5C3B18.c`](text/sub_5C3B18.c) | an initialiser | `0x5C3B18` | `0x5EC428` | 28 | **byte-exact on both** |
| [`text/sub_5C3E28.c`](text/sub_5C3E28.c) | an initialiser | `0x5C3E28` | `0x5EC608` | 28 | **byte-exact on both** |
| [`text/sub_5C3E48.c`](text/sub_5C3E48.c) | an initialiser | `0x5C3E48` | `0x5EC624` | 28 | **byte-exact on both** |
| [`text/sub_5C59C0.c`](text/sub_5C59C0.c) | a wrapper | `0x5C59C0` | `0x5EDE24` | 40 | **byte-exact on both** |
| [`text/sub_5CE208.c`](text/sub_5CE208.c) | an initialiser | `0x5CE208` | `0x5F6480` | 32 | **byte-exact on both** |
| [`text/sub_5CE228.c`](text/sub_5CE228.c) | an initialiser | `0x5CE228` | `0x5F6548` | 32 | **byte-exact on both** |
| [`text/sub_5CE450.c`](text/sub_5CE450.c) | an initialiser | `0x5CE450` | `0x5F6610` | 36 | **byte-exact on both** |
| [`text/sub_5CE478.c`](text/sub_5CE478.c) | an initialiser | `0x5CE478` | `0x5F6634` | 36 | **byte-exact on both** |
| [`text/sub_5D01A8.c`](text/sub_5D01A8.c) | an accessor | `0x5D01A8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5D0360.c`](text/sub_5D0360.c) | a setter | `0x5D0360` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5D0370.c`](text/sub_5D0370.c) | a setter | `0x5D0370` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5D0388.c`](text/sub_5D0388.c) | a setter | `0x5D0388` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5D0C98.c`](text/sub_5D0C98.c) | a wrapper | `0x5D0C98` | `0x5F8FC8` | 44 | **byte-exact on both** |
| [`text/sub_5D0CC8.c`](text/sub_5D0CC8.c) | a wrapper | `0x5D0CC8` | `0x5F910C` | 44 | **byte-exact on both** |
| [`text/sub_5D0CF8.c`](text/sub_5D0CF8.c) | a wrapper | `0x5D0CF8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D0F50.c`](text/sub_5D0F50.c) | a wrapper | `0x5D0F50` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D0F80.c`](text/sub_5D0F80.c) | a wrapper | `0x5D0F80` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D0FB0.c`](text/sub_5D0FB0.c) | a wrapper | `0x5D0FB0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5D0FE0.c`](text/sub_5D0FE0.c) | a wrapper | `0x5D0FE0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5D1010.c`](text/sub_5D1010.c) | a wrapper | `0x5D1010` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5D1038.c`](text/sub_5D1038.c) | a routine of three calls | `0x5D1038` | `0x5F8FF4` | 64 | **byte-exact on both** |
| [`text/sub_5D11F0.c`](text/sub_5D11F0.c) | a wrapper | `0x5D11F0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1220.c`](text/sub_5D1220.c) | a wrapper | `0x5D1220` | `0x5F9138` | 44 | **byte-exact on both** |
| [`text/sub_5D1250.c`](text/sub_5D1250.c) | a wrapper | `0x5D1250` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1280.c`](text/sub_5D1280.c) | a wrapper | `0x5D1280` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D12B0.c`](text/sub_5D12B0.c) | a wrapper | `0x5D12B0` | `0x5F930C` | 44 | **byte-exact on both** |
| [`text/sub_5D12E0.c`](text/sub_5D12E0.c) | a wrapper | `0x5D12E0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1310.c`](text/sub_5D1310.c) | a wrapper | `0x5D1310` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1340.c`](text/sub_5D1340.c) | a wrapper | `0x5D1340` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1370.c`](text/sub_5D1370.c) | a wrapper | `0x5D1370` | `0x5F93C8` | 44 | **byte-exact on both** |
| [`text/sub_5D13A0.c`](text/sub_5D13A0.c) | a wrapper | `0x5D13A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D13D0.c`](text/sub_5D13D0.c) | a wrapper | `0x5D13D0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D1400.c`](text/sub_5D1400.c) | a wrapper | `0x5D1400` | `0x5F95A8` | 44 | **byte-exact on both** |
| [`text/sub_5D1430.c`](text/sub_5D1430.c) | a wrapper | `0x5D1430` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D14A8.c`](text/sub_5D14A8.c) | a wrapper | `0x5D14A8` | `0x5F964C` | 44 | **byte-exact on both** |
| [`text/sub_5D14D8.c`](text/sub_5D14D8.c) | a wrapper | `0x5D14D8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5D54D0.c`](text/sub_5D54D0.c) | a setter | `0x5D54D0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5EF1E0.c`](text/sub_5EF1E0.c) | a setter | `0x5EF1E0` | `0x6166A0` | 24 | **byte-exact on both** |
| [`text/sub_5EF1F8.c`](text/sub_5EF1F8.c) | a setter | `0x5EF1F8` | `0x6166B8` | 24 | **byte-exact on both** |
| [`text/sub_5EF210.c`](text/sub_5EF210.c) | a setter | `0x5EF210` | `0x616688` | 12 | **byte-exact on both** |
| [`text/sub_5EF220.c`](text/sub_5EF220.c) | a setter | `0x5EF220` | `0x616670` | 12 | **byte-exact on both** |
| [`text/sub_5EF230.c`](text/sub_5EF230.c) | a setter | `0x5EF230` | `0x616694` | 12 | **byte-exact on both** |
| [`text/sub_5EF240.c`](text/sub_5EF240.c) | a setter | `0x5EF240` | `0x61667C` | 12 | **byte-exact on both** |
| [`text/sub_5F47E0.c`](text/sub_5F47E0.c) | a setter | `0x5F47E0` | `0x61BFA4` | 12 | **byte-exact on both** |
| [`text/sub_5F47F0.c`](text/sub_5F47F0.c) | a setter | `0x5F47F0` | `0x61C114` | 12 | **byte-exact on both** |
| [`text/sub_5F5B38.c`](text/sub_5F5B38.c) | an initialiser | `0x5F5B38` | `0x61CDA0` | 24 | **byte-exact on both** |
| [`text/sub_5F5B58.c`](text/sub_5F5B58.c) | an initialiser | `0x5F5B58` | `0x61CDBC` | 24 | **byte-exact on both** |
| [`text/sub_5F5B90.c`](text/sub_5F5B90.c) | an initialiser | `0x5F5B90` | `0x61CDEC` | 28 | **byte-exact on both** |
| [`text/sub_5F5BB0.c`](text/sub_5F5BB0.c) | an initialiser | `0x5F5BB0` | `0x61CE08` | 28 | **byte-exact on both** |
| [`text/sub_5F5BD0.c`](text/sub_5F5BD0.c) | an initialiser | `0x5F5BD0` | `0x61CDD4` | 24 | **byte-exact on both** |
| [`text/sub_5F68D8.c`](text/sub_5F68D8.c) | a setter | `0x5F68D8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5F68F0.c`](text/sub_5F68F0.c) | a setter | `0x5F68F0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5F6998.c`](text/sub_5F6998.c) | a setter | `0x5F6998` | `0x61DB40` | 12 | **byte-exact on both** |
| [`text/sub_5F69A8.c`](text/sub_5F69A8.c) | a setter | `0x5F69A8` | `0x61DBD8` | 12 | **byte-exact on both** |
| [`text/sub_5F69B8.c`](text/sub_5F69B8.c) | an accessor | `0x5F69B8` | `0x61DBE4` | 12 | **byte-exact on both** |
| [`text/sub_5F8A28.c`](text/sub_5F8A28.c) | a wrapper | `0x5F8A28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5F8B00.c`](text/sub_5F8B00.c) | a wrapper | `0x5F8B00` | `0x61FE24` | 44 | **byte-exact on both** |
| [`text/sub_5F9A70.c`](text/sub_5F9A70.c) | a wrapper | `0x5F9A70` | `0x620D6C` | 44 | **byte-exact on both** |
| [`text/sub_5FA6E8.c`](text/sub_5FA6E8.c) | a setter | `0x5FA6E8` | `0x621870` | 20 | **byte-exact on both** |
| [`text/sub_5FA700.c`](text/sub_5FA700.c) | a setter | `0x5FA700` | `0x621884` | 20 | **byte-exact on both** |
| [`text/sub_5FD170.c`](text/sub_5FD170.c) | an accessor | `0x5FD170` | `0x6241F4` | 16 | **byte-exact on both** |
| [`text/sub_5FD180.c`](text/sub_5FD180.c) | an accessor | `0x5FD180` | `0x624204` | 12 | **byte-exact on both** |
| [`text/sub_5FD288.c`](text/sub_5FD288.c) | a setter | `0x5FD288` | `0x624104` | 16 | **byte-exact on both** |
| [`text/sub_5FD590.c`](text/sub_5FD590.c) | an accessor | `0x5FD590` | `0x624210` | 12 | **byte-exact on both** |
| [`text/sub_603140.c`](text/sub_603140.c) | a wrapper | `0x603140` | - | 44 | **byte-exact on the disc** |
| [`text/sub_605588.c`](text/sub_605588.c) | a setter | `0x605588` | `0x62B800` | 48 | **byte-exact on both** |
| [`text/sub_613360.c`](text/sub_613360.c) | an accessor | `0x613360` | `0x6394E4` | 24 | **byte-exact on both** |
| [`text/sub_614538.c`](text/sub_614538.c) | a setter | `0x614538` | `0x63A680` | 24 | **byte-exact on both** |
| [`text/sub_616DA0.c`](text/sub_616DA0.c) | an accessor | `0x616DA0` | `0x63D038` | 8 | **byte-exact on both** |
| [`text/sub_616F18.c`](text/sub_616F18.c) | an initialiser | `0x616F18` | `0x63D040` | 136 | **byte-exact on both** |
| [`text/sub_619C20.c`](text/sub_619C20.c) | a setter | `0x619C20` | `0x63FA1C` | 20 | **byte-exact on both** |
| [`text/sub_619C38.c`](text/sub_619C38.c) | a setter | `0x619C38` | `0x63FA30` | 20 | **byte-exact on both** |
| [`text/sub_61B6D0.c`](text/sub_61B6D0.c) | a setter | `0x61B6D0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_61BF60.c`](text/sub_61BF60.c) | a setter | `0x61BF60` | `0x641D44` | 12 | **byte-exact on both** |
| [`text/sub_61BFC8.c`](text/sub_61BFC8.c) | a setter | `0x61BFC8` | `0x641DA0` | 12 | **byte-exact on both** |
| [`text/sub_61C5F8.c`](text/sub_61C5F8.c) | a setter | `0x61C5F8` | `0x64227C` | 16 | **byte-exact on both** |
| [`text/sub_61C608.c`](text/sub_61C608.c) | a setter | `0x61C608` | `0x64228C` | 16 | **byte-exact on both** |
| [`text/sub_61C668.c`](text/sub_61C668.c) | a setter | `0x61C668` | `0x6422AC` | 12 | **byte-exact on both** |
| [`text/sub_61C760.c`](text/sub_61C760.c) | a setter | `0x61C760` | `0x64236C` | 12 | **byte-exact on both** |
| [`text/sub_61CE08.c`](text/sub_61CE08.c) | a setter | `0x61CE08` | `0x642B20` | 20 | **byte-exact on both** |
| [`text/sub_61E290.c`](text/sub_61E290.c) | an accessor | `0x61E290` | `0x644358` | 12 | **byte-exact on both** |
| [`text/sub_61E2A0.c`](text/sub_61E2A0.c) | a test | `0x61E2A0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_61EA08.c`](text/sub_61EA08.c) | a setter | `0x61EA08` | - | 16 | **byte-exact on the disc** |
| [`text/sub_626B50.c`](text/sub_626B50.c) | a setter | `0x626B50` | `0x64EDA8` | 24 | **byte-exact on both** |
| [`text/sub_626B68.c`](text/sub_626B68.c) | a setter | `0x626B68` | `0x64EDC0` | 24 | **byte-exact on both** |
| [`text/sub_627648.c`](text/sub_627648.c) | a setter | `0x627648` | `0x64F270` | 8 | **byte-exact on both** |
| [`text/sub_627650.c`](text/sub_627650.c) | a setter | `0x627650` | `0x64F278` | 8 | **byte-exact on both** |
| [`text/sub_62C160.c`](text/sub_62C160.c) | a setter | `0x62C160` | `0x653E4C` | 12 | **byte-exact on both** |
| [`text/sub_62C170.c`](text/sub_62C170.c) | a setter | `0x62C170` | `0x653E58` | 12 | **byte-exact on both** |
| [`text/sub_62E050.c`](text/sub_62E050.c) | a wrapper | `0x62E050` | - | 40 | **byte-exact on the disc** |
| [`text/sub_632768.c`](text/sub_632768.c) | a wrapper | `0x632768` | - | 40 | **byte-exact on the disc** |
| [`text/sub_633758.c`](text/sub_633758.c) | a routine of four calls | `0x633758` | - | 84 | **byte-exact on the disc** |
| [`text/sub_6361E8.c`](text/sub_6361E8.c) | a setter | `0x6361E8` | `0x65DA64` | 12 | **byte-exact on both** |
| [`text/sub_6361F8.c`](text/sub_6361F8.c) | a setter | `0x6361F8` | `0x65DA70` | 12 | **byte-exact on both** |
| [`text/sub_637C68.c`](text/sub_637C68.c) | an accessor | `0x637C68` | - | 24 | **byte-exact on the disc** |
| [`text/sub_6393A0.c`](text/sub_6393A0.c) | a wrapper | `0x6393A0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6393F0.c`](text/sub_6393F0.c) | a setter | `0x6393F0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_639578.c`](text/sub_639578.c) | a setter | `0x639578` | `0x6607F4` | 12 | **byte-exact on both** |
| [`text/sub_63B9D8.c`](text/sub_63B9D8.c) | a test | `0x63B9D8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_63C170.c`](text/sub_63C170.c) | a setter | `0x63C170` | `0x66248C` | 12 | **byte-exact on both** |
| [`text/sub_63C180.c`](text/sub_63C180.c) | a setter | `0x63C180` | `0x662498` | 12 | **byte-exact on both** |
| [`text/sub_63C190.c`](text/sub_63C190.c) | a test | `0x63C190` | - | 28 | **byte-exact on the disc** |
| [`text/sub_63CB70.c`](text/sub_63CB70.c) | a wrapper | `0x63CB70` | `0x6627F0` | 40 | **byte-exact on both** |
| [`text/sub_63CB98.c`](text/sub_63CB98.c) | a wrapper | `0x63CB98` | `0x662654` | 40 | **byte-exact on both** |
| [`text/sub_63DA50.c`](text/sub_63DA50.c) | a wrapper | `0x63DA50` | `0x663BBC` | 40 | **byte-exact on both** |
| [`text/sub_6418C8.c`](text/sub_6418C8.c) | a setter | `0x6418C8` | `0x6677D8` | 12 | **byte-exact on both** |
| [`text/sub_641938.c`](text/sub_641938.c) | a setter | `0x641938` | `0x667858` | 12 | **byte-exact on both** |
| [`text/sub_641948.c`](text/sub_641948.c) | a setter | `0x641948` | `0x667864` | 12 | **byte-exact on both** |
| [`text/sub_641998.c`](text/sub_641998.c) | an accessor | `0x641998` | `0x667958` | 16 | **byte-exact on both** |
| [`text/sub_641A60.c`](text/sub_641A60.c) | a wrapper | `0x641A60` | `0x6677E8` | 40 | **byte-exact on both** |
| [`text/sub_642740.c`](text/sub_642740.c) | a wrapper | `0x642740` | - | 44 | **byte-exact on the disc** |
| [`text/sub_64B920.c`](text/sub_64B920.c) | a test | `0x64B920` | - | 28 | **byte-exact on the disc** |
| [`text/sub_64D6C8.c`](text/sub_64D6C8.c) | a test | `0x64D6C8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_658F28.c`](text/sub_658F28.c) | a setter | `0x658F28` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6590C8.c`](text/sub_6590C8.c) | a test | `0x6590C8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_659938.c`](text/sub_659938.c) | a wrapper | `0x659938` | - | 40 | **byte-exact on the disc** |
| [`text/sub_65C840.c`](text/sub_65C840.c) | a setter | `0x65C840` | - | 20 | **byte-exact on the disc** |
| [`text/sub_661D58.c`](text/sub_661D58.c) | a routine of two calls | `0x661D58` | - | 76 | **byte-exact on the disc** |
| [`text/sub_661EF8.c`](text/sub_661EF8.c) | a setter | `0x661EF8` | `0x68AA58` | 12 | **byte-exact on both** |
| [`text/sub_661F08.c`](text/sub_661F08.c) | a setter | `0x661F08` | `0x68AA64` | 12 | **byte-exact on both** |
| [`text/sub_661F50.c`](text/sub_661F50.c) | a setter | `0x661F50` | `0x68AAAC` | 12 | **byte-exact on both** |
| [`text/sub_662FD0.c`](text/sub_662FD0.c) | a setter | `0x662FD0` | `0x68BBAC` | 36 | **byte-exact on both** |
| [`text/sub_662FF8.c`](text/sub_662FF8.c) | a setter | `0x662FF8` | `0x68BC28` | 12 | **byte-exact on both** |
| [`text/sub_6638F8.c`](text/sub_6638F8.c) | an accessor | `0x6638F8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_663AA0.c`](text/sub_663AA0.c) | a wrapper | `0x663AA0` | `0x68BBD0` | 44 | **byte-exact on both** |
| [`text/sub_663AD0.c`](text/sub_663AD0.c) | a wrapper | `0x663AD0` | `0x68BBFC` | 44 | **byte-exact on both** |
| [`text/sub_664910.c`](text/sub_664910.c) | an initialiser | `0x664910` | - | 60 | **byte-exact on the disc** |
| [`text/sub_666D78.c`](text/sub_666D78.c) | a wrapper | `0x666D78` | `0x68FA18` | 44 | **byte-exact on both** |
| [`text/sub_666EB8.c`](text/sub_666EB8.c) | a routine of two calls | `0x666EB8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_666F20.c`](text/sub_666F20.c) | a routine of two calls | `0x666F20` | - | 104 | **byte-exact on the disc** |
| [`text/sub_667ED8.c`](text/sub_667ED8.c) | a routine of three calls | `0x667ED8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_668028.c`](text/sub_668028.c) | a routine of three calls | `0x668028` | - | 92 | **byte-exact on the disc** |
| [`text/sub_668680.c`](text/sub_668680.c) | an accessor | `0x668680` | `0x691190` | 24 | **byte-exact on both** |
| [`text/sub_668CA0.c`](text/sub_668CA0.c) | a wrapper | `0x668CA0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_669060.c`](text/sub_669060.c) | a wrapper | `0x669060` | `0x6915FC` | 48 | **byte-exact on both** |
| [`text/sub_66B918.c`](text/sub_66B918.c) | a setter | `0x66B918` | - | 24 | **byte-exact on the disc** |
| [`text/sub_66BC70.c`](text/sub_66BC70.c) | a routine of two calls | `0x66BC70` | - | 64 | **byte-exact on the disc** |
| [`text/sub_66DF60.c`](text/sub_66DF60.c) | a routine of two calls | `0x66DF60` | - | 68 | **byte-exact on the disc** |
| [`text/sub_66EB48.c`](text/sub_66EB48.c) | a routine of four calls | `0x66EB48` | - | 108 | **byte-exact on the disc** |
| [`text/sub_66EBB8.c`](text/sub_66EBB8.c) | a routine of three calls | `0x66EBB8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_66EC18.c`](text/sub_66EC18.c) | a routine of four calls | `0x66EC18` | - | 108 | **byte-exact on the disc** |
| [`text/sub_66ED38.c`](text/sub_66ED38.c) | a routine of four calls | `0x66ED38` | - | 104 | **byte-exact on the disc** |
| [`text/sub_6700D0.c`](text/sub_6700D0.c) | an accessor | `0x6700D0` | `0x698744` | 8 | **byte-exact on both** |
| [`text/sub_6700D8.c`](text/sub_6700D8.c) | an accessor | `0x6700D8` | `0x69874C` | 12 | **byte-exact on both** |
| [`text/sub_677E98.c`](text/sub_677E98.c) | a routine of three calls | `0x677E98` | - | 76 | **byte-exact on the disc** |
| [`text/sub_678198.c`](text/sub_678198.c) | a routine of three calls | `0x678198` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6781E8.c`](text/sub_6781E8.c) | a routine of three calls | `0x6781E8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6782B0.c`](text/sub_6782B0.c) | a routine of three calls | `0x6782B0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_678300.c`](text/sub_678300.c) | a routine of three calls | `0x678300` | - | 76 | **byte-exact on the disc** |
| [`text/sub_678350.c`](text/sub_678350.c) | a routine of three calls | `0x678350` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6783A0.c`](text/sub_6783A0.c) | a routine of three calls | `0x6783A0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_67F330.c`](text/sub_67F330.c) | a wrapper | `0x67F330` | `0x6A7A40` | 44 | **byte-exact on both** |
| [`text/sub_68DF88.c`](text/sub_68DF88.c) | an accessor | `0x68DF88` | `0x6B43AC` | 12 | **byte-exact on both** |
| [`text/sub_68DF98.c`](text/sub_68DF98.c) | a setter | `0x68DF98` | `0x6B43A0` | 12 | **byte-exact on both** |
| [`text/sub_68F2F8.c`](text/sub_68F2F8.c) | a wrapper | `0x68F2F8` | `0x6B5C04` | 44 | **byte-exact on both** |
| [`text/sub_68FF50.c`](text/sub_68FF50.c) | a setter | `0x68FF50` | - | 20 | **byte-exact on the disc** |
| [`text/sub_68FF68.c`](text/sub_68FF68.c) | a setter | `0x68FF68` | - | 20 | **byte-exact on the disc** |
| [`text/sub_68FF80.c`](text/sub_68FF80.c) | a setter | `0x68FF80` | - | 20 | **byte-exact on the disc** |
| [`text/sub_690028.c`](text/sub_690028.c) | a wrapper | `0x690028` | - | 48 | **byte-exact on the disc** |
| [`text/sub_690670.c`](text/sub_690670.c) | a wrapper | `0x690670` | - | 48 | **byte-exact on the disc** |
| [`text/sub_690758.c`](text/sub_690758.c) | a routine of two calls | `0x690758` | - | 64 | **byte-exact on the disc** |
| [`text/sub_6940B8.c`](text/sub_6940B8.c) | a setter | `0x6940B8` | `0x6BAED4` | 12 | **byte-exact on both** |
| [`text/sub_6940E0.c`](text/sub_6940E0.c) | an accessor | `0x6940E0` | `0x6BAF60` | 12 | **byte-exact on both** |
| [`text/sub_694420.c`](text/sub_694420.c) | an initialiser | `0x694420` | `0x6BB234` | 24 | **byte-exact on both** |
| [`text/sub_694748.c`](text/sub_694748.c) | an accessor | `0x694748` | `0x6BB5C4` | 16 | **byte-exact on both** |
| [`text/sub_694760.c`](text/sub_694760.c) | an accessor | `0x694760` | `0x6BB5DC` | 16 | **byte-exact on both** |
| [`text/sub_69ADF8.c`](text/sub_69ADF8.c) | a setter | `0x69ADF8` | `0x6C2450` | 20 | **byte-exact on both** |
| [`text/sub_69AE10.c`](text/sub_69AE10.c) | a setter | `0x69AE10` | `0x6C2464` | 20 | **byte-exact on both** |
| [`text/sub_69B620.c`](text/sub_69B620.c) | an accessor | `0x69B620` | `0x6C2E74` | 16 | **byte-exact on both** |
| [`text/sub_69B868.c`](text/sub_69B868.c) | an accessor | `0x69B868` | `0x6C2EB0` | 16 | **byte-exact on both** |
| [`text/sub_69B9F8.c`](text/sub_69B9F8.c) | a setter | `0x69B9F8` | `0x6C2F4C` | 12 | **byte-exact on both** |
| [`text/sub_69BA28.c`](text/sub_69BA28.c) | a setter | `0x69BA28` | `0x6C2F74` | 12 | **byte-exact on both** |
| [`text/sub_69FDE8.c`](text/sub_69FDE8.c) | an initialiser | `0x69FDE8` | `0x6C8DF0` | 60 | **byte-exact on both** |
| [`text/sub_69FE28.c`](text/sub_69FE28.c) | an initialiser | `0x69FE28` | `0x6C8E2C` | 60 | **byte-exact on both** |
| [`text/sub_6A06F8.c`](text/sub_6A06F8.c) | a setter | `0x6A06F8` | `0x6C95C0` | 24 | **byte-exact on both** |
| [`text/sub_6A0710.c`](text/sub_6A0710.c) | a setter | `0x6A0710` | `0x6C95D8` | 24 | **byte-exact on both** |
| [`text/sub_6A0768.c`](text/sub_6A0768.c) | a test | `0x6A0768` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6A4778.c`](text/sub_6A4778.c) | a setter | `0x6A4778` | - | 20 | **byte-exact on the disc** |
| [`text/sub_6A4790.c`](text/sub_6A4790.c) | a setter | `0x6A4790` | - | 20 | **byte-exact on the disc** |
| [`text/sub_6A7798.c`](text/sub_6A7798.c) | a wrapper | `0x6A7798` | `0x6D1A3C` | 40 | **byte-exact on both** |
| [`text/sub_6A7C30.c`](text/sub_6A7C30.c) | a routine of three calls | `0x6A7C30` | - | 96 | **byte-exact on the disc** |
| [`text/sub_6A87C0.c`](text/sub_6A87C0.c) | a routine of two calls | `0x6A87C0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A8FD0.c`](text/sub_6A8FD0.c) | a routine of two calls | `0x6A8FD0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_6AA050.c`](text/sub_6AA050.c) | a setter | `0x6AA050` | `0x6D3A38` | 24 | **byte-exact on both** |
| [`text/sub_6AA068.c`](text/sub_6AA068.c) | a setter | `0x6AA068` | `0x6D3A50` | 24 | **byte-exact on both** |
| [`text/sub_6AACD0.c`](text/sub_6AACD0.c) | a setter | `0x6AACD0` | `0x6D470C` | 12 | **byte-exact on both** |
| [`text/sub_6AACE0.c`](text/sub_6AACE0.c) | a setter | `0x6AACE0` | `0x6D4718` | 12 | **byte-exact on both** |
| [`text/sub_6AB5F0.c`](text/sub_6AB5F0.c) | a leaf | `0x6AB5F0` | `0x6D4F70` | 24 | **byte-exact on both** |
| [`text/sub_6AB608.c`](text/sub_6AB608.c) | a leaf | `0x6AB608` | `0x6D4F88` | 20 | **byte-exact on both** |
| [`text/sub_6AB6B0.c`](text/sub_6AB6B0.c) | a leaf | `0x6AB6B0` | `0x6D50AC` | 20 | **byte-exact on both** |
| [`text/sub_6AB6C8.c`](text/sub_6AB6C8.c) | a leaf | `0x6AB6C8` | `0x6D50C0` | 20 | **byte-exact on both** |
| [`text/sub_6AB6E0.c`](text/sub_6AB6E0.c) | a leaf | `0x6AB6E0` | `0x6D50D4` | 20 | **byte-exact on both** |
| [`text/sub_6AB6F8.c`](text/sub_6AB6F8.c) | a leaf | `0x6AB6F8` | `0x6D50E8` | 20 | **byte-exact on both** |
| [`text/sub_6AB710.c`](text/sub_6AB710.c) | a leaf | `0x6AB710` | `0x6D4F9C` | 20 | **byte-exact on both** |
| [`text/sub_6AB728.c`](text/sub_6AB728.c) | a leaf | `0x6AB728` | `0x6D5000` | 20 | **byte-exact on both** |
| [`text/sub_6AB740.c`](text/sub_6AB740.c) | a leaf | `0x6AB740` | `0x6D50FC` | 20 | **byte-exact on both** |
| [`text/sub_6AB758.c`](text/sub_6AB758.c) | a leaf | `0x6AB758` | `0x6D5110` | 20 | **byte-exact on both** |
| [`text/sub_6AB770.c`](text/sub_6AB770.c) | a leaf | `0x6AB770` | `0x6D5014` | 20 | **byte-exact on both** |
| [`text/sub_6AB788.c`](text/sub_6AB788.c) | a leaf | `0x6AB788` | `0x6D5124` | 20 | **byte-exact on both** |
| [`text/sub_6AB7A0.c`](text/sub_6AB7A0.c) | a wrapper | `0x6AB7A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6AB7D0.c`](text/sub_6AB7D0.c) | a wrapper | `0x6AB7D0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6BF7B8.c`](text/sub_6BF7B8.c) | a leaf | `0x6BF7B8` | `0x6E5C70` | 16 | **byte-exact on both** |
| [`text/sub_6BF840.c`](text/sub_6BF840.c) | a setter | `0x6BF840` | `0x6E5D6C` | 36 | **byte-exact on both** |
| [`text/sub_6C7770.c`](text/sub_6C7770.c) | a setter | `0x6C7770` | `0x6ECA48` | 36 | **byte-exact on both** |
| [`text/sub_6D93B8.c`](text/sub_6D93B8.c) | a wrapper | `0x6D93B8` | `0x704A28` | 48 | **byte-exact on both** |
| [`text/sub_70F6EC.c`](text/sub_70F6EC.c) | a wrapper | `0x6E407C` | `0x70F6EC` | 44 | **byte-exact on both** |
| [`text/sub_70F718.c`](text/sub_70F718.c) | a wrapper | `0x6E40A8` | `0x70F718` | 44 | **byte-exact on both** |
| [`text/sub_70F744.c`](text/sub_70F744.c) | a wrapper | `0x6E40D4` | `0x70F744` | 40 | **byte-exact on both** |
| [`text/sub_6E4C08.c`](text/sub_6E4C08.c) | a routine of five calls | `0x6E4C08` | - | 84 | **byte-exact on the disc** |
| [`text/sub_6F25C4.c`](text/sub_6F25C4.c) | a wrapper | `0x6F25C4` | `0x71DC34` | 48 | **byte-exact on both** |
| [`text/sub_6F492C.c`](text/sub_6F492C.c) | a setter | `0x6F492C` | `0x71FF9C` | 32 | **byte-exact on both** |
| [`text/sub_70361C.c`](text/sub_70361C.c) | a routine of three calls | `0x70361C` | `0x72EC8C` | 52 | **byte-exact on both** |
| [`text/sub_70428C.c`](text/sub_70428C.c) | a routine of three calls | `0x70428C` | `0x72F8FC` | 56 | **byte-exact on both** |
| [`text/sub_7042C4.c`](text/sub_7042C4.c) | a routine of three calls | `0x7042C4` | `0x72F934` | 56 | **byte-exact on both** |
| [`text/sub_712EB4.c`](text/sub_712EB4.c) | a wrapper | `0x712EB4` | `0x73E524` | 44 | **byte-exact on both** |
| [`text/sub_712EE0.c`](text/sub_712EE0.c) | a wrapper | `0x712EE0` | `0x73E550` | 44 | **byte-exact on both** |
| [`text/sub_712F0C.c`](text/sub_712F0C.c) | a wrapper | `0x712F0C` | `0x73E57C` | 44 | **byte-exact on both** |
| [`text/sub_712F4C.c`](text/sub_712F4C.c) | a wrapper | `0x712F4C` | `0x73E5BC` | 44 | **byte-exact on both** |
| [`text/sub_712F78.c`](text/sub_712F78.c) | an accessor | `0x712F78` | `0x73E5E8` | 8 | **byte-exact on both** |
| [`text/sub_712F80.c`](text/sub_712F80.c) | a wrapper | `0x712F80` | `0x73E5F0` | 44 | **byte-exact on both** |
| [`text/sub_71404C.c`](text/sub_71404C.c) | an initialiser | `0x71404C` | `0x73F6BC` | 36 | **byte-exact on both** |
| [`text/sub_714580.c`](text/sub_714580.c) | an initialiser | `0x714580` | `0x73FBF0` | 36 | **byte-exact on both** |
| [`text/sub_714834.c`](text/sub_714834.c) | an accessor | `0x714834` | `0x73FEA4` | 8 | **byte-exact on both** |
| [`text/sub_719FB4.c`](text/sub_719FB4.c) | a wrapper | `0x719FB4` | `0x745624` | 76 | **byte-exact on both** |
| [`text/sub_71F5F4.c`](text/sub_71F5F4.c) | a setter | `0x71F5F4` | `0x74AC64` | 20 | **byte-exact on both** |
| [`text/sub_71F64C.c`](text/sub_71F64C.c) | an accessor | `0x71F64C` | `0x74ACBC` | 8 | **byte-exact on both** |
| [`text/sub_71F654.c`](text/sub_71F654.c) | an accessor | `0x71F654` | `0x74ACC4` | 8 | **byte-exact on both** |
| [`text/sub_71F79C.c`](text/sub_71F79C.c) | a setter | `0x71F79C` | `0x74AE0C` | 20 | **byte-exact on both** |
| [`text/sub_71F7B0.c`](text/sub_71F7B0.c) | a setter | `0x71F7B0` | `0x74AE20` | 20 | **byte-exact on both** |
| [`text/sub_7584B8.c`](text/sub_7584B8.c) | an initialiser | `0x7584B8` | `0x7838F4` | 36 | **byte-exact on both** |
| [`text/sub_7584DC.c`](text/sub_7584DC.c) | an initialiser | `0x7584DC` | `0x783918` | 36 | **byte-exact on both** |
| [`text/sub_758CB4.c`](text/sub_758CB4.c) | an initialiser | `0x758CB4` | `0x7840F0` | 72 | **byte-exact on both** |
| [`text/sub_7590B0.c`](text/sub_7590B0.c) | a setter | `0x7590B0` | `0x7844EC` | 28 | **byte-exact on both** |
| [`text/sub_75931C.c`](text/sub_75931C.c) | a setter | `0x75931C` | `0x784758` | 28 | **byte-exact on both** |
| [`text/sub_7597A8.c`](text/sub_7597A8.c) | an accessor | `0x7597A8` | `0x784BE4` | 16 | **byte-exact on both** |
| [`text/sub_7597B8.c`](text/sub_7597B8.c) | an accessor | `0x7597B8` | `0x784BF4` | 16 | **byte-exact on both** |
| [`text/sub_75A774.c`](text/sub_75A774.c) | a setter | `0x75A774` | `0x785BB0` | 20 | **byte-exact on both** |
| [`text/sub_75A788.c`](text/sub_75A788.c) | a setter | `0x75A788` | `0x785BC4` | 20 | **byte-exact on both** |
| [`text/sub_75A7E4.c`](text/sub_75A7E4.c) | a setter | `0x75A7E4` | `0x785C20` | 20 | **byte-exact on both** |
| [`text/sub_75EC54.c`](text/sub_75EC54.c) | an accessor | `0x75EC54` | `0x78A090` | 16 | **byte-exact on both** |
| [`text/sub_75EC64.c`](text/sub_75EC64.c) | an accessor | `0x75EC64` | `0x78A0A0` | 16 | **byte-exact on both** |
| [`text/sub_765638.c`](text/sub_765638.c) | an accessor | `0x765638` | `0x790A74` | 8 | **byte-exact on both** |
| [`text/sub_773FC0.c`](text/sub_773FC0.c) | a setter | `0x773FC0` | `0x79F3FC` | 12 | **byte-exact on both** |
| [`text/sub_773FE4.c`](text/sub_773FE4.c) | a setter | `0x773FE4` | `0x79F420` | 32 | **byte-exact on both** |
| [`text/sub_774004.c`](text/sub_774004.c) | a setter | `0x774004` | `0x79F440` | 24 | **byte-exact on both** |
| [`text/sub_775C08.c`](text/sub_775C08.c) | a wrapper | `0x775C08` | `0x7A1044` | 60 | **byte-exact on both** |
| [`text/sub_77E39C.c`](text/sub_77E39C.c) | an accessor | `0x77E39C` | `0x7A97D8` | 16 | **byte-exact on both** |
| [`text/sub_77E3AC.c`](text/sub_77E3AC.c) | an accessor | `0x77E3AC` | `0x7A97E8` | 16 | **byte-exact on both** |
| [`text/sub_77E3BC.c`](text/sub_77E3BC.c) | an accessor | `0x77E3BC` | `0x7A97F8` | 16 | **byte-exact on both** |
| [`text/sub_77E3CC.c`](text/sub_77E3CC.c) | an accessor | `0x77E3CC` | `0x7A9808` | 16 | **byte-exact on both** |
| [`text/sub_77E3DC.c`](text/sub_77E3DC.c) | an accessor | `0x77E3DC` | `0x7A9818` | 16 | **byte-exact on both** |
| [`text/sub_77E3EC.c`](text/sub_77E3EC.c) | an accessor | `0x77E3EC` | `0x7A9828` | 16 | **byte-exact on both** |
| [`text/sub_77E3FC.c`](text/sub_77E3FC.c) | an accessor | `0x77E3FC` | `0x7A9838` | 16 | **byte-exact on both** |
| [`text/sub_77E40C.c`](text/sub_77E40C.c) | an accessor | `0x77E40C` | `0x7A9848` | 16 | **byte-exact on both** |
| [`text/sub_77E41C.c`](text/sub_77E41C.c) | an accessor | `0x77E41C` | `0x7A9858` | 16 | **byte-exact on both** |
| [`text/sub_7A0928.c`](text/sub_7A0928.c) | a wrapper | `0x7A0928` | `0x7CBD64` | 72 | **byte-exact on both** |
| [`text/sub_7A0970.c`](text/sub_7A0970.c) | a wrapper | `0x7A0970` | `0x7CBDAC` | 72 | **byte-exact on both** |
| [`text/sub_7AA7F8.c`](text/sub_7AA7F8.c) | a setter | `0x7AA7F8` | `0x7D5C34` | 20 | **byte-exact on both** |
| [`text/sub_7ABC40.c`](text/sub_7ABC40.c) | an accessor | `0x7ABC40` | `0x7D707C` | 16 | **byte-exact on both** |
| [`text/sub_7ADBD8.c`](text/sub_7ADBD8.c) | an accessor | `0x7ADBD8` | `0x7D9014` | 8 | **byte-exact on both** |
| [`text/sub_7ADBE0.c`](text/sub_7ADBE0.c) | a setter | `0x7ADBE0` | `0x7D901C` | 20 | **byte-exact on both** |
| [`text/sub_7ADD54.c`](text/sub_7ADD54.c) | a setter | `0x7ADD54` | `0x7D9190` | 28 | **byte-exact on both** |
| [`text/sub_7ADD70.c`](text/sub_7ADD70.c) | a setter | `0x7ADD70` | `0x7D91AC` | 28 | **byte-exact on both** |
| [`text/sub_7ADD8C.c`](text/sub_7ADD8C.c) | a setter | `0x7ADD8C` | `0x7D91C8` | 16 | **byte-exact on both** |
| [`text/sub_7ADD9C.c`](text/sub_7ADD9C.c) | a setter | `0x7ADD9C` | `0x7D91D8` | 16 | **byte-exact on both** |
| [`text/sub_7BC52C.c`](text/sub_7BC52C.c) | a wrapper | `0x7BC52C` | `0x7E7968` | 44 | **byte-exact on both** |
| [`text/sub_7BC558.c`](text/sub_7BC558.c) | a wrapper | `0x7BC558` | `0x7E7994` | 44 | **byte-exact on both** |
| [`text/sub_7E43A0.c`](text/sub_7E43A0.c) | a setter | `0x7E43A0` | `0x80F7D8` | 12 | **byte-exact on both** |
| [`text/sub_7E43E0.c`](text/sub_7E43E0.c) | a setter | `0x7E43E0` | `0x80F818` | 20 | **byte-exact on both** |
| [`text/sub_7E43F8.c`](text/sub_7E43F8.c) | a setter | `0x7E43F8` | `0x80F830` | 20 | **byte-exact on both** |
| [`text/sub_7E4FA8.c`](text/sub_7E4FA8.c) | an initialiser | `0x7E4FA8` | `0x8103E0` | 32 | **byte-exact on both** |
| [`text/sub_7E4FC8.c`](text/sub_7E4FC8.c) | an initialiser | `0x7E4FC8` | `0x810400` | 32 | **byte-exact on both** |
| [`text/sub_7E53C0.c`](text/sub_7E53C0.c) | an initialiser | `0x7E53C0` | `0x8107F8` | 48 | **byte-exact on both** |
| [`text/sub_7E5630.c`](text/sub_7E5630.c) | a wrapper | `0x7E5630` | `0x810A68` | 48 | **byte-exact on both** |
| [`text/sub_7E5CA0.c`](text/sub_7E5CA0.c) | an initialiser | `0x7E5CA0` | `0x8110D8` | 36 | **byte-exact on both** |
| [`text/sub_7E5CC8.c`](text/sub_7E5CC8.c) | an initialiser | `0x7E5CC8` | `0x811100` | 36 | **byte-exact on both** |
| [`text/sub_7E6ED0.c`](text/sub_7E6ED0.c) | an accessor | `0x7E6ED0` | `0x812308` | 24 | **byte-exact on both** |
| [`text/sub_7E7AB8.c`](text/sub_7E7AB8.c) | a setter | `0x7E7AB8` | `0x812EF0` | 12 | **byte-exact on both** |
| [`text/sub_7E7AC8.c`](text/sub_7E7AC8.c) | a setter | `0x7E7AC8` | `0x812F00` | 12 | **byte-exact on both** |
| [`text/sub_7EBEE8.c`](text/sub_7EBEE8.c) | a leaf | `0x7EBEE8` | `0x817320` | 12 | **byte-exact on both** |
| [`text/sub_814B58.c`](text/sub_814B58.c) | a routine of two calls | `0x814B58` | `0x840280` | 96 | **byte-exact on both** |
| [`text/sub_814BB8.c`](text/sub_814BB8.c) | a routine of two calls | `0x814BB8` | `0x8402E0` | 96 | **byte-exact on both** |
| [`text/sub_8158E8.c`](text/sub_8158E8.c) | a routine of three calls | `0x8158E8` | `0x841010` | 116 | **byte-exact on both** |
| [`text/sub_815960.c`](text/sub_815960.c) | a routine of three calls | `0x815960` | `0x841088` | 92 | **byte-exact on both** |
| [`text/sub_815C40.c`](text/sub_815C40.c) | a wrapper | `0x815C40` | `0x841368` | 40 | **byte-exact on both** |
| [`text/sub_8172D8.c`](text/sub_8172D8.c) | a wrapper | `0x8172D8` | `0x842A00` | 44 | **byte-exact on both** |
| [`text/sub_81D650.c`](text/sub_81D650.c) | a wrapper | `0x81D650` | `0x848D78` | 40 | **byte-exact on both** |
| [`text/sub_81E958.c`](text/sub_81E958.c) | a wrapper | `0x81E958` | `0x84A080` | 44 | **byte-exact on both** |
| [`text/sub_8269C8.c`](text/sub_8269C8.c) | a wrapper | `0x8269C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_82C748.c`](text/sub_82C748.c) | a wrapper | `0x82C748` | `0x857C48` | 40 | **byte-exact on both** |
| [`text/sub_82D088.c`](text/sub_82D088.c) | a wrapper | `0x82D088` | `0x858588` | 40 | **byte-exact on both** |
| [`text/sub_838648.c`](text/sub_838648.c) | a wrapper | `0x838648` | `0x86338C` | 44 | **byte-exact on both** |
| [`text/sub_8386F8.c`](text/sub_8386F8.c) | a wrapper | `0x8386F8` | `0x863438` | 44 | **byte-exact on both** |
| [`text/sub_838728.c`](text/sub_838728.c) | a routine of two calls | `0x838728` | - | 68 | **byte-exact on the disc** |
| [`text/sub_14760.c`](text/sub_14760.c) | an empty function | `0x14760` | - | 4 | **byte-exact on the disc** |
| [`text/sub_14790.c`](text/sub_14790.c) | an empty function | `0x14790` | - | 4 | **byte-exact on the disc** |
| [`text/sub_14890.c`](text/sub_14890.c) | an empty function | `0x14890` | - | 4 | **byte-exact on the disc** |
| [`text/sub_15728.c`](text/sub_15728.c) | an empty function | `0x15728` | - | 4 | **byte-exact on the disc** |
| [`text/sub_15730.c`](text/sub_15730.c) | an empty function | `0x15730` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1A458.c`](text/sub_1A458.c) | an empty function | `0x1A458` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1C558.c`](text/sub_1C558.c) | an empty function | `0x1C558` | - | 4 | **byte-exact on the disc** |
| [`text/sub_24CA0.c`](text/sub_24CA0.c) | an empty function | `0x24CA0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_36C58.c`](text/sub_36C58.c) | an empty function | `0x36C58` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A398.c`](text/sub_3A398.c) | an empty function | `0x3A398` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A3A0.c`](text/sub_3A3A0.c) | an empty function | `0x3A3A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A710.c`](text/sub_3A710.c) | an empty function | `0x3A710` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A720.c`](text/sub_3A720.c) | an empty function | `0x3A720` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A728.c`](text/sub_3A728.c) | an empty function | `0x3A728` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3DDD8.c`](text/sub_3DDD8.c) | an empty function | `0x3DDD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3DDE0.c`](text/sub_3DDE0.c) | an empty function | `0x3DDE0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_43E50.c`](text/sub_43E50.c) | an empty function | `0x43E50` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4D8F0.c`](text/sub_4D8F0.c) | an empty function | `0x4D8F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C8D0.c`](text/sub_5C8D0.c) | an empty function | `0x5C8D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FAE0.c`](text/sub_5FAE0.c) | an empty function | `0x5FAE0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_61918.c`](text/sub_61918.c) | an empty function | `0x61918` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63078.c`](text/sub_63078.c) | an empty function | `0x63078` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63080.c`](text/sub_63080.c) | an empty function | `0x63080` | - | 4 | **byte-exact on the disc** |
| [`text/sub_66D28.c`](text/sub_66D28.c) | an empty function | `0x66D28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_66D30.c`](text/sub_66D30.c) | an empty function | `0x66D30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A1E8.c`](text/sub_6A1E8.c) | an empty function | `0x6A1E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A1F0.c`](text/sub_6A1F0.c) | an empty function | `0x6A1F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A1F8.c`](text/sub_6A1F8.c) | an empty function | `0x6A1F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A200.c`](text/sub_6A200.c) | an empty function | `0x6A200` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A208.c`](text/sub_6A208.c) | an empty function | `0x6A208` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6AFF0.c`](text/sub_6AFF0.c) | an empty function | `0x6AFF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6C140.c`](text/sub_6C140.c) | an empty function | `0x6C140` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6C220.c`](text/sub_6C220.c) | an empty function | `0x6C220` | - | 4 | **byte-exact on the disc** |
| [`text/sub_72160.c`](text/sub_72160.c) | an empty function | `0x72160` | - | 4 | **byte-exact on the disc** |
| [`text/sub_72810.c`](text/sub_72810.c) | an empty function | `0x72810` | - | 4 | **byte-exact on the disc** |
| [`text/sub_72818.c`](text/sub_72818.c) | an empty function | `0x72818` | - | 4 | **byte-exact on the disc** |
| [`text/sub_76EA8.c`](text/sub_76EA8.c) | an empty function | `0x76EA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7B348.c`](text/sub_7B348.c) | an empty function | `0x7B348` | - | 4 | **byte-exact on the disc** |
| [`text/sub_7FF48.c`](text/sub_7FF48.c) | an empty function | `0x7FF48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE0A0.c`](text/sub_BE0A0.c) | an empty function | `0xBE0A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE0A8.c`](text/sub_BE0A8.c) | an empty function | `0xBE0A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE118.c`](text/sub_BE118.c) | an empty function | `0xBE118` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE120.c`](text/sub_BE120.c) | an empty function | `0xBE120` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE138.c`](text/sub_BE138.c) | an empty function | `0xBE138` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE260.c`](text/sub_BE260.c) | an empty function | `0xBE260` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE268.c`](text/sub_BE268.c) | an empty function | `0xBE268` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE270.c`](text/sub_BE270.c) | an empty function | `0xBE270` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE278.c`](text/sub_BE278.c) | an empty function | `0xBE278` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE280.c`](text/sub_BE280.c) | an empty function | `0xBE280` | - | 4 | **byte-exact on the disc** |
| [`text/sub_BE290.c`](text/sub_BE290.c) | an empty function | `0xBE290` | - | 4 | **byte-exact on the disc** |
| [`text/sub_C3578.c`](text/sub_C3578.c) | an empty function | `0xC3578` | - | 4 | **byte-exact on the disc** |
| [`text/sub_C3580.c`](text/sub_C3580.c) | an empty function | `0xC3580` | - | 4 | **byte-exact on the disc** |
| [`text/sub_C3CA8.c`](text/sub_C3CA8.c) | an empty function | `0xC3CA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_C3CB0.c`](text/sub_C3CB0.c) | an empty function | `0xC3CB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_C4520.c`](text/sub_C4520.c) | an empty function | `0xC4520` | - | 4 | **byte-exact on the disc** |
| [`text/sub_CC988.c`](text/sub_CC988.c) | an empty function | `0xCC988` | - | 4 | **byte-exact on the disc** |
| [`text/sub_CDCB0.c`](text/sub_CDCB0.c) | an empty function | `0xCDCB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DBD98.c`](text/sub_DBD98.c) | an empty function | `0xDBD98` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DBDA0.c`](text/sub_DBDA0.c) | an empty function | `0xDBDA0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DC960.c`](text/sub_DC960.c) | an empty function | `0xDC960` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DC968.c`](text/sub_DC968.c) | an empty function | `0xDC968` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DC970.c`](text/sub_DC970.c) | an empty function | `0xDC970` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DC978.c`](text/sub_DC978.c) | an empty function | `0xDC978` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DE530.c`](text/sub_DE530.c) | an empty function | `0xDE530` | - | 4 | **byte-exact on the disc** |
| [`text/sub_DFDB0.c`](text/sub_DFDB0.c) | an empty function | `0xDFDB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E3A38.c`](text/sub_E3A38.c) | an empty function | `0xE3A38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E4088.c`](text/sub_E4088.c) | an empty function | `0xE4088` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E4C30.c`](text/sub_E4C30.c) | an empty function | `0xE4C30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E4C38.c`](text/sub_E4C38.c) | an empty function | `0xE4C38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E4C40.c`](text/sub_E4C40.c) | an empty function | `0xE4C40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E4C48.c`](text/sub_E4C48.c) | an empty function | `0xE4C48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E5D48.c`](text/sub_E5D48.c) | an empty function | `0xE5D48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E5D50.c`](text/sub_E5D50.c) | an empty function | `0xE5D50` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E8EC0.c`](text/sub_E8EC0.c) | an empty function | `0xE8EC0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E8EC8.c`](text/sub_E8EC8.c) | an empty function | `0xE8EC8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E8ED0.c`](text/sub_E8ED0.c) | an empty function | `0xE8ED0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_E8ED8.c`](text/sub_E8ED8.c) | an empty function | `0xE8ED8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_EBBC8.c`](text/sub_EBBC8.c) | an empty function | `0xEBBC8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_EBBD0.c`](text/sub_EBBD0.c) | an empty function | `0xEBBD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_EBBE0.c`](text/sub_EBBE0.c) | an empty function | `0xEBBE0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_ED980.c`](text/sub_ED980.c) | an empty function | `0xED980` | - | 4 | **byte-exact on the disc** |
| [`text/sub_F1340.c`](text/sub_F1340.c) | an empty function | `0xF1340` | - | 4 | **byte-exact on the disc** |
| [`text/sub_F6458.c`](text/sub_F6458.c) | an empty function | `0xF6458` | - | 4 | **byte-exact on the disc** |
| [`text/sub_F6460.c`](text/sub_F6460.c) | an empty function | `0xF6460` | - | 4 | **byte-exact on the disc** |
| [`text/sub_FB078.c`](text/sub_FB078.c) | an empty function | `0xFB078` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1057B0.c`](text/sub_1057B0.c) | an empty function | `0x1057B0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_10DF08.c`](text/sub_10DF08.c) | an empty function | `0x10DF08` | - | 4 | **byte-exact on the disc** |
| [`text/sub_10DF10.c`](text/sub_10DF10.c) | an empty function | `0x10DF10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_10DF18.c`](text/sub_10DF18.c) | an empty function | `0x10DF18` | - | 4 | **byte-exact on the disc** |
| [`text/sub_110970.c`](text/sub_110970.c) | an empty function | `0x110970` | - | 4 | **byte-exact on the disc** |
| [`text/sub_110978.c`](text/sub_110978.c) | an empty function | `0x110978` | - | 4 | **byte-exact on the disc** |
| [`text/sub_110980.c`](text/sub_110980.c) | an empty function | `0x110980` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1112E8.c`](text/sub_1112E8.c) | an empty function | `0x1112E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1112F0.c`](text/sub_1112F0.c) | an empty function | `0x1112F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1112F8.c`](text/sub_1112F8.c) | an empty function | `0x1112F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_111778.c`](text/sub_111778.c) | an empty function | `0x111778` | - | 4 | **byte-exact on the disc** |
| [`text/sub_111780.c`](text/sub_111780.c) | an empty function | `0x111780` | - | 4 | **byte-exact on the disc** |
| [`text/sub_111790.c`](text/sub_111790.c) | an empty function | `0x111790` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1123D0.c`](text/sub_1123D0.c) | an empty function | `0x1123D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1123D8.c`](text/sub_1123D8.c) | an empty function | `0x1123D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1125C0.c`](text/sub_1125C0.c) | an empty function | `0x1125C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_114D38.c`](text/sub_114D38.c) | an empty function | `0x114D38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_11BA40.c`](text/sub_11BA40.c) | an empty function | `0x11BA40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_11BA48.c`](text/sub_11BA48.c) | an empty function | `0x11BA48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_11C218.c`](text/sub_11C218.c) | an empty function | `0x11C218` | - | 4 | **byte-exact on the disc** |
| [`text/sub_11C220.c`](text/sub_11C220.c) | an empty function | `0x11C220` | - | 4 | **byte-exact on the disc** |
| [`text/sub_126678.c`](text/sub_126678.c) | an empty function | `0x126678` | - | 4 | **byte-exact on the disc** |
| [`text/sub_126CB8.c`](text/sub_126CB8.c) | an empty function | `0x126CB8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_126CC0.c`](text/sub_126CC0.c) | an empty function | `0x126CC0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_126CD0.c`](text/sub_126CD0.c) | an empty function | `0x126CD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_127568.c`](text/sub_127568.c) | an empty function | `0x127568` | - | 4 | **byte-exact on the disc** |
| [`text/sub_127570.c`](text/sub_127570.c) | an empty function | `0x127570` | - | 4 | **byte-exact on the disc** |
| [`text/sub_127578.c`](text/sub_127578.c) | an empty function | `0x127578` | - | 4 | **byte-exact on the disc** |
| [`text/sub_12BE30.c`](text/sub_12BE30.c) | an empty function | `0x12BE30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_130618.c`](text/sub_130618.c) | an empty function | `0x130618` | - | 4 | **byte-exact on the disc** |
| [`text/sub_130620.c`](text/sub_130620.c) | an empty function | `0x130620` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13E9D8.c`](text/sub_13E9D8.c) | an empty function | `0x13E9D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13E9E0.c`](text/sub_13E9E0.c) | an empty function | `0x13E9E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13F058.c`](text/sub_13F058.c) | an empty function | `0x13F058` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13F060.c`](text/sub_13F060.c) | an empty function | `0x13F060` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13F068.c`](text/sub_13F068.c) | an empty function | `0x13F068` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13F070.c`](text/sub_13F070.c) | an empty function | `0x13F070` | - | 4 | **byte-exact on the disc** |
| [`text/sub_13F078.c`](text/sub_13F078.c) | an empty function | `0x13F078` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1416D8.c`](text/sub_1416D8.c) | an empty function | `0x1416D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1418D8.c`](text/sub_1418D8.c) | an empty function | `0x1418D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_15D0A8.c`](text/sub_15D0A8.c) | an empty function | `0x15D0A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_160788.c`](text/sub_160788.c) | an empty function | `0x160788` | - | 4 | **byte-exact on the disc** |
| [`text/sub_16CF20.c`](text/sub_16CF20.c) | an empty function | `0x16CF20` | - | 4 | **byte-exact on the disc** |
| [`text/sub_16F370.c`](text/sub_16F370.c) | an empty function | `0x16F370` | - | 4 | **byte-exact on the disc** |
| [`text/sub_170D88.c`](text/sub_170D88.c) | an empty function | `0x170D88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_177B20.c`](text/sub_177B20.c) | an empty function | `0x177B20` | - | 4 | **byte-exact on the disc** |
| [`text/sub_180648.c`](text/sub_180648.c) | returns a constant | `0x180648` | - | 8 | **byte-exact on the disc** |
| [`text/sub_184458.c`](text/sub_184458.c) | an empty function | `0x184458` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1870C8.c`](text/sub_1870C8.c) | an empty function | `0x1870C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_18EE58.c`](text/sub_18EE58.c) | an empty function | `0x18EE58` | - | 4 | **byte-exact on the disc** |
| [`text/sub_19C1B8.c`](text/sub_19C1B8.c) | an empty function | `0x19C1B8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_19C1F8.c`](text/sub_19C1F8.c) | an empty function | `0x19C1F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1CCA68.c`](text/sub_1CCA68.c) | an empty function | `0x1CCA68` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1D38F0.c`](text/sub_1D38F0.c) | an empty function | `0x1D38F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1D7050.c`](text/sub_1D7050.c) | an empty function | `0x1D7050` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1DCAD0.c`](text/sub_1DCAD0.c) | an empty function | `0x1DCAD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1DE030.c`](text/sub_1DE030.c) | an empty function | `0x1DE030` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1DEEA8.c`](text/sub_1DEEA8.c) | an empty function | `0x1DEEA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1E0E50.c`](text/sub_1E0E50.c) | an empty function | `0x1E0E50` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1E1360.c`](text/sub_1E1360.c) | an empty function | `0x1E1360` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1E1368.c`](text/sub_1E1368.c) | an empty function | `0x1E1368` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1E85F0.c`](text/sub_1E85F0.c) | an empty function | `0x1E85F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1F7BF0.c`](text/sub_1F7BF0.c) | an empty function | `0x1F7BF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1FE988.c`](text/sub_1FE988.c) | an empty function | `0x1FE988` | - | 4 | **byte-exact on the disc** |
| [`text/sub_1FFA70.c`](text/sub_1FFA70.c) | an empty function | `0x1FFA70` | - | 4 | **byte-exact on the disc** |
| [`text/sub_201A58.c`](text/sub_201A58.c) | an empty function | `0x201A58` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20A2D8.c`](text/sub_20A2D8.c) | an empty function | `0x20A2D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20A2E0.c`](text/sub_20A2E0.c) | an empty function | `0x20A2E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20A2E8.c`](text/sub_20A2E8.c) | an empty function | `0x20A2E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20A2F0.c`](text/sub_20A2F0.c) | an empty function | `0x20A2F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20F028.c`](text/sub_20F028.c) | an empty function | `0x20F028` | - | 4 | **byte-exact on the disc** |
| [`text/sub_20FD20.c`](text/sub_20FD20.c) | an empty function | `0x20FD20` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2129C0.c`](text/sub_2129C0.c) | an empty function | `0x2129C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_218668.c`](text/sub_218668.c) | an empty function | `0x218668` | - | 4 | **byte-exact on the disc** |
| [`text/sub_218670.c`](text/sub_218670.c) | an empty function | `0x218670` | - | 4 | **byte-exact on the disc** |
| [`text/sub_218678.c`](text/sub_218678.c) | an empty function | `0x218678` | - | 4 | **byte-exact on the disc** |
| [`text/sub_219CA8.c`](text/sub_219CA8.c) | an empty function | `0x219CA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_21EB88.c`](text/sub_21EB88.c) | an empty function | `0x21EB88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_21EB90.c`](text/sub_21EB90.c) | an empty function | `0x21EB90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_222FA0.c`](text/sub_222FA0.c) | an empty function | `0x222FA0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2289C8.c`](text/sub_2289C8.c) | an empty function | `0x2289C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_22B2B8.c`](text/sub_22B2B8.c) | an empty function | `0x22B2B8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_22FB48.c`](text/sub_22FB48.c) | an empty function | `0x22FB48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_233D10.c`](text/sub_233D10.c) | an empty function | `0x233D10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_233D18.c`](text/sub_233D18.c) | an empty function | `0x233D18` | - | 4 | **byte-exact on the disc** |
| [`text/sub_234CF0.c`](text/sub_234CF0.c) | an empty function | `0x234CF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_234DD0.c`](text/sub_234DD0.c) | an empty function | `0x234DD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_234DD8.c`](text/sub_234DD8.c) | an empty function | `0x234DD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_235380.c`](text/sub_235380.c) | an empty function | `0x235380` | - | 4 | **byte-exact on the disc** |
| [`text/sub_235388.c`](text/sub_235388.c) | an empty function | `0x235388` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2354C0.c`](text/sub_2354C0.c) | an empty function | `0x2354C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2354C8.c`](text/sub_2354C8.c) | an empty function | `0x2354C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_235A38.c`](text/sub_235A38.c) | an empty function | `0x235A38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_239878.c`](text/sub_239878.c) | an empty function | `0x239878` | - | 4 | **byte-exact on the disc** |
| [`text/sub_239880.c`](text/sub_239880.c) | an empty function | `0x239880` | - | 4 | **byte-exact on the disc** |
| [`text/sub_239898.c`](text/sub_239898.c) | an empty function | `0x239898` | - | 4 | **byte-exact on the disc** |
| [`text/sub_239958.c`](text/sub_239958.c) | an empty function | `0x239958` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23B180.c`](text/sub_23B180.c) | an empty function | `0x23B180` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23B700.c`](text/sub_23B700.c) | an empty function | `0x23B700` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23C578.c`](text/sub_23C578.c) | an empty function | `0x23C578` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23C9C8.c`](text/sub_23C9C8.c) | an empty function | `0x23C9C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23CE40.c`](text/sub_23CE40.c) | an empty function | `0x23CE40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_23CE48.c`](text/sub_23CE48.c) | an empty function | `0x23CE48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2414B8.c`](text/sub_2414B8.c) | an empty function | `0x2414B8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_242318.c`](text/sub_242318.c) | an empty function | `0x242318` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246558.c`](text/sub_246558.c) | an empty function | `0x246558` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246560.c`](text/sub_246560.c) | an empty function | `0x246560` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246568.c`](text/sub_246568.c) | an empty function | `0x246568` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246578.c`](text/sub_246578.c) | an empty function | `0x246578` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246588.c`](text/sub_246588.c) | an empty function | `0x246588` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246590.c`](text/sub_246590.c) | an empty function | `0x246590` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246598.c`](text/sub_246598.c) | an empty function | `0x246598` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2465A0.c`](text/sub_2465A0.c) | an empty function | `0x2465A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246638.c`](text/sub_246638.c) | an empty function | `0x246638` | - | 4 | **byte-exact on the disc** |
| [`text/sub_246640.c`](text/sub_246640.c) | an empty function | `0x246640` | - | 4 | **byte-exact on the disc** |
| [`text/sub_257370.c`](text/sub_257370.c) | an empty function | `0x257370` | - | 4 | **byte-exact on the disc** |
| [`text/sub_262498.c`](text/sub_262498.c) | an empty function | `0x262498` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2624A0.c`](text/sub_2624A0.c) | an empty function | `0x2624A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_265438.c`](text/sub_265438.c) | an empty function | `0x265438` | `0x27F9D4` | 4 | **byte-exact on both** |
| [`text/sub_266680.c`](text/sub_266680.c) | an empty function | `0x266680` | - | 4 | **byte-exact on the disc** |
| [`text/sub_276CB8.c`](text/sub_276CB8.c) | a setter: a constant, 32 bits | `0x276CB8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2770D8.c`](text/sub_2770D8.c) | an empty function | `0x2770D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2770E0.c`](text/sub_2770E0.c) | an empty function | `0x2770E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2770E8.c`](text/sub_2770E8.c) | an empty function | `0x2770E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_277338.c`](text/sub_277338.c) | an empty function | `0x277338` | - | 4 | **byte-exact on the disc** |
| [`text/sub_277340.c`](text/sub_277340.c) | an empty function | `0x277340` | - | 4 | **byte-exact on the disc** |
| [`text/sub_277348.c`](text/sub_277348.c) | an empty function | `0x277348` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2773D8.c`](text/sub_2773D8.c) | an empty function | `0x2773D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2773E0.c`](text/sub_2773E0.c) | an empty function | `0x2773E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_27ADB0.c`](text/sub_27ADB0.c) | an empty function | `0x27ADB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2D6930.c`](text/sub_2D6930.c) | an empty function | `0x2D6930` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2DE688.c`](text/sub_2DE688.c) | an empty function | `0x2DE688` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2DEDD0.c`](text/sub_2DEDD0.c) | an empty function | `0x2DEDD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2E9A88.c`](text/sub_2E9A88.c) | an empty function | `0x2E9A88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2E9A90.c`](text/sub_2E9A90.c) | an empty function | `0x2E9A90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2ECAF0.c`](text/sub_2ECAF0.c) | an empty function | `0x2ECAF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3021C0.c`](text/sub_3021C0.c) | an empty function | `0x3021C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_307378.c`](text/sub_307378.c) | an empty function | `0x307378` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3170E8.c`](text/sub_3170E8.c) | an empty function | `0x3170E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_331180.c`](text/sub_331180.c) | an empty function | `0x331180` | - | 4 | **byte-exact on the disc** |
| [`text/sub_331188.c`](text/sub_331188.c) | an empty function | `0x331188` | - | 4 | **byte-exact on the disc** |
| [`text/sub_357070.c`](text/sub_357070.c) | an empty function | `0x357070` | - | 4 | **byte-exact on the disc** |
| [`text/sub_366CF0.c`](text/sub_366CF0.c) | an empty function | `0x366CF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_369AD8.c`](text/sub_369AD8.c) | an empty function | `0x369AD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_369AE0.c`](text/sub_369AE0.c) | an empty function | `0x369AE0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_376568.c`](text/sub_376568.c) | an empty function | `0x376568` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3769B8.c`](text/sub_3769B8.c) | an empty function | `0x3769B8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_37AAF8.c`](text/sub_37AAF8.c) | an empty function | `0x37AAF8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390970.c`](text/sub_390970.c) | an empty function | `0x390970` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390978.c`](text/sub_390978.c) | an empty function | `0x390978` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390980.c`](text/sub_390980.c) | an empty function | `0x390980` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390988.c`](text/sub_390988.c) | an empty function | `0x390988` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390990.c`](text/sub_390990.c) | an empty function | `0x390990` | - | 4 | **byte-exact on the disc** |
| [`text/sub_390998.c`](text/sub_390998.c) | an empty function | `0x390998` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3909A0.c`](text/sub_3909A0.c) | an empty function | `0x3909A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39AD80.c`](text/sub_39AD80.c) | an empty function | `0x39AD80` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39DE88.c`](text/sub_39DE88.c) | an empty function | `0x39DE88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39E0A0.c`](text/sub_39E0A0.c) | an empty function | `0x39E0A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3C2478.c`](text/sub_3C2478.c) | an empty function | `0x3C2478` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3C75E0.c`](text/sub_3C75E0.c) | an empty function | `0x3C75E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3C75E8.c`](text/sub_3C75E8.c) | an empty function | `0x3C75E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3D4330.c`](text/sub_3D4330.c) | an empty function | `0x3D4330` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4316F8.c`](text/sub_4316F8.c) | an empty function | `0x4316F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4345D8.c`](text/sub_4345D8.c) | an empty function | `0x4345D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_437498.c`](text/sub_437498.c) | an empty function | `0x437498` | - | 4 | **byte-exact on the disc** |
| [`text/sub_43BF68.c`](text/sub_43BF68.c) | an empty function | `0x43BF68` | - | 4 | **byte-exact on the disc** |
| [`text/sub_43C090.c`](text/sub_43C090.c) | an empty function | `0x43C090` | - | 4 | **byte-exact on the disc** |
| [`text/sub_43E4E0.c`](text/sub_43E4E0.c) | an empty function | `0x43E4E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_442918.c`](text/sub_442918.c) | an empty function | `0x442918` | - | 4 | **byte-exact on the disc** |
| [`text/sub_454880.c`](text/sub_454880.c) | an empty function | `0x454880` | - | 4 | **byte-exact on the disc** |
| [`text/sub_455060.c`](text/sub_455060.c) | an empty function | `0x455060` | - | 4 | **byte-exact on the disc** |
| [`text/sub_466D58.c`](text/sub_466D58.c) | an empty function | `0x466D58` | `0x49B7F8` | 4 | **byte-exact on both** |
| [`text/sub_466D60.c`](text/sub_466D60.c) | an empty function | `0x466D60` | `0x49B7FC` | 4 | **byte-exact on both** |
| [`text/sub_467198.c`](text/sub_467198.c) | an empty function | `0x467198` | - | 4 | **byte-exact on the disc** |
| [`text/sub_48F410.c`](text/sub_48F410.c) | an empty function | `0x48F410` | - | 4 | **byte-exact on the disc** |
| [`text/sub_48F418.c`](text/sub_48F418.c) | an empty function | `0x48F418` | - | 4 | **byte-exact on the disc** |
| [`text/sub_48F4D0.c`](text/sub_48F4D0.c) | an empty function | `0x48F4D0` | `0x4C89D4` | 4 | **byte-exact on both** |
| [`text/sub_494B98.c`](text/sub_494B98.c) | a setter: a constant, 32 bits | `0x494B98` | - | 12 | **byte-exact on the disc** |
| [`text/sub_494BA8.c`](text/sub_494BA8.c) | a setter: a constant, 32 bits | `0x494BA8` | `0x4CDB48` | 12 | **byte-exact on both** |
| [`text/sub_49C738.c`](text/sub_49C738.c) | an empty function | `0x49C738` | `0x4D4954` | 4 | **byte-exact on both** |
| [`text/sub_49DAE8.c`](text/sub_49DAE8.c) | an empty function | `0x49DAE8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4A81F8.c`](text/sub_4A81F8.c) | an empty function | `0x4A81F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4A8200.c`](text/sub_4A8200.c) | an empty function | `0x4A8200` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4BDFF0.c`](text/sub_4BDFF0.c) | an empty function | `0x4BDFF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4C3598.c`](text/sub_4C3598.c) | an empty function | `0x4C3598` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4C35A0.c`](text/sub_4C35A0.c) | an empty function | `0x4C35A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4EED70.c`](text/sub_4EED70.c) | an empty function | `0x4EED70` | `0x52560C` | 4 | **byte-exact on both** |
| [`text/sub_4F41B8.c`](text/sub_4F41B8.c) | an empty function | `0x4F41B8` | `0x52A350` | 4 | **byte-exact on both** |
| [`text/sub_4F4728.c`](text/sub_4F4728.c) | an empty function | `0x4F4728` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4F4730.c`](text/sub_4F4730.c) | an empty function | `0x4F4730` | - | 4 | **byte-exact on the disc** |
| [`text/sub_501BD0.c`](text/sub_501BD0.c) | an empty function | `0x501BD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_51CFB0.c`](text/sub_51CFB0.c) | an empty function | `0x51CFB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_51CFB8.c`](text/sub_51CFB8.c) | an empty function | `0x51CFB8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_537348.c`](text/sub_537348.c) | an empty function | `0x537348` | - | 4 | **byte-exact on the disc** |
| [`text/sub_53A4E8.c`](text/sub_53A4E8.c) | an empty function | `0x53A4E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5409F0.c`](text/sub_5409F0.c) | an empty function | `0x5409F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5409F8.c`](text/sub_5409F8.c) | an empty function | `0x5409F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_540A00.c`](text/sub_540A00.c) | an empty function | `0x540A00` | - | 4 | **byte-exact on the disc** |
| [`text/sub_540A08.c`](text/sub_540A08.c) | an empty function | `0x540A08` | `0x5727C0` | 4 | **byte-exact on both** |
| [`text/sub_540A10.c`](text/sub_540A10.c) | an empty function | `0x540A10` | `0x5727C4` | 4 | **byte-exact on both** |
| [`text/sub_54F160.c`](text/sub_54F160.c) | an empty function | `0x54F160` | `0x58025C` | 4 | **byte-exact on both** |
| [`text/sub_54F168.c`](text/sub_54F168.c) | an empty function | `0x54F168` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5A64C8.c`](text/sub_5A64C8.c) | an empty function | `0x5A64C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5AA468.c`](text/sub_5AA468.c) | an empty function | `0x5AA468` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B3990.c`](text/sub_5B3990.c) | an empty function | `0x5B3990` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BA0.c`](text/sub_5B7BA0.c) | an empty function | `0x5B7BA0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BC0.c`](text/sub_5B7BC0.c) | an empty function | `0x5B7BC0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BC8.c`](text/sub_5B7BC8.c) | an empty function | `0x5B7BC8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BD0.c`](text/sub_5B7BD0.c) | an empty function | `0x5B7BD0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BD8.c`](text/sub_5B7BD8.c) | an empty function | `0x5B7BD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B7BE0.c`](text/sub_5B7BE0.c) | an empty function | `0x5B7BE0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B9390.c`](text/sub_5B9390.c) | an empty function | `0x5B9390` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B9398.c`](text/sub_5B9398.c) | an empty function | `0x5B9398` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5B93A0.c`](text/sub_5B93A0.c) | an empty function | `0x5B93A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BA9D8.c`](text/sub_5BA9D8.c) | an empty function | `0x5BA9D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BB2B0.c`](text/sub_5BB2B0.c) | an empty function | `0x5BB2B0` | `0x5E3E98` | 4 | **byte-exact on both** |
| [`text/sub_5BB460.c`](text/sub_5BB460.c) | an empty function | `0x5BB460` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BB468.c`](text/sub_5BB468.c) | an empty function | `0x5BB468` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BB480.c`](text/sub_5BB480.c) | an empty function | `0x5BB480` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BC7A8.c`](text/sub_5BC7A8.c) | an empty function | `0x5BC7A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BE0E0.c`](text/sub_5BE0E0.c) | an empty function | `0x5BE0E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BE0E8.c`](text/sub_5BE0E8.c) | an empty function | `0x5BE0E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BE318.c`](text/sub_5BE318.c) | an empty function | `0x5BE318` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BF028.c`](text/sub_5BF028.c) | an empty function | `0x5BF028` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C0558.c`](text/sub_5C0558.c) | an empty function | `0x5C0558` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C0560.c`](text/sub_5C0560.c) | an empty function | `0x5C0560` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C62C8.c`](text/sub_5C62C8.c) | an empty function | `0x5C62C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C62D0.c`](text/sub_5C62D0.c) | an empty function | `0x5C62D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5C62D8.c`](text/sub_5C62D8.c) | an empty function | `0x5C62D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5CB670.c`](text/sub_5CB670.c) | an empty function | `0x5CB670` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5E9B10.c`](text/sub_5E9B10.c) | an empty function | `0x5E9B10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5EF530.c`](text/sub_5EF530.c) | an empty function | `0x5EF530` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F5780.c`](text/sub_5F5780.c) | an empty function | `0x5F5780` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F5788.c`](text/sub_5F5788.c) | an empty function | `0x5F5788` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F5B50.c`](text/sub_5F5B50.c) | an empty function | `0x5F5B50` | `0x61CDB8` | 4 | **byte-exact on both** |
| [`text/sub_5F8718.c`](text/sub_5F8718.c) | an empty function | `0x5F8718` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F8720.c`](text/sub_5F8720.c) | an empty function | `0x5F8720` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F8778.c`](text/sub_5F8778.c) | an empty function | `0x5F8778` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F89D8.c`](text/sub_5F89D8.c) | an empty function | `0x5F89D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F89E0.c`](text/sub_5F89E0.c) | an empty function | `0x5F89E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5F8CA8.c`](text/sub_5F8CA8.c) | an empty function | `0x5F8CA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FA660.c`](text/sub_5FA660.c) | an empty function | `0x5FA660` | `0x62180C` | 4 | **byte-exact on both** |
| [`text/sub_5FA668.c`](text/sub_5FA668.c) | an empty function | `0x5FA668` | `0x621810` | 4 | **byte-exact on both** |
| [`text/sub_5FA670.c`](text/sub_5FA670.c) | an empty function | `0x5FA670` | `0x621814` | 4 | **byte-exact on both** |
| [`text/sub_5FA678.c`](text/sub_5FA678.c) | an empty function | `0x5FA678` | `0x621818` | 4 | **byte-exact on both** |
| [`text/sub_5FA880.c`](text/sub_5FA880.c) | an empty function | `0x5FA880` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FBD18.c`](text/sub_5FBD18.c) | an empty function | `0x5FBD18` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FBDB8.c`](text/sub_5FBDB8.c) | an empty function | `0x5FBDB8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FBDC0.c`](text/sub_5FBDC0.c) | an empty function | `0x5FBDC0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FE2F8.c`](text/sub_5FE2F8.c) | an empty function | `0x5FE2F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FE300.c`](text/sub_5FE300.c) | an empty function | `0x5FE300` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FE308.c`](text/sub_5FE308.c) | an empty function | `0x5FE308` | - | 4 | **byte-exact on the disc** |
| [`text/sub_602C78.c`](text/sub_602C78.c) | an empty function | `0x602C78` | - | 4 | **byte-exact on the disc** |
| [`text/sub_602C80.c`](text/sub_602C80.c) | an empty function | `0x602C80` | - | 4 | **byte-exact on the disc** |
| [`text/sub_602C88.c`](text/sub_602C88.c) | an empty function | `0x602C88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_602C98.c`](text/sub_602C98.c) | an empty function | `0x602C98` | `0x62966C` | 4 | **byte-exact on both** |
| [`text/sub_602CA0.c`](text/sub_602CA0.c) | an empty function | `0x602CA0` | `0x629670` | 4 | **byte-exact on both** |
| [`text/sub_602CA8.c`](text/sub_602CA8.c) | an empty function | `0x602CA8` | `0x629674` | 4 | **byte-exact on both** |
| [`text/sub_605008.c`](text/sub_605008.c) | an empty function | `0x605008` | - | 4 | **byte-exact on the disc** |
| [`text/sub_605070.c`](text/sub_605070.c) | an empty function | `0x605070` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6050E8.c`](text/sub_6050E8.c) | an empty function | `0x6050E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_613380.c`](text/sub_613380.c) | an accessor: a signed 32-bit field | `0x613380` | `0x639504` | 12 | **byte-exact on both** |
| [`text/sub_613390.c`](text/sub_613390.c) | an empty function | `0x613390` | `0x639510` | 4 | **byte-exact on both** |
| [`text/sub_613398.c`](text/sub_613398.c) | an empty function | `0x613398` | `0x639514` | 4 | **byte-exact on both** |
| [`text/sub_614550.c`](text/sub_614550.c) | an empty function | `0x614550` | - | 4 | **byte-exact on the disc** |
| [`text/sub_615898.c`](text/sub_615898.c) | an empty function | `0x615898` | - | 4 | **byte-exact on the disc** |
| [`text/sub_617D20.c`](text/sub_617D20.c) | an empty function | `0x617D20` | - | 4 | **byte-exact on the disc** |
| [`text/sub_617D28.c`](text/sub_617D28.c) | an empty function | `0x617D28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_61B6E8.c`](text/sub_61B6E8.c) | an empty function | `0x61B6E8` | `0x641518` | 4 | **byte-exact on both** |
| [`text/sub_61B6F0.c`](text/sub_61B6F0.c) | an empty function | `0x61B6F0` | `0x64151C` | 4 | **byte-exact on both** |
| [`text/sub_61B6F8.c`](text/sub_61B6F8.c) | an empty function | `0x61B6F8` | `0x641520` | 4 | **byte-exact on both** |
| [`text/sub_61B700.c`](text/sub_61B700.c) | an empty function | `0x61B700` | `0x641524` | 4 | **byte-exact on both** |
| [`text/sub_61B710.c`](text/sub_61B710.c) | an empty function | `0x61B710` | `0x641530` | 4 | **byte-exact on both** |
| [`text/sub_61B718.c`](text/sub_61B718.c) | an accessor: a signed 32-bit field | `0x61B718` | `0x641534` | 12 | **byte-exact on both** |
| [`text/sub_61BFD8.c`](text/sub_61BFD8.c) | an empty function | `0x61BFD8` | `0x641DAC` | 4 | **byte-exact on both** |
| [`text/sub_61BFE0.c`](text/sub_61BFE0.c) | an empty function | `0x61BFE0` | `0x641DB0` | 4 | **byte-exact on both** |
| [`text/sub_61BFE8.c`](text/sub_61BFE8.c) | an empty function | `0x61BFE8` | `0x641DB4` | 4 | **byte-exact on both** |
| [`text/sub_61CE00.c`](text/sub_61CE00.c) | an empty function | `0x61CE00` | - | 4 | **byte-exact on the disc** |
| [`text/sub_61CE50.c`](text/sub_61CE50.c) | an empty function | `0x61CE50` | - | 4 | **byte-exact on the disc** |
| [`text/sub_626F48.c`](text/sub_626F48.c) | an empty function | `0x626F48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_627658.c`](text/sub_627658.c) | an empty function | `0x627658` | `0x64F280` | 4 | **byte-exact on both** |
| [`text/sub_627660.c`](text/sub_627660.c) | an empty function | `0x627660` | `0x64F284` | 4 | **byte-exact on both** |
| [`text/sub_62B868.c`](text/sub_62B868.c) | an empty function | `0x62B868` | - | 4 | **byte-exact on the disc** |
| [`text/sub_62B870.c`](text/sub_62B870.c) | an empty function | `0x62B870` | - | 4 | **byte-exact on the disc** |
| [`text/sub_62B878.c`](text/sub_62B878.c) | an empty function | `0x62B878` | - | 4 | **byte-exact on the disc** |
| [`text/sub_62B880.c`](text/sub_62B880.c) | an empty function | `0x62B880` | - | 4 | **byte-exact on the disc** |
| [`text/sub_62B888.c`](text/sub_62B888.c) | an empty function | `0x62B888` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6336C0.c`](text/sub_6336C0.c) | an empty function | `0x6336C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6336C8.c`](text/sub_6336C8.c) | an empty function | `0x6336C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6336D0.c`](text/sub_6336D0.c) | an empty function | `0x6336D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6336E0.c`](text/sub_6336E0.c) | an empty function | `0x6336E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6336E8.c`](text/sub_6336E8.c) | an empty function | `0x6336E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_636208.c`](text/sub_636208.c) | an empty function | `0x636208` | `0x65DA7C` | 4 | **byte-exact on both** |
| [`text/sub_636210.c`](text/sub_636210.c) | an empty function | `0x636210` | `0x65DA80` | 4 | **byte-exact on both** |
| [`text/sub_636218.c`](text/sub_636218.c) | an empty function | `0x636218` | `0x65DA84` | 4 | **byte-exact on both** |
| [`text/sub_636E28.c`](text/sub_636E28.c) | an empty function | `0x636E28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_636E30.c`](text/sub_636E30.c) | an empty function | `0x636E30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_636E38.c`](text/sub_636E38.c) | an empty function | `0x636E38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_636E40.c`](text/sub_636E40.c) | an empty function | `0x636E40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_636E48.c`](text/sub_636E48.c) | an empty function | `0x636E48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_637C30.c`](text/sub_637C30.c) | an empty function | `0x637C30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1B0.c`](text/sub_63C1B0.c) | an empty function | `0x63C1B0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1B8.c`](text/sub_63C1B8.c) | an empty function | `0x63C1B8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1C0.c`](text/sub_63C1C0.c) | an empty function | `0x63C1C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1C8.c`](text/sub_63C1C8.c) | an empty function | `0x63C1C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1D0.c`](text/sub_63C1D0.c) | an empty function | `0x63C1D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1D8.c`](text/sub_63C1D8.c) | an empty function | `0x63C1D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1E0.c`](text/sub_63C1E0.c) | an empty function | `0x63C1E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1E8.c`](text/sub_63C1E8.c) | an empty function | `0x63C1E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1F0.c`](text/sub_63C1F0.c) | an empty function | `0x63C1F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63C1F8.c`](text/sub_63C1F8.c) | an empty function | `0x63C1F8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63D998.c`](text/sub_63D998.c) | an empty function | `0x63D998` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6418D8.c`](text/sub_6418D8.c) | an empty function | `0x6418D8` | `0x6677E4` | 4 | **byte-exact on both** |
| [`text/sub_641930.c`](text/sub_641930.c) | an empty function | `0x641930` | `0x667854` | 4 | **byte-exact on both** |
| [`text/sub_6419A8.c`](text/sub_6419A8.c) | an empty function | `0x6419A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6476A8.c`](text/sub_6476A8.c) | an empty function | `0x6476A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_64BDD8.c`](text/sub_64BDD8.c) | an empty function | `0x64BDD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_65E838.c`](text/sub_65E838.c) | an empty function | `0x65E838` | - | 4 | **byte-exact on the disc** |
| [`text/sub_65E840.c`](text/sub_65E840.c) | an empty function | `0x65E840` | - | 4 | **byte-exact on the disc** |
| [`text/sub_661618.c`](text/sub_661618.c) | an empty function | `0x661618` | - | 4 | **byte-exact on the disc** |
| [`text/sub_666D70.c`](text/sub_666D70.c) | an empty function | `0x666D70` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68EF88.c`](text/sub_68EF88.c) | an empty function | `0x68EF88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68EF90.c`](text/sub_68EF90.c) | an empty function | `0x68EF90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68EF98.c`](text/sub_68EF98.c) | an empty function | `0x68EF98` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68EFA0.c`](text/sub_68EFA0.c) | an empty function | `0x68EFA0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68FF98.c`](text/sub_68FF98.c) | an empty function | `0x68FF98` | - | 4 | **byte-exact on the disc** |
| [`text/sub_68FFF0.c`](text/sub_68FFF0.c) | an empty function | `0x68FFF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_690798.c`](text/sub_690798.c) | an empty function | `0x690798` | - | 4 | **byte-exact on the disc** |
| [`text/sub_691648.c`](text/sub_691648.c) | an empty function | `0x691648` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6921D0.c`](text/sub_6921D0.c) | an empty function | `0x6921D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6928C0.c`](text/sub_6928C0.c) | an accessor: a signed 32-bit field | `0x6928C0` | `0x6B9610` | 12 | **byte-exact on both** |
| [`text/sub_6941D0.c`](text/sub_6941D0.c) | an empty function | `0x6941D0` | `0x6BAF6C` | 4 | **byte-exact on both** |
| [`text/sub_694A38.c`](text/sub_694A38.c) | an empty function | `0x694A38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_694A40.c`](text/sub_694A40.c) | an empty function | `0x694A40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_694A48.c`](text/sub_694A48.c) | an empty function | `0x694A48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_696458.c`](text/sub_696458.c) | an empty function | `0x696458` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6991D0.c`](text/sub_6991D0.c) | an empty function | `0x6991D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_699D50.c`](text/sub_699D50.c) | an empty function | `0x699D50` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A4358.c`](text/sub_6A4358.c) | an empty function | `0x6A4358` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6A4360.c`](text/sub_6A4360.c) | an empty function | `0x6A4360` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BC5C8.c`](text/sub_6BC5C8.c) | an empty function | `0x6BC5C8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BE828.c`](text/sub_6BE828.c) | an empty function | `0x6BE828` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BE830.c`](text/sub_6BE830.c) | an empty function | `0x6BE830` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BE838.c`](text/sub_6BE838.c) | an empty function | `0x6BE838` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BE840.c`](text/sub_6BE840.c) | an empty function | `0x6BE840` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BF350.c`](text/sub_6BF350.c) | an empty function | `0x6BF350` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6BF610.c`](text/sub_6BF610.c) | an empty function | `0x6BF610` | `0x6E5AF8` | 4 | **byte-exact on both** |
| [`text/sub_6BF618.c`](text/sub_6BF618.c) | an empty function | `0x6BF618` | `0x6E5AFC` | 4 | **byte-exact on both** |
| [`text/sub_7E7000.c`](text/sub_7E7000.c) | an empty function | `0x7E7000` | `0x812438` | 4 | **byte-exact on both** |
| [`text/sub_810428.c`](text/sub_810428.c) | an empty function | `0x810428` | - | 4 | **byte-exact on the disc** |
| [`text/sub_810468.c`](text/sub_810468.c) | an empty function | `0x810468` | - | 4 | **byte-exact on the disc** |
| [`text/sub_810470.c`](text/sub_810470.c) | an empty function | `0x810470` | - | 4 | **byte-exact on the disc** |
| [`text/sub_810478.c`](text/sub_810478.c) | an empty function | `0x810478` | `0x83B914` | 4 | **byte-exact on both** |
| [`text/sub_826C98.c`](text/sub_826C98.c) | an empty function | `0x826C98` | `0x852198` | 4 | **byte-exact on both** |
| [`text/sub_827DF8.c`](text/sub_827DF8.c) | an empty function | `0x827DF8` | `0x8532F8` | 4 | **byte-exact on both** |
| [`text/sub_14388.c`](text/sub_14388.c) | an accessor | `0x14388` | - | 16 | **byte-exact on the disc** |
| [`text/sub_143A8.c`](text/sub_143A8.c) | a wrapper | `0x143A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_24DD0.c`](text/sub_24DD0.c) | a wrapper | `0x24DD0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_25198.c`](text/sub_25198.c) | a wrapper | `0x25198` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27238.c`](text/sub_27238.c) | a wrapper | `0x27238` | - | 48 | **byte-exact on the disc** |
| [`text/sub_273A0.c`](text/sub_273A0.c) | a wrapper | `0x273A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_36F98.c`](text/sub_36F98.c) | a wrapper | `0x36F98` | - | 40 | **byte-exact on the disc** |
| [`text/sub_4D8D8.c`](text/sub_4D8D8.c) | a setter | `0x4D8D8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_664B0.c`](text/sub_664B0.c) | a wrapper | `0x664B0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_67FB0.c`](text/sub_67FB0.c) | a wrapper | `0x67FB0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_67FE0.c`](text/sub_67FE0.c) | a wrapper | `0x67FE0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_68010.c`](text/sub_68010.c) | a wrapper | `0x68010` | - | 48 | **byte-exact on the disc** |
| [`text/sub_68040.c`](text/sub_68040.c) | a wrapper | `0x68040` | - | 44 | **byte-exact on the disc** |
| [`text/sub_68070.c`](text/sub_68070.c) | a wrapper | `0x68070` | - | 44 | **byte-exact on the disc** |
| [`text/sub_680A0.c`](text/sub_680A0.c) | a wrapper | `0x680A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7B028.c`](text/sub_7B028.c) | an initialiser | `0x7B028` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7B250.c`](text/sub_7B250.c) | an initialiser | `0x7B250` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7FA78.c`](text/sub_7FA78.c) | a wrapper | `0x7FA78` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7FC18.c`](text/sub_7FC18.c) | an accessor | `0x7FC18` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7FF50.c`](text/sub_7FF50.c) | a wrapper | `0x7FF50` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7FF80.c`](text/sub_7FF80.c) | a wrapper | `0x7FF80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_184E90.c`](text/sub_184E90.c) | a setter | `0x184E90` | - | 32 | **byte-exact on the disc** |
| [`text/sub_19BEC8.c`](text/sub_19BEC8.c) | a setter | `0x19BEC8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1ADF80.c`](text/sub_1ADF80.c) | an accessor | `0x1ADF80` | - | 16 | **byte-exact on the disc** |
| [`text/sub_1D1398.c`](text/sub_1D1398.c) | a wrapper | `0x1D1398` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1D3260.c`](text/sub_1D3260.c) | a wrapper | `0x1D3260` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1D6C10.c`](text/sub_1D6C10.c) | a wrapper | `0x1D6C10` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1D8CC8.c`](text/sub_1D8CC8.c) | a setter | `0x1D8CC8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1E0510.c`](text/sub_1E0510.c) | a wrapper | `0x1E0510` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1E1F78.c`](text/sub_1E1F78.c) | a wrapper | `0x1E1F78` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1E8480.c`](text/sub_1E8480.c) | a setter | `0x1E8480` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1F0E70.c`](text/sub_1F0E70.c) | a wrapper | `0x1F0E70` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1FADA0.c`](text/sub_1FADA0.c) | a wrapper | `0x1FADA0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_207CD0.c`](text/sub_207CD0.c) | a wrapper | `0x207CD0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_20D368.c`](text/sub_20D368.c) | a setter | `0x20D368` | - | 36 | **byte-exact on the disc** |
| [`text/sub_21B128.c`](text/sub_21B128.c) | a wrapper | `0x21B128` | - | 40 | **byte-exact on the disc** |
| [`text/sub_22A160.c`](text/sub_22A160.c) | a setter | `0x22A160` | - | 16 | **byte-exact on the disc** |
| [`text/sub_235FD0.c`](text/sub_235FD0.c) | a setter | `0x235FD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_235FE0.c`](text/sub_235FE0.c) | a setter | `0x235FE0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_241158.c`](text/sub_241158.c) | a wrapper | `0x241158` | - | 40 | **byte-exact on the disc** |
| [`text/sub_242C18.c`](text/sub_242C18.c) | a setter | `0x242C18` | - | 32 | **byte-exact on the disc** |
| [`text/sub_2433A8.c`](text/sub_2433A8.c) | a wrapper | `0x2433A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_244510.c`](text/sub_244510.c) | an accessor | `0x244510` | - | 12 | **byte-exact on the disc** |
| [`text/sub_244630.c`](text/sub_244630.c) | a wrapper | `0x244630` | - | 40 | **byte-exact on the disc** |
| [`text/sub_24CBC8.c`](text/sub_24CBC8.c) | a wrapper | `0x24CBC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_25ADE0.c`](text/sub_25ADE0.c) | a wrapper | `0x25ADE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_25B838.c`](text/sub_25B838.c) | a wrapper | `0x25B838` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2600B0.c`](text/sub_2600B0.c) | a wrapper | `0x2600B0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2616A8.c`](text/sub_2616A8.c) | a wrapper | `0x2616A8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_262E88.c`](text/sub_262E88.c) | a wrapper | `0x262E88` | - | 40 | **byte-exact on the disc** |
| [`text/sub_263AF0.c`](text/sub_263AF0.c) | a setter | `0x263AF0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_264FA8.c`](text/sub_264FA8.c) | a setter | `0x264FA8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_26CA50.c`](text/sub_26CA50.c) | a wrapper | `0x26CA50` | - | 40 | **byte-exact on the disc** |
| [`text/sub_275EE0.c`](text/sub_275EE0.c) | a wrapper | `0x275EE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_275F08.c`](text/sub_275F08.c) | a routine of two calls | `0x275F08` | - | 64 | **byte-exact on the disc** |
| [`text/sub_276260.c`](text/sub_276260.c) | a wrapper | `0x276260` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2775C0.c`](text/sub_2775C0.c) | a wrapper | `0x2775C0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2775E8.c`](text/sub_2775E8.c) | a wrapper | `0x2775E8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_277BF8.c`](text/sub_277BF8.c) | a wrapper | `0x277BF8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_277C50.c`](text/sub_277C50.c) | a wrapper | `0x277C50` | - | 44 | **byte-exact on the disc** |
| [`text/sub_277C80.c`](text/sub_277C80.c) | a wrapper | `0x277C80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_277CB0.c`](text/sub_277CB0.c) | a wrapper | `0x277CB0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_277D48.c`](text/sub_277D48.c) | a wrapper | `0x277D48` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277D70.c`](text/sub_277D70.c) | a wrapper | `0x277D70` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2783B8.c`](text/sub_2783B8.c) | a wrapper | `0x2783B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2783E0.c`](text/sub_2783E0.c) | a routine of two calls | `0x2783E0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_278410.c`](text/sub_278410.c) | a wrapper | `0x278410` | - | 36 | **byte-exact on the disc** |
| [`text/sub_278438.c`](text/sub_278438.c) | a wrapper | `0x278438` | - | 36 | **byte-exact on the disc** |
| [`text/sub_278460.c`](text/sub_278460.c) | a wrapper | `0x278460` | - | 36 | **byte-exact on the disc** |
| [`text/sub_278488.c`](text/sub_278488.c) | a wrapper | `0x278488` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2788B8.c`](text/sub_2788B8.c) | a wrapper | `0x2788B8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_27A608.c`](text/sub_27A608.c) | a wrapper | `0x27A608` | - | 44 | **byte-exact on the disc** |
| [`text/sub_27A678.c`](text/sub_27A678.c) | a wrapper | `0x27A678` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27ABE0.c`](text/sub_27ABE0.c) | a wrapper | `0x27ABE0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_27AC10.c`](text/sub_27AC10.c) | a wrapper | `0x27AC10` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27ADB8.c`](text/sub_27ADB8.c) | a wrapper | `0x27ADB8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27ADE0.c`](text/sub_27ADE0.c) | a wrapper | `0x27ADE0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27AEA8.c`](text/sub_27AEA8.c) | a wrapper | `0x27AEA8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_27BBC8.c`](text/sub_27BBC8.c) | a wrapper | `0x27BBC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D08B0.c`](text/sub_2D08B0.c) | a wrapper | `0x2D08B0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D1300.c`](text/sub_2D1300.c) | a wrapper | `0x2D1300` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2D1D18.c`](text/sub_2D1D18.c) | a wrapper | `0x2D1D18` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2DD710.c`](text/sub_2DD710.c) | a wrapper | `0x2DD710` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2DEE48.c`](text/sub_2DEE48.c) | a wrapper | `0x2DEE48` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2E0410.c`](text/sub_2E0410.c) | a routine of two calls | `0x2E0410` | - | 72 | **byte-exact on the disc** |
| [`text/sub_2E8300.c`](text/sub_2E8300.c) | a routine of two calls | `0x2E8300` | - | 84 | **byte-exact on the disc** |
| [`text/sub_2EC030.c`](text/sub_2EC030.c) | a wrapper | `0x2EC030` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2EC420.c`](text/sub_2EC420.c) | a setter | `0x2EC420` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2EEB88.c`](text/sub_2EEB88.c) | a wrapper | `0x2EEB88` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2F3F18.c`](text/sub_2F3F18.c) | a routine of two calls | `0x2F3F18` | - | 72 | **byte-exact on the disc** |
| [`text/sub_2F9D30.c`](text/sub_2F9D30.c) | a wrapper | `0x2F9D30` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2F9ED8.c`](text/sub_2F9ED8.c) | a wrapper | `0x2F9ED8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FF100.c`](text/sub_2FF100.c) | a wrapper | `0x2FF100` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FFE80.c`](text/sub_2FFE80.c) | a routine of two calls | `0x2FFE80` | - | 72 | **byte-exact on the disc** |
| [`text/sub_2FFEC8.c`](text/sub_2FFEC8.c) | a routine of two calls | `0x2FFEC8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3029E8.c`](text/sub_3029E8.c) | a wrapper | `0x3029E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_304948.c`](text/sub_304948.c) | a wrapper | `0x304948` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3119B8.c`](text/sub_3119B8.c) | a routine of two calls | `0x3119B8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_315320.c`](text/sub_315320.c) | a routine of two calls | `0x315320` | - | 68 | **byte-exact on the disc** |
| [`text/sub_315708.c`](text/sub_315708.c) | a routine of two calls | `0x315708` | - | 64 | **byte-exact on the disc** |
| [`text/sub_3170F0.c`](text/sub_3170F0.c) | a routine of two calls | `0x3170F0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_31A818.c`](text/sub_31A818.c) | a setter | `0x31A818` | - | 12 | **byte-exact on the disc** |
| [`text/sub_31E0C0.c`](text/sub_31E0C0.c) | a routine of two calls | `0x31E0C0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_331C00.c`](text/sub_331C00.c) | a routine of two calls | `0x331C00` | - | 76 | **byte-exact on the disc** |
| [`text/sub_339798.c`](text/sub_339798.c) | a routine of two calls | `0x339798` | - | 72 | **byte-exact on the disc** |
| [`text/sub_33CC78.c`](text/sub_33CC78.c) | a routine of two calls | `0x33CC78` | - | 80 | **byte-exact on the disc** |
| [`text/sub_33EAB8.c`](text/sub_33EAB8.c) | a routine of two calls | `0x33EAB8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_33EC68.c`](text/sub_33EC68.c) | a routine of two calls | `0x33EC68` | - | 72 | **byte-exact on the disc** |
| [`text/sub_342810.c`](text/sub_342810.c) | a routine of two calls | `0x342810` | - | 68 | **byte-exact on the disc** |
| [`text/sub_344F98.c`](text/sub_344F98.c) | a wrapper | `0x344F98` | - | 36 | **byte-exact on the disc** |
| [`text/sub_348A60.c`](text/sub_348A60.c) | a routine of two calls | `0x348A60` | - | 68 | **byte-exact on the disc** |
| [`text/sub_348DA8.c`](text/sub_348DA8.c) | a routine of two calls | `0x348DA8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3490F0.c`](text/sub_3490F0.c) | a routine of two calls | `0x3490F0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_357900.c`](text/sub_357900.c) | a routine of three calls | `0x357900` | - | 84 | **byte-exact on the disc** |
| [`text/sub_35CA60.c`](text/sub_35CA60.c) | a wrapper | `0x35CA60` | - | 40 | **byte-exact on the disc** |
| [`text/sub_35EB48.c`](text/sub_35EB48.c) | a wrapper | `0x35EB48` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3619A8.c`](text/sub_3619A8.c) | a setter | `0x3619A8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_361EC8.c`](text/sub_361EC8.c) | a wrapper | `0x361EC8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3721C8.c`](text/sub_3721C8.c) | a routine of two calls | `0x3721C8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_372618.c`](text/sub_372618.c) | a routine of two calls | `0x372618` | - | 72 | **byte-exact on the disc** |
| [`text/sub_373628.c`](text/sub_373628.c) | a routine of two calls | `0x373628` | - | 72 | **byte-exact on the disc** |
| [`text/sub_375B90.c`](text/sub_375B90.c) | a routine of two calls | `0x375B90` | - | 72 | **byte-exact on the disc** |
| [`text/sub_376648.c`](text/sub_376648.c) | a routine of two calls | `0x376648` | - | 76 | **byte-exact on the disc** |
| [`text/sub_376768.c`](text/sub_376768.c) | a routine of two calls | `0x376768` | - | 68 | **byte-exact on the disc** |
| [`text/sub_37B500.c`](text/sub_37B500.c) | a routine of two calls | `0x37B500` | - | 72 | **byte-exact on the disc** |
| [`text/sub_383390.c`](text/sub_383390.c) | a routine of two calls | `0x383390` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3833D8.c`](text/sub_3833D8.c) | a routine of three calls | `0x3833D8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_384540.c`](text/sub_384540.c) | a wrapper | `0x384540` | - | 48 | **byte-exact on the disc** |
| [`text/sub_384A00.c`](text/sub_384A00.c) | a routine of two calls | `0x384A00` | - | 72 | **byte-exact on the disc** |
| [`text/sub_384D60.c`](text/sub_384D60.c) | a routine of three calls | `0x384D60` | - | 84 | **byte-exact on the disc** |
| [`text/sub_384DB8.c`](text/sub_384DB8.c) | a routine of two calls | `0x384DB8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_389C40.c`](text/sub_389C40.c) | a wrapper | `0x389C40` | - | 36 | **byte-exact on the disc** |
| [`text/sub_38A820.c`](text/sub_38A820.c) | a wrapper | `0x38A820` | - | 40 | **byte-exact on the disc** |
| [`text/sub_38A848.c`](text/sub_38A848.c) | a wrapper | `0x38A848` | - | 44 | **byte-exact on the disc** |
| [`text/sub_38A878.c`](text/sub_38A878.c) | a wrapper | `0x38A878` | - | 40 | **byte-exact on the disc** |
| [`text/sub_38E3B0.c`](text/sub_38E3B0.c) | a wrapper | `0x38E3B0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_38E3E0.c`](text/sub_38E3E0.c) | a wrapper | `0x38E3E0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_38E410.c`](text/sub_38E410.c) | a wrapper | `0x38E410` | - | 44 | **byte-exact on the disc** |
| [`text/sub_38E440.c`](text/sub_38E440.c) | an accessor | `0x38E440` | - | 12 | **byte-exact on the disc** |
| [`text/sub_38E6C0.c`](text/sub_38E6C0.c) | a wrapper | `0x38E6C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_391A30.c`](text/sub_391A30.c) | a routine of twelve calls | `0x391A30` | - | 128 | **byte-exact on the disc** |
| [`text/sub_394708.c`](text/sub_394708.c) | a wrapper | `0x394708` | - | 40 | **byte-exact on the disc** |
| [`text/sub_398FF8.c`](text/sub_398FF8.c) | a routine of two calls | `0x398FF8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3A4D80.c`](text/sub_3A4D80.c) | a wrapper | `0x3A4D80` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A4DA8.c`](text/sub_3A4DA8.c) | a routine of two calls | `0x3A4DA8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3A63F8.c`](text/sub_3A63F8.c) | a wrapper | `0x3A63F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3AABF8.c`](text/sub_3AABF8.c) | a routine of two calls | `0x3AABF8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3ABF30.c`](text/sub_3ABF30.c) | a setter | `0x3ABF30` | - | 16 | **byte-exact on the disc** |
| [`text/sub_3ABFB0.c`](text/sub_3ABFB0.c) | a setter | `0x3ABFB0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3ADD48.c`](text/sub_3ADD48.c) | a setter | `0x3ADD48` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3AF848.c`](text/sub_3AF848.c) | a setter | `0x3AF848` | - | 16 | **byte-exact on the disc** |
| [`text/sub_3B45F0.c`](text/sub_3B45F0.c) | a wrapper | `0x3B45F0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3B4618.c`](text/sub_3B4618.c) | a routine of two calls | `0x3B4618` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3B6838.c`](text/sub_3B6838.c) | a wrapper | `0x3B6838` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3BA3C0.c`](text/sub_3BA3C0.c) | a wrapper | `0x3BA3C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3BBA78.c`](text/sub_3BBA78.c) | a wrapper | `0x3BBA78` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3C1050.c`](text/sub_3C1050.c) | a wrapper | `0x3C1050` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3C2480.c`](text/sub_3C2480.c) | a wrapper | `0x3C2480` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3C4FF8.c`](text/sub_3C4FF8.c) | a wrapper | `0x3C4FF8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3C5060.c`](text/sub_3C5060.c) | a wrapper | `0x3C5060` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3C6AA8.c`](text/sub_3C6AA8.c) | a setter | `0x3C6AA8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_3CA1F0.c`](text/sub_3CA1F0.c) | a wrapper | `0x3CA1F0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3CAC48.c`](text/sub_3CAC48.c) | a wrapper | `0x3CAC48` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3CE2D8.c`](text/sub_3CE2D8.c) | a routine of two calls | `0x3CE2D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3CF1B8.c`](text/sub_3CF1B8.c) | a routine of two calls | `0x3CF1B8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3CF200.c`](text/sub_3CF200.c) | a wrapper | `0x3CF200` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3CFAB0.c`](text/sub_3CFAB0.c) | a setter | `0x3CFAB0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3CFAD0.c`](text/sub_3CFAD0.c) | a setter | `0x3CFAD0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_42B430.c`](text/sub_42B430.c) | a wrapper | `0x42B430` | - | 36 | **byte-exact on the disc** |
| [`text/sub_42C400.c`](text/sub_42C400.c) | a wrapper | `0x42C400` | - | 36 | **byte-exact on the disc** |
| [`text/sub_42E040.c`](text/sub_42E040.c) | a wrapper | `0x42E040` | - | 36 | **byte-exact on the disc** |
| [`text/sub_436368.c`](text/sub_436368.c) | a wrapper | `0x436368` | - | 48 | **byte-exact on the disc** |
| [`text/sub_43A350.c`](text/sub_43A350.c) | a wrapper | `0x43A350` | - | 40 | **byte-exact on the disc** |
| [`text/sub_43AC00.c`](text/sub_43AC00.c) | a wrapper | `0x43AC00` | - | 36 | **byte-exact on the disc** |
| [`text/sub_43BFB8.c`](text/sub_43BFB8.c) | a wrapper | `0x43BFB8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_440130.c`](text/sub_440130.c) | a wrapper | `0x440130` | - | 40 | **byte-exact on the disc** |
| [`text/sub_440158.c`](text/sub_440158.c) | a wrapper | `0x440158` | - | 44 | **byte-exact on the disc** |
| [`text/sub_4401D8.c`](text/sub_4401D8.c) | a wrapper | `0x4401D8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_44D7E8.c`](text/sub_44D7E8.c) | a wrapper | `0x44D7E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_450020.c`](text/sub_450020.c) | a routine of two calls | `0x450020` | - | 80 | **byte-exact on the disc** |
| [`text/sub_4548B0.c`](text/sub_4548B0.c) | a wrapper | `0x4548B0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_455188.c`](text/sub_455188.c) | a wrapper | `0x455188` | - | 40 | **byte-exact on the disc** |
| [`text/sub_456410.c`](text/sub_456410.c) | a routine of two calls | `0x456410` | - | 72 | **byte-exact on the disc** |
| [`text/sub_45E0A8.c`](text/sub_45E0A8.c) | a wrapper | `0x45E0A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_45EA28.c`](text/sub_45EA28.c) | a wrapper | `0x45EA28` | - | 36 | **byte-exact on the disc** |
| [`text/sub_4611E8.c`](text/sub_4611E8.c) | a routine of two calls | `0x4611E8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_4627C8.c`](text/sub_4627C8.c) | a wrapper | `0x4627C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_463048.c`](text/sub_463048.c) | a wrapper | `0x463048` | - | 40 | **byte-exact on the disc** |
| [`text/sub_468858.c`](text/sub_468858.c) | a routine of two calls | `0x468858` | - | 60 | **byte-exact on the disc** |
| [`text/sub_4760F0.c`](text/sub_4760F0.c) | a routine of two calls | `0x4760F0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_476E10.c`](text/sub_476E10.c) | a routine of two calls | `0x476E10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_477B10.c`](text/sub_477B10.c) | a routine of two calls | `0x477B10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_47DF10.c`](text/sub_47DF10.c) | a routine of two calls | `0x47DF10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_488050.c`](text/sub_488050.c) | an accessor | `0x488050` | - | 16 | **byte-exact on the disc** |
| [`text/sub_489C88.c`](text/sub_489C88.c) | a routine of seven calls | `0x489C88` | - | 128 | **byte-exact on the disc** |
| [`text/sub_48B4D8.c`](text/sub_48B4D8.c) | a setter | `0x48B4D8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_48B4E8.c`](text/sub_48B4E8.c) | an accessor | `0x48B4E8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_48DAD8.c`](text/sub_48DAD8.c) | a setter | `0x48DAD8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_48F488.c`](text/sub_48F488.c) | a leaf | `0x48F488` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4A82F0.c`](text/sub_4A82F0.c) | a setter | `0x4A82F0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4F41C0.c`](text/sub_4F41C0.c) | an accessor | `0x4F41C0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4F41E0.c`](text/sub_4F41E0.c) | an accessor | `0x4F41E0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_51BD20.c`](text/sub_51BD20.c) | a routine of five calls | `0x51BD20` | - | 68 | **byte-exact on the disc** |
| [`text/sub_520578.c`](text/sub_520578.c) | a wrapper | `0x520578` | - | 36 | **byte-exact on the disc** |
| [`text/sub_539CE0.c`](text/sub_539CE0.c) | an accessor | `0x539CE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_541708.c`](text/sub_541708.c) | a wrapper | `0x541708` | - | 48 | **byte-exact on the disc** |
| [`text/sub_599E08.c`](text/sub_599E08.c) | a wrapper | `0x599E08` | - | 44 | **byte-exact on the disc** |
| [`text/sub_59E840.c`](text/sub_59E840.c) | an accessor | `0x59E840` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5A7B28.c`](text/sub_5A7B28.c) | a routine of two calls | `0x5A7B28` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5ABA40.c`](text/sub_5ABA40.c) | an accessor | `0x5ABA40` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5AD970.c`](text/sub_5AD970.c) | a setter | `0x5AD970` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5BFE08.c`](text/sub_5BFE08.c) | an accessor | `0x5BFE08` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5BFE80.c`](text/sub_5BFE80.c) | a wrapper | `0x5BFE80` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5C39E8.c`](text/sub_5C39E8.c) | a leaf | `0x5C39E8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5D54B8.c`](text/sub_5D54B8.c) | a setter | `0x5D54B8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5E5910.c`](text/sub_5E5910.c) | a setter | `0x5E5910` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5F5AE8.c`](text/sub_5F5AE8.c) | a setter | `0x5F5AE8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5FA808.c`](text/sub_5FA808.c) | an accessor | `0x5FA808` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5FA818.c`](text/sub_5FA818.c) | an accessor | `0x5FA818` | - | 12 | **byte-exact on the disc** |
| [`text/sub_602390.c`](text/sub_602390.c) | a setter | `0x602390` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6023A0.c`](text/sub_6023A0.c) | an accessor | `0x6023A0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6023B0.c`](text/sub_6023B0.c) | a setter | `0x6023B0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_60AEE8.c`](text/sub_60AEE8.c) | a setter | `0x60AEE8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_60B3A8.c`](text/sub_60B3A8.c) | a setter | `0x60B3A8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_60B418.c`](text/sub_60B418.c) | a wrapper | `0x60B418` | - | 40 | **byte-exact on the disc** |
| [`text/sub_60B7C0.c`](text/sub_60B7C0.c) | a setter | `0x60B7C0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6141E0.c`](text/sub_6141E0.c) | an accessor | `0x6141E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_61C678.c`](text/sub_61C678.c) | a setter | `0x61C678` | - | 16 | **byte-exact on the disc** |
| [`text/sub_61EA88.c`](text/sub_61EA88.c) | a setter | `0x61EA88` | - | 24 | **byte-exact on the disc** |
| [`text/sub_62E028.c`](text/sub_62E028.c) | a wrapper | `0x62E028` | - | 40 | **byte-exact on the disc** |
| [`text/sub_632710.c`](text/sub_632710.c) | a setter | `0x632710` | - | 12 | **byte-exact on the disc** |
| [`text/sub_633748.c`](text/sub_633748.c) | a setter | `0x633748` | - | 16 | **byte-exact on the disc** |
| [`text/sub_63BC00.c`](text/sub_63BC00.c) | a wrapper | `0x63BC00` | - | 48 | **byte-exact on the disc** |
| [`text/sub_63BC30.c`](text/sub_63BC30.c) | a wrapper | `0x63BC30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_63BC60.c`](text/sub_63BC60.c) | a wrapper | `0x63BC60` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63BF10.c`](text/sub_63BF10.c) | a setter | `0x63BF10` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63BF20.c`](text/sub_63BF20.c) | an accessor | `0x63BF20` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63DCC0.c`](text/sub_63DCC0.c) | a wrapper | `0x63DCC0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63DCE8.c`](text/sub_63DCE8.c) | a wrapper | `0x63DCE8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63DD10.c`](text/sub_63DD10.c) | a wrapper | `0x63DD10` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63DD38.c`](text/sub_63DD38.c) | a routine of two calls | `0x63DD38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_641360.c`](text/sub_641360.c) | a setter | `0x641360` | - | 16 | **byte-exact on the disc** |
| [`text/sub_641A30.c`](text/sub_641A30.c) | a wrapper | `0x641A30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_641E30.c`](text/sub_641E30.c) | a setter | `0x641E30` | - | 12 | **byte-exact on the disc** |
| [`text/sub_644588.c`](text/sub_644588.c) | a wrapper | `0x644588` | - | 40 | **byte-exact on the disc** |
| [`text/sub_647698.c`](text/sub_647698.c) | a setter | `0x647698` | - | 16 | **byte-exact on the disc** |
| [`text/sub_64DB38.c`](text/sub_64DB38.c) | a wrapper | `0x64DB38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_64F988.c`](text/sub_64F988.c) | a setter | `0x64F988` | - | 16 | **byte-exact on the disc** |
| [`text/sub_64FA70.c`](text/sub_64FA70.c) | a setter | `0x64FA70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_64FA80.c`](text/sub_64FA80.c) | a setter | `0x64FA80` | - | 16 | **byte-exact on the disc** |
| [`text/sub_651418.c`](text/sub_651418.c) | an accessor | `0x651418` | - | 12 | **byte-exact on the disc** |
| [`text/sub_65A550.c`](text/sub_65A550.c) | an accessor | `0x65A550` | - | 12 | **byte-exact on the disc** |
| [`text/sub_667380.c`](text/sub_667380.c) | an accessor | `0x667380` | - | 12 | **byte-exact on the disc** |
| [`text/sub_68DD30.c`](text/sub_68DD30.c) | a wrapper | `0x68DD30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6921D8.c`](text/sub_6921D8.c) | a wrapper | `0x6921D8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_692208.c`](text/sub_692208.c) | a wrapper | `0x692208` | - | 48 | **byte-exact on the disc** |
| [`text/sub_692290.c`](text/sub_692290.c) | a wrapper | `0x692290` | - | 40 | **byte-exact on the disc** |
| [`text/sub_692C98.c`](text/sub_692C98.c) | a wrapper | `0x692C98` | - | 44 | **byte-exact on the disc** |
| [`text/sub_692CC8.c`](text/sub_692CC8.c) | a wrapper | `0x692CC8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_692CF8.c`](text/sub_692CF8.c) | a wrapper | `0x692CF8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_692D28.c`](text/sub_692D28.c) | a wrapper | `0x692D28` | - | 48 | **byte-exact on the disc** |
| [`text/sub_692D58.c`](text/sub_692D58.c) | a wrapper | `0x692D58` | - | 48 | **byte-exact on the disc** |
| [`text/sub_692EF0.c`](text/sub_692EF0.c) | a wrapper | `0x692EF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_692F18.c`](text/sub_692F18.c) | a wrapper | `0x692F18` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6930B8.c`](text/sub_6930B8.c) | a wrapper | `0x6930B8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6930E8.c`](text/sub_6930E8.c) | a wrapper | `0x6930E8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6936A0.c`](text/sub_6936A0.c) | a wrapper | `0x6936A0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_693788.c`](text/sub_693788.c) | a wrapper | `0x693788` | - | 60 | **byte-exact on the disc** |
| [`text/sub_696460.c`](text/sub_696460.c) | an accessor | `0x696460` | - | 12 | **byte-exact on the disc** |
| [`text/sub_69AD80.c`](text/sub_69AD80.c) | a wrapper | `0x69AD80` | - | 40 | **byte-exact on the disc** |
| [`text/sub_69ADA8.c`](text/sub_69ADA8.c) | a wrapper | `0x69ADA8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_69ADD0.c`](text/sub_69ADD0.c) | a wrapper | `0x69ADD0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6A4750.c`](text/sub_6A4750.c) | a wrapper | `0x6A4750` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6AB530.c`](text/sub_6AB530.c) | an accessor | `0x6AB530` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6B8310.c`](text/sub_6B8310.c) | a wrapper | `0x6B8310` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6BF730.c`](text/sub_6BF730.c) | a setter | `0x6BF730` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6CD468.c`](text/sub_6CD468.c) | an accessor | `0x6CD468` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6D8E68.c`](text/sub_6D8E68.c) | a wrapper | `0x6D8E68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6D8FA4.c`](text/sub_6D8FA4.c) | an accessor | `0x6D8FA4` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6DA340.c`](text/sub_6DA340.c) | an accessor | `0x6DA340` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6DBF8C.c`](text/sub_6DBF8C.c) | an accessor | `0x6DBF8C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6DDAC8.c`](text/sub_6DDAC8.c) | an accessor | `0x6DDAC8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6E0854.c`](text/sub_6E0854.c) | an accessor | `0x6E0854` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6E0860.c`](text/sub_6E0860.c) | a setter | `0x6E0860` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6E28C8.c`](text/sub_6E28C8.c) | an accessor | `0x6E28C8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6E28D8.c`](text/sub_6E28D8.c) | an accessor | `0x6E28D8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6E39FC.c`](text/sub_6E39FC.c) | a setter | `0x6E39FC` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6E6794.c`](text/sub_6E6794.c) | a setter | `0x6E6794` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6E67A0.c`](text/sub_6E67A0.c) | a setter | `0x6E67A0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6EEC0C.c`](text/sub_6EEC0C.c) | an accessor | `0x6EEC0C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6EEC50.c`](text/sub_6EEC50.c) | a setter | `0x6EEC50` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6EEC5C.c`](text/sub_6EEC5C.c) | an accessor | `0x6EEC5C` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6F2A4C.c`](text/sub_6F2A4C.c) | an accessor | `0x6F2A4C` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6F5B44.c`](text/sub_6F5B44.c) | an accessor | `0x6F5B44` | - | 20 | **byte-exact on the disc** |
| [`text/sub_70473C.c`](text/sub_70473C.c) | a setter | `0x70473C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_70474C.c`](text/sub_70474C.c) | a setter | `0x70474C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7047FC.c`](text/sub_7047FC.c) | an accessor | `0x7047FC` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7165D4.c`](text/sub_7165D4.c) | a wrapper | `0x7165D4` | - | 44 | **byte-exact on the disc** |
| [`text/sub_71A72C.c`](text/sub_71A72C.c) | a setter | `0x71A72C` | - | 12 | **byte-exact on the disc** |
| [`text/sub_71A738.c`](text/sub_71A738.c) | a setter | `0x71A738` | - | 12 | **byte-exact on the disc** |
| [`text/sub_71A744.c`](text/sub_71A744.c) | a wrapper | `0x71A744` | - | 44 | **byte-exact on the disc** |
| [`text/sub_71E324.c`](text/sub_71E324.c) | a setter | `0x71E324` | - | 12 | **byte-exact on the disc** |
| [`text/sub_71E330.c`](text/sub_71E330.c) | a wrapper | `0x71E330` | - | 44 | **byte-exact on the disc** |
| [`text/sub_71E384.c`](text/sub_71E384.c) | a setter | `0x71E384` | - | 12 | **byte-exact on the disc** |
| [`text/sub_71E390.c`](text/sub_71E390.c) | a setter | `0x71E390` | - | 12 | **byte-exact on the disc** |
| [`text/sub_71E39C.c`](text/sub_71E39C.c) | a wrapper | `0x71E39C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_720654.c`](text/sub_720654.c) | a setter | `0x720654` | - | 16 | **byte-exact on the disc** |
| [`text/sub_720664.c`](text/sub_720664.c) | a setter | `0x720664` | - | 16 | **byte-exact on the disc** |
| [`text/sub_720674.c`](text/sub_720674.c) | a setter | `0x720674` | - | 12 | **byte-exact on the disc** |
| [`text/sub_720680.c`](text/sub_720680.c) | a setter | `0x720680` | - | 12 | **byte-exact on the disc** |
| [`text/sub_72068C.c`](text/sub_72068C.c) | a wrapper | `0x72068C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7BC854.c`](text/sub_7BC854.c) | an accessor | `0x7BC854` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7BC860.c`](text/sub_7BC860.c) | an accessor | `0x7BC860` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7D4274.c`](text/sub_7D4274.c) | a wrapper | `0x7D4274` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7D429C.c`](text/sub_7D429C.c) | a wrapper | `0x7D429C` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7E26BC.c`](text/sub_7E26BC.c) | a setter | `0x7E26BC` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7E26C8.c`](text/sub_7E26C8.c) | a setter | `0x7E26C8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7E26D4.c`](text/sub_7E26D4.c) | a wrapper | `0x7E26D4` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7E5600.c`](text/sub_7E5600.c) | a wrapper | `0x7E5600` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7E56E8.c`](text/sub_7E56E8.c) | a wrapper | `0x7E56E8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_805EB0.c`](text/sub_805EB0.c) | an accessor | `0x805EB0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_810418.c`](text/sub_810418.c) | a setter | `0x810418` | - | 12 | **byte-exact on the disc** |
| [`text/sub_81C718.c`](text/sub_81C718.c) | a wrapper | `0x81C718` | - | 44 | **byte-exact on the disc** |
| [`text/sub_81E988.c`](text/sub_81E988.c) | a wrapper | `0x81E988` | - | 44 | **byte-exact on the disc** |
| [`text/sub_81FC08.c`](text/sub_81FC08.c) | an accessor | `0x81FC08` | - | 12 | **byte-exact on the disc** |
| [`text/sub_823838.c`](text/sub_823838.c) | an accessor | `0x823838` | - | 20 | **byte-exact on the disc** |
| [`text/sub_826050.c`](text/sub_826050.c) | an accessor | `0x826050` | - | 12 | **byte-exact on the disc** |
| [`text/sub_826060.c`](text/sub_826060.c) | an accessor | `0x826060` | - | 12 | **byte-exact on the disc** |
| [`text/sub_8266F8.c`](text/sub_8266F8.c) | an accessor | `0x8266F8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_828260.c`](text/sub_828260.c) | a wrapper | `0x828260` | - | 44 | **byte-exact on the disc** |
| [`text/sub_828290.c`](text/sub_828290.c) | a wrapper | `0x828290` | - | 40 | **byte-exact on the disc** |
| [`text/sub_830670.c`](text/sub_830670.c) | a leaf | `0x830670` | - | 20 | **byte-exact on the disc** |
| [`text/sub_8306C8.c`](text/sub_8306C8.c) | a setter | `0x8306C8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_832960.c`](text/sub_832960.c) | a setter | `0x832960` | - | 12 | **byte-exact on the disc** |
| [`text/sub_149E8.c`](text/sub_149E8.c) | a routine of three calls | `0x149E8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_24E00.c`](text/sub_24E00.c) | a wrapper | `0x24E00` | - | 48 | **byte-exact on the disc** |
| [`text/sub_24E30.c`](text/sub_24E30.c) | a wrapper | `0x24E30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_24E60.c`](text/sub_24E60.c) | a wrapper | `0x24E60` | - | 48 | **byte-exact on the disc** |
| [`text/sub_25C30.c`](text/sub_25C30.c) | a wrapper | `0x25C30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_57470.c`](text/sub_57470.c) | a wrapper | `0x57470` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7FA40.c`](text/sub_7FA40.c) | a wrapper | `0x7FA40` | - | 52 | **byte-exact on the disc** |
| [`text/sub_EBB10.c`](text/sub_EBB10.c) | a routine of three calls | `0xEBB10` | - | 96 | **byte-exact on the disc** |
| [`text/sub_16D2E0.c`](text/sub_16D2E0.c) | a wrapper | `0x16D2E0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1CD500.c`](text/sub_1CD500.c) | a wrapper | `0x1CD500` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1D2760.c`](text/sub_1D2760.c) | a wrapper | `0x1D2760` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1FF108.c`](text/sub_1FF108.c) | a routine of two calls | `0x1FF108` | - | 80 | **byte-exact on the disc** |
| [`text/sub_20C2F8.c`](text/sub_20C2F8.c) | a wrapper | `0x20C2F8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_20FD90.c`](text/sub_20FD90.c) | a wrapper | `0x20FD90` | - | 84 | **byte-exact on the disc** |
| [`text/sub_21A268.c`](text/sub_21A268.c) | a wrapper | `0x21A268` | - | 48 | **byte-exact on the disc** |
| [`text/sub_21EC00.c`](text/sub_21EC00.c) | a wrapper | `0x21EC00` | - | 84 | **byte-exact on the disc** |
| [`text/sub_235400.c`](text/sub_235400.c) | a wrapper | `0x235400` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2355F8.c`](text/sub_2355F8.c) | a wrapper | `0x2355F8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2394A8.c`](text/sub_2394A8.c) | a routine of three calls | `0x2394A8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_242388.c`](text/sub_242388.c) | a wrapper | `0x242388` | - | 48 | **byte-exact on the disc** |
| [`text/sub_24DA88.c`](text/sub_24DA88.c) | a wrapper | `0x24DA88` | - | 48 | **byte-exact on the disc** |
| [`text/sub_256448.c`](text/sub_256448.c) | a routine of three calls | `0x256448` | - | 100 | **byte-exact on the disc** |
| [`text/sub_274710.c`](text/sub_274710.c) | a routine of two calls | `0x274710` | - | 104 | **byte-exact on the disc** |
| [`text/sub_27E158.c`](text/sub_27E158.c) | a wrapper | `0x27E158` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2E3A68.c`](text/sub_2E3A68.c) | a wrapper | `0x2E3A68` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2F3928.c`](text/sub_2F3928.c) | a wrapper | `0x2F3928` | - | 68 | **byte-exact on the disc** |
| [`text/sub_320EE8.c`](text/sub_320EE8.c) | a routine of four calls | `0x320EE8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_332230.c`](text/sub_332230.c) | a routine of two calls | `0x332230` | - | 76 | **byte-exact on the disc** |
| [`text/sub_39AD88.c`](text/sub_39AD88.c) | a routine of three calls | `0x39AD88` | - | 96 | **byte-exact on the disc** |
| [`text/sub_3B1A20.c`](text/sub_3B1A20.c) | a routine of two calls | `0x3B1A20` | - | 80 | **byte-exact on the disc** |
| [`text/sub_46AB58.c`](text/sub_46AB58.c) | a wrapper | `0x46AB58` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46AB90.c`](text/sub_46AB90.c) | a wrapper | `0x46AB90` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46AC38.c`](text/sub_46AC38.c) | a wrapper | `0x46AC38` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46ADB8.c`](text/sub_46ADB8.c) | a routine of two calls | `0x46ADB8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_46B328.c`](text/sub_46B328.c) | a wrapper | `0x46B328` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46B360.c`](text/sub_46B360.c) | a wrapper | `0x46B360` | - | 48 | **byte-exact on the disc** |
| [`text/sub_46B390.c`](text/sub_46B390.c) | a wrapper | `0x46B390` | - | 48 | **byte-exact on the disc** |
| [`text/sub_46B3C0.c`](text/sub_46B3C0.c) | a wrapper | `0x46B3C0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46B3F8.c`](text/sub_46B3F8.c) | a wrapper | `0x46B3F8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_46B430.c`](text/sub_46B430.c) | a wrapper | `0x46B430` | - | 48 | **byte-exact on the disc** |
| [`text/sub_46B460.c`](text/sub_46B460.c) | a wrapper | `0x46B460` | - | 56 | **byte-exact on the disc** |
| [`text/sub_46B498.c`](text/sub_46B498.c) | a wrapper | `0x46B498` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46B4F0.c`](text/sub_46B4F0.c) | a wrapper | `0x46B4F0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B3200.c`](text/sub_5B3200.c) | a wrapper | `0x5B3200` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5C3DF8.c`](text/sub_5C3DF8.c) | a wrapper | `0x5C3DF8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5C5988.c`](text/sub_5C5988.c) | a wrapper | `0x5C5988` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5D1460.c`](text/sub_5D1460.c) | a routine of two calls | `0x5D1460` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5F5ED0.c`](text/sub_5F5ED0.c) | a wrapper | `0x5F5ED0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5F8CF0.c`](text/sub_5F8CF0.c) | a wrapper | `0x5F8CF0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6916D8.c`](text/sub_6916D8.c) | a routine of two calls | `0x6916D8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6949A0.c`](text/sub_6949A0.c) | a wrapper | `0x6949A0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6D969C.c`](text/sub_6D969C.c) | a routine of two calls | `0x6D969C` | - | 56 | **byte-exact on the disc** |
| [`text/sub_6F1FE0.c`](text/sub_6F1FE0.c) | a wrapper | `0x6F1FE0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_830690.c`](text/sub_830690.c) | a wrapper | `0x830690` | - | 52 | **byte-exact on the disc** |
| [`text/sub_832928.c`](text/sub_832928.c) | a wrapper | `0x832928` | - | 52 | **byte-exact on the disc** |
| [`text/class_841830.cpp`](text/class_841830.cpp) | a class: an override and two destructors (C++) | `0x157D8`, `0x15828`, `0x15838` | - | 140 | **byte-exact on the disc** |
| [`text/sub_14748.c`](text/sub_14748.c) | a setter | `0x14748` | - | 20 | **byte-exact on the disc** |
| [`text/sub_158C8.c`](text/sub_158C8.c) | a wrapper | `0x158C8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_211F8.c`](text/sub_211F8.c) | a routine of two calls | `0x211F8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_21E20.c`](text/sub_21E20.c) | a routine of two calls | `0x21E20` | - | 88 | **byte-exact on the disc** |
| [`text/sub_57D28.c`](text/sub_57D28.c) | a wrapper | `0x57D28` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6AB98.c`](text/sub_6AB98.c) | a wrapper | `0x6AB98` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6B060.c`](text/sub_6B060.c) | a wrapper | `0x6B060` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6C190.c`](text/sub_6C190.c) | a wrapper | `0x6C190` | - | 68 | **byte-exact on the disc** |
| [`text/sub_73C08.c`](text/sub_73C08.c) | a wrapper | `0x73C08` | - | 48 | **byte-exact on the disc** |
| [`text/sub_79CF8.c`](text/sub_79CF8.c) | a wrapper | `0x79CF8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_C2548.c`](text/sub_C2548.c) | a wrapper | `0xC2548` | - | 76 | **byte-exact on the disc** |
| [`text/sub_D56B8.c`](text/sub_D56B8.c) | a wrapper | `0xD56B8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_EC1E8.c`](text/sub_EC1E8.c) | a wrapper | `0xEC1E8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_1167F8.c`](text/sub_1167F8.c) | a wrapper | `0x1167F8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_126840.c`](text/sub_126840.c) | a routine of three calls | `0x126840` | - | 96 | **byte-exact on the disc** |
| [`text/sub_130578.c`](text/sub_130578.c) | a wrapper | `0x130578` | - | 68 | **byte-exact on the disc** |
| [`text/sub_139FE0.c`](text/sub_139FE0.c) | a wrapper | `0x139FE0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1CD468.c`](text/sub_1CD468.c) | a setter | `0x1CD468` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1D2710.c`](text/sub_1D2710.c) | a wrapper | `0x1D2710` | - | 80 | **byte-exact on the disc** |
| [`text/sub_1D30B0.c`](text/sub_1D30B0.c) | a wrapper | `0x1D30B0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1D3940.c`](text/sub_1D3940.c) | a wrapper | `0x1D3940` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1D6A60.c`](text/sub_1D6A60.c) | a wrapper | `0x1D6A60` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1F1168.c`](text/sub_1F1168.c) | a wrapper | `0x1F1168` | - | 76 | **byte-exact on the disc** |
| [`text/sub_202FC8.c`](text/sub_202FC8.c) | a wrapper | `0x202FC8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_231790.c`](text/sub_231790.c) | a wrapper | `0x231790` | - | 76 | **byte-exact on the disc** |
| [`text/sub_232FF8.c`](text/sub_232FF8.c) | a wrapper | `0x232FF8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_2387C8.c`](text/sub_2387C8.c) | a wrapper | `0x2387C8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_23A410.c`](text/sub_23A410.c) | a wrapper | `0x23A410` | - | 60 | **byte-exact on the disc** |
| [`text/sub_241420.c`](text/sub_241420.c) | a wrapper | `0x241420` | - | 76 | **byte-exact on the disc** |
| [`text/sub_268808.c`](text/sub_268808.c) | a wrapper | `0x268808` | - | 60 | **byte-exact on the disc** |
| [`text/sub_2F3A00.c`](text/sub_2F3A00.c) | a routine of two calls | `0x2F3A00` | - | 92 | **byte-exact on the disc** |
| [`text/sub_2F8878.c`](text/sub_2F8878.c) | a wrapper | `0x2F8878` | - | 60 | **byte-exact on the disc** |
| [`text/sub_2FEB30.c`](text/sub_2FEB30.c) | a wrapper | `0x2FEB30` | - | 68 | **byte-exact on the disc** |
| [`text/sub_30CD50.c`](text/sub_30CD50.c) | a wrapper | `0x30CD50` | - | 64 | **byte-exact on the disc** |
| [`text/sub_372270.c`](text/sub_372270.c) | a wrapper | `0x372270` | - | 72 | **byte-exact on the disc** |
| [`text/sub_385B28.c`](text/sub_385B28.c) | a wrapper | `0x385B28` | - | 116 | **byte-exact on the disc** |
| [`text/sub_388500.c`](text/sub_388500.c) | a wrapper | `0x388500` | - | 84 | **byte-exact on the disc** |
| [`text/sub_389708.c`](text/sub_389708.c) | a wrapper | `0x389708` | - | 76 | **byte-exact on the disc** |
| [`text/sub_389948.c`](text/sub_389948.c) | a wrapper | `0x389948` | - | 76 | **byte-exact on the disc** |
| [`text/sub_3C1078.c`](text/sub_3C1078.c) | a wrapper | `0x3C1078` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3D1848.c`](text/sub_3D1848.c) | a wrapper | `0x3D1848` | - | 68 | **byte-exact on the disc** |
| [`text/sub_429E90.c`](text/sub_429E90.c) | a wrapper | `0x429E90` | - | 60 | **byte-exact on the disc** |
| [`text/sub_434378.c`](text/sub_434378.c) | a wrapper | `0x434378` | - | 60 | **byte-exact on the disc** |
| [`text/sub_4343B8.c`](text/sub_4343B8.c) | a wrapper | `0x4343B8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_4354C8.c`](text/sub_4354C8.c) | a routine of two calls | `0x4354C8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_435518.c`](text/sub_435518.c) | a wrapper | `0x435518` | - | 76 | **byte-exact on the disc** |
| [`text/sub_468898.c`](text/sub_468898.c) | a wrapper | `0x468898` | - | 80 | **byte-exact on the disc** |
| [`text/sub_46B5A0.c`](text/sub_46B5A0.c) | a setter | `0x46B5A0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_4789B8.c`](text/sub_4789B8.c) | a wrapper | `0x4789B8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_487F88.c`](text/sub_487F88.c) | a wrapper | `0x487F88` | - | 64 | **byte-exact on the disc** |
| [`text/sub_48FE40.c`](text/sub_48FE40.c) | a routine of two calls | `0x48FE40` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5B4130.c`](text/sub_5B4130.c) | a wrapper | `0x5B4130` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5D07B0.c`](text/sub_5D07B0.c) | a wrapper | `0x5D07B0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5D5A60.c`](text/sub_5D5A60.c) | a wrapper | `0x5D5A60` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5E28D0.c`](text/sub_5E28D0.c) | an initialiser | `0x5E28D0` | - | 172 | **byte-exact on the disc** |
| [`text/sub_602DF8.c`](text/sub_602DF8.c) | a wrapper | `0x602DF8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_602E50.c`](text/sub_602E50.c) | a wrapper | `0x602E50` | - | 84 | **byte-exact on the disc** |
| [`text/sub_616FA0.c`](text/sub_616FA0.c) | an initialiser | `0x616FA0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_61B2B8.c`](text/sub_61B2B8.c) | a wrapper | `0x61B2B8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_61BEF8.c`](text/sub_61BEF8.c) | a routine of two calls | `0x61BEF8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_658F00.c`](text/sub_658F00.c) | a setter | `0x658F00` | - | 40 | **byte-exact on the disc** |
| [`text/sub_674CA0.c`](text/sub_674CA0.c) | a routine of two calls | `0x674CA0` | - | 172 | **byte-exact on the disc** |
| [`text/sub_692E00.c`](text/sub_692E00.c) | a routine of two calls | `0x692E00` | - | 128 | **byte-exact on the disc** |
| [`text/sub_692E80.c`](text/sub_692E80.c) | a routine of two calls | `0x692E80` | - | 112 | **byte-exact on the disc** |
| [`text/sub_6AA358.c`](text/sub_6AA358.c) | a wrapper | `0x6AA358` | - | 60 | **byte-exact on the disc** |
| [`text/class_8417B8.cpp`](text/class_8417B8.cpp) | the destructors of a class (C++) | `0x157B8`, `0x15780` | - | 64 | **byte-exact on the disc** |
| [`text/class_841860.cpp`](text/class_841860.cpp) | the destructors of a class (C++) | `0x16218`, `0x16228` | - | 64 | **byte-exact on the disc** |
| [`text/class_8418B0.cpp`](text/class_8418B0.cpp) | the destructors of a class (C++) | `0x16638`, `0x16650` | - | 88 | **byte-exact on the disc** |
| [`text/class_841910.cpp`](text/class_841910.cpp) | the destructors of a class (C++) | `0x16988`, `0x169A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_841970.cpp`](text/class_841970.cpp) | the destructors of a class (C++) | `0x16CD8`, `0x16CF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8419D0.cpp`](text/class_8419D0.cpp) | the destructors of a class (C++) | `0x17238`, `0x17248` | - | 64 | **byte-exact on the disc** |
| [`text/class_841A00.cpp`](text/class_841A00.cpp) | the destructors of a class (C++) | `0x17818`, `0x177E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_841A60.cpp`](text/class_841A60.cpp) | the destructors of a class (C++) | `0x17AE0`, `0x17AF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_841A90.cpp`](text/class_841A90.cpp) | the destructors of a class (C++) | `0x17D48`, `0x17D10` | - | 64 | **byte-exact on the disc** |
| [`text/class_841AC0.cpp`](text/class_841AC0.cpp) | the destructors of a class (C++) | `0x18020`, `0x17FE8` | - | 64 | **byte-exact on the disc** |
| [`text/class_841AF0.cpp`](text/class_841AF0.cpp) | the destructors of a class (C++) | `0x183B8`, `0x18380` | - | 64 | **byte-exact on the disc** |
| [`text/class_841B20.cpp`](text/class_841B20.cpp) | the destructors of a class (C++) | `0x18668`, `0x18678` | - | 64 | **byte-exact on the disc** |
| [`text/class_841B50.cpp`](text/class_841B50.cpp) | the destructors of a class (C++) | `0x189D8`, `0x189A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_841B80.cpp`](text/class_841B80.cpp) | the destructors of a class (C++) | `0x18E68`, `0x18E78` | - | 64 | **byte-exact on the disc** |
| [`text/class_841BB0.cpp`](text/class_841BB0.cpp) | the destructors of a class (C++) | `0x19058`, `0x19020` | - | 64 | **byte-exact on the disc** |
| [`text/class_841BE0.cpp`](text/class_841BE0.cpp) | the destructors of a class (C++) | `0x1A0C0`, `0x1A0D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_841C10.cpp`](text/class_841C10.cpp) | the destructors of a class (C++) | `0x1A1B8`, `0x1A1C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_841C40.cpp`](text/class_841C40.cpp) | the destructors of a class (C++) | `0x1A438`, `0x1A400` | - | 64 | **byte-exact on the disc** |
| [`text/class_841C70.cpp`](text/class_841C70.cpp) | the destructors of a class (C++) | `0x1AA10`, `0x1AA28` | - | 88 | **byte-exact on the disc** |
| [`text/class_841CA0.cpp`](text/class_841CA0.cpp) | the destructors of a class (C++) | `0x1AD88`, `0x1AD98` | - | 64 | **byte-exact on the disc** |
| [`text/class_841D00.cpp`](text/class_841D00.cpp) | the destructors of a class (C++) | `0x1C548`, `0x1C510` | - | 64 | **byte-exact on the disc** |
| [`text/class_841D30.cpp`](text/class_841D30.cpp) | the destructors of a class (C++) | `0x1C810`, `0x1C7D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_841D60.cpp`](text/class_841D60.cpp) | the destructors of a class (C++) | `0x1D7A8`, `0x1D7B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_841D90.cpp`](text/class_841D90.cpp) | the destructors of a class (C++) | `0x1DAF8`, `0x1DB08` | - | 64 | **byte-exact on the disc** |
| [`text/class_841DC0.cpp`](text/class_841DC0.cpp) | the destructors of a class (C++) | `0x1EAC8`, `0x1EA88` | - | 88 | **byte-exact on the disc** |
| [`text/class_841DF0.cpp`](text/class_841DF0.cpp) | the destructors of a class (C++) | `0x1EC28`, `0x1EC40` | - | 88 | **byte-exact on the disc** |
| [`text/class_841E20.cpp`](text/class_841E20.cpp) | the destructors of a class (C++) | `0x1F348`, `0x1F358` | - | 64 | **byte-exact on the disc** |
| [`text/class_841E50.cpp`](text/class_841E50.cpp) | the destructors of a class (C++) | `0x20228`, `0x20238` | - | 64 | **byte-exact on the disc** |
| [`text/class_8422C0.cpp`](text/class_8422C0.cpp) | the destructors of a class (C++) | `0x573E0`, `0x573F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_842360.cpp`](text/class_842360.cpp) | the destructors of a class (C++) | `0x57D78`, `0x57D88` | - | 64 | **byte-exact on the disc** |
| [`text/class_842390.cpp`](text/class_842390.cpp) | the destructors of a class (C++) | `0x58220`, `0x58230` | - | 64 | **byte-exact on the disc** |
| [`text/class_8423C0.cpp`](text/class_8423C0.cpp) | the destructors of a class (C++) | `0x59AC0`, `0x59AD0` | - | 64 | **byte-exact on the disc** |
| [`text/class_842420.cpp`](text/class_842420.cpp) | the destructors of a class (C++) | `0x5BBC0`, `0x5BB88` | - | 64 | **byte-exact on the disc** |
| [`text/class_842450.cpp`](text/class_842450.cpp) | the destructors of a class (C++) | `0x5C1E0`, `0x5C1A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_842480.cpp`](text/class_842480.cpp) | the destructors of a class (C++) | `0x5C8C0`, `0x5C888` | - | 64 | **byte-exact on the disc** |
| [`text/class_8424B0.cpp`](text/class_8424B0.cpp) | the destructors of a class (C++) | `0x5E960`, `0x5E970` | - | 64 | **byte-exact on the disc** |
| [`text/class_842510.cpp`](text/class_842510.cpp) | the destructors of a class (C++) | `0x5F010`, `0x5F020` | - | 64 | **byte-exact on the disc** |
| [`text/class_842540.cpp`](text/class_842540.cpp) | the destructors of a class (C++) | `0x5F210`, `0x5F220` | - | 64 | **byte-exact on the disc** |
| [`text/class_842570.cpp`](text/class_842570.cpp) | the destructors of a class (C++) | `0x5F368`, `0x5F378` | - | 64 | **byte-exact on the disc** |
| [`text/class_8425A0.cpp`](text/class_8425A0.cpp) | the destructors of a class (C++) | `0x5FA88`, `0x5FAA0` | - | 88 | **byte-exact on the disc** |
| [`text/class_842600.cpp`](text/class_842600.cpp) | the destructors of a class (C++) | `0x611C0`, `0x611D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842660.cpp`](text/class_842660.cpp) | the destructors of a class (C++) | `0x617D8`, `0x617F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8426C0.cpp`](text/class_8426C0.cpp) | the destructors of a class (C++) | `0x61A58`, `0x61A70` | - | 88 | **byte-exact on the disc** |
| [`text/class_842780.cpp`](text/class_842780.cpp) | the destructors of a class (C++) | `0x627D0`, `0x627E8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8427E0.cpp`](text/class_8427E0.cpp) | the destructors of a class (C++) | `0x63060`, `0x63020` | - | 88 | **byte-exact on the disc** |
| [`text/class_842840.cpp`](text/class_842840.cpp) | the destructors of a class (C++) | `0x63768`, `0x63728` | - | 88 | **byte-exact on the disc** |
| [`text/class_842900.cpp`](text/class_842900.cpp) | the destructors of a class (C++) | `0x648E0`, `0x648F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842960.cpp`](text/class_842960.cpp) | the destructors of a class (C++) | `0x64BE8`, `0x64C00` | - | 88 | **byte-exact on the disc** |
| [`text/class_842A20.cpp`](text/class_842A20.cpp) | the destructors of a class (C++) | `0x65628`, `0x65640` | - | 88 | **byte-exact on the disc** |
| [`text/class_842A80.cpp`](text/class_842A80.cpp) | the destructors of a class (C++) | `0x65838`, `0x657F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842AE0.cpp`](text/class_842AE0.cpp) | the destructors of a class (C++) | `0x659C0`, `0x659D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842B40.cpp`](text/class_842B40.cpp) | the destructors of a class (C++) | `0x65D50`, `0x65D68` | - | 88 | **byte-exact on the disc** |
| [`text/class_842C00.cpp`](text/class_842C00.cpp) | the destructors of a class (C++) | `0x66500`, `0x66518` | - | 88 | **byte-exact on the disc** |
| [`text/class_842C60.cpp`](text/class_842C60.cpp) | the destructors of a class (C++) | `0x66618`, `0x66630` | - | 88 | **byte-exact on the disc** |
| [`text/class_842CC0.cpp`](text/class_842CC0.cpp) | the destructors of a class (C++) | `0x667F0`, `0x667B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_842D20.cpp`](text/class_842D20.cpp) | the destructors of a class (C++) | `0x66A68`, `0x66A80` | - | 88 | **byte-exact on the disc** |
| [`text/class_842D80.cpp`](text/class_842D80.cpp) | the destructors of a class (C++) | `0x66B60`, `0x66B78` | - | 88 | **byte-exact on the disc** |
| [`text/class_842DE0.cpp`](text/class_842DE0.cpp) | the destructors of a class (C++) | `0x66CD0`, `0x66CE8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842E40.cpp`](text/class_842E40.cpp) | the destructors of a class (C++) | `0x673B0`, `0x673C8` | - | 88 | **byte-exact on the disc** |
| [`text/class_842EA0.cpp`](text/class_842EA0.cpp) | the destructors of a class (C++) | `0x67480`, `0x67498` | - | 88 | **byte-exact on the disc** |
| [`text/class_842F00.cpp`](text/class_842F00.cpp) | the destructors of a class (C++) | `0x677C8`, `0x677E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_842FC0.cpp`](text/class_842FC0.cpp) | the destructors of a class (C++) | `0x67D08`, `0x67D20` | - | 88 | **byte-exact on the disc** |
| [`text/class_843020.cpp`](text/class_843020.cpp) | the destructors of a class (C++) | `0x69220`, `0x69230` | - | 64 | **byte-exact on the disc** |
| [`text/class_843038.cpp`](text/class_843038.cpp) | the destructors of a class (C++) | `0x69758`, `0x69768` | - | 64 | **byte-exact on the disc** |
| [`text/class_843050.cpp`](text/class_843050.cpp) | the destructors of a class (C++) | `0x6A038`, `0x6A048` | - | 64 | **byte-exact on the disc** |
| [`text/class_843098.cpp`](text/class_843098.cpp) | the destructors of a class (C++) | `0x6A248`, `0x6A210` | - | 64 | **byte-exact on the disc** |
| [`text/class_8430F0.cpp`](text/class_8430F0.cpp) | the destructors of a class (C++) | `0x6A588`, `0x6A598` | - | 64 | **byte-exact on the disc** |
| [`text/class_843148.cpp`](text/class_843148.cpp) | the destructors of a class (C++) | `0x6AA50`, `0x6AA60` | - | 64 | **byte-exact on the disc** |
| [`text/class_8431A0.cpp`](text/class_8431A0.cpp) | the destructors of a class (C++) | `0x6AFC0`, `0x6AF88` | - | 64 | **byte-exact on the disc** |
| [`text/class_8431F8.cpp`](text/class_8431F8.cpp) | the destructors of a class (C++) | `0x6B8D0`, `0x6B8E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_843250.cpp`](text/class_843250.cpp) | the destructors of a class (C++) | `0x6C0F8`, `0x6C108` | - | 64 | **byte-exact on the disc** |
| [`text/class_8432A8.cpp`](text/class_8432A8.cpp) | the destructors of a class (C++) | `0x6C1D8`, `0x6C1E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843358.cpp`](text/class_843358.cpp) | the destructors of a class (C++) | `0x6CDC0`, `0x6CD88` | - | 64 | **byte-exact on the disc** |
| [`text/class_8433B0.cpp`](text/class_8433B0.cpp) | the destructors of a class (C++) | `0x6CE58`, `0x6CE70` | - | 88 | **byte-exact on the disc** |
| [`text/class_843408.cpp`](text/class_843408.cpp) | the destructors of a class (C++) | `0x6D450`, `0x6D460` | - | 64 | **byte-exact on the disc** |
| [`text/class_843460.cpp`](text/class_843460.cpp) | the destructors of a class (C++) | `0x716A0`, `0x71668` | - | 64 | **byte-exact on the disc** |
| [`text/class_8434B8.cpp`](text/class_8434B8.cpp) | the destructors of a class (C++) | `0x72150`, `0x72118` | - | 64 | **byte-exact on the disc** |
| [`text/class_843510.cpp`](text/class_843510.cpp) | the destructors of a class (C++) | `0x727C8`, `0x727D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843568.cpp`](text/class_843568.cpp) | the destructors of a class (C++) | `0x72888`, `0x72898` | - | 64 | **byte-exact on the disc** |
| [`text/class_8435C0.cpp`](text/class_8435C0.cpp) | the destructors of a class (C++) | `0x72E50`, `0x72E60` | - | 64 | **byte-exact on the disc** |
| [`text/class_843618.cpp`](text/class_843618.cpp) | the destructors of a class (C++) | `0x73B58`, `0x73B68` | - | 64 | **byte-exact on the disc** |
| [`text/class_843670.cpp`](text/class_843670.cpp) | the destructors of a class (C++) | `0x74110`, `0x74120` | - | 64 | **byte-exact on the disc** |
| [`text/class_8436C8.cpp`](text/class_8436C8.cpp) | the destructors of a class (C++) | `0x764F0`, `0x76500` | - | 64 | **byte-exact on the disc** |
| [`text/class_843720.cpp`](text/class_843720.cpp) | the destructors of a class (C++) | `0x76E98`, `0x76E60` | - | 64 | **byte-exact on the disc** |
| [`text/class_843780.cpp`](text/class_843780.cpp) | the destructors of a class (C++) | `0x77DF8`, `0x77DC0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8437E0.cpp`](text/class_8437E0.cpp) | the destructors of a class (C++) | `0x780A8`, `0x780B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843838.cpp`](text/class_843838.cpp) | the destructors of a class (C++) | `0x78720`, `0x786E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843890.cpp`](text/class_843890.cpp) | the destructors of a class (C++) | `0x78A20`, `0x789E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8438E8.cpp`](text/class_8438E8.cpp) | the destructors of a class (C++) | `0x79000`, `0x78FC8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843940.cpp`](text/class_843940.cpp) | the destructors of a class (C++) | `0x795C8`, `0x795D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843998.cpp`](text/class_843998.cpp) | the destructors of a class (C++) | `0x79910`, `0x79920` | - | 64 | **byte-exact on the disc** |
| [`text/class_8439F0.cpp`](text/class_8439F0.cpp) | the destructors of a class (C++) | `0x79DA8`, `0x79DB8` | - | 64 | **byte-exact on the disc** |
| [`text/class_843A48.cpp`](text/class_843A48.cpp) | the destructors of a class (C++) | `0x7A278`, `0x7A288` | - | 64 | **byte-exact on the disc** |
| [`text/class_843AA0.cpp`](text/class_843AA0.cpp) | the destructors of a class (C++) | `0x7A940`, `0x7A950` | - | 64 | **byte-exact on the disc** |
| [`text/class_843AF8.cpp`](text/class_843AF8.cpp) | the destructors of a class (C++) | `0x7AC38`, `0x7AC48` | - | 64 | **byte-exact on the disc** |
| [`text/class_843B50.cpp`](text/class_843B50.cpp) | the destructors of a class (C++) | `0x7ACE8`, `0x7AC98` | - | 88 | **byte-exact on the disc** |
| [`text/class_843BD0.cpp`](text/class_843BD0.cpp) | the destructors of a class (C++) | `0x7AD88`, `0x7AD48` | - | 88 | **byte-exact on the disc** |
| [`text/class_843C10.cpp`](text/class_843C10.cpp) | the destructors of a class (C++) | `0x7ADF0`, `0x7ADB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_843C50.cpp`](text/class_843C50.cpp) | the destructors of a class (C++) | `0x7AE58`, `0x7AE18` | - | 88 | **byte-exact on the disc** |
| [`text/class_843C90.cpp`](text/class_843C90.cpp) | the destructors of a class (C++) | `0x7AEC0`, `0x7AE80` | - | 88 | **byte-exact on the disc** |
| [`text/class_843CD0.cpp`](text/class_843CD0.cpp) | the destructors of a class (C++) | `0x7AF28`, `0x7AEE8` | - | 88 | **byte-exact on the disc** |
| [`text/class_843D10.cpp`](text/class_843D10.cpp) | the destructors of a class (C++) | `0x7AFA8`, `0x7AF68` | - | 88 | **byte-exact on the disc** |
| [`text/class_843D50.cpp`](text/class_843D50.cpp) | the destructors of a class (C++) | `0x7B010`, `0x7AFD0` | - | 88 | **byte-exact on the disc** |
| [`text/class_843D90.cpp`](text/class_843D90.cpp) | the destructors of a class (C++) | `0x7B090`, `0x7B050` | - | 88 | **byte-exact on the disc** |
| [`text/class_843DD0.cpp`](text/class_843DD0.cpp) | the destructors of a class (C++) | `0x7B0F8`, `0x7B0B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_843E10.cpp`](text/class_843E10.cpp) | the destructors of a class (C++) | `0x7B160`, `0x7B120` | - | 88 | **byte-exact on the disc** |
| [`text/class_843E50.cpp`](text/class_843E50.cpp) | the destructors of a class (C++) | `0x7B1D0`, `0x7B190` | - | 88 | **byte-exact on the disc** |
| [`text/class_843E90.cpp`](text/class_843E90.cpp) | the destructors of a class (C++) | `0x7B238`, `0x7B1F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_843ED0.cpp`](text/class_843ED0.cpp) | the destructors of a class (C++) | `0x7B2B8`, `0x7B278` | - | 88 | **byte-exact on the disc** |
| [`text/class_843F10.cpp`](text/class_843F10.cpp) | the destructors of a class (C++) | `0x7B330`, `0x7B2F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_843F88.cpp`](text/class_843F88.cpp) | the destructors of a class (C++) | `0x806B8`, `0x80680` | - | 64 | **byte-exact on the disc** |
| [`text/class_844060.cpp`](text/class_844060.cpp) | the destructors of a class (C++) | `0xC25D0`, `0xC2598` | - | 64 | **byte-exact on the disc** |
| [`text/class_844090.cpp`](text/class_844090.cpp) | the destructors of a class (C++) | `0xC3C98`, `0xC3C60` | - | 64 | **byte-exact on the disc** |
| [`text/class_8440B8.cpp`](text/class_8440B8.cpp) | the destructors of a class (C++) | `0xC4510`, `0xC44D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8440E0.cpp`](text/class_8440E0.cpp) | the destructors of a class (C++) | `0xC7538`, `0xC7500` | - | 64 | **byte-exact on the disc** |
| [`text/class_844150.cpp`](text/class_844150.cpp) | the destructors of a class (C++) | `0xC9DA8`, `0xC9DC0` | - | 88 | **byte-exact on the disc** |
| [`text/class_844268.cpp`](text/class_844268.cpp) | the destructors of a class (C++) | `0xCC3F8`, `0xCC410` | - | 88 | **byte-exact on the disc** |
| [`text/class_844328.cpp`](text/class_844328.cpp) | the destructors of a class (C++) | `0xD4878`, `0xD4890` | - | 88 | **byte-exact on the disc** |
| [`text/class_844388.cpp`](text/class_844388.cpp) | the destructors of a class (C++) | `0xD4A40`, `0xD4A58` | - | 88 | **byte-exact on the disc** |
| [`text/class_8443E8.cpp`](text/class_8443E8.cpp) | the destructors of a class (C++) | `0xD4C50`, `0xD4C68` | - | 88 | **byte-exact on the disc** |
| [`text/class_844448.cpp`](text/class_844448.cpp) | the destructors of a class (C++) | `0xD4E18`, `0xD4E30` | - | 88 | **byte-exact on the disc** |
| [`text/class_8444A8.cpp`](text/class_8444A8.cpp) | the destructors of a class (C++) | `0xD5028`, `0xD5040` | - | 88 | **byte-exact on the disc** |
| [`text/class_844508.cpp`](text/class_844508.cpp) | the destructors of a class (C++) | `0xD54F0`, `0xD5508` | - | 88 | **byte-exact on the disc** |
| [`text/class_844568.cpp`](text/class_844568.cpp) | the destructors of a class (C++) | `0xD56F8`, `0xD5710` | - | 88 | **byte-exact on the disc** |
| [`text/class_8445C8.cpp`](text/class_8445C8.cpp) | the destructors of a class (C++) | `0xD58C0`, `0xD58D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_844628.cpp`](text/class_844628.cpp) | the destructors of a class (C++) | `0xD5C20`, `0xD5C38` | - | 88 | **byte-exact on the disc** |
| [`text/class_844688.cpp`](text/class_844688.cpp) | the destructors of a class (C++) | `0xD6210`, `0xD6228` | - | 88 | **byte-exact on the disc** |
| [`text/class_8446E8.cpp`](text/class_8446E8.cpp) | the destructors of a class (C++) | `0xD6450`, `0xD6468` | - | 88 | **byte-exact on the disc** |
| [`text/class_844748.cpp`](text/class_844748.cpp) | the destructors of a class (C++) | `0xD69B0`, `0xD69C8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8447A8.cpp`](text/class_8447A8.cpp) | the destructors of a class (C++) | `0xD7700`, `0xD76C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_844828.cpp`](text/class_844828.cpp) | the destructors of a class (C++) | `0xD7A18`, `0xD7A30` | - | 88 | **byte-exact on the disc** |
| [`text/class_844888.cpp`](text/class_844888.cpp) | the destructors of a class (C++) | `0xD7D58`, `0xD7D70` | - | 88 | **byte-exact on the disc** |
| [`text/class_844918.cpp`](text/class_844918.cpp) | the destructors of a class (C++) | `0xDA530`, `0xDA540` | - | 64 | **byte-exact on the disc** |
| [`text/class_8449C8.cpp`](text/class_8449C8.cpp) | the destructors of a class (C++) | `0xDBD50`, `0xDBD60` | - | 64 | **byte-exact on the disc** |
| [`text/class_844A58.cpp`](text/class_844A58.cpp) | the destructors of a class (C++) | `0xDD0B8`, `0xDD0C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_844B48.cpp`](text/class_844B48.cpp) | the destructors of a class (C++) | `0xDFDA0`, `0xDFD68` | - | 64 | **byte-exact on the disc** |
| [`text/class_844B78.cpp`](text/class_844B78.cpp) | the destructors of a class (C++) | `0xE0918`, `0xE0928` | - | 64 | **byte-exact on the disc** |
| [`text/class_844BE8.cpp`](text/class_844BE8.cpp) | the destructors of a class (C++) | `0xE39F0`, `0xE3A00` | - | 64 | **byte-exact on the disc** |
| [`text/class_844CE0.cpp`](text/class_844CE0.cpp) | the destructors of a class (C++) | `0xE5CE0`, `0xE5CF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_844D10.cpp`](text/class_844D10.cpp) | the destructors of a class (C++) | `0xE68F0`, `0xE6900` | - | 64 | **byte-exact on the disc** |
| [`text/class_844D40.cpp`](text/class_844D40.cpp) | the destructors of a class (C++) | `0xE6AF8`, `0xE6B08` | - | 64 | **byte-exact on the disc** |
| [`text/class_844D70.cpp`](text/class_844D70.cpp) | the destructors of a class (C++) | `0xE7840`, `0xE7850` | - | 64 | **byte-exact on the disc** |
| [`text/class_844DD0.cpp`](text/class_844DD0.cpp) | the destructors of a class (C++) | `0xE8E30`, `0xE8E40` | - | 64 | **byte-exact on the disc** |
| [`text/class_844E00.cpp`](text/class_844E00.cpp) | the destructors of a class (C++) | `0xE8F50`, `0xE8F60` | - | 64 | **byte-exact on the disc** |
| [`text/class_844E90.cpp`](text/class_844E90.cpp) | the destructors of a class (C++) | `0xEA790`, `0xEA758` | - | 64 | **byte-exact on the disc** |
| [`text/class_844EC0.cpp`](text/class_844EC0.cpp) | the destructors of a class (C++) | `0xEBA78`, `0xEBA88` | - | 64 | **byte-exact on the disc** |
| [`text/class_844EF0.cpp`](text/class_844EF0.cpp) | the destructors of a class (C++) | `0xEBB70`, `0xEBB88` | - | 88 | **byte-exact on the disc** |
| [`text/class_844F20.cpp`](text/class_844F20.cpp) | the destructors of a class (C++) | `0xEBD88`, `0xEBD50` | - | 64 | **byte-exact on the disc** |
| [`text/class_844F50.cpp`](text/class_844F50.cpp) | the destructors of a class (C++) | `0xECE60`, `0xECE78` | - | 88 | **byte-exact on the disc** |
| [`text/class_844F80.cpp`](text/class_844F80.cpp) | the destructors of a class (C++) | `0xED7F0`, `0xED808` | - | 88 | **byte-exact on the disc** |
| [`text/class_844FC0.cpp`](text/class_844FC0.cpp) | the destructors of a class (C++) | `0xED968`, `0xED928` | - | 88 | **byte-exact on the disc** |
| [`text/class_844FF0.cpp`](text/class_844FF0.cpp) | the destructors of a class (C++) | `0xEDE30`, `0xEDE48` | - | 88 | **byte-exact on the disc** |
| [`text/class_845028.cpp`](text/class_845028.cpp) | the destructors of a class (C++) | `0xEE430`, `0xEE3F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845058.cpp`](text/class_845058.cpp) | the destructors of a class (C++) | `0xEEBE8`, `0xEEBF8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845088.cpp`](text/class_845088.cpp) | the destructors of a class (C++) | `0xEF2E8`, `0xEF2F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8450B8.cpp`](text/class_8450B8.cpp) | the destructors of a class (C++) | `0xEFBB8`, `0xEFBC8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8450E8.cpp`](text/class_8450E8.cpp) | the destructors of a class (C++) | `0xF1330`, `0xF12F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845118.cpp`](text/class_845118.cpp) | the destructors of a class (C++) | `0xF1960`, `0xF1928` | - | 64 | **byte-exact on the disc** |
| [`text/class_845148.cpp`](text/class_845148.cpp) | the destructors of a class (C++) | `0xF19B0`, `0xF19C8` | - | 88 | **byte-exact on the disc** |
| [`text/class_845180.cpp`](text/class_845180.cpp) | the destructors of a class (C++) | `0xF2D78`, `0xF2D88` | - | 64 | **byte-exact on the disc** |
| [`text/class_8451B0.cpp`](text/class_8451B0.cpp) | the destructors of a class (C++) | `0xF45A8`, `0xF45B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8451E0.cpp`](text/class_8451E0.cpp) | the destructors of a class (C++) | `0xF49A8`, `0xF49B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845210.cpp`](text/class_845210.cpp) | the destructors of a class (C++) | `0xF5090`, `0xF5058` | - | 64 | **byte-exact on the disc** |
| [`text/class_845240.cpp`](text/class_845240.cpp) | the destructors of a class (C++) | `0xF5A10`, `0xF5A20` | - | 64 | **byte-exact on the disc** |
| [`text/class_845270.cpp`](text/class_845270.cpp) | the destructors of a class (C++) | `0xF6390`, `0xF63A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8452A0.cpp`](text/class_8452A0.cpp) | the destructors of a class (C++) | `0xF6D50`, `0xF6D10` | - | 88 | **byte-exact on the disc** |
| [`text/class_8452E8.cpp`](text/class_8452E8.cpp) | the destructors of a class (C++) | `0xF82F8`, `0xF82C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845318.cpp`](text/class_845318.cpp) | the destructors of a class (C++) | `0xF8F90`, `0xF8FA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_845348.cpp`](text/class_845348.cpp) | the destructors of a class (C++) | `0xF99F0`, `0xF9A00` | - | 64 | **byte-exact on the disc** |
| [`text/class_845378.cpp`](text/class_845378.cpp) | the destructors of a class (C++) | `0xF9AE8`, `0xF9B00` | - | 88 | **byte-exact on the disc** |
| [`text/class_8453B8.cpp`](text/class_8453B8.cpp) | the destructors of a class (C++) | `0xFA528`, `0xFA540` | - | 88 | **byte-exact on the disc** |
| [`text/class_8453E8.cpp`](text/class_8453E8.cpp) | the destructors of a class (C++) | `0xFB030`, `0xFB040` | - | 64 | **byte-exact on the disc** |
| [`text/class_845420.cpp`](text/class_845420.cpp) | the destructors of a class (C++) | `0xFC570`, `0xFC580` | - | 64 | **byte-exact on the disc** |
| [`text/class_845450.cpp`](text/class_845450.cpp) | the destructors of a class (C++) | `0xFD000`, `0xFD010` | - | 64 | **byte-exact on the disc** |
| [`text/class_845488.cpp`](text/class_845488.cpp) | the destructors of a class (C++) | `0xFD728`, `0xFD738` | - | 64 | **byte-exact on the disc** |
| [`text/class_8454B8.cpp`](text/class_8454B8.cpp) | the destructors of a class (C++) | `0xFE350`, `0xFE360` | - | 64 | **byte-exact on the disc** |
| [`text/class_8454E8.cpp`](text/class_8454E8.cpp) | the destructors of a class (C++) | `0xFF5B8`, `0xFF5C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845518.cpp`](text/class_845518.cpp) | the destructors of a class (C++) | `0xFF9B8`, `0xFF9C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845548.cpp`](text/class_845548.cpp) | the destructors of a class (C++) | `0xFFB38`, `0xFFB00` | - | 64 | **byte-exact on the disc** |
| [`text/class_845578.cpp`](text/class_845578.cpp) | the destructors of a class (C++) | `0xFFD78`, `0xFFD88` | - | 64 | **byte-exact on the disc** |
| [`text/class_8455A8.cpp`](text/class_8455A8.cpp) | the destructors of a class (C++) | `0x100170`, `0x100180` | - | 64 | **byte-exact on the disc** |
| [`text/class_8455D8.cpp`](text/class_8455D8.cpp) | the destructors of a class (C++) | `0x100728`, `0x1006F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845608.cpp`](text/class_845608.cpp) | the destructors of a class (C++) | `0x100AC8`, `0x100AD8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845638.cpp`](text/class_845638.cpp) | the destructors of a class (C++) | `0x1013D8`, `0x1013E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845668.cpp`](text/class_845668.cpp) | the destructors of a class (C++) | `0x1025B8`, `0x1025C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845698.cpp`](text/class_845698.cpp) | the destructors of a class (C++) | `0x102898`, `0x1028A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8456C8.cpp`](text/class_8456C8.cpp) | the destructors of a class (C++) | `0x102CD8`, `0x102CE8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8456F8.cpp`](text/class_8456F8.cpp) | the destructors of a class (C++) | `0x103110`, `0x1030D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845728.cpp`](text/class_845728.cpp) | the destructors of a class (C++) | `0x104C00`, `0x104C10` | - | 64 | **byte-exact on the disc** |
| [`text/class_845758.cpp`](text/class_845758.cpp) | the destructors of a class (C++) | `0x105488`, `0x105498` | - | 64 | **byte-exact on the disc** |
| [`text/class_845788.cpp`](text/class_845788.cpp) | the destructors of a class (C++) | `0x105768`, `0x105778` | - | 64 | **byte-exact on the disc** |
| [`text/class_8457B8.cpp`](text/class_8457B8.cpp) | the destructors of a class (C++) | `0x105B80`, `0x105B90` | - | 64 | **byte-exact on the disc** |
| [`text/class_8457E8.cpp`](text/class_8457E8.cpp) | the destructors of a class (C++) | `0x106C20`, `0x106C30` | - | 64 | **byte-exact on the disc** |
| [`text/class_845818.cpp`](text/class_845818.cpp) | the destructors of a class (C++) | `0x107750`, `0x107760` | - | 64 | **byte-exact on the disc** |
| [`text/class_845848.cpp`](text/class_845848.cpp) | the destructors of a class (C++) | `0x1083A8`, `0x108370` | - | 64 | **byte-exact on the disc** |
| [`text/class_845878.cpp`](text/class_845878.cpp) | the destructors of a class (C++) | `0x108A98`, `0x108AA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8458A8.cpp`](text/class_8458A8.cpp) | the destructors of a class (C++) | `0x109228`, `0x109238` | - | 64 | **byte-exact on the disc** |
| [`text/class_8458D8.cpp`](text/class_8458D8.cpp) | the destructors of a class (C++) | `0x109B30`, `0x109AF8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845908.cpp`](text/class_845908.cpp) | the destructors of a class (C++) | `0x10A078`, `0x10A088` | - | 64 | **byte-exact on the disc** |
| [`text/class_845938.cpp`](text/class_845938.cpp) | the destructors of a class (C++) | `0x10AA08`, `0x10AA18` | - | 64 | **byte-exact on the disc** |
| [`text/class_845968.cpp`](text/class_845968.cpp) | the destructors of a class (C++) | `0x10AC78`, `0x10AC88` | - | 64 | **byte-exact on the disc** |
| [`text/class_845998.cpp`](text/class_845998.cpp) | the destructors of a class (C++) | `0x10BCC8`, `0x10BC90` | - | 64 | **byte-exact on the disc** |
| [`text/class_8459C8.cpp`](text/class_8459C8.cpp) | the destructors of a class (C++) | `0x10CC90`, `0x10CCA0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8459F8.cpp`](text/class_8459F8.cpp) | the destructors of a class (C++) | `0x10D3E0`, `0x10D3F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845A28.cpp`](text/class_845A28.cpp) | the destructors of a class (C++) | `0x10D9C8`, `0x10D990` | - | 64 | **byte-exact on the disc** |
| [`text/class_845A58.cpp`](text/class_845A58.cpp) | the destructors of a class (C++) | `0x10DEF8`, `0x10DEC0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845A88.cpp`](text/class_845A88.cpp) | the destructors of a class (C++) | `0x10DF28`, `0x10DF38` | - | 64 | **byte-exact on the disc** |
| [`text/class_845AB8.cpp`](text/class_845AB8.cpp) | the destructors of a class (C++) | `0x10F270`, `0x10F280` | - | 64 | **byte-exact on the disc** |
| [`text/class_845AE8.cpp`](text/class_845AE8.cpp) | the destructors of a class (C++) | `0x10FC10`, `0x10FC20` | - | 64 | **byte-exact on the disc** |
| [`text/class_845B18.cpp`](text/class_845B18.cpp) | the destructors of a class (C++) | `0x110928`, `0x110938` | - | 64 | **byte-exact on the disc** |
| [`text/class_845B48.cpp`](text/class_845B48.cpp) | the destructors of a class (C++) | `0x110990`, `0x1109A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845B78.cpp`](text/class_845B78.cpp) | the destructors of a class (C++) | `0x110B58`, `0x110B70` | - | 88 | **byte-exact on the disc** |
| [`text/class_845BA8.cpp`](text/class_845BA8.cpp) | the destructors of a class (C++) | `0x1112A0`, `0x1112B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845BD8.cpp`](text/class_845BD8.cpp) | the destructors of a class (C++) | `0x111730`, `0x111740` | - | 64 | **byte-exact on the disc** |
| [`text/class_845C08.cpp`](text/class_845C08.cpp) | the destructors of a class (C++) | `0x111BD8`, `0x111BE8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845C38.cpp`](text/class_845C38.cpp) | the destructors of a class (C++) | `0x112378`, `0x112390` | - | 88 | **byte-exact on the disc** |
| [`text/class_845C68.cpp`](text/class_845C68.cpp) | the destructors of a class (C++) | `0x112578`, `0x112588` | - | 64 | **byte-exact on the disc** |
| [`text/class_845C98.cpp`](text/class_845C98.cpp) | the destructors of a class (C++) | `0x112A78`, `0x112A88` | - | 64 | **byte-exact on the disc** |
| [`text/class_845CC8.cpp`](text/class_845CC8.cpp) | the destructors of a class (C++) | `0x112BA8`, `0x112BC0` | - | 88 | **byte-exact on the disc** |
| [`text/class_845CF8.cpp`](text/class_845CF8.cpp) | the destructors of a class (C++) | `0x113D90`, `0x113DA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_845D28.cpp`](text/class_845D28.cpp) | the destructors of a class (C++) | `0x114A70`, `0x114A38` | - | 64 | **byte-exact on the disc** |
| [`text/class_845D58.cpp`](text/class_845D58.cpp) | the destructors of a class (C++) | `0x114CF0`, `0x114D00` | - | 64 | **byte-exact on the disc** |
| [`text/class_845D88.cpp`](text/class_845D88.cpp) | the destructors of a class (C++) | `0x1161A8`, `0x1161C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_845DB8.cpp`](text/class_845DB8.cpp) | the destructors of a class (C++) | `0x116750`, `0x116760` | - | 64 | **byte-exact on the disc** |
| [`text/class_845DE8.cpp`](text/class_845DE8.cpp) | the destructors of a class (C++) | `0x116838`, `0x116850` | - | 88 | **byte-exact on the disc** |
| [`text/class_845E18.cpp`](text/class_845E18.cpp) | the destructors of a class (C++) | `0x116F80`, `0x116F90` | - | 64 | **byte-exact on the disc** |
| [`text/class_845E48.cpp`](text/class_845E48.cpp) | the destructors of a class (C++) | `0x1177B8`, `0x1177C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845E78.cpp`](text/class_845E78.cpp) | the destructors of a class (C++) | `0x117A98`, `0x117AA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845EA8.cpp`](text/class_845EA8.cpp) | the destructors of a class (C++) | `0x1182E0`, `0x1182F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845ED8.cpp`](text/class_845ED8.cpp) | the destructors of a class (C++) | `0x1190B8`, `0x119080` | - | 64 | **byte-exact on the disc** |
| [`text/class_845F08.cpp`](text/class_845F08.cpp) | the destructors of a class (C++) | `0x119C80`, `0x119C90` | - | 64 | **byte-exact on the disc** |
| [`text/class_845F38.cpp`](text/class_845F38.cpp) | the destructors of a class (C++) | `0x11AA10`, `0x11AA20` | - | 64 | **byte-exact on the disc** |
| [`text/class_845F68.cpp`](text/class_845F68.cpp) | the destructors of a class (C++) | `0x11B8C8`, `0x11B8D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_845F98.cpp`](text/class_845F98.cpp) | the destructors of a class (C++) | `0x11B9A0`, `0x11B9B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_845FC8.cpp`](text/class_845FC8.cpp) | the destructors of a class (C++) | `0x11C1D0`, `0x11C1E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_845FF8.cpp`](text/class_845FF8.cpp) | the destructors of a class (C++) | `0x11D358`, `0x11D318` | - | 88 | **byte-exact on the disc** |
| [`text/class_846028.cpp`](text/class_846028.cpp) | the destructors of a class (C++) | `0x11E6A0`, `0x11E6B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846058.cpp`](text/class_846058.cpp) | the destructors of a class (C++) | `0x11E8B8`, `0x11E8D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_846088.cpp`](text/class_846088.cpp) | the destructors of a class (C++) | `0x11F3C0`, `0x11F3D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8460B8.cpp`](text/class_8460B8.cpp) | the destructors of a class (C++) | `0x11F6C8`, `0x11F6E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8460E8.cpp`](text/class_8460E8.cpp) | the destructors of a class (C++) | `0x120158`, `0x120120` | - | 64 | **byte-exact on the disc** |
| [`text/class_846118.cpp`](text/class_846118.cpp) | the destructors of a class (C++) | `0x120290`, `0x1202A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846148.cpp`](text/class_846148.cpp) | the destructors of a class (C++) | `0x121908`, `0x1218D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846178.cpp`](text/class_846178.cpp) | the destructors of a class (C++) | `0x1233A8`, `0x1233C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8461A8.cpp`](text/class_8461A8.cpp) | the destructors of a class (C++) | `0x1248E0`, `0x1248F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8461D8.cpp`](text/class_8461D8.cpp) | the destructors of a class (C++) | `0x125310`, `0x125328` | - | 88 | **byte-exact on the disc** |
| [`text/class_846210.cpp`](text/class_846210.cpp) | the destructors of a class (C++) | `0x125CC0`, `0x125CD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_846240.cpp`](text/class_846240.cpp) | the destructors of a class (C++) | `0x126620`, `0x126638` | - | 88 | **byte-exact on the disc** |
| [`text/class_846270.cpp`](text/class_846270.cpp) | the destructors of a class (C++) | `0x126CA0`, `0x126C60` | - | 88 | **byte-exact on the disc** |
| [`text/class_8462A0.cpp`](text/class_8462A0.cpp) | the destructors of a class (C++) | `0x127268`, `0x127278` | - | 64 | **byte-exact on the disc** |
| [`text/class_8462D0.cpp`](text/class_8462D0.cpp) | the destructors of a class (C++) | `0x127520`, `0x127530` | - | 64 | **byte-exact on the disc** |
| [`text/class_846300.cpp`](text/class_846300.cpp) | the destructors of a class (C++) | `0x128028`, `0x128040` | - | 88 | **byte-exact on the disc** |
| [`text/class_846330.cpp`](text/class_846330.cpp) | the destructors of a class (C++) | `0x128830`, `0x1287F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_846390.cpp`](text/class_846390.cpp) | the destructors of a class (C++) | `0x129250`, `0x129260` | - | 64 | **byte-exact on the disc** |
| [`text/class_8463C0.cpp`](text/class_8463C0.cpp) | the destructors of a class (C++) | `0x12B770`, `0x12B738` | - | 64 | **byte-exact on the disc** |
| [`text/class_8463F0.cpp`](text/class_8463F0.cpp) | the destructors of a class (C++) | `0x12BE20`, `0x12BDE8` | - | 64 | **byte-exact on the disc** |
| [`text/class_846420.cpp`](text/class_846420.cpp) | the destructors of a class (C++) | `0x12D028`, `0x12D038` | - | 64 | **byte-exact on the disc** |
| [`text/class_846450.cpp`](text/class_846450.cpp) | the destructors of a class (C++) | `0x12DFD0`, `0x12DF90` | - | 88 | **byte-exact on the disc** |
| [`text/class_846480.cpp`](text/class_846480.cpp) | the destructors of a class (C++) | `0x12E7E0`, `0x12E7F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8464B8.cpp`](text/class_8464B8.cpp) | the destructors of a class (C++) | `0x12ED08`, `0x12ED20` | - | 88 | **byte-exact on the disc** |
| [`text/class_8464E8.cpp`](text/class_8464E8.cpp) | the destructors of a class (C++) | `0x12F1D8`, `0x12F1F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_846518.cpp`](text/class_846518.cpp) | the destructors of a class (C++) | `0x130330`, `0x130340` | - | 64 | **byte-exact on the disc** |
| [`text/class_846548.cpp`](text/class_846548.cpp) | the destructors of a class (C++) | `0x1305C0`, `0x1305D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_846578.cpp`](text/class_846578.cpp) | the destructors of a class (C++) | `0x131FF8`, `0x131FC0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8465A8.cpp`](text/class_8465A8.cpp) | the destructors of a class (C++) | `0x133648`, `0x133660` | - | 88 | **byte-exact on the disc** |
| [`text/class_8465D8.cpp`](text/class_8465D8.cpp) | the destructors of a class (C++) | `0x133740`, `0x133758` | - | 88 | **byte-exact on the disc** |
| [`text/class_846608.cpp`](text/class_846608.cpp) | the destructors of a class (C++) | `0x133EB0`, `0x133E78` | - | 64 | **byte-exact on the disc** |
| [`text/class_846638.cpp`](text/class_846638.cpp) | the destructors of a class (C++) | `0x1350C0`, `0x1350D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846668.cpp`](text/class_846668.cpp) | the destructors of a class (C++) | `0x1353A0`, `0x1353B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846698.cpp`](text/class_846698.cpp) | the destructors of a class (C++) | `0x135C90`, `0x135CA0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8466C8.cpp`](text/class_8466C8.cpp) | the destructors of a class (C++) | `0x1364D0`, `0x136498` | - | 64 | **byte-exact on the disc** |
| [`text/class_8466F8.cpp`](text/class_8466F8.cpp) | the destructors of a class (C++) | `0x136E30`, `0x136E40` | - | 64 | **byte-exact on the disc** |
| [`text/class_846728.cpp`](text/class_846728.cpp) | the destructors of a class (C++) | `0x137B18`, `0x137B28` | - | 64 | **byte-exact on the disc** |
| [`text/class_846758.cpp`](text/class_846758.cpp) | the destructors of a class (C++) | `0x1389E8`, `0x1389B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846788.cpp`](text/class_846788.cpp) | the destructors of a class (C++) | `0x139208`, `0x139218` | - | 64 | **byte-exact on the disc** |
| [`text/class_8467B8.cpp`](text/class_8467B8.cpp) | the destructors of a class (C++) | `0x139A10`, `0x1399D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8467E8.cpp`](text/class_8467E8.cpp) | the destructors of a class (C++) | `0x13A030`, `0x13A048` | - | 88 | **byte-exact on the disc** |
| [`text/class_846828.cpp`](text/class_846828.cpp) | the destructors of a class (C++) | `0x13AA60`, `0x13AA78` | - | 88 | **byte-exact on the disc** |
| [`text/class_846858.cpp`](text/class_846858.cpp) | the destructors of a class (C++) | `0x13BDC0`, `0x13BDD0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846888.cpp`](text/class_846888.cpp) | the destructors of a class (C++) | `0x13C618`, `0x13C628` | - | 64 | **byte-exact on the disc** |
| [`text/class_8468B8.cpp`](text/class_8468B8.cpp) | the destructors of a class (C++) | `0x13C690`, `0x13C6A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8468F0.cpp`](text/class_8468F0.cpp) | the destructors of a class (C++) | `0x13C718`, `0x13C730` | - | 88 | **byte-exact on the disc** |
| [`text/class_846920.cpp`](text/class_846920.cpp) | the destructors of a class (C++) | `0x13CBD8`, `0x13CBF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_846950.cpp`](text/class_846950.cpp) | the destructors of a class (C++) | `0x13DE10`, `0x13DE20` | - | 64 | **byte-exact on the disc** |
| [`text/class_846980.cpp`](text/class_846980.cpp) | the destructors of a class (C++) | `0x13DFC0`, `0x13DFD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8469B8.cpp`](text/class_8469B8.cpp) | the destructors of a class (C++) | `0x13E058`, `0x13E070` | - | 88 | **byte-exact on the disc** |
| [`text/class_8469E8.cpp`](text/class_8469E8.cpp) | the destructors of a class (C++) | `0x13E840`, `0x13E850` | - | 64 | **byte-exact on the disc** |
| [`text/class_846A18.cpp`](text/class_846A18.cpp) | the destructors of a class (C++) | `0x13F010`, `0x13F020` | - | 64 | **byte-exact on the disc** |
| [`text/class_846A48.cpp`](text/class_846A48.cpp) | the destructors of a class (C++) | `0x13F128`, `0x13F138` | - | 64 | **byte-exact on the disc** |
| [`text/class_846A78.cpp`](text/class_846A78.cpp) | the destructors of a class (C++) | `0x13F198`, `0x13F1B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_846AB0.cpp`](text/class_846AB0.cpp) | the destructors of a class (C++) | `0x13F758`, `0x13F770` | - | 88 | **byte-exact on the disc** |
| [`text/class_846AE8.cpp`](text/class_846AE8.cpp) | the destructors of a class (C++) | `0x140690`, `0x140658` | - | 64 | **byte-exact on the disc** |
| [`text/class_846B18.cpp`](text/class_846B18.cpp) | the destructors of a class (C++) | `0x140D38`, `0x140D48` | - | 64 | **byte-exact on the disc** |
| [`text/class_846B48.cpp`](text/class_846B48.cpp) | the destructors of a class (C++) | `0x141690`, `0x1416A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846B78.cpp`](text/class_846B78.cpp) | the destructors of a class (C++) | `0x141800`, `0x141818` | - | 88 | **byte-exact on the disc** |
| [`text/class_846BA8.cpp`](text/class_846BA8.cpp) | the destructors of a class (C++) | `0x141880`, `0x141898` | - | 88 | **byte-exact on the disc** |
| [`text/class_846BD8.cpp`](text/class_846BD8.cpp) | the destructors of a class (C++) | `0x141918`, `0x141928` | - | 64 | **byte-exact on the disc** |
| [`text/class_846C08.cpp`](text/class_846C08.cpp) | the destructors of a class (C++) | `0x142120`, `0x142130` | - | 64 | **byte-exact on the disc** |
| [`text/class_846C38.cpp`](text/class_846C38.cpp) | the destructors of a class (C++) | `0x1429D0`, `0x1429E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846C68.cpp`](text/class_846C68.cpp) | the destructors of a class (C++) | `0x144898`, `0x1448A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_846C98.cpp`](text/class_846C98.cpp) | the destructors of a class (C++) | `0x1479F0`, `0x147A00` | - | 64 | **byte-exact on the disc** |
| [`text/class_846CC8.cpp`](text/class_846CC8.cpp) | the destructors of a class (C++) | `0x147CD0`, `0x147CE0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846CF8.cpp`](text/class_846CF8.cpp) | the destructors of a class (C++) | `0x148BF8`, `0x148C08` | - | 64 | **byte-exact on the disc** |
| [`text/class_846D28.cpp`](text/class_846D28.cpp) | the destructors of a class (C++) | `0x1497F8`, `0x149808` | - | 64 | **byte-exact on the disc** |
| [`text/class_846D58.cpp`](text/class_846D58.cpp) | the destructors of a class (C++) | `0x14ADC0`, `0x14ADD0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846D88.cpp`](text/class_846D88.cpp) | the destructors of a class (C++) | `0x14C3B0`, `0x14C3C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846DB8.cpp`](text/class_846DB8.cpp) | the destructors of a class (C++) | `0x14E710`, `0x14E720` | - | 64 | **byte-exact on the disc** |
| [`text/class_846DE8.cpp`](text/class_846DE8.cpp) | the destructors of a class (C++) | `0x150350`, `0x150360` | - | 64 | **byte-exact on the disc** |
| [`text/class_846E18.cpp`](text/class_846E18.cpp) | the destructors of a class (C++) | `0x150B28`, `0x150AF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846E48.cpp`](text/class_846E48.cpp) | the destructors of a class (C++) | `0x1522C8`, `0x1522D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_846E78.cpp`](text/class_846E78.cpp) | the destructors of a class (C++) | `0x1528E0`, `0x1528F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846EA8.cpp`](text/class_846EA8.cpp) | the destructors of a class (C++) | `0x153510`, `0x153520` | - | 64 | **byte-exact on the disc** |
| [`text/class_846ED8.cpp`](text/class_846ED8.cpp) | the destructors of a class (C++) | `0x153C70`, `0x153C38` | - | 64 | **byte-exact on the disc** |
| [`text/class_846F08.cpp`](text/class_846F08.cpp) | the destructors of a class (C++) | `0x156590`, `0x1565A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846F60.cpp`](text/class_846F60.cpp) | the destructors of a class (C++) | `0x156F68`, `0x156F80` | - | 88 | **byte-exact on the disc** |
| [`text/class_846F90.cpp`](text/class_846F90.cpp) | the destructors of a class (C++) | `0x157AB0`, `0x157AC0` | - | 64 | **byte-exact on the disc** |
| [`text/class_846FD8.cpp`](text/class_846FD8.cpp) | the destructors of a class (C++) | `0x158178`, `0x158188` | - | 64 | **byte-exact on the disc** |
| [`text/class_847008.cpp`](text/class_847008.cpp) | the destructors of a class (C++) | `0x1593F0`, `0x1593B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847038.cpp`](text/class_847038.cpp) | the destructors of a class (C++) | `0x15B060`, `0x15B070` | - | 64 | **byte-exact on the disc** |
| [`text/class_847068.cpp`](text/class_847068.cpp) | the destructors of a class (C++) | `0x15B4A0`, `0x15B4B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_847098.cpp`](text/class_847098.cpp) | the destructors of a class (C++) | `0x15BC10`, `0x15BC20` | - | 64 | **byte-exact on the disc** |
| [`text/class_8470C8.cpp`](text/class_8470C8.cpp) | the destructors of a class (C++) | `0x15D060`, `0x15D070` | - | 64 | **byte-exact on the disc** |
| [`text/class_8470F8.cpp`](text/class_8470F8.cpp) | the destructors of a class (C++) | `0x15F948`, `0x15F958` | - | 64 | **byte-exact on the disc** |
| [`text/class_847148.cpp`](text/class_847148.cpp) | the destructors of a class (C++) | `0x160770`, `0x160730` | - | 88 | **byte-exact on the disc** |
| [`text/class_847178.cpp`](text/class_847178.cpp) | the destructors of a class (C++) | `0x161468`, `0x161478` | - | 64 | **byte-exact on the disc** |
| [`text/class_8471A8.cpp`](text/class_8471A8.cpp) | the destructors of a class (C++) | `0x161760`, `0x161778` | - | 88 | **byte-exact on the disc** |
| [`text/class_8471D8.cpp`](text/class_8471D8.cpp) | the destructors of a class (C++) | `0x161FC8`, `0x161F90` | - | 64 | **byte-exact on the disc** |
| [`text/class_847208.cpp`](text/class_847208.cpp) | the destructors of a class (C++) | `0x162798`, `0x1627A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847238.cpp`](text/class_847238.cpp) | the destructors of a class (C++) | `0x162FE0`, `0x162FA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847268.cpp`](text/class_847268.cpp) | the destructors of a class (C++) | `0x164E30`, `0x164E40` | - | 64 | **byte-exact on the disc** |
| [`text/class_847298.cpp`](text/class_847298.cpp) | the destructors of a class (C++) | `0x1663F0`, `0x166400` | - | 64 | **byte-exact on the disc** |
| [`text/class_8472C8.cpp`](text/class_8472C8.cpp) | the destructors of a class (C++) | `0x166830`, `0x166840` | - | 64 | **byte-exact on the disc** |
| [`text/class_8472F8.cpp`](text/class_8472F8.cpp) | the destructors of a class (C++) | `0x1675F0`, `0x167600` | - | 64 | **byte-exact on the disc** |
| [`text/class_847328.cpp`](text/class_847328.cpp) | the destructors of a class (C++) | `0x1681D8`, `0x1681E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847358.cpp`](text/class_847358.cpp) | the destructors of a class (C++) | `0x169778`, `0x169788` | - | 64 | **byte-exact on the disc** |
| [`text/class_847388.cpp`](text/class_847388.cpp) | the destructors of a class (C++) | `0x16AD08`, `0x16AD18` | - | 64 | **byte-exact on the disc** |
| [`text/class_8473B8.cpp`](text/class_8473B8.cpp) | the destructors of a class (C++) | `0x16C9D0`, `0x16C9E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8473E8.cpp`](text/class_8473E8.cpp) | the destructors of a class (C++) | `0x16CEC8`, `0x16CEE0` | - | 88 | **byte-exact on the disc** |
| [`text/class_847448.cpp`](text/class_847448.cpp) | the destructors of a class (C++) | `0x16DE08`, `0x16DE18` | - | 64 | **byte-exact on the disc** |
| [`text/class_847478.cpp`](text/class_847478.cpp) | the destructors of a class (C++) | `0x16F320`, `0x16F330` | - | 64 | **byte-exact on the disc** |
| [`text/class_8474A8.cpp`](text/class_8474A8.cpp) | the destructors of a class (C++) | `0x170BD0`, `0x170BE0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8474D8.cpp`](text/class_8474D8.cpp) | the destructors of a class (C++) | `0x170D40`, `0x170D50` | - | 64 | **byte-exact on the disc** |
| [`text/class_847508.cpp`](text/class_847508.cpp) | the destructors of a class (C++) | `0x1723A8`, `0x1723B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847568.cpp`](text/class_847568.cpp) | the destructors of a class (C++) | `0x172448`, `0x172460` | - | 88 | **byte-exact on the disc** |
| [`text/class_8475A0.cpp`](text/class_8475A0.cpp) | the destructors of a class (C++) | `0x173FD8`, `0x173FA0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8475E8.cpp`](text/class_8475E8.cpp) | the destructors of a class (C++) | `0x174478`, `0x174490` | - | 88 | **byte-exact on the disc** |
| [`text/class_847628.cpp`](text/class_847628.cpp) | the destructors of a class (C++) | `0x1749B8`, `0x1749C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_847688.cpp`](text/class_847688.cpp) | the destructors of a class (C++) | `0x1768E0`, `0x1768F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8476C0.cpp`](text/class_8476C0.cpp) | the destructors of a class (C++) | `0x177A90`, `0x177A58` | - | 64 | **byte-exact on the disc** |
| [`text/class_847730.cpp`](text/class_847730.cpp) | the destructors of a class (C++) | `0x177E80`, `0x177E90` | - | 64 | **byte-exact on the disc** |
| [`text/class_847778.cpp`](text/class_847778.cpp) | the destructors of a class (C++) | `0x179198`, `0x1791A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8477A8.cpp`](text/class_8477A8.cpp) | the destructors of a class (C++) | `0x179650`, `0x179660` | - | 64 | **byte-exact on the disc** |
| [`text/class_847948.cpp`](text/class_847948.cpp) | the destructors of a class (C++) | `0x17E4F0`, `0x17E4B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_847AB8.cpp`](text/class_847AB8.cpp) | the destructors of a class (C++) | `0x180630`, `0x1805F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_848670.cpp`](text/class_848670.cpp) | the destructors of a class (C++) | `0x19B3C8`, `0x19B3E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_848E60.cpp`](text/class_848E60.cpp) | the destructors of a class (C++) | `0x1B4B00`, `0x1B4B18` | - | 88 | **byte-exact on the disc** |
| [`text/class_8491F8.cpp`](text/class_8491F8.cpp) | the destructors of a class (C++) | `0x1BECB0`, `0x1BECC8` | - | 88 | **byte-exact on the disc** |
| [`text/class_849428.cpp`](text/class_849428.cpp) | the destructors of a class (C++) | `0x1C36A0`, `0x1C3660` | - | 88 | **byte-exact on the disc** |
| [`text/class_849650.cpp`](text/class_849650.cpp) | the destructors of a class (C++) | `0x1CD3D8`, `0x1CD428` | - | 88 | **byte-exact on the disc** |
| [`text/class_849708.cpp`](text/class_849708.cpp) | the destructors of a class (C++) | `0x1CD3C8`, `0x1CD3F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8497E8.cpp`](text/class_8497E8.cpp) | the destructors of a class (C++) | `0x1D02E0`, `0x1D02A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_849848.cpp`](text/class_849848.cpp) | the destructors of a class (C++) | `0x1D0E20`, `0x1D0DE0` | - | 88 | **byte-exact on the disc** |
| [`text/class_849DD8.cpp`](text/class_849DD8.cpp) | the destructors of a class (C++) | `0x1D91D8`, `0x1D9198` | - | 88 | **byte-exact on the disc** |
| [`text/class_849EA0.cpp`](text/class_849EA0.cpp) | the destructors of a class (C++) | `0x1DA470`, `0x1DA480` | - | 64 | **byte-exact on the disc** |
| [`text/class_849EF0.cpp`](text/class_849EF0.cpp) | the destructors of a class (C++) | `0x1DACD8`, `0x1DACF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_849F48.cpp`](text/class_849F48.cpp) | the destructors of a class (C++) | `0x1DB448`, `0x1DB458` | - | 64 | **byte-exact on the disc** |
| [`text/class_849F98.cpp`](text/class_849F98.cpp) | the destructors of a class (C++) | `0x1DC068`, `0x1DC078` | - | 64 | **byte-exact on the disc** |
| [`text/class_849FE8.cpp`](text/class_849FE8.cpp) | the destructors of a class (C++) | `0x1DCAC0`, `0x1DCA88` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A038.cpp`](text/class_84A038.cpp) | the destructors of a class (C++) | `0x1DD1A8`, `0x1DD170` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A088.cpp`](text/class_84A088.cpp) | the destructors of a class (C++) | `0x1DD888`, `0x1DD898` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A0D8.cpp`](text/class_84A0D8.cpp) | the destructors of a class (C++) | `0x1DDC30`, `0x1DDBF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A128.cpp`](text/class_84A128.cpp) | the destructors of a class (C++) | `0x1DDFD8`, `0x1DDFF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A178.cpp`](text/class_84A178.cpp) | the destructors of a class (C++) | `0x1DEA00`, `0x1DEA10` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A1F0.cpp`](text/class_84A1F0.cpp) | the destructors of a class (C++) | `0x1DEE60`, `0x1DEE70` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A240.cpp`](text/class_84A240.cpp) | the destructors of a class (C++) | `0x1DFBF0`, `0x1DFC00` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A2D0.cpp`](text/class_84A2D0.cpp) | the destructors of a class (C++) | `0x1E00E0`, `0x1E00F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A378.cpp`](text/class_84A378.cpp) | the destructors of a class (C++) | `0x1E12B8`, `0x1E12C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A3C0.cpp`](text/class_84A3C0.cpp) | the destructors of a class (C++) | `0x1E18C0`, `0x1E1888` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A4B0.cpp`](text/class_84A4B0.cpp) | the destructors of a class (C++) | `0x1F6E08`, `0x1F6E18` | - | 64 | **byte-exact on the disc** |
| [`text/class_84A4E8.cpp`](text/class_84A4E8.cpp) | the destructors of a class (C++) | `0x1F7B98`, `0x1F7BB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A518.cpp`](text/class_84A518.cpp) | the destructors of a class (C++) | `0x1F83D0`, `0x1F83E8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A548.cpp`](text/class_84A548.cpp) | the destructors of a class (C++) | `0x1F9520`, `0x1F9538` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A638.cpp`](text/class_84A638.cpp) | the destructors of a class (C++) | `0x1FAAC0`, `0x1FAAD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A668.cpp`](text/class_84A668.cpp) | the destructors of a class (C++) | `0x1FCE50`, `0x1FCE68` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A698.cpp`](text/class_84A698.cpp) | the destructors of a class (C++) | `0x1FD4C8`, `0x1FD4E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A7B8.cpp`](text/class_84A7B8.cpp) | the destructors of a class (C++) | `0x1FFA18`, `0x1FFA30` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A7E8.cpp`](text/class_84A7E8.cpp) | the destructors of a class (C++) | `0x1FFFF8`, `0x200010` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A818.cpp`](text/class_84A818.cpp) | the destructors of a class (C++) | `0x201A40`, `0x201A00` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A848.cpp`](text/class_84A848.cpp) | the destructors of a class (C++) | `0x202568`, `0x202580` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A878.cpp`](text/class_84A878.cpp) | the destructors of a class (C++) | `0x202E90`, `0x202EA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AE80.cpp`](text/class_84AE80.cpp) | the destructors of a class (C++) | `0x20DDF0`, `0x20DE08` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AEB0.cpp`](text/class_84AEB0.cpp) | the destructors of a class (C++) | `0x20E018`, `0x20E030` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AEE0.cpp`](text/class_84AEE0.cpp) | the destructors of a class (C++) | `0x20EFD0`, `0x20EFE8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AF10.cpp`](text/class_84AF10.cpp) | the destructors of a class (C++) | `0x20FCC8`, `0x20FCE0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AF40.cpp`](text/class_84AF40.cpp) | the destructors of a class (C++) | `0x2114D0`, `0x2114E8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AF70.cpp`](text/class_84AF70.cpp) | the destructors of a class (C++) | `0x2186C8`, `0x218738` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B050.cpp`](text/class_84B050.cpp) | the destructors of a class (C++) | `0x21A1A8`, `0x21A1C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B080.cpp`](text/class_84B080.cpp) | the destructors of a class (C++) | `0x21ABF0`, `0x21ABB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B0B0.cpp`](text/class_84B0B0.cpp) | the destructors of a class (C++) | `0x21EB18`, `0x21EAD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B0E0.cpp`](text/class_84B0E0.cpp) | the destructors of a class (C++) | `0x21FFB8`, `0x21FFD0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B1A0.cpp`](text/class_84B1A0.cpp) | the destructors of a class (C++) | `0x222F48`, `0x222F60` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B1D0.cpp`](text/class_84B1D0.cpp) | the destructors of a class (C++) | `0x2252D8`, `0x2252F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B230.cpp`](text/class_84B230.cpp) | the destructors of a class (C++) | `0x227678`, `0x227690` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B260.cpp`](text/class_84B260.cpp) | the destructors of a class (C++) | `0x228970`, `0x228988` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B290.cpp`](text/class_84B290.cpp) | the destructors of a class (C++) | `0x229DF8`, `0x229DB8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B320.cpp`](text/class_84B320.cpp) | the destructors of a class (C++) | `0x22A8B8`, `0x22A878` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B350.cpp`](text/class_84B350.cpp) | the destructors of a class (C++) | `0x22B260`, `0x22B278` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B380.cpp`](text/class_84B380.cpp) | the destructors of a class (C++) | `0x22B948`, `0x22B960` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B3B0.cpp`](text/class_84B3B0.cpp) | the destructors of a class (C++) | `0x22C298`, `0x22C2B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B3E0.cpp`](text/class_84B3E0.cpp) | the destructors of a class (C++) | `0x22C750`, `0x22C768` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B470.cpp`](text/class_84B470.cpp) | the destructors of a class (C++) | `0x22D010`, `0x22D028` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B500.cpp`](text/class_84B500.cpp) | the destructors of a class (C++) | `0x22E688`, `0x22E648` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B560.cpp`](text/class_84B560.cpp) | the destructors of a class (C++) | `0x22EF18`, `0x22EF30` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B6D8.cpp`](text/class_84B6D8.cpp) | the destructors of a class (C++) | `0x231738`, `0x231750` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B738.cpp`](text/class_84B738.cpp) | the destructors of a class (C++) | `0x231818`, `0x2317E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84B768.cpp`](text/class_84B768.cpp) | the destructors of a class (C++) | `0x2321F8`, `0x2321C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84B820.cpp`](text/class_84B820.cpp) | the destructors of a class (C++) | `0x233080`, `0x233048` | - | 64 | **byte-exact on the disc** |
| [`text/class_84B880.cpp`](text/class_84B880.cpp) | the destructors of a class (C++) | `0x2347C0`, `0x2347D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B8B0.cpp`](text/class_84B8B0.cpp) | the destructors of a class (C++) | `0x2348F0`, `0x234908` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B8E0.cpp`](text/class_84B8E0.cpp) | the destructors of a class (C++) | `0x234A28`, `0x234A40` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B910.cpp`](text/class_84B910.cpp) | the destructors of a class (C++) | `0x234B60`, `0x234B78` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B940.cpp`](text/class_84B940.cpp) | the destructors of a class (C++) | `0x234C98`, `0x234CB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B970.cpp`](text/class_84B970.cpp) | the destructors of a class (C++) | `0x234D88`, `0x234D98` | - | 64 | **byte-exact on the disc** |
| [`text/class_84B9A0.cpp`](text/class_84B9A0.cpp) | the destructors of a class (C++) | `0x235150`, `0x235118` | - | 64 | **byte-exact on the disc** |
| [`text/class_84B9D0.cpp`](text/class_84B9D0.cpp) | the destructors of a class (C++) | `0x235328`, `0x235340` | - | 88 | **byte-exact on the disc** |
| [`text/class_84BA00.cpp`](text/class_84BA00.cpp) | the destructors of a class (C++) | `0x235478`, `0x235488` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BA60.cpp`](text/class_84BA60.cpp) | the destructors of a class (C++) | `0x2359A0`, `0x235968` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BA90.cpp`](text/class_84BA90.cpp) | the destructors of a class (C++) | `0x235F00`, `0x235F10` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BB48.cpp`](text/class_84BB48.cpp) | the destructors of a class (C++) | `0x238818`, `0x238828` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BBA8.cpp`](text/class_84BBA8.cpp) | the destructors of a class (C++) | `0x239820`, `0x239838` | - | 88 | **byte-exact on the disc** |
| [`text/class_84BBD8.cpp`](text/class_84BBD8.cpp) | the destructors of a class (C++) | `0x239910`, `0x239920` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BC08.cpp`](text/class_84BC08.cpp) | the destructors of a class (C++) | `0x23A198`, `0x23A1A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BC38.cpp`](text/class_84BC38.cpp) | the destructors of a class (C++) | `0x23ACB0`, `0x23ACC8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84BC78.cpp`](text/class_84BC78.cpp) | the destructors of a class (C++) | `0x23B160`, `0x23B128` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BCA8.cpp`](text/class_84BCA8.cpp) | the destructors of a class (C++) | `0x23B6B8`, `0x23B6C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BD68.cpp`](text/class_84BD68.cpp) | the destructors of a class (C++) | `0x23CC30`, `0x23CBF8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BD98.cpp`](text/class_84BD98.cpp) | the destructors of a class (C++) | `0x23CDE8`, `0x23CE00` | - | 88 | **byte-exact on the disc** |
| [`text/class_84BDC8.cpp`](text/class_84BDC8.cpp) | the destructors of a class (C++) | `0x23D488`, `0x23D498` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BDF8.cpp`](text/class_84BDF8.cpp) | the destructors of a class (C++) | `0x23D7C8`, `0x23D7D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BEA8.cpp`](text/class_84BEA8.cpp) | the destructors of a class (C++) | `0x2414A8`, `0x241470` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BF18.cpp`](text/class_84BF18.cpp) | the destructors of a class (C++) | `0x2428E8`, `0x2428F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BF78.cpp`](text/class_84BF78.cpp) | the destructors of a class (C++) | `0x2432B0`, `0x243278` | - | 64 | **byte-exact on the disc** |
| [`text/class_84BFA8.cpp`](text/class_84BFA8.cpp) | the destructors of a class (C++) | `0x2444F8`, `0x2444B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84C000.cpp`](text/class_84C000.cpp) | the destructors of a class (C++) | `0x2465F0`, `0x2465B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84C060.cpp`](text/class_84C060.cpp) | the destructors of a class (C++) | `0x2465A8`, `0x246600` | - | 64 | **byte-exact on the disc** |
| [`text/class_84C0F8.cpp`](text/class_84C0F8.cpp) | the destructors of a class (C++) | `0x249348`, `0x249358` | - | 64 | **byte-exact on the disc** |
| [`text/class_84C6A8.cpp`](text/class_84C6A8.cpp) | the destructors of a class (C++) | `0x263AA8`, `0x263AB8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84C6F8.cpp`](text/class_84C6F8.cpp) | the destructors of a class (C++) | `0x263CB8`, `0x263CC8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CCC0.cpp`](text/class_84CCC0.cpp) | the destructors of a class (C++) | `0x2939D8`, `0x2939E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CCF0.cpp`](text/class_84CCF0.cpp) | the destructors of a class (C++) | `0x294560`, `0x294528` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CD20.cpp`](text/class_84CD20.cpp) | the destructors of a class (C++) | `0x2D68E8`, `0x2D68F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CD70.cpp`](text/class_84CD70.cpp) | the destructors of a class (C++) | `0x2D8BE0`, `0x2D8BF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CDC0.cpp`](text/class_84CDC0.cpp) | the destructors of a class (C++) | `0x2D8C80`, `0x2D8C90` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CE10.cpp`](text/class_84CE10.cpp) | the destructors of a class (C++) | `0x2DAC00`, `0x2DAC10` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CE60.cpp`](text/class_84CE60.cpp) | the destructors of a class (C++) | `0x2DB230`, `0x2DB240` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CEB0.cpp`](text/class_84CEB0.cpp) | the destructors of a class (C++) | `0x2DBBD8`, `0x2DBBE8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CF50.cpp`](text/class_84CF50.cpp) | the destructors of a class (C++) | `0x2DD4C8`, `0x2DD490` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CFF8.cpp`](text/class_84CFF8.cpp) | the destructors of a class (C++) | `0x2DDE88`, `0x2DDEA0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D050.cpp`](text/class_84D050.cpp) | the destructors of a class (C++) | `0x2DE670`, `0x2DE630` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D0A8.cpp`](text/class_84D0A8.cpp) | the destructors of a class (C++) | `0x2DED78`, `0x2DED90` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D248.cpp`](text/class_84D248.cpp) | the destructors of a class (C++) | `0x2E2718`, `0x2E2728` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D4F0.cpp`](text/class_84D4F0.cpp) | a destructor of a class (C++) | `0x2E5470` | - | 24 | **byte-exact on the disc** |
| [`text/class_84D658.cpp`](text/class_84D658.cpp) | the destructors of a class (C++) | `0x2E7B00`, `0x2E7B18` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D6D0.cpp`](text/class_84D6D0.cpp) | the destructors of a class (C++) | `0x2E80F8`, `0x2E8108` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D798.cpp`](text/class_84D798.cpp) | the destructors of a class (C++) | `0x2E92C0`, `0x2E9288` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D7E8.cpp`](text/class_84D7E8.cpp) | the destructors of a class (C++) | `0x2E9A30`, `0x2E9A48` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D9F0.cpp`](text/class_84D9F0.cpp) | the destructors of a class (C++) | `0x2EC948`, `0x2EC958` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DA40.cpp`](text/class_84DA40.cpp) | the destructors of a class (C++) | `0x2ECA08`, `0x2ECA20` | - | 88 | **byte-exact on the disc** |
| [`text/class_84DA98.cpp`](text/class_84DA98.cpp) | the destructors of a class (C++) | `0x2ECAA8`, `0x2ECAB8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DAE8.cpp`](text/class_84DAE8.cpp) | the destructors of a class (C++) | `0x2ED4B0`, `0x2ED4C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DB38.cpp`](text/class_84DB38.cpp) | the destructors of a class (C++) | `0x2ED6D0`, `0x2ED698` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DB88.cpp`](text/class_84DB88.cpp) | the destructors of a class (C++) | `0x2EE9D0`, `0x2EE9E0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DD58.cpp`](text/class_84DD58.cpp) | the destructors of a class (C++) | `0x2F2148`, `0x2F2110` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DDA8.cpp`](text/class_84DDA8.cpp) | the destructors of a class (C++) | `0x2F38E0`, `0x2F38F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DE30.cpp`](text/class_84DE30.cpp) | the destructors of a class (C++) | `0x2F3C50`, `0x2F3C18` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DE80.cpp`](text/class_84DE80.cpp) | the destructors of a class (C++) | `0x2F40D8`, `0x2F40E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DED0.cpp`](text/class_84DED0.cpp) | the destructors of a class (C++) | `0x2F4D08`, `0x2F4CD0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DF20.cpp`](text/class_84DF20.cpp) | the destructors of a class (C++) | `0x2F8C78`, `0x2F8C88` | - | 64 | **byte-exact on the disc** |
| [`text/class_84E098.cpp`](text/class_84E098.cpp) | the destructors of a class (C++) | `0x2FDF40`, `0x2FDF00` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E0F0.cpp`](text/class_84E0F0.cpp) | the destructors of a class (C++) | `0x2FE5E0`, `0x2FE5A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E148.cpp`](text/class_84E148.cpp) | the destructors of a class (C++) | `0x2FEA98`, `0x2FEA58` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E1A0.cpp`](text/class_84E1A0.cpp) | the destructors of a class (C++) | `0x2FEE18`, `0x2FEE30` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E1F8.cpp`](text/class_84E1F8.cpp) | the destructors of a class (C++) | `0x2FFCE8`, `0x2FFD00` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E2D8.cpp`](text/class_84E2D8.cpp) | the destructors of a class (C++) | `0x302890`, `0x3028A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E428.cpp`](text/class_84E428.cpp) | the destructors of a class (C++) | `0x304490`, `0x304450` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E578.cpp`](text/class_84E578.cpp) | the destructors of a class (C++) | `0x3057C0`, `0x3057D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E5E8.cpp`](text/class_84E5E8.cpp) | the destructors of a class (C++) | `0x305F08`, `0x305F20` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E658.cpp`](text/class_84E658.cpp) | the destructors of a class (C++) | `0x306C90`, `0x306C50` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E6C8.cpp`](text/class_84E6C8.cpp) | the destructors of a class (C++) | `0x307320`, `0x307338` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E738.cpp`](text/class_84E738.cpp) | the destructors of a class (C++) | `0x307708`, `0x307720` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E888.cpp`](text/class_84E888.cpp) | the destructors of a class (C++) | `0x308B78`, `0x308B38` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E8F8.cpp`](text/class_84E8F8.cpp) | the destructors of a class (C++) | `0x3093E8`, `0x3093A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E9B0.cpp`](text/class_84E9B0.cpp) | the destructors of a class (C++) | `0x30AF88`, `0x30AF48` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EA08.cpp`](text/class_84EA08.cpp) | the destructors of a class (C++) | `0x30CC48`, `0x30CC08` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EAC0.cpp`](text/class_84EAC0.cpp) | the destructors of a class (C++) | `0x30E230`, `0x30E248` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EB18.cpp`](text/class_84EB18.cpp) | the destructors of a class (C++) | `0x30F358`, `0x30F370` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EB70.cpp`](text/class_84EB70.cpp) | the destructors of a class (C++) | `0x3100A0`, `0x3100B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EBC8.cpp`](text/class_84EBC8.cpp) | the destructors of a class (C++) | `0x3116F0`, `0x3116B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EC20.cpp`](text/class_84EC20.cpp) | the destructors of a class (C++) | `0x311A00`, `0x311A18` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EC80.cpp`](text/class_84EC80.cpp) | the destructors of a class (C++) | `0x314070`, `0x314088` | - | 88 | **byte-exact on the disc** |
| [`text/class_84ECD8.cpp`](text/class_84ECD8.cpp) | the destructors of a class (C++) | `0x315018`, `0x315030` | - | 88 | **byte-exact on the disc** |
| [`text/class_84ED30.cpp`](text/class_84ED30.cpp) | the destructors of a class (C++) | `0x315368`, `0x315380` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EF58.cpp`](text/class_84EF58.cpp) | the destructors of a class (C++) | `0x31F358`, `0x31F370` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EFB0.cpp`](text/class_84EFB0.cpp) | the destructors of a class (C++) | `0x320928`, `0x320940` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F008.cpp`](text/class_84F008.cpp) | the destructors of a class (C++) | `0x3222D8`, `0x3222F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F060.cpp`](text/class_84F060.cpp) | the destructors of a class (C++) | `0x323530`, `0x323548` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F0B8.cpp`](text/class_84F0B8.cpp) | the destructors of a class (C++) | `0x327968`, `0x327928` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F110.cpp`](text/class_84F110.cpp) | the destructors of a class (C++) | `0x328918`, `0x328930` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F168.cpp`](text/class_84F168.cpp) | the destructors of a class (C++) | `0x3293E0`, `0x3293A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F1C0.cpp`](text/class_84F1C0.cpp) | the destructors of a class (C++) | `0x32D418`, `0x32D430` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F218.cpp`](text/class_84F218.cpp) | the destructors of a class (C++) | `0x32E7F0`, `0x32E808` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F270.cpp`](text/class_84F270.cpp) | the destructors of a class (C++) | `0x32FBD8`, `0x32FBF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F2C8.cpp`](text/class_84F2C8.cpp) | the destructors of a class (C++) | `0x330D10`, `0x330CD0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F380.cpp`](text/class_84F380.cpp) | the destructors of a class (C++) | `0x3318F8`, `0x331910` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F3D8.cpp`](text/class_84F3D8.cpp) | the destructors of a class (C++) | `0x331C50`, `0x331C68` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F438.cpp`](text/class_84F438.cpp) | the destructors of a class (C++) | `0x3338F8`, `0x333910` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F490.cpp`](text/class_84F490.cpp) | the destructors of a class (C++) | `0x334F38`, `0x334EF8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F4E8.cpp`](text/class_84F4E8.cpp) | the destructors of a class (C++) | `0x339780`, `0x339740` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F540.cpp`](text/class_84F540.cpp) | the destructors of a class (C++) | `0x33A610`, `0x33A5D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F598.cpp`](text/class_84F598.cpp) | the destructors of a class (C++) | `0x33B498`, `0x33B458` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F5F0.cpp`](text/class_84F5F0.cpp) | the destructors of a class (C++) | `0x33CB90`, `0x33CBA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F6F8.cpp`](text/class_84F6F8.cpp) | the destructors of a class (C++) | `0x341198`, `0x3411B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F800.cpp`](text/class_84F800.cpp) | the destructors of a class (C++) | `0x342B98`, `0x342BB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F860.cpp`](text/class_84F860.cpp) | the destructors of a class (C++) | `0x343778`, `0x343738` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F8C0.cpp`](text/class_84F8C0.cpp) | the destructors of a class (C++) | `0x347CB0`, `0x347CC8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F918.cpp`](text/class_84F918.cpp) | the destructors of a class (C++) | `0x348770`, `0x348788` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F970.cpp`](text/class_84F970.cpp) | the destructors of a class (C++) | `0x348AA8`, `0x348AC0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F9D0.cpp`](text/class_84F9D0.cpp) | the destructors of a class (C++) | `0x348DF0`, `0x348E08` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FA30.cpp`](text/class_84FA30.cpp) | the destructors of a class (C++) | `0x349138`, `0x349150` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FA90.cpp`](text/class_84FA90.cpp) | the destructors of a class (C++) | `0x34C018`, `0x34BFD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FAF0.cpp`](text/class_84FAF0.cpp) | the destructors of a class (C++) | `0x34DA88`, `0x34DAA0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FB48.cpp`](text/class_84FB48.cpp) | the destructors of a class (C++) | `0x34F5A8`, `0x34F5C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FBF8.cpp`](text/class_84FBF8.cpp) | the destructors of a class (C++) | `0x356868`, `0x356828` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FC50.cpp`](text/class_84FC50.cpp) | the destructors of a class (C++) | `0x357018`, `0x357030` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FCA8.cpp`](text/class_84FCA8.cpp) | the destructors of a class (C++) | `0x357418`, `0x357430` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FD00.cpp`](text/class_84FD00.cpp) | the destructors of a class (C++) | `0x35B240`, `0x35B258` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FD60.cpp`](text/class_84FD60.cpp) | the destructors of a class (C++) | `0x35BB80`, `0x35BB98` | - | 88 | **byte-exact on the disc** |
| [`text/class_84FDB8.cpp`](text/class_84FDB8.cpp) | the destructors of a class (C++) | `0x35C448`, `0x35C408` | - | 88 | **byte-exact on the disc** |
| [`text/class_850360.cpp`](text/class_850360.cpp) | the destructors of a class (C++) | `0x372218`, `0x372230` | - | 88 | **byte-exact on the disc** |
| [`text/class_8503B8.cpp`](text/class_8503B8.cpp) | the destructors of a class (C++) | `0x3722B8`, `0x3722D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_850410.cpp`](text/class_850410.cpp) | the destructors of a class (C++) | `0x3735E0`, `0x3735F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_850468.cpp`](text/class_850468.cpp) | the destructors of a class (C++) | `0x374148`, `0x374158` | - | 64 | **byte-exact on the disc** |
| [`text/class_8504B8.cpp`](text/class_8504B8.cpp) | the destructors of a class (C++) | `0x374440`, `0x374458` | - | 88 | **byte-exact on the disc** |
| [`text/class_850520.cpp`](text/class_850520.cpp) | the destructors of a class (C++) | `0x375738`, `0x375750` | - | 88 | **byte-exact on the disc** |
| [`text/class_850588.cpp`](text/class_850588.cpp) | the destructors of a class (C++) | `0x375A30`, `0x375A48` | - | 88 | **byte-exact on the disc** |
| [`text/class_8505F0.cpp`](text/class_8505F0.cpp) | the destructors of a class (C++) | `0x375DB8`, `0x375DD0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8506B0.cpp`](text/class_8506B0.cpp) | the destructors of a class (C++) | `0x376848`, `0x376858` | - | 64 | **byte-exact on the disc** |
| [`text/class_850700.cpp`](text/class_850700.cpp) | the destructors of a class (C++) | `0x37A7E8`, `0x37A810` | - | 64 | **byte-exact on the disc** |
| [`text/class_850800.cpp`](text/class_850800.cpp) | the destructors of a class (C++) | `0x37E7C0`, `0x37E820` | - | 64 | **byte-exact on the disc** |
| [`text/class_850850.cpp`](text/class_850850.cpp) | the destructors of a class (C++) | `0x37E810`, `0x37E858` | - | 64 | **byte-exact on the disc** |
| [`text/class_8508F8.cpp`](text/class_8508F8.cpp) | the destructors of a class (C++) | `0x383230`, `0x3831F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_850948.cpp`](text/class_850948.cpp) | the destructors of a class (C++) | `0x3831E8`, `0x383258` | - | 64 | **byte-exact on the disc** |
| [`text/class_850998.cpp`](text/class_850998.cpp) | the destructors of a class (C++) | `0x3835E0`, `0x3835F8` | - | 88 | **byte-exact on the disc** |
| [`text/class_850A00.cpp`](text/class_850A00.cpp) | the destructors of a class (C++) | `0x3840A8`, `0x3840B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_850A58.cpp`](text/class_850A58.cpp) | the destructors of a class (C++) | `0x3841A0`, `0x384168` | - | 64 | **byte-exact on the disc** |
| [`text/class_850B10.cpp`](text/class_850B10.cpp) | the destructors of a class (C++) | `0x3849E8`, `0x3849A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_850B78.cpp`](text/class_850B78.cpp) | the destructors of a class (C++) | `0x384B78`, `0x384B88` | - | 64 | **byte-exact on the disc** |
| [`text/class_850BC8.cpp`](text/class_850BC8.cpp) | the destructors of a class (C++) | `0x384C50`, `0x384C68` | - | 88 | **byte-exact on the disc** |
| [`text/class_850C30.cpp`](text/class_850C30.cpp) | the destructors of a class (C++) | `0x384F48`, `0x384F60` | - | 88 | **byte-exact on the disc** |
| [`text/class_850C98.cpp`](text/class_850C98.cpp) | the destructors of a class (C++) | `0x3851B8`, `0x3851D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_850D00.cpp`](text/class_850D00.cpp) | the destructors of a class (C++) | `0x385720`, `0x385738` | - | 88 | **byte-exact on the disc** |
| [`text/class_850E20.cpp`](text/class_850E20.cpp) | the destructors of a class (C++) | `0x386EC8`, `0x386E88` | - | 88 | **byte-exact on the disc** |
| [`text/class_850E88.cpp`](text/class_850E88.cpp) | the destructors of a class (C++) | `0x387520`, `0x387538` | - | 88 | **byte-exact on the disc** |
| [`text/class_850EF0.cpp`](text/class_850EF0.cpp) | the destructors of a class (C++) | `0x3875A0`, `0x3875B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_850F58.cpp`](text/class_850F58.cpp) | the destructors of a class (C++) | `0x387F98`, `0x387FA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_850FA8.cpp`](text/class_850FA8.cpp) | the destructors of a class (C++) | `0x388378`, `0x388390` | - | 88 | **byte-exact on the disc** |
| [`text/class_851040.cpp`](text/class_851040.cpp) | the destructors of a class (C++) | `0x388438`, `0x388450` | - | 88 | **byte-exact on the disc** |
| [`text/class_8510A8.cpp`](text/class_8510A8.cpp) | the destructors of a class (C++) | `0x388590`, `0x388558` | - | 64 | **byte-exact on the disc** |
| [`text/class_851118.cpp`](text/class_851118.cpp) | the destructors of a class (C++) | `0x389670`, `0x389680` | - | 64 | **byte-exact on the disc** |
| [`text/class_851150.cpp`](text/class_851150.cpp) | the destructors of a class (C++) | `0x3898C0`, `0x3898D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_851188.cpp`](text/class_851188.cpp) | the destructors of a class (C++) | `0x389BB8`, `0x389BD0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8511C0.cpp`](text/class_8511C0.cpp) | the destructors of a class (C++) | `0x38A020`, `0x38A030` | - | 64 | **byte-exact on the disc** |
| [`text/class_8511F8.cpp`](text/class_8511F8.cpp) | the destructors of a class (C++) | `0x38A158`, `0x38A168` | - | 64 | **byte-exact on the disc** |
| [`text/class_851230.cpp`](text/class_851230.cpp) | the destructors of a class (C++) | `0x38A2B0`, `0x38A2C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_851298.cpp`](text/class_851298.cpp) | the destructors of a class (C++) | `0x390A00`, `0x390A58` | - | 64 | **byte-exact on the disc** |
| [`text/class_8515F0.cpp`](text/class_8515F0.cpp) | the destructors of a class (C++) | `0x39FA70`, `0x39FA80` | - | 64 | **byte-exact on the disc** |
| [`text/class_8516E0.cpp`](text/class_8516E0.cpp) | the destructors of a class (C++) | `0x3A1DC0`, `0x3A1D88` | - | 64 | **byte-exact on the disc** |
| [`text/class_851898.cpp`](text/class_851898.cpp) | the destructors of a class (C++) | `0x3A2B20`, `0x3A2B38` | - | 88 | **byte-exact on the disc** |
| [`text/class_851950.cpp`](text/class_851950.cpp) | the destructors of a class (C++) | `0x3A47A0`, `0x3A4768` | - | 64 | **byte-exact on the disc** |
| [`text/class_8519A0.cpp`](text/class_8519A0.cpp) | the destructors of a class (C++) | `0x3A63B0`, `0x3A63C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8519F0.cpp`](text/class_8519F0.cpp) | the destructors of a class (C++) | `0x3A68A0`, `0x3A68B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_851A40.cpp`](text/class_851A40.cpp) | the destructors of a class (C++) | `0x3A6E98`, `0x3A6EB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_851A98.cpp`](text/class_851A98.cpp) | the destructors of a class (C++) | `0x3A8F28`, `0x3A8F38` | - | 64 | **byte-exact on the disc** |
| [`text/class_851AF0.cpp`](text/class_851AF0.cpp) | the destructors of a class (C++) | `0x3AA970`, `0x3AA980` | - | 64 | **byte-exact on the disc** |
| [`text/class_851B90.cpp`](text/class_851B90.cpp) | the destructors of a class (C++) | `0x3ADD38`, `0x3ADD00` | - | 64 | **byte-exact on the disc** |
| [`text/class_851BE0.cpp`](text/class_851BE0.cpp) | the destructors of a class (C++) | `0x3AF800`, `0x3AF810` | - | 64 | **byte-exact on the disc** |
| [`text/class_851C30.cpp`](text/class_851C30.cpp) | the destructors of a class (C++) | `0x3B1220`, `0x3B1230` | - | 64 | **byte-exact on the disc** |
| [`text/class_851CD8.cpp`](text/class_851CD8.cpp) | the destructors of a class (C++) | `0x3B32F0`, `0x3B3300` | - | 64 | **byte-exact on the disc** |
| [`text/class_851D28.cpp`](text/class_851D28.cpp) | the destructors of a class (C++) | `0x3B44A0`, `0x3B4468` | - | 64 | **byte-exact on the disc** |
| [`text/class_851D78.cpp`](text/class_851D78.cpp) | the destructors of a class (C++) | `0x3B4F20`, `0x3B4F30` | - | 64 | **byte-exact on the disc** |
| [`text/class_851DC8.cpp`](text/class_851DC8.cpp) | the destructors of a class (C++) | `0x3BA168`, `0x3BA178` | - | 64 | **byte-exact on the disc** |
| [`text/class_851E68.cpp`](text/class_851E68.cpp) | the destructors of a class (C++) | `0x3BE7D8`, `0x3BE7E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_851EB8.cpp`](text/class_851EB8.cpp) | the destructors of a class (C++) | `0x3C0F40`, `0x3C0F50` | - | 64 | **byte-exact on the disc** |
| [`text/class_851F08.cpp`](text/class_851F08.cpp) | the destructors of a class (C++) | `0x3C2430`, `0x3C2440` | - | 64 | **byte-exact on the disc** |
| [`text/class_851F58.cpp`](text/class_851F58.cpp) | the destructors of a class (C++) | `0x3C24A8`, `0x3C24B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_852048.cpp`](text/class_852048.cpp) | the destructors of a class (C++) | `0x3C45C0`, `0x3C45D0` | - | 64 | **byte-exact on the disc** |
| [`text/class_852098.cpp`](text/class_852098.cpp) | the destructors of a class (C++) | `0x3C4830`, `0x3C4840` | - | 64 | **byte-exact on the disc** |
| [`text/class_8520E8.cpp`](text/class_8520E8.cpp) | the destructors of a class (C++) | `0x3C4F28`, `0x3C4F38` | - | 64 | **byte-exact on the disc** |
| [`text/class_852138.cpp`](text/class_852138.cpp) | the destructors of a class (C++) | `0x3C6A98`, `0x3C6A60` | - | 64 | **byte-exact on the disc** |
| [`text/class_852188.cpp`](text/class_852188.cpp) | the destructors of a class (C++) | `0x3C7018`, `0x3C7028` | - | 64 | **byte-exact on the disc** |
| [`text/class_8521D0.cpp`](text/class_8521D0.cpp) | the destructors of a class (C++) | `0x3C75D0`, `0x3C7598` | - | 64 | **byte-exact on the disc** |
| [`text/class_852218.cpp`](text/class_852218.cpp) | the destructors of a class (C++) | `0x3C75F0`, `0x3C7600` | - | 64 | **byte-exact on the disc** |
| [`text/class_852260.cpp`](text/class_852260.cpp) | the destructors of a class (C++) | `0x3C78C8`, `0x3C78D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8522E0.cpp`](text/class_8522E0.cpp) | the destructors of a class (C++) | `0x3CA9A8`, `0x3CA9B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_852320.cpp`](text/class_852320.cpp) | the destructors of a class (C++) | `0x3CB0E8`, `0x3CB0F8` | - | 64 | **byte-exact on the disc** |
| [`text/class_852360.cpp`](text/class_852360.cpp) | the destructors of a class (C++) | `0x3CCC90`, `0x3CCC58` | - | 64 | **byte-exact on the disc** |
| [`text/class_8523E0.cpp`](text/class_8523E0.cpp) | the destructors of a class (C++) | `0x3CDE38`, `0x3CDE00` | - | 64 | **byte-exact on the disc** |
| [`text/class_852420.cpp`](text/class_852420.cpp) | the destructors of a class (C++) | `0x3CE320`, `0x3CE330` | - | 64 | **byte-exact on the disc** |
| [`text/class_852460.cpp`](text/class_852460.cpp) | the destructors of a class (C++) | `0x3CEB00`, `0x3CEAC8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8524A0.cpp`](text/class_8524A0.cpp) | the destructors of a class (C++) | `0x3CFA88`, `0x3CFA50` | - | 64 | **byte-exact on the disc** |
| [`text/class_8524E0.cpp`](text/class_8524E0.cpp) | the destructors of a class (C++) | `0x3CFCE0`, `0x3CFCF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_852520.cpp`](text/class_852520.cpp) | the destructors of a class (C++) | `0x3D1600`, `0x3D15C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_852560.cpp`](text/class_852560.cpp) | the destructors of a class (C++) | `0x3D1800`, `0x3D1810` | - | 64 | **byte-exact on the disc** |
| [`text/class_8525A0.cpp`](text/class_8525A0.cpp) | the destructors of a class (C++) | `0x3D1F58`, `0x3D1F20` | - | 64 | **byte-exact on the disc** |
| [`text/class_852658.cpp`](text/class_852658.cpp) | the destructors of a class (C++) | `0x3D42E0`, `0x3D42F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8526E0.cpp`](text/class_8526E0.cpp) | the destructors of a class (C++) | `0x3D4900`, `0x3D4918` | - | 88 | **byte-exact on the disc** |
| [`text/class_852BB8.cpp`](text/class_852BB8.cpp) | the destructors of a class (C++) | `0x42A848`, `0x42A860` | - | 88 | **byte-exact on the disc** |
| [`text/class_852C60.cpp`](text/class_852C60.cpp) | the destructors of a class (C++) | `0x42C190`, `0x42C1A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_852D10.cpp`](text/class_852D10.cpp) | the destructors of a class (C++) | `0x42C428`, `0x42C440` | - | 88 | **byte-exact on the disc** |
| [`text/class_852D68.cpp`](text/class_852D68.cpp) | the destructors of a class (C++) | `0x42CD48`, `0x42CD60` | - | 88 | **byte-exact on the disc** |
| [`text/class_852DC0.cpp`](text/class_852DC0.cpp) | the destructors of a class (C++) | `0x42DA98`, `0x42DA58` | - | 88 | **byte-exact on the disc** |
| [`text/class_852EB8.cpp`](text/class_852EB8.cpp) | the destructors of a class (C++) | `0x42F318`, `0x42F328` | - | 64 | **byte-exact on the disc** |
| [`text/class_852F08.cpp`](text/class_852F08.cpp) | the destructors of a class (C++) | `0x431378`, `0x431340` | - | 64 | **byte-exact on the disc** |
| [`text/class_852F58.cpp`](text/class_852F58.cpp) | the destructors of a class (C++) | `0x4316B0`, `0x4316C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_852FA8.cpp`](text/class_852FA8.cpp) | the destructors of a class (C++) | `0x431758`, `0x431768` | - | 64 | **byte-exact on the disc** |
| [`text/class_8530A0.cpp`](text/class_8530A0.cpp) | a destructor of a class (C++) | `0x432450` | - | 12 | **byte-exact on the disc** |
| [`text/class_853258.cpp`](text/class_853258.cpp) | the destructors of a class (C++) | `0x434360`, `0x434320` | - | 88 | **byte-exact on the disc** |
| [`text/class_853300.cpp`](text/class_853300.cpp) | the destructors of a class (C++) | `0x434580`, `0x434598` | - | 88 | **byte-exact on the disc** |
| [`text/class_853350.cpp`](text/class_853350.cpp) | the destructors of a class (C++) | `0x434628`, `0x434640` | - | 88 | **byte-exact on the disc** |
| [`text/class_8533A0.cpp`](text/class_8533A0.cpp) | the destructors of a class (C++) | `0x434840`, `0x434858` | - | 88 | **byte-exact on the disc** |
| [`text/class_8533F0.cpp`](text/class_8533F0.cpp) | the destructors of a class (C++) | `0x4349F0`, `0x434A08` | - | 88 | **byte-exact on the disc** |
| [`text/class_8534A0.cpp`](text/class_8534A0.cpp) | the destructors of a class (C++) | `0x435740`, `0x435758` | - | 88 | **byte-exact on the disc** |
| [`text/class_8534F0.cpp`](text/class_8534F0.cpp) | the destructors of a class (C++) | `0x436350`, `0x436310` | - | 88 | **byte-exact on the disc** |
| [`text/class_853598.cpp`](text/class_853598.cpp) | the destructors of a class (C++) | `0x436AE8`, `0x436B00` | - | 88 | **byte-exact on the disc** |
| [`text/class_8535E8.cpp`](text/class_8535E8.cpp) | the destructors of a class (C++) | `0x436B68`, `0x436B80` | - | 88 | **byte-exact on the disc** |
| [`text/class_853638.cpp`](text/class_853638.cpp) | the destructors of a class (C++) | `0x436BE8`, `0x436C00` | - | 88 | **byte-exact on the disc** |
| [`text/class_853688.cpp`](text/class_853688.cpp) | the destructors of a class (C++) | `0x4370F8`, `0x437110` | - | 88 | **byte-exact on the disc** |
| [`text/class_8536F0.cpp`](text/class_8536F0.cpp) | the destructors of a class (C++) | `0x4374E0`, `0x4374A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8537C0.cpp`](text/class_8537C0.cpp) | the destructors of a class (C++) | `0x438A10`, `0x438A28` | - | 88 | **byte-exact on the disc** |
| [`text/class_853828.cpp`](text/class_853828.cpp) | the destructors of a class (C++) | `0x438F28`, `0x438EE8` | - | 88 | **byte-exact on the disc** |
| [`text/class_853890.cpp`](text/class_853890.cpp) | the destructors of a class (C++) | `0x439638`, `0x439648` | - | 64 | **byte-exact on the disc** |
| [`text/class_853948.cpp`](text/class_853948.cpp) | the destructors of a class (C++) | `0x439C38`, `0x439C50` | - | 88 | **byte-exact on the disc** |
| [`text/class_853A20.cpp`](text/class_853A20.cpp) | the destructors of a class (C++) | `0x43ABE8`, `0x43ABA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_853AE0.cpp`](text/class_853AE0.cpp) | the destructors of a class (C++) | `0x43B2E8`, `0x43B2A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_853B30.cpp`](text/class_853B30.cpp) | the destructors of a class (C++) | `0x43BAF0`, `0x43BB08` | - | 88 | **byte-exact on the disc** |
| [`text/class_853B80.cpp`](text/class_853B80.cpp) | the destructors of a class (C++) | `0x43BF10`, `0x43BF28` | - | 88 | **byte-exact on the disc** |
| [`text/class_853C30.cpp`](text/class_853C30.cpp) | the destructors of a class (C++) | `0x43C530`, `0x43C548` | - | 88 | **byte-exact on the disc** |
| [`text/class_853CA8.cpp`](text/class_853CA8.cpp) | the destructors of a class (C++) | `0x43C7D8`, `0x43C7F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_853D00.cpp`](text/class_853D00.cpp) | the destructors of a class (C++) | `0x43D720`, `0x43D6E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_853E78.cpp`](text/class_853E78.cpp) | the destructors of a class (C++) | `0x43F518`, `0x43F530` | - | 88 | **byte-exact on the disc** |
| [`text/class_853ED0.cpp`](text/class_853ED0.cpp) | the destructors of a class (C++) | `0x440090`, `0x440050` | - | 88 | **byte-exact on the disc** |
| [`text/class_8540F0.cpp`](text/class_8540F0.cpp) | the destructors of a class (C++) | `0x4428C0`, `0x4428D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_854190.cpp`](text/class_854190.cpp) | the destructors of a class (C++) | `0x4433F8`, `0x443408` | - | 64 | **byte-exact on the disc** |
| [`text/class_8541F8.cpp`](text/class_8541F8.cpp) | the destructors of a class (C++) | `0x4438C0`, `0x4438D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_854310.cpp`](text/class_854310.cpp) | the destructors of a class (C++) | `0x444C58`, `0x444C70` | - | 88 | **byte-exact on the disc** |
| [`text/class_854368.cpp`](text/class_854368.cpp) | the destructors of a class (C++) | `0x4450F8`, `0x445108` | - | 64 | **byte-exact on the disc** |
| [`text/class_854460.cpp`](text/class_854460.cpp) | the destructors of a class (C++) | `0x446CD8`, `0x446CF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_854510.cpp`](text/class_854510.cpp) | the destructors of a class (C++) | `0x447A90`, `0x447A58` | - | 64 | **byte-exact on the disc** |
| [`text/class_854668.cpp`](text/class_854668.cpp) | the destructors of a class (C++) | `0x44B548`, `0x44B508` | - | 88 | **byte-exact on the disc** |
| [`text/class_854720.cpp`](text/class_854720.cpp) | the destructors of a class (C++) | `0x44E268`, `0x44E230` | - | 64 | **byte-exact on the disc** |
| [`text/class_8547C8.cpp`](text/class_8547C8.cpp) | the destructors of a class (C++) | `0x450C78`, `0x450C88` | - | 64 | **byte-exact on the disc** |
| [`text/class_854820.cpp`](text/class_854820.cpp) | the destructors of a class (C++) | `0x450FE0`, `0x450FA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8549B0.cpp`](text/class_8549B0.cpp) | the destructors of a class (C++) | `0x452E40`, `0x452E00` | - | 88 | **byte-exact on the disc** |
| [`text/class_854C90.cpp`](text/class_854C90.cpp) | the destructors of a class (C++) | `0x455008`, `0x455020` | - | 88 | **byte-exact on the disc** |
| [`text/class_854DA0.cpp`](text/class_854DA0.cpp) | the destructors of a class (C++) | `0x459500`, `0x459518` | - | 88 | **byte-exact on the disc** |
| [`text/class_854E70.cpp`](text/class_854E70.cpp) | the destructors of a class (C++) | `0x45A448`, `0x45A408` | - | 88 | **byte-exact on the disc** |
| [`text/class_854F20.cpp`](text/class_854F20.cpp) | the destructors of a class (C++) | `0x45DE50`, `0x45DE10` | - | 88 | **byte-exact on the disc** |
| [`text/class_854F88.cpp`](text/class_854F88.cpp) | the destructors of a class (C++) | `0x4606B8`, `0x4606C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_854FD8.cpp`](text/class_854FD8.cpp) | the destructors of a class (C++) | `0x460708`, `0x460718` | - | 64 | **byte-exact on the disc** |
| [`text/class_855028.cpp`](text/class_855028.cpp) | the destructors of a class (C++) | `0x461ED0`, `0x461EE0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8550B0.cpp`](text/class_8550B0.cpp) | the destructors of a class (C++) | `0x46A370`, `0x46A388` | - | 88 | **byte-exact on the disc** |
| [`text/class_8551B0.cpp`](text/class_8551B0.cpp) | the destructors of a class (C++) | `0x470360`, `0x470320` | - | 88 | **byte-exact on the disc** |
| [`text/class_855330.cpp`](text/class_855330.cpp) | the destructors of a class (C++) | `0x472488`, `0x472448` | - | 88 | **byte-exact on the disc** |
| [`text/class_8553B0.cpp`](text/class_8553B0.cpp) | the destructors of a class (C++) | `0x473D30`, `0x473CF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8554B0.cpp`](text/class_8554B0.cpp) | the destructors of a class (C++) | `0x475340`, `0x475300` | - | 88 | **byte-exact on the disc** |
| [`text/class_855530.cpp`](text/class_855530.cpp) | the destructors of a class (C++) | `0x475A18`, `0x4759D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8558B0.cpp`](text/class_8558B0.cpp) | the destructors of a class (C++) | `0x47DD00`, `0x47DD18` | - | 88 | **byte-exact on the disc** |
| [`text/class_855A30.cpp`](text/class_855A30.cpp) | the destructors of a class (C++) | `0x481830`, `0x4817F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_855B30.cpp`](text/class_855B30.cpp) | the destructors of a class (C++) | `0x4826C8`, `0x482688` | - | 88 | **byte-exact on the disc** |
| [`text/class_855BB0.cpp`](text/class_855BB0.cpp) | the destructors of a class (C++) | `0x482FD8`, `0x482FF0` | - | 88 | **byte-exact on the disc** |
| [`text/class_855CC8.cpp`](text/class_855CC8.cpp) | the destructors of a class (C++) | `0x487FC8`, `0x487FE0` | - | 88 | **byte-exact on the disc** |
| [`text/class_855F38.cpp`](text/class_855F38.cpp) | the destructors of a class (C++) | `0x5B93E0`, `0x5B93A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8561B8.cpp`](text/class_8561B8.cpp) | the destructors of a class (C++) | `0x5F8990`, `0x5F89A0` | - | 64 | **byte-exact on the disc** |
| [`text/class_8561F0.cpp`](text/class_8561F0.cpp) | the destructors of a class (C++) | `0x5F8C98`, `0x5F8C60` | - | 64 | **byte-exact on the disc** |
| [`text/class_856220.cpp`](text/class_856220.cpp) | the destructors of a class (C++) | `0x5F9A28`, `0x5F9A38` | - | 64 | **byte-exact on the disc** |
| [`text/class_856250.cpp`](text/class_856250.cpp) | the destructors of a class (C++) | `0x5FA648`, `0x5FA610` | - | 64 | **byte-exact on the disc** |
| [`text/class_856280.cpp`](text/class_856280.cpp) | the destructors of a class (C++) | `0x5FA6A0`, `0x5FA6B0` | - | 64 | **byte-exact on the disc** |
| [`text/class_856348.cpp`](text/class_856348.cpp) | the destructors of a class (C++) | `0x61C588`, `0x61C598` | - | 64 | **byte-exact on the disc** |
| [`text/class_856460.cpp`](text/class_856460.cpp) | the destructors of a class (C++) | `0x61E428`, `0x61E3F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_856470.cpp`](text/class_856470.cpp) | the destructors of a class (C++) | `0x6276B8`, `0x6279D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8564E8.cpp`](text/class_8564E8.cpp) | the destructors of a class (C++) | `0x636ED0`, `0x636E98` | - | 64 | **byte-exact on the disc** |
| [`text/class_8565C0.cpp`](text/class_8565C0.cpp) | the destructors of a class (C++) | `0x63D988`, `0x63D950` | - | 64 | **byte-exact on the disc** |
| [`text/class_856600.cpp`](text/class_856600.cpp) | the destructors of a class (C++) | `0x63DAB0`, `0x63DA78` | - | 64 | **byte-exact on the disc** |
| [`text/class_856640.cpp`](text/class_856640.cpp) | the destructors of a class (C++) | `0x641DE8`, `0x641DF8` | - | 64 | **byte-exact on the disc** |
| [`text/class_856740.cpp`](text/class_856740.cpp) | the destructors of a class (C++) | `0x643608`, `0x643618` | - | 64 | **byte-exact on the disc** |
| [`text/class_856838.cpp`](text/class_856838.cpp) | the destructors of a class (C++) | `0x660BC0`, `0x660BD0` | - | 64 | **byte-exact on the disc** |
| [`text/class_856860.cpp`](text/class_856860.cpp) | the destructors of a class (C++) | `0x661E48`, `0x661E58` | - | 64 | **byte-exact on the disc** |
| [`text/class_8568A8.cpp`](text/class_8568A8.cpp) | the destructors of a class (C++) | `0x662460`, `0x662470` | - | 64 | **byte-exact on the disc** |
| [`text/class_856990.cpp`](text/class_856990.cpp) | the destructors of a class (C++) | `0x690478`, `0x690440` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1A210.c`](text/sub_1A210.c) | an accessor with one test | `0x1A210` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1C5C8.c`](text/sub_1C5C8.c) | a routine with one test | `0x1C5C8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_1C9B0.c`](text/sub_1C9B0.c) | a routine with one test | `0x1C9B0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_202E0.c`](text/sub_202E0.c) | a routine with one test | `0x202E0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_20348.c`](text/sub_20348.c) | a routine with one test | `0x20348` | - | 64 | **byte-exact on the disc** |
| [`text/sub_20F38.c`](text/sub_20F38.c) | a routine with one test | `0x20F38` | - | 100 | **byte-exact on the disc** |
| [`text/sub_20FA0.c`](text/sub_20FA0.c) | a routine with one test | `0x20FA0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_24AB0.c`](text/sub_24AB0.c) | an accessor with one test | `0x24AB0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_24CA8.c`](text/sub_24CA8.c) | an accessor with one test | `0x24CA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_259E0.c`](text/sub_259E0.c) | a routine with one test | `0x259E0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_25E38.c`](text/sub_25E38.c) | a routine with one test | `0x25E38` | - | 68 | **byte-exact on the disc** |
| [`text/sub_26638.c`](text/sub_26638.c) | a routine with one test | `0x26638` | - | 120 | **byte-exact on the disc** |
| [`text/sub_267D0.c`](text/sub_267D0.c) | a routine with one test | `0x267D0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_26848.c`](text/sub_26848.c) | a routine with one test | `0x26848` | - | 120 | **byte-exact on the disc** |
| [`text/sub_268C0.c`](text/sub_268C0.c) | a routine with one test | `0x268C0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_26AF0.c`](text/sub_26AF0.c) | a routine with one test | `0x26AF0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_35370.c`](text/sub_35370.c) | a routine with one test | `0x35370` | - | 64 | **byte-exact on the disc** |
| [`text/sub_3BDB8.c`](text/sub_3BDB8.c) | a routine with one test | `0x3BDB8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5D730.c`](text/sub_5D730.c) | a routine with one test | `0x5D730` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5EAA8.c`](text/sub_5EAA8.c) | a routine with one test | `0x5EAA8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5EB10.c`](text/sub_5EB10.c) | a routine with one test | `0x5EB10` | - | 136 | **byte-exact on the disc** |
| [`text/sub_5F688.c`](text/sub_5F688.c) | a routine with one test | `0x5F688` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5F9B0.c`](text/sub_5F9B0.c) | a routine with one test | `0x5F9B0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5F9E8.c`](text/sub_5F9E8.c) | a routine with one test | `0x5F9E8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_6C458.c`](text/sub_6C458.c) | a routine with one test | `0x6C458` | - | 104 | **byte-exact on the disc** |
| [`text/sub_6D498.c`](text/sub_6D498.c) | a setter with three tests | `0x6D498` | - | 64 | **byte-exact on the disc** |
| [`text/sub_716B0.c`](text/sub_716B0.c) | an accessor with one test | `0x716B0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_71908.c`](text/sub_71908.c) | a routine with one test | `0x71908` | - | 72 | **byte-exact on the disc** |
| [`text/sub_798D8.c`](text/sub_798D8.c) | a routine with one test | `0x798D8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7FBC0.c`](text/sub_7FBC0.c) | a setter with one test | `0x7FBC0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7FBE8.c`](text/sub_7FBE8.c) | an accessor with one test | `0x7FBE8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_BBF08.c`](text/sub_BBF08.c) | a routine with one test | `0xBBF08` | - | 92 | **byte-exact on the disc** |
| [`text/sub_C8210.c`](text/sub_C8210.c) | a routine with one test | `0xC8210` | - | 108 | **byte-exact on the disc** |
| [`text/sub_CB628.c`](text/sub_CB628.c) | a routine with one test | `0xCB628` | - | 96 | **byte-exact on the disc** |
| [`text/sub_CF588.c`](text/sub_CF588.c) | an accessor with one test | `0xCF588` | - | 40 | **byte-exact on the disc** |
| [`text/sub_D11C8.c`](text/sub_D11C8.c) | a routine with one test | `0xD11C8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_DB2C0.c`](text/sub_DB2C0.c) | a routine with one test | `0xDB2C0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_DB9F0.c`](text/sub_DB9F0.c) | a routine with one test | `0xDB9F0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_DD238.c`](text/sub_DD238.c) | a routine with one test | `0xDD238` | - | 56 | **byte-exact on the disc** |
| [`text/sub_DD820.c`](text/sub_DD820.c) | a routine with one test | `0xDD820` | - | 56 | **byte-exact on the disc** |
| [`text/sub_E40E0.c`](text/sub_E40E0.c) | an accessor with one test | `0xE40E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_E6EF8.c`](text/sub_E6EF8.c) | a routine with one test | `0xE6EF8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_E8930.c`](text/sub_E8930.c) | a routine with one test | `0xE8930` | - | 88 | **byte-exact on the disc** |
| [`text/sub_E9990.c`](text/sub_E9990.c) | an accessor with one test | `0xE9990` | - | 40 | **byte-exact on the disc** |
| [`text/sub_EAA70.c`](text/sub_EAA70.c) | a routine with one test | `0xEAA70` | - | 56 | **byte-exact on the disc** |
| [`text/sub_EBAC0.c`](text/sub_EBAC0.c) | a routine with one test | `0xEBAC0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_ED188.c`](text/sub_ED188.c) | a routine with one test | `0xED188` | - | 60 | **byte-exact on the disc** |
| [`text/sub_ED1C8.c`](text/sub_ED1C8.c) | a routine with one test | `0xED1C8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_EFD18.c`](text/sub_EFD18.c) | a routine with one test | `0xEFD18` | - | 56 | **byte-exact on the disc** |
| [`text/sub_F9010.c`](text/sub_F9010.c) | a routine with one test | `0xF9010` | - | 60 | **byte-exact on the disc** |
| [`text/sub_FF630.c`](text/sub_FF630.c) | a routine with one test | `0xFF630` | - | 96 | **byte-exact on the disc** |
| [`text/sub_FFDC8.c`](text/sub_FFDC8.c) | a routine with one test | `0xFFDC8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_103430.c`](text/sub_103430.c) | a routine with one test | `0x103430` | - | 60 | **byte-exact on the disc** |
| [`text/sub_106CF8.c`](text/sub_106CF8.c) | a routine with one test | `0x106CF8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_110C90.c`](text/sub_110C90.c) | a routine with one test | `0x110C90` | - | 72 | **byte-exact on the disc** |
| [`text/sub_112AC0.c`](text/sub_112AC0.c) | a routine with one test | `0x112AC0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_116798.c`](text/sub_116798.c) | a routine with one test | `0x116798` | - | 96 | **byte-exact on the disc** |
| [`text/sub_11AE30.c`](text/sub_11AE30.c) | a routine with one test | `0x11AE30` | - | 60 | **byte-exact on the disc** |
| [`text/sub_11C960.c`](text/sub_11C960.c) | a routine with one test | `0x11C960` | - | 56 | **byte-exact on the disc** |
| [`text/sub_120A88.c`](text/sub_120A88.c) | an accessor with one test | `0x120A88` | - | 28 | **byte-exact on the disc** |
| [`text/sub_121D08.c`](text/sub_121D08.c) | an accessor with one test | `0x121D08` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1237B8.c`](text/sub_1237B8.c) | a routine with one test | `0x1237B8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_123850.c`](text/sub_123850.c) | an accessor with one test | `0x123850` | - | 28 | **byte-exact on the disc** |
| [`text/sub_124CC8.c`](text/sub_124CC8.c) | a routine with one test | `0x124CC8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1274B0.c`](text/sub_1274B0.c) | a routine with one test | `0x1274B0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_128990.c`](text/sub_128990.c) | a routine with two tests | `0x128990` | - | 136 | **byte-exact on the disc** |
| [`text/sub_1306A8.c`](text/sub_1306A8.c) | a routine with one test | `0x1306A8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_1336A0.c`](text/sub_1336A0.c) | a routine with one test | `0x1336A0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1336F0.c`](text/sub_1336F0.c) | a routine with one test | `0x1336F0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_137F28.c`](text/sub_137F28.c) | a routine with one test | `0x137F28` | - | 60 | **byte-exact on the disc** |
| [`text/sub_13AC38.c`](text/sub_13AC38.c) | a routine with one test | `0x13AC38` | - | 60 | **byte-exact on the disc** |
| [`text/sub_13CDB0.c`](text/sub_13CDB0.c) | a routine with one test | `0x13CDB0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_13EBD8.c`](text/sub_13EBD8.c) | a routine with one test | `0x13EBD8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_13F968.c`](text/sub_13F968.c) | a routine with one test | `0x13F968` | - | 56 | **byte-exact on the disc** |
| [`text/sub_1406F8.c`](text/sub_1406F8.c) | a routine with one test | `0x1406F8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_141170.c`](text/sub_141170.c) | a routine with one test | `0x141170` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1418E0.c`](text/sub_1418E0.c) | a routine with one test | `0x1418E0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_14F0D0.c`](text/sub_14F0D0.c) | a routine with one test | `0x14F0D0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_152B48.c`](text/sub_152B48.c) | a routine with one test | `0x152B48` | - | 56 | **byte-exact on the disc** |
| [`text/sub_1607C0.c`](text/sub_1607C0.c) | a routine with one test | `0x1607C0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_16E898.c`](text/sub_16E898.c) | a routine with one test | `0x16E898` | - | 60 | **byte-exact on the disc** |
| [`text/sub_175988.c`](text/sub_175988.c) | a routine with one test | `0x175988` | - | 68 | **byte-exact on the disc** |
| [`text/sub_178050.c`](text/sub_178050.c) | a routine with one test | `0x178050` | - | 80 | **byte-exact on the disc** |
| [`text/sub_179770.c`](text/sub_179770.c) | a setter with two tests | `0x179770` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1797A8.c`](text/sub_1797A8.c) | a setter with two tests | `0x1797A8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_181A00.c`](text/sub_181A00.c) | a routine with one test | `0x181A00` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1846D8.c`](text/sub_1846D8.c) | a routine with one test | `0x1846D8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_187188.c`](text/sub_187188.c) | a routine with one test | `0x187188` | - | 76 | **byte-exact on the disc** |
| [`text/sub_193D68.c`](text/sub_193D68.c) | a routine with one test | `0x193D68` | - | 104 | **byte-exact on the disc** |
| [`text/sub_1A1E10.c`](text/sub_1A1E10.c) | a routine with one test | `0x1A1E10` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1B2A58.c`](text/sub_1B2A58.c) | a routine with one test | `0x1B2A58` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1BEC18.c`](text/sub_1BEC18.c) | a routine with one test | `0x1BEC18` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1CDCE8.c`](text/sub_1CDCE8.c) | a setter with two tests | `0x1CDCE8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_1CE018.c`](text/sub_1CE018.c) | a routine with one test | `0x1CE018` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1D3830.c`](text/sub_1D3830.c) | a routine with one test | `0x1D3830` | - | 88 | **byte-exact on the disc** |
| [`text/sub_1D7580.c`](text/sub_1D7580.c) | an accessor with one test | `0x1D7580` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1D76D8.c`](text/sub_1D76D8.c) | a setter with one test | `0x1D76D8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1E1A80.c`](text/sub_1E1A80.c) | an accessor with one test | `0x1E1A80` | - | 32 | **byte-exact on the disc** |
| [`text/sub_1E8578.c`](text/sub_1E8578.c) | an accessor with one test | `0x1E8578` | - | 48 | **byte-exact on the disc** |
| [`text/sub_222FD8.c`](text/sub_222FD8.c) | an accessor with one test | `0x222FD8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_230818.c`](text/sub_230818.c) | a routine with one test | `0x230818` | - | 60 | **byte-exact on the disc** |
| [`text/sub_232670.c`](text/sub_232670.c) | a routine with one test | `0x232670` | - | 84 | **byte-exact on the disc** |
| [`text/sub_233160.c`](text/sub_233160.c) | an accessor with one test | `0x233160` | - | 40 | **byte-exact on the disc** |
| [`text/sub_238650.c`](text/sub_238650.c) | an accessor with one test | `0x238650` | - | 48 | **byte-exact on the disc** |
| [`text/sub_253E18.c`](text/sub_253E18.c) | an accessor with one test | `0x253E18` | - | 28 | **byte-exact on the disc** |
| [`text/sub_266688.c`](text/sub_266688.c) | a setter with one test | `0x266688` | - | 40 | **byte-exact on the disc** |
| [`text/sub_266798.c`](text/sub_266798.c) | a routine with one test | `0x266798` | - | 80 | **byte-exact on the disc** |
| [`text/sub_276D08.c`](text/sub_276D08.c) | a setter with one test | `0x276D08` | - | 32 | **byte-exact on the disc** |
| [`text/sub_276D28.c`](text/sub_276D28.c) | a setter with one test | `0x276D28` | - | 32 | **byte-exact on the disc** |
| [`text/sub_276E28.c`](text/sub_276E28.c) | an accessor with one test | `0x276E28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277570.c`](text/sub_277570.c) | a routine with one test | `0x277570` | - | 80 | **byte-exact on the disc** |
| [`text/sub_277D08.c`](text/sub_277D08.c) | a routine with one test | `0x277D08` | - | 60 | **byte-exact on the disc** |
| [`text/sub_278278.c`](text/sub_278278.c) | a routine with one test | `0x278278` | - | 56 | **byte-exact on the disc** |
| [`text/sub_27B108.c`](text/sub_27B108.c) | an accessor with one test | `0x27B108` | - | 32 | **byte-exact on the disc** |
| [`text/sub_27B338.c`](text/sub_27B338.c) | a routine with one test | `0x27B338` | - | 76 | **byte-exact on the disc** |
| [`text/sub_27DF48.c`](text/sub_27DF48.c) | a routine with one test | `0x27DF48` | - | 128 | **byte-exact on the disc** |
| [`text/sub_2FB850.c`](text/sub_2FB850.c) | an accessor with one test | `0x2FB850` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FB878.c`](text/sub_2FB878.c) | an accessor with one test | `0x2FB878` | - | 40 | **byte-exact on the disc** |
| [`text/sub_302D98.c`](text/sub_302D98.c) | a routine with one test | `0x302D98` | - | 68 | **byte-exact on the disc** |
| [`text/sub_365160.c`](text/sub_365160.c) | a routine with one test | `0x365160` | - | 144 | **byte-exact on the disc** |
| [`text/sub_366CC0.c`](text/sub_366CC0.c) | an accessor with one test | `0x366CC0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_369620.c`](text/sub_369620.c) | a routine with one test | `0x369620` | - | 80 | **byte-exact on the disc** |
| [`text/sub_369670.c`](text/sub_369670.c) | a routine with one test | `0x369670` | - | 84 | **byte-exact on the disc** |
| [`text/sub_375BD8.c`](text/sub_375BD8.c) | a routine with one test | `0x375BD8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_385278.c`](text/sub_385278.c) | a routine with one test | `0x385278` | - | 80 | **byte-exact on the disc** |
| [`text/sub_3852C8.c`](text/sub_3852C8.c) | a routine with one test | `0x3852C8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_388D60.c`](text/sub_388D60.c) | an accessor with one test | `0x388D60` | - | 40 | **byte-exact on the disc** |
| [`text/sub_38A7E0.c`](text/sub_38A7E0.c) | a routine with one test | `0x38A7E0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_39DF68.c`](text/sub_39DF68.c) | an accessor with one test | `0x39DF68` | - | 32 | **byte-exact on the disc** |
| [`text/sub_39DF88.c`](text/sub_39DF88.c) | an accessor with one test | `0x39DF88` | - | 32 | **byte-exact on the disc** |
| [`text/sub_39DFA8.c`](text/sub_39DFA8.c) | an accessor with one test | `0x39DFA8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_39EF20.c`](text/sub_39EF20.c) | a routine with one test | `0x39EF20` | - | 80 | **byte-exact on the disc** |
| [`text/sub_3A3840.c`](text/sub_3A3840.c) | a routine with one test | `0x3A3840` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3A47E0.c`](text/sub_3A47E0.c) | an accessor with one test | `0x3A47E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3A5110.c`](text/sub_3A5110.c) | a setter with one test | `0x3A5110` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3A5148.c`](text/sub_3A5148.c) | a setter with two tests | `0x3A5148` | - | 96 | **byte-exact on the disc** |
| [`text/sub_3A5258.c`](text/sub_3A5258.c) | a setter with one test | `0x3A5258` | - | 56 | **byte-exact on the disc** |
| [`text/sub_3BB158.c`](text/sub_3BB158.c) | a routine with one test | `0x3BB158` | - | 108 | **byte-exact on the disc** |
| [`text/sub_3BBAA0.c`](text/sub_3BBAA0.c) | a routine with two tests | `0x3BBAA0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_3C10C0.c`](text/sub_3C10C0.c) | a routine with one test | `0x3C10C0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_3D4728.c`](text/sub_3D4728.c) | an accessor with one test | `0x3D4728` | - | 48 | **byte-exact on the disc** |
| [`text/sub_433588.c`](text/sub_433588.c) | a routine with one test | `0x433588` | - | 72 | **byte-exact on the disc** |
| [`text/sub_434530.c`](text/sub_434530.c) | a routine with one test | `0x434530` | - | 80 | **byte-exact on the disc** |
| [`text/sub_4345E0.c`](text/sub_4345E0.c) | a routine with one test | `0x4345E0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_435798.c`](text/sub_435798.c) | an accessor with one test | `0x435798` | - | 40 | **byte-exact on the disc** |
| [`text/sub_435A30.c`](text/sub_435A30.c) | an accessor with one test | `0x435A30` | - | 40 | **byte-exact on the disc** |
| [`text/sub_436CF0.c`](text/sub_436CF0.c) | a routine with one test | `0x436CF0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_439BD8.c`](text/sub_439BD8.c) | a routine with one test | `0x439BD8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_439C90.c`](text/sub_439C90.c) | an accessor with one test | `0x439C90` | - | 40 | **byte-exact on the disc** |
| [`text/sub_43A028.c`](text/sub_43A028.c) | an accessor with one test | `0x43A028` | - | 40 | **byte-exact on the disc** |
| [`text/sub_43F298.c`](text/sub_43F298.c) | a routine with one test | `0x43F298` | - | 124 | **byte-exact on the disc** |
| [`text/sub_4418F8.c`](text/sub_4418F8.c) | a routine with one test | `0x4418F8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_44E2E8.c`](text/sub_44E2E8.c) | an accessor with one test | `0x44E2E8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_44FF30.c`](text/sub_44FF30.c) | an accessor with one test | `0x44FF30` | - | 28 | **byte-exact on the disc** |
| [`text/sub_450D10.c`](text/sub_450D10.c) | a routine with one test | `0x450D10` | - | 84 | **byte-exact on the disc** |
| [`text/sub_4557C0.c`](text/sub_4557C0.c) | an accessor with one test | `0x4557C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_45DE90.c`](text/sub_45DE90.c) | an accessor with one test | `0x45DE90` | - | 36 | **byte-exact on the disc** |
| [`text/sub_45DEB8.c`](text/sub_45DEB8.c) | an accessor with one test | `0x45DEB8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_45DF68.c`](text/sub_45DF68.c) | an accessor with one test | `0x45DF68` | - | 32 | **byte-exact on the disc** |
| [`text/sub_460750.c`](text/sub_460750.c) | a setter with one test | `0x460750` | - | 20 | **byte-exact on the disc** |
| [`text/sub_462E10.c`](text/sub_462E10.c) | a setter with one test | `0x462E10` | - | 32 | **byte-exact on the disc** |
| [`text/sub_462E30.c`](text/sub_462E30.c) | a setter with one test | `0x462E30` | - | 32 | **byte-exact on the disc** |
| [`text/sub_462EA8.c`](text/sub_462EA8.c) | a setter with one test | `0x462EA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_462EE0.c`](text/sub_462EE0.c) | an accessor with one test | `0x462EE0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_465CC0.c`](text/sub_465CC0.c) | an accessor with one test | `0x465CC0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_465CE0.c`](text/sub_465CE0.c) | an accessor with one test | `0x465CE0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_4666A8.c`](text/sub_4666A8.c) | an accessor with one test | `0x4666A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_466FD8.c`](text/sub_466FD8.c) | a setter with one test | `0x466FD8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_46A4C0.c`](text/sub_46A4C0.c) | an accessor with one test | `0x46A4C0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_475DF0.c`](text/sub_475DF0.c) | a routine with one test | `0x475DF0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_48B4A8.c`](text/sub_48B4A8.c) | an accessor with one test | `0x48B4A8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_4901A0.c`](text/sub_4901A0.c) | a setter with one test | `0x4901A0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_493E60.c`](text/sub_493E60.c) | a routine with one test | `0x493E60` | - | 104 | **byte-exact on the disc** |
| [`text/sub_494100.c`](text/sub_494100.c) | a routine with one test | `0x494100` | - | 88 | **byte-exact on the disc** |
| [`text/sub_494158.c`](text/sub_494158.c) | a routine with one test | `0x494158` | - | 88 | **byte-exact on the disc** |
| [`text/sub_494208.c`](text/sub_494208.c) | a routine with one test | `0x494208` | - | 88 | **byte-exact on the disc** |
| [`text/sub_494260.c`](text/sub_494260.c) | a routine with one test | `0x494260` | - | 68 | **byte-exact on the disc** |
| [`text/sub_495120.c`](text/sub_495120.c) | an accessor with one test | `0x495120` | - | 36 | **byte-exact on the disc** |
| [`text/sub_495148.c`](text/sub_495148.c) | an accessor with one test | `0x495148` | - | 48 | **byte-exact on the disc** |
| [`text/sub_4A78A8.c`](text/sub_4A78A8.c) | a setter with one test | `0x4A78A8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_4EEB48.c`](text/sub_4EEB48.c) | a setter with two tests | `0x4EEB48` | - | 152 | **byte-exact on the disc** |
| [`text/sub_4EEC10.c`](text/sub_4EEC10.c) | a setter with two tests | `0x4EEC10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4EECC8.c`](text/sub_4EECC8.c) | a setter with one test | `0x4EECC8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_4EED30.c`](text/sub_4EED30.c) | a setter with one test | `0x4EED30` | - | 64 | **byte-exact on the disc** |
| [`text/sub_511398.c`](text/sub_511398.c) | a routine with one test | `0x511398` | - | 160 | **byte-exact on the disc** |
| [`text/sub_51E180.c`](text/sub_51E180.c) | an accessor with one test | `0x51E180` | - | 48 | **byte-exact on the disc** |
| [`text/sub_51F5E8.c`](text/sub_51F5E8.c) | a setter with one test | `0x51F5E8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5352F8.c`](text/sub_5352F8.c) | an accessor with one test | `0x5352F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_554000.c`](text/sub_554000.c) | an accessor with one test | `0x554000` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5ADCE8.c`](text/sub_5ADCE8.c) | an accessor with one test | `0x5ADCE8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5B4938.c`](text/sub_5B4938.c) | an accessor with one test | `0x5B4938` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5B6160.c`](text/sub_5B6160.c) | a routine with one test | `0x5B6160` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B6BF8.c`](text/sub_5B6BF8.c) | a routine with one test | `0x5B6BF8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BF000.c`](text/sub_5BF000.c) | an accessor with one test | `0x5BF000` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BFE60.c`](text/sub_5BFE60.c) | an accessor with one test | `0x5BFE60` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5C3A28.c`](text/sub_5C3A28.c) | an accessor with one test | `0x5C3A28` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5CE018.c`](text/sub_5CE018.c) | a setter with one test | `0x5CE018` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5CE050.c`](text/sub_5CE050.c) | an accessor with one test | `0x5CE050` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5CE4A0.c`](text/sub_5CE4A0.c) | a routine with one test | `0x5CE4A0` | - | 136 | **byte-exact on the disc** |
| [`text/sub_5D1510.c`](text/sub_5D1510.c) | a setter with one test | `0x5D1510` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5D1560.c`](text/sub_5D1560.c) | an accessor with one test | `0x5D1560` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5D34C8.c`](text/sub_5D34C8.c) | a setter with one test | `0x5D34C8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5E6558.c`](text/sub_5E6558.c) | a routine with one test | `0x5E6558` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5F57D8.c`](text/sub_5F57D8.c) | a setter with one test | `0x5F57D8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5F8CB8.c`](text/sub_5F8CB8.c) | a routine with one test | `0x5F8CB8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5FA680.c`](text/sub_5FA680.c) | an accessor with one test | `0x5FA680` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5FA7E8.c`](text/sub_5FA7E8.c) | an accessor with one test | `0x5FA7E8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5FA968.c`](text/sub_5FA968.c) | a routine with one test | `0x5FA968` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5FA9D0.c`](text/sub_5FA9D0.c) | a routine with one test | `0x5FA9D0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_61B968.c`](text/sub_61B968.c) | a routine with one test | `0x61B968` | - | 64 | **byte-exact on the disc** |
| [`text/sub_61B9A8.c`](text/sub_61B9A8.c) | a routine with one test | `0x61B9A8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_61C5D0.c`](text/sub_61C5D0.c) | an accessor with one test | `0x61C5D0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_61C688.c`](text/sub_61C688.c) | an accessor with one test | `0x61C688` | - | 28 | **byte-exact on the disc** |
| [`text/sub_627628.c`](text/sub_627628.c) | a setter with one test | `0x627628` | - | 24 | **byte-exact on the disc** |
| [`text/sub_62C208.c`](text/sub_62C208.c) | a routine with one test | `0x62C208` | - | 96 | **byte-exact on the disc** |
| [`text/sub_6336F8.c`](text/sub_6336F8.c) | an accessor with one test | `0x6336F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_633720.c`](text/sub_633720.c) | an accessor with one test | `0x633720` | - | 36 | **byte-exact on the disc** |
| [`text/sub_639520.c`](text/sub_639520.c) | an accessor with one test | `0x639520` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63B9F8.c`](text/sub_63B9F8.c) | an accessor with one test | `0x63B9F8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_63BA18.c`](text/sub_63BA18.c) | an accessor with one test | `0x63BA18` | - | 32 | **byte-exact on the disc** |
| [`text/sub_63C150.c`](text/sub_63C150.c) | an accessor with one test | `0x63C150` | - | 28 | **byte-exact on the disc** |
| [`text/sub_63DC18.c`](text/sub_63DC18.c) | a routine with one test | `0x63DC18` | - | 52 | **byte-exact on the disc** |
| [`text/sub_63DC50.c`](text/sub_63DC50.c) | a routine with two tests | `0x63DC50` | - | 108 | **byte-exact on the disc** |
| [`text/sub_6411A0.c`](text/sub_6411A0.c) | a routine with one test | `0x6411A0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_641958.c`](text/sub_641958.c) | a setter with one test | `0x641958` | - | 64 | **byte-exact on the disc** |
| [`text/sub_643650.c`](text/sub_643650.c) | an accessor with one test | `0x643650` | - | 36 | **byte-exact on the disc** |
| [`text/sub_643BF0.c`](text/sub_643BF0.c) | an accessor with one test | `0x643BF0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_643DB8.c`](text/sub_643DB8.c) | an accessor with one test | `0x643DB8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_649918.c`](text/sub_649918.c) | an accessor with one test | `0x649918` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6499F0.c`](text/sub_6499F0.c) | a routine with one test | `0x6499F0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_661E90.c`](text/sub_661E90.c) | a setter with one test | `0x661E90` | - | 28 | **byte-exact on the disc** |
| [`text/sub_661EB0.c`](text/sub_661EB0.c) | a setter with one test | `0x661EB0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_662C28.c`](text/sub_662C28.c) | an accessor with one test | `0x662C28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_662D70.c`](text/sub_662D70.c) | a routine with one test | `0x662D70` | - | 96 | **byte-exact on the disc** |
| [`text/sub_662DD0.c`](text/sub_662DD0.c) | an accessor with one test | `0x662DD0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_662E10.c`](text/sub_662E10.c) | an accessor with one test | `0x662E10` | - | 40 | **byte-exact on the disc** |
| [`text/sub_666DA8.c`](text/sub_666DA8.c) | a routine with one test | `0x666DA8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_66B930.c`](text/sub_66B930.c) | a setter with one test | `0x66B930` | - | 40 | **byte-exact on the disc** |
| [`text/sub_66BD98.c`](text/sub_66BD98.c) | a routine with one test | `0x66BD98` | - | 236 | **byte-exact on the disc** |
| [`text/sub_66C050.c`](text/sub_66C050.c) | a routine with two tests | `0x66C050` | - | 232 | **byte-exact on the disc** |
| [`text/sub_66F440.c`](text/sub_66F440.c) | a routine with one test | `0x66F440` | - | 120 | **byte-exact on the disc** |
| [`text/sub_692238.c`](text/sub_692238.c) | a routine with one test | `0x692238` | - | 88 | **byte-exact on the disc** |
| [`text/sub_692D88.c`](text/sub_692D88.c) | a routine with one test | `0x692D88` | - | 116 | **byte-exact on the disc** |
| [`text/sub_693F58.c`](text/sub_693F58.c) | a routine with one test | `0x693F58` | - | 112 | **byte-exact on the disc** |
| [`text/sub_693FC8.c`](text/sub_693FC8.c) | a routine with one test | `0x693FC8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_694040.c`](text/sub_694040.c) | a routine with one test | `0x694040` | - | 120 | **byte-exact on the disc** |
| [`text/sub_694480.c`](text/sub_694480.c) | an accessor with one test | `0x694480` | - | 32 | **byte-exact on the disc** |
| [`text/sub_699D30.c`](text/sub_699D30.c) | an accessor with one test | `0x699D30` | - | 32 | **byte-exact on the disc** |
| [`text/sub_69F868.c`](text/sub_69F868.c) | a setter with two tests | `0x69F868` | - | 80 | **byte-exact on the disc** |
| [`text/sub_69F8B8.c`](text/sub_69F8B8.c) | a setter with two tests | `0x69F8B8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6A0748.c`](text/sub_6A0748.c) | an accessor with one test | `0x6A0748` | - | 32 | **byte-exact on the disc** |
| [`text/sub_6A77C0.c`](text/sub_6A77C0.c) | a routine with one test | `0x6A77C0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_6AB5B8.c`](text/sub_6AB5B8.c) | a setter with one test | `0x6AB5B8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_6B57B8.c`](text/sub_6B57B8.c) | an accessor with one test | `0x6B57B8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_7E7D28.c`](text/sub_7E7D28.c) | a setter with one test | `0x7E7D28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7EE160.c`](text/sub_7EE160.c) | a setter with one test | `0x7EE160` | - | 24 | **byte-exact on the disc** |
| [`text/sub_7EFCD0.c`](text/sub_7EFCD0.c) | an accessor with one test | `0x7EFCD0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7EFCF8.c`](text/sub_7EFCF8.c) | an accessor with one test | `0x7EFCF8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7EFD20.c`](text/sub_7EFD20.c) | an accessor with one test | `0x7EFD20` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7EFD48.c`](text/sub_7EFD48.c) | a setter with one test | `0x7EFD48` | - | 28 | **byte-exact on the disc** |
| [`text/sub_7F1090.c`](text/sub_7F1090.c) | a routine with one test | `0x7F1090` | - | 72 | **byte-exact on the disc** |
| [`text/sub_820290.c`](text/sub_820290.c) | an accessor with one test | `0x820290` | - | 24 | **byte-exact on the disc** |
| [`text/sub_8312B0.c`](text/sub_8312B0.c) | a routine with one test | `0x8312B0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_831578.c`](text/sub_831578.c) | a routine with one test | `0x831578` | - | 52 | **byte-exact on the disc** |
| [`text/sub_838678.c`](text/sub_838678.c) | a routine with one test | `0x838678` | - | 80 | **byte-exact on the disc** |
| [`text/sub_1D858.c`](text/sub_1D858.c) | a routine with three tests | `0x1D858` | - | 160 | **byte-exact on the disc** |
| [`text/sub_25A20.c`](text/sub_25A20.c) | a routine with two tests | `0x25A20` | - | 88 | **byte-exact on the disc** |
| [`text/sub_4E3A8.c`](text/sub_4E3A8.c) | a routine with one test | `0x4E3A8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1B4D60.c`](text/sub_1B4D60.c) | a routine with four tests | `0x1B4D60` | - | 136 | **byte-exact on the disc** |
| [`text/sub_1D75A8.c`](text/sub_1D75A8.c) | a routine with two tests | `0x1D75A8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_1E2890.c`](text/sub_1E2890.c) | a routine with four tests | `0x1E2890` | - | 256 | **byte-exact on the disc** |
| [`text/sub_20BA90.c`](text/sub_20BA90.c) | a routine with two tests | `0x20BA90` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2255D8.c`](text/sub_2255D8.c) | a routine with two tests | `0x2255D8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_235538.c`](text/sub_235538.c) | a routine with five tests | `0x235538` | - | 192 | **byte-exact on the disc** |
| [`text/sub_243FD8.c`](text/sub_243FD8.c) | a routine with two tests | `0x243FD8` | - | 128 | **byte-exact on the disc** |
| [`text/sub_26CFC0.c`](text/sub_26CFC0.c) | a routine with two tests | `0x26CFC0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_277380.c`](text/sub_277380.c) | an accessor with two tests | `0x277380` | - | 64 | **byte-exact on the disc** |
| [`text/sub_27B218.c`](text/sub_27B218.c) | an accessor with two tests | `0x27B218` | - | 64 | **byte-exact on the disc** |
| [`text/sub_27BF68.c`](text/sub_27BF68.c) | a routine with two tests | `0x27BF68` | - | 88 | **byte-exact on the disc** |
| [`text/sub_3943E0.c`](text/sub_3943E0.c) | a routine with three tests | `0x3943E0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_39B700.c`](text/sub_39B700.c) | an accessor with two tests | `0x39B700` | - | 64 | **byte-exact on the disc** |
| [`text/sub_4442C8.c`](text/sub_4442C8.c) | a routine with two tests | `0x4442C8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_5A6C38.c`](text/sub_5A6C38.c) | a routine with five tests | `0x5A6C38` | - | 184 | **byte-exact on the disc** |
| [`text/sub_5C6158.c`](text/sub_5C6158.c) | an accessor with two tests | `0x5C6158` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5CE070.c`](text/sub_5CE070.c) | a setter with two tests | `0x5CE070` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5CE0F8.c`](text/sub_5CE0F8.c) | a setter with two tests | `0x5CE0F8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5CE180.c`](text/sub_5CE180.c) | a setter with two tests | `0x5CE180` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5EF198.c`](text/sub_5EF198.c) | an accessor with two tests | `0x5EF198` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5F6908.c`](text/sub_5F6908.c) | an accessor with two tests | `0x5F6908` | - | 80 | **byte-exact on the disc** |
| [`text/sub_63C4E0.c`](text/sub_63C4E0.c) | a routine with two tests | `0x63C4E0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_6498B0.c`](text/sub_6498B0.c) | an accessor with four tests | `0x6498B0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_657E98.c`](text/sub_657E98.c) | an accessor with two tests | `0x657E98` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6991D8.c`](text/sub_6991D8.c) | a routine with two tests | `0x6991D8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_699E28.c`](text/sub_699E28.c) | an accessor with two tests | `0x699E28` | - | 80 | **byte-exact on the disc** |
| [`text/sub_69BA80.c`](text/sub_69BA80.c) | an accessor with two tests | `0x69BA80` | - | 56 | **byte-exact on the disc** |
| [`text/sub_7F0A78.c`](text/sub_7F0A78.c) | a routine with two tests | `0x7F0A78` | - | 104 | **byte-exact on the disc** |
| [`text/sub_81DFC8.c`](text/sub_81DFC8.c) | a setter with two tests | `0x81DFC8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_683F0.c`](text/sub_683F0.c) | an accessor with a loop and one test | `0x683F0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_CA6E0.c`](text/sub_CA6E0.c) | a routine with a loop | `0xCA6E0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_179858.c`](text/sub_179858.c) | a setter with a loop | `0x179858` | - | 40 | **byte-exact on the disc** |
| [`text/sub_19C2A8.c`](text/sub_19C2A8.c) | a setter with a loop | `0x19C2A8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_236230.c`](text/sub_236230.c) | an accessor with a loop and two tests | `0x236230` | - | 80 | **byte-exact on the disc** |
| [`text/sub_35D450.c`](text/sub_35D450.c) | an accessor with a loop | `0x35D450` | - | 48 | **byte-exact on the disc** |
| [`text/sub_35DDD8.c`](text/sub_35DDD8.c) | an accessor with a loop | `0x35DDD8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3AA9B8.c`](text/sub_3AA9B8.c) | a setter with a loop and two tests | `0x3AA9B8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5B17B0.c`](text/sub_5B17B0.c) | a setter with a loop and two tests | `0x5B17B0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5D54E8.c`](text/sub_5D54E8.c) | a setter with a loop | `0x5D54E8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5FD2E0.c`](text/sub_5FD2E0.c) | a routine with a loop and one test | `0x5FD2E0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_6403E0.c`](text/sub_6403E0.c) | a leaf with a loop and one test | `0x6403E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_69C228.c`](text/sub_69C228.c) | a setter with a loop and one test | `0x69C228` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6A0A90.c`](text/sub_6A0A90.c) | an accessor with a loop | `0x6A0A90` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7E7048.c`](text/sub_7E7048.c) | an accessor with a loop and one test | `0x7E7048` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7E70E8.c`](text/sub_7E70E8.c) | an accessor with a loop and one test | `0x7E70E8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_815D40.c`](text/sub_815D40.c) | an accessor with a loop and one test | `0x815D40` | - | 64 | **byte-exact on the disc** |
| [`text/sub_81FAD0.c`](text/sub_81FAD0.c) | a setter with a loop | `0x81FAD0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_81FBC0.c`](text/sub_81FBC0.c) | a setter with a loop | `0x81FBC0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_821380.c`](text/sub_821380.c) | a routine with a loop | `0x821380` | - | 128 | **byte-exact on the disc** |
| [`text/unit_105BD0.c`](text/unit_105BD0.c) | the construction of a file's static objects | `0x105BD0`, `0x105C28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_106C90.c`](text/unit_106C90.c) | the construction of a file's static objects | `0x106C90`, `0x106CE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_10D9D8.c`](text/unit_10D9D8.c) | the construction of a file's static objects | `0x10D9D8`, `0x10DA30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_126680.c`](text/unit_126680.c) | the construction of a file's static objects | `0x126680`, `0x1266D8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_129298.c`](text/unit_129298.c) | the construction of a file's static objects | `0x129298`, `0x1292F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_12ED60.c`](text/unit_12ED60.c) | the construction of a file's static objects | `0x12ED60`, `0x12EDB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_135400.c`](text/unit_135400.c) | the construction of a file's static objects | `0x135400`, `0x135458` | - | 104 | **byte-exact on the disc** |
| [`text/unit_13AAF0.c`](text/unit_13AAF0.c) | the construction of a file's static objects | `0x13AAF0`, `0x13AB48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_13CC68.c`](text/unit_13CC68.c) | the construction of a file's static objects | `0x13CC68`, `0x13CCC0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_13F810.c`](text/unit_13F810.c) | the construction of a file's static objects | `0x13F810`, `0x13F868` | - | 104 | **byte-exact on the disc** |
| [`text/unit_144CB0.c`](text/unit_144CB0.c) | the construction of a file's static objects | `0x144CB0`, `0x144D08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_14C430.c`](text/unit_14C430.c) | the construction of a file's static objects | `0x14C430`, `0x14C488` | - | 104 | **byte-exact on the disc** |
| [`text/unit_14E788.c`](text/unit_14E788.c) | the construction of a file's static objects | `0x14E788`, `0x14E7E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1617B8.c`](text/unit_1617B8.c) | the construction of a file's static objects | `0x1617B8`, `0x161810` | - | 104 | **byte-exact on the disc** |
| [`text/unit_174A08.c`](text/unit_174A08.c) | the construction of a file's static objects | `0x174A08`, `0x174A60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1870D0.c`](text/unit_1870D0.c) | the construction of a file's static objects | `0x1870D0`, `0x187128` | - | 104 | **byte-exact on the disc** |
| [`text/unit_19C2D0.c`](text/unit_19C2D0.c) | the construction of a file's static objects | `0x19C2D0`, `0x19C328` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1A238.c`](text/unit_1A238.c) | the construction of a file's static objects | `0x1A238`, `0x1A290` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1A460.c`](text/unit_1A460.c) | the construction of a file's static objects | `0x1A460`, `0x1A4B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1AAC0.c`](text/unit_1AAC0.c) | the construction of a file's static objects | `0x1AAC0`, `0x1AB18` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1ADD0.c`](text/unit_1ADD0.c) | the construction of a file's static objects | `0x1ADD0`, `0x1AE28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1ADFA0.c`](text/unit_1ADFA0.c) | the construction of a file's static objects | `0x1ADFA0`, `0x1ADFF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1B2840.c`](text/unit_1B2840.c) | the construction of a file's static objects | `0x1B2840`, `0x1B2898` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1B3AE0.c`](text/unit_1B3AE0.c) | two functions of one source file | `0x1B3AE0`, `0x1B3B10` | - | 116 | **byte-exact on the disc** |
| [`text/unit_1B8E90.c`](text/unit_1B8E90.c) | the construction of a file's static objects | `0x1B8E90`, `0x1B8EE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1C188.c`](text/unit_1C188.c) | the construction of a file's static objects | `0x1C188`, `0x1C1E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1C560.c`](text/unit_1C560.c) | the construction of a file's static objects | `0x1C560`, `0x1C5B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1C820.c`](text/unit_1C820.c) | the construction of a file's static objects | `0x1C820`, `0x1C878` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1CD498.c`](text/unit_1CD498.c) | the construction of a file's static objects | `0x1CD498`, `0x1CD4F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1D7F0.c`](text/unit_1D7F0.c) | the construction of a file's static objects | `0x1D7F0`, `0x1D848` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1D8CE0.c`](text/unit_1D8CE0.c) | the construction of a file's static objects | `0x1D8CE0`, `0x1D8D38` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1D9270.c`](text/unit_1D9270.c) | the construction of a file's static objects | `0x1D9270`, `0x1D92C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1DA4B8.c`](text/unit_1DA4B8.c) | the construction of a file's static objects | `0x1DA4B8`, `0x1DA510` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1DBC8.c`](text/unit_1DBC8.c) | the construction of a file's static objects | `0x1DBC8`, `0x1DC20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1DCAD8.c`](text/unit_1DCAD8.c) | the construction of a file's static objects | `0x1DCAD8`, `0x1DCB30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1DD1B8.c`](text/unit_1DD1B8.c) | the construction of a file's static objects | `0x1DD1B8`, `0x1DD210` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E0D80.c`](text/unit_1E0D80.c) | the construction of a file's static objects | `0x1E0D80`, `0x1E0DD8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E1048.c`](text/unit_1E1048.c) | the construction of a file's static objects | `0x1E1048`, `0x1E10A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E1370.c`](text/unit_1E1370.c) | the construction of a file's static objects | `0x1E1370`, `0x1E13C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E23D0.c`](text/unit_1E23D0.c) | the construction of a file's static objects | `0x1E23D0`, `0x1E2428` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E85F8.c`](text/unit_1E85F8.c) | the construction of a file's static objects | `0x1E85F8`, `0x1E8650` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1EA440.c`](text/unit_1EA440.c) | the construction of a file's static objects | `0x1EA440`, `0x1EA498` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1EF478.c`](text/unit_1EF478.c) | the construction of a file's static objects | `0x1EF478`, `0x1EF4D0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1EF648.c`](text/unit_1EF648.c) | the construction of a file's static objects | `0x1EF648`, `0x1EF6A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F0140.c`](text/unit_1F0140.c) | the construction of a file's static objects | `0x1F0140`, `0x1F0198` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F0E08.c`](text/unit_1F0E08.c) | the construction of a file's static objects | `0x1F0E08`, `0x1F0E60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F12C8.c`](text/unit_1F12C8.c) | the construction of a file's static objects | `0x1F12C8`, `0x1F1320` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F5508.c`](text/unit_1F5508.c) | the construction of a file's static objects | `0x1F5508`, `0x1F5560` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F6EC8.c`](text/unit_1F6EC8.c) | the construction of a file's static objects | `0x1F6EC8`, `0x1F6F20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F7BF8.c`](text/unit_1F7BF8.c) | the construction of a file's static objects | `0x1F7BF8`, `0x1F7C50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F8428.c`](text/unit_1F8428.c) | the construction of a file's static objects | `0x1F8428`, `0x1F8480` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F9578.c`](text/unit_1F9578.c) | the construction of a file's static objects | `0x1F9578`, `0x1F95D0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F98E0.c`](text/unit_1F98E0.c) | the construction of a file's static objects | `0x1F98E0`, `0x1F9938` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F9C78.c`](text/unit_1F9C78.c) | the construction of a file's static objects | `0x1F9C78`, `0x1F9CD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1F9FC0.c`](text/unit_1F9FC0.c) | the construction of a file's static objects | `0x1F9FC0`, `0x1FA018` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FA3E0.c`](text/unit_1FA3E0.c) | the construction of a file's static objects | `0x1FA3E0`, `0x1FA438` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FAB18.c`](text/unit_1FAB18.c) | the construction of a file's static objects | `0x1FAB18`, `0x1FAB70` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FCEA8.c`](text/unit_1FCEA8.c) | the construction of a file's static objects | `0x1FCEA8`, `0x1FCF00` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FD530.c`](text/unit_1FD530.c) | the construction of a file's static objects | `0x1FD530`, `0x1FD588` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FDB70.c`](text/unit_1FDB70.c) | the construction of a file's static objects | `0x1FDB70`, `0x1FDBC8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FDF08.c`](text/unit_1FDF08.c) | the construction of a file's static objects | `0x1FDF08`, `0x1FDF60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FE140.c`](text/unit_1FE140.c) | the construction of a file's static objects | `0x1FE140`, `0x1FE198` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FE530.c`](text/unit_1FE530.c) | the construction of a file's static objects | `0x1FE530`, `0x1FE588` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FE9E8.c`](text/unit_1FE9E8.c) | the construction of a file's static objects | `0x1FE9E8`, `0x1FEA40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1FFA78.c`](text/unit_1FFA78.c) | the construction of a file's static objects | `0x1FFA78`, `0x1FFAD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2000C0.c`](text/unit_2000C0.c) | the construction of a file's static objects | `0x2000C0`, `0x200118` | - | 104 | **byte-exact on the disc** |
| [`text/unit_201AD8.c`](text/unit_201AD8.c) | the construction of a file's static objects | `0x201AD8`, `0x201B30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2025C0.c`](text/unit_2025C0.c) | the construction of a file's static objects | `0x2025C0`, `0x202618` | - | 104 | **byte-exact on the disc** |
| [`text/unit_202F60.c`](text/unit_202F60.c) | the construction of a file's static objects | `0x202F60`, `0x202FB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_203608.c`](text/unit_203608.c) | the construction of a file's static objects | `0x203608`, `0x203660` | - | 104 | **byte-exact on the disc** |
| [`text/unit_204500.c`](text/unit_204500.c) | the construction of a file's static objects | `0x204500`, `0x204558` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2047A8.c`](text/unit_2047A8.c) | the construction of a file's static objects | `0x2047A8`, `0x204800` | - | 104 | **byte-exact on the disc** |
| [`text/unit_205F78.c`](text/unit_205F78.c) | the construction of a file's static objects | `0x205F78`, `0x205FD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_206620.c`](text/unit_206620.c) | the construction of a file's static objects | `0x206620`, `0x206678` | - | 104 | **byte-exact on the disc** |
| [`text/unit_207120.c`](text/unit_207120.c) | the construction of a file's static objects | `0x207120`, `0x207178` | - | 104 | **byte-exact on the disc** |
| [`text/unit_208608.c`](text/unit_208608.c) | the construction of a file's static objects | `0x208608`, `0x208660` | - | 104 | **byte-exact on the disc** |
| [`text/unit_208988.c`](text/unit_208988.c) | the construction of a file's static objects | `0x208988`, `0x2089E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_208EE8.c`](text/unit_208EE8.c) | the construction of a file's static objects | `0x208EE8`, `0x208F40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_209448.c`](text/unit_209448.c) | the construction of a file's static objects | `0x209448`, `0x2094A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_209A08.c`](text/unit_209A08.c) | the construction of a file's static objects | `0x209A08`, `0x209A60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_209E10.c`](text/unit_209E10.c) | the construction of a file's static objects | `0x209E10`, `0x209E68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20A300.c`](text/unit_20A300.c) | the construction of a file's static objects | `0x20A300`, `0x20A358` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20A3C0.c`](text/unit_20A3C0.c) | the construction of a file's static objects | `0x20A3C0`, `0x20A418` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20A9E8.c`](text/unit_20A9E8.c) | the construction of a file's static objects | `0x20A9E8`, `0x20AA40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20B080.c`](text/unit_20B080.c) | the construction of a file's static objects | `0x20B080`, `0x20B0D8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20B560.c`](text/unit_20B560.c) | the construction of a file's static objects | `0x20B560`, `0x20B5B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20BA28.c`](text/unit_20BA28.c) | the construction of a file's static objects | `0x20BA28`, `0x20BA80` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20BDD0.c`](text/unit_20BDD0.c) | the construction of a file's static objects | `0x20BDD0`, `0x20BE28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20C5F0.c`](text/unit_20C5F0.c) | the construction of a file's static objects | `0x20C5F0`, `0x20C648` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20C990.c`](text/unit_20C990.c) | the construction of a file's static objects | `0x20C990`, `0x20C9E8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20CF68.c`](text/unit_20CF68.c) | the construction of a file's static objects | `0x20CF68`, `0x20CFC0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20D710.c`](text/unit_20D710.c) | the construction of a file's static objects | `0x20D710`, `0x20D768` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20DE48.c`](text/unit_20DE48.c) | the construction of a file's static objects | `0x20DE48`, `0x20DEA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20E070.c`](text/unit_20E070.c) | the construction of a file's static objects | `0x20E070`, `0x20E0C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20F030.c`](text/unit_20F030.c) | the construction of a file's static objects | `0x20F030`, `0x20F088` | - | 104 | **byte-exact on the disc** |
| [`text/unit_20FD28.c`](text/unit_20FD28.c) | the construction of a file's static objects | `0x20FD28`, `0x20FD80` | - | 104 | **byte-exact on the disc** |
| [`text/unit_212A88.c`](text/unit_212A88.c) | the construction of a file's static objects | `0x212A88`, `0x212AE0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_218810.c`](text/unit_218810.c) | the construction of a file's static objects | `0x218810`, `0x218868` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2199E0.c`](text/unit_2199E0.c) | the construction of a file's static objects | `0x2199E0`, `0x219A38` | - | 104 | **byte-exact on the disc** |
| [`text/unit_219CB8.c`](text/unit_219CB8.c) | the construction of a file's static objects | `0x219CB8`, `0x219D10` | - | 104 | **byte-exact on the disc** |
| [`text/unit_21A200.c`](text/unit_21A200.c) | the construction of a file's static objects | `0x21A200`, `0x21A258` | - | 104 | **byte-exact on the disc** |
| [`text/unit_21B0C0.c`](text/unit_21B0C0.c) | the construction of a file's static objects | `0x21B0C0`, `0x21B118` | - | 104 | **byte-exact on the disc** |
| [`text/unit_21EB98.c`](text/unit_21EB98.c) | the construction of a file's static objects | `0x21EB98`, `0x21EBF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_220010.c`](text/unit_220010.c) | the construction of a file's static objects | `0x220010`, `0x220068` | - | 104 | **byte-exact on the disc** |
| [`text/unit_220398.c`](text/unit_220398.c) | the construction of a file's static objects | `0x220398`, `0x2203F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_220B10.c`](text/unit_220B10.c) | the construction of a file's static objects | `0x220B10`, `0x220B68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_222D40.c`](text/unit_222D40.c) | the construction of a file's static objects | `0x222D40`, `0x222D98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_223000.c`](text/unit_223000.c) | the construction of a file's static objects | `0x223000`, `0x223058` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2253B8.c`](text/unit_2253B8.c) | the construction of a file's static objects | `0x2253B8`, `0x225410` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22678.c`](text/unit_22678.c) | the construction of a file's static objects | `0x22678`, `0x226D0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_226AB0.c`](text/unit_226AB0.c) | the construction of a file's static objects | `0x226AB0`, `0x226B08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2276D0.c`](text/unit_2276D0.c) | the construction of a file's static objects | `0x2276D0`, `0x227728` | - | 104 | **byte-exact on the disc** |
| [`text/unit_228A48.c`](text/unit_228A48.c) | the construction of a file's static objects | `0x228A48`, `0x228AA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_229E10.c`](text/unit_229E10.c) | the construction of a file's static objects | `0x229E10`, `0x229E68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22A1C8.c`](text/unit_22A1C8.c) | the construction of a file's static objects | `0x22A1C8`, `0x22A220` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22A410.c`](text/unit_22A410.c) | the construction of a file's static objects | `0x22A410`, `0x22A468` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22A8D0.c`](text/unit_22A8D0.c) | the construction of a file's static objects | `0x22A8D0`, `0x22A928` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22B2C0.c`](text/unit_22B2C0.c) | the construction of a file's static objects | `0x22B2C0`, `0x22B318` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22B9C0.c`](text/unit_22B9C0.c) | the construction of a file's static objects | `0x22B9C0`, `0x22BA18` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22C2F0.c`](text/unit_22C2F0.c) | the construction of a file's static objects | `0x22C2F0`, `0x22C348` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22C7A8.c`](text/unit_22C7A8.c) | the construction of a file's static objects | `0x22C7A8`, `0x22C800` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22C990.c`](text/unit_22C990.c) | the construction of a file's static objects | `0x22C990`, `0x22C9E8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22CB78.c`](text/unit_22CB78.c) | the construction of a file's static objects | `0x22CB78`, `0x22CBD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22D068.c`](text/unit_22D068.c) | the construction of a file's static objects | `0x22D068`, `0x22D0C0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22D3D0.c`](text/unit_22D3D0.c) | the construction of a file's static objects | `0x22D3D0`, `0x22D428` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22D738.c`](text/unit_22D738.c) | the construction of a file's static objects | `0x22D738`, `0x22D790` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22E6A0.c`](text/unit_22E6A0.c) | the construction of a file's static objects | `0x22E6A0`, `0x22E6F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22E9B8.c`](text/unit_22E9B8.c) | the construction of a file's static objects | `0x22E9B8`, `0x22EA10` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22EF70.c`](text/unit_22EF70.c) | the construction of a file's static objects | `0x22EF70`, `0x22EFC8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22F2A8.c`](text/unit_22F2A8.c) | the construction of a file's static objects | `0x22F2A8`, `0x22F300` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22FB50.c`](text/unit_22FB50.c) | the construction of a file's static objects | `0x22FB50`, `0x22FBA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_22FD98.c`](text/unit_22FD98.c) | the construction of a file's static objects | `0x22FD98`, `0x22FDF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_230290.c`](text/unit_230290.c) | the construction of a file's static objects | `0x230290`, `0x2302E8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2304F0.c`](text/unit_2304F0.c) | the construction of a file's static objects | `0x2304F0`, `0x230548` | - | 104 | **byte-exact on the disc** |
| [`text/unit_231828.c`](text/unit_231828.c) | the construction of a file's static objects | `0x231828`, `0x231880` | - | 104 | **byte-exact on the disc** |
| [`text/unit_232290.c`](text/unit_232290.c) | the construction of a file's static objects | `0x232290`, `0x2322E8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2331E8.c`](text/unit_2331E8.c) | the construction of a file's static objects | `0x2331E8`, `0x233240` | - | 104 | **byte-exact on the disc** |
| [`text/unit_233EF8.c`](text/unit_233EF8.c) | the construction of a file's static objects | `0x233EF8`, `0x233F50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2346E0.c`](text/unit_2346E0.c) | the construction of a file's static objects | `0x2346E0`, `0x234738` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234818.c`](text/unit_234818.c) | the construction of a file's static objects | `0x234818`, `0x234870` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234948.c`](text/unit_234948.c) | the construction of a file's static objects | `0x234948`, `0x2349A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234A80.c`](text/unit_234A80.c) | the construction of a file's static objects | `0x234A80`, `0x234AD8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234BB8.c`](text/unit_234BB8.c) | the construction of a file's static objects | `0x234BB8`, `0x234C10` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234CF8.c`](text/unit_234CF8.c) | the construction of a file's static objects | `0x234CF8`, `0x234D50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_234DE0.c`](text/unit_234DE0.c) | the construction of a file's static objects | `0x234DE0`, `0x234E38` | - | 104 | **byte-exact on the disc** |
| [`text/unit_235160.c`](text/unit_235160.c) | the construction of a file's static objects | `0x235160`, `0x2351B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_235398.c`](text/unit_235398.c) | the construction of a file's static objects | `0x235398`, `0x2353F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2354D0.c`](text/unit_2354D0.c) | the construction of a file's static objects | `0x2354D0`, `0x235528` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2356B8.c`](text/unit_2356B8.c) | the construction of a file's static objects | `0x2356B8`, `0x235710` | - | 104 | **byte-exact on the disc** |
| [`text/unit_235A40.c`](text/unit_235A40.c) | the construction of a file's static objects | `0x235A40`, `0x235A98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_236298.c`](text/unit_236298.c) | the construction of a file's static objects | `0x236298`, `0x2362F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_238718.c`](text/unit_238718.c) | the construction of a file's static objects | `0x238718`, `0x238770` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2389D8.c`](text/unit_2389D8.c) | the construction of a file's static objects | `0x2389D8`, `0x238A30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2393E8.c`](text/unit_2393E8.c) | the construction of a file's static objects | `0x2393E8`, `0x239440` | - | 104 | **byte-exact on the disc** |
| [`text/unit_239618.c`](text/unit_239618.c) | the construction of a file's static objects | `0x239618`, `0x239670` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2398A8.c`](text/unit_2398A8.c) | the construction of a file's static objects | `0x2398A8`, `0x239900` | - | 104 | **byte-exact on the disc** |
| [`text/unit_239960.c`](text/unit_239960.c) | the construction of a file's static objects | `0x239960`, `0x2399B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23A210.c`](text/unit_23A210.c) | the construction of a file's static objects | `0x23A210`, `0x23A268` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23AD08.c`](text/unit_23AD08.c) | the construction of a file's static objects | `0x23AD08`, `0x23AD60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23B188.c`](text/unit_23B188.c) | the construction of a file's static objects | `0x23B188`, `0x23B1E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23B708.c`](text/unit_23B708.c) | the construction of a file's static objects | `0x23B708`, `0x23B760` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23BD90.c`](text/unit_23BD90.c) | the construction of a file's static objects | `0x23BD90`, `0x23BDE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23C180.c`](text/unit_23C180.c) | the construction of a file's static objects | `0x23C180`, `0x23C1D8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23C688.c`](text/unit_23C688.c) | the construction of a file's static objects | `0x23C688`, `0x23C6E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23CC40.c`](text/unit_23CC40.c) | the construction of a file's static objects | `0x23CC40`, `0x23CC98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23CE50.c`](text/unit_23CE50.c) | the construction of a file's static objects | `0x23CE50`, `0x23CEA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23D4D0.c`](text/unit_23D4D0.c) | the construction of a file's static objects | `0x23D4D0`, `0x23D528` | - | 104 | **byte-exact on the disc** |
| [`text/unit_23DDF8.c`](text/unit_23DDF8.c) | the construction of a file's static objects | `0x23DDF8`, `0x23DE50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_241520.c`](text/unit_241520.c) | the construction of a file's static objects | `0x241520`, `0x241578` | - | 104 | **byte-exact on the disc** |
| [`text/unit_242320.c`](text/unit_242320.c) | the construction of a file's static objects | `0x242320`, `0x242378` | - | 104 | **byte-exact on the disc** |
| [`text/unit_242930.c`](text/unit_242930.c) | the construction of a file's static objects | `0x242930`, `0x242988` | - | 104 | **byte-exact on the disc** |
| [`text/unit_242B70.c`](text/unit_242B70.c) | the construction of a file's static objects | `0x242B70`, `0x242BC8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2467D0.c`](text/unit_2467D0.c) | the construction of a file's static objects | `0x2467D0`, `0x246828` | - | 104 | **byte-exact on the disc** |
| [`text/unit_247DA8.c`](text/unit_247DA8.c) | the construction of a file's static objects | `0x247DA8`, `0x247E00` | - | 104 | **byte-exact on the disc** |
| [`text/unit_24CB60.c`](text/unit_24CB60.c) | the construction of a file's static objects | `0x24CB60`, `0x24CBB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_24DA20.c`](text/unit_24DA20.c) | the construction of a file's static objects | `0x24DA20`, `0x24DA78` | - | 104 | **byte-exact on the disc** |
| [`text/unit_24E838.c`](text/unit_24E838.c) | the construction of a file's static objects | `0x24E838`, `0x24E890` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2FD3E0.c`](text/unit_2FD3E0.c) | two functions of one source file | `0x2FD3E0`, `0x2FD410` | - | 116 | **byte-exact on the disc** |
| [`text/unit_36C80.c`](text/unit_36C80.c) | the construction of a file's static objects | `0x36C80`, `0x36CD8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A4D50.c`](text/unit_3A4D50.c) | two functions of one source file | `0x3A4D50`, `0x3A5098` | - | 168 | **byte-exact on the disc** |
| [`text/unit_3AC08.c`](text/unit_3AC08.c) | two functions of one source file | `0x3AC08`, `0x3AC38` | - | 116 | **byte-exact on the disc** |
| [`text/unit_57DE8.c`](text/unit_57DE8.c) | the construction of a file's static objects | `0x57DE8`, `0x57E40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_58310.c`](text/unit_58310.c) | the construction of a file's static objects | `0x58310`, `0x58368` | - | 104 | **byte-exact on the disc** |
| [`text/unit_59B30.c`](text/unit_59B30.c) | the construction of a file's static objects | `0x59B30`, `0x59B88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5AD60.c`](text/unit_5AD60.c) | the construction of a file's static objects | `0x5AD60`, `0x5ADB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5BBD0.c`](text/unit_5BBD0.c) | the construction of a file's static objects | `0x5BBD0`, `0x5BC28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5C1F8.c`](text/unit_5C1F8.c) | the construction of a file's static objects | `0x5C1F8`, `0x5C250` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5C9C0.c`](text/unit_5C9C0.c) | the construction of a file's static objects | `0x5C9C0`, `0x5CA18` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5E9D0.c`](text/unit_5E9D0.c) | the construction of a file's static objects | `0x5E9D0`, `0x5EA28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5EE60.c`](text/unit_5EE60.c) | the construction of a file's static objects | `0x5EE60`, `0x5EEB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5F098.c`](text/unit_5F098.c) | the construction of a file's static objects | `0x5F098`, `0x5F0F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5F2A0.c`](text/unit_5F2A0.c) | the construction of a file's static objects | `0x5F2A0`, `0x5F2F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5F3B0.c`](text/unit_5F3B0.c) | the construction of a file's static objects | `0x5F3B0`, `0x5F408` | - | 104 | **byte-exact on the disc** |
| [`text/unit_61AB0.c`](text/unit_61AB0.c) | the construction of a file's static objects | `0x61AB0`, `0x61B08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_62828.c`](text/unit_62828.c) | the construction of a file's static objects | `0x62828`, `0x62880` | - | 104 | **byte-exact on the disc** |
| [`text/unit_63088.c`](text/unit_63088.c) | the construction of a file's static objects | `0x63088`, `0x630E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_63780.c`](text/unit_63780.c) | the construction of a file's static objects | `0x63780`, `0x637D8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_64C40.c`](text/unit_64C40.c) | the construction of a file's static objects | `0x64C40`, `0x64C98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_65850.c`](text/unit_65850.c) | the construction of a file's static objects | `0x65850`, `0x658A8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_66670.c`](text/unit_66670.c) | the construction of a file's static objects | `0x66670`, `0x666C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_66D38.c`](text/unit_66D38.c) | the construction of a file's static objects | `0x66D38`, `0x66D90` | - | 104 | **byte-exact on the disc** |
| [`text/unit_67D60.c`](text/unit_67D60.c) | the construction of a file's static objects | `0x67D60`, `0x67DB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_68438.c`](text/unit_68438.c) | the construction of a file's static objects | `0x68438`, `0x68490` | - | 104 | **byte-exact on the disc** |
| [`text/unit_68E90.c`](text/unit_68E90.c) | the construction of a file's static objects | `0x68E90`, `0x68EE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_69268.c`](text/unit_69268.c) | the construction of a file's static objects | `0x69268`, `0x692C0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_69AD0.c`](text/unit_69AD0.c) | the construction of a file's static objects | `0x69AD0`, `0x69B28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6A278.c`](text/unit_6A278.c) | the construction of a file's static objects | `0x6A278`, `0x6A2D0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6A5D0.c`](text/unit_6A5D0.c) | the construction of a file's static objects | `0x6A5D0`, `0x6A628` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6AB30.c`](text/unit_6AB30.c) | the construction of a file's static objects | `0x6AB30`, `0x6AB88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6AFF8.c`](text/unit_6AFF8.c) | the construction of a file's static objects | `0x6AFF8`, `0x6B050` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6B960.c`](text/unit_6B960.c) | the construction of a file's static objects | `0x6B960`, `0x6B9B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6C228.c`](text/unit_6C228.c) | the construction of a file's static objects | `0x6C228`, `0x6C280` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6C588.c`](text/unit_6C588.c) | the construction of a file's static objects | `0x6C588`, `0x6C5E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6CDF0.c`](text/unit_6CDF0.c) | the construction of a file's static objects | `0x6CDF0`, `0x6CE48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6CEB0.c`](text/unit_6CEB0.c) | the construction of a file's static objects | `0x6CEB0`, `0x6CF08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6D818.c`](text/unit_6D818.c) | the construction of a file's static objects | `0x6D818`, `0x6D870` | - | 104 | **byte-exact on the disc** |
| [`text/unit_716D0.c`](text/unit_716D0.c) | the construction of a file's static objects | `0x716D0`, `0x71728` | - | 104 | **byte-exact on the disc** |
| [`text/unit_72230.c`](text/unit_72230.c) | the construction of a file's static objects | `0x72230`, `0x72288` | - | 104 | **byte-exact on the disc** |
| [`text/unit_72820.c`](text/unit_72820.c) | the construction of a file's static objects | `0x72820`, `0x72878` | - | 104 | **byte-exact on the disc** |
| [`text/unit_72918.c`](text/unit_72918.c) | the construction of a file's static objects | `0x72918`, `0x72970` | - | 104 | **byte-exact on the disc** |
| [`text/unit_72E98.c`](text/unit_72E98.c) | the construction of a file's static objects | `0x72E98`, `0x72EF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_73BA0.c`](text/unit_73BA0.c) | the construction of a file's static objects | `0x73BA0`, `0x73BF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_74208.c`](text/unit_74208.c) | the construction of a file's static objects | `0x74208`, `0x74260` | - | 104 | **byte-exact on the disc** |
| [`text/unit_76538.c`](text/unit_76538.c) | the construction of a file's static objects | `0x76538`, `0x76590` | - | 104 | **byte-exact on the disc** |
| [`text/unit_76EB0.c`](text/unit_76EB0.c) | the construction of a file's static objects | `0x76EB0`, `0x76F08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_77E08.c`](text/unit_77E08.c) | the construction of a file's static objects | `0x77E08`, `0x77E60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_780F0.c`](text/unit_780F0.c) | the construction of a file's static objects | `0x780F0`, `0x78148` | - | 104 | **byte-exact on the disc** |
| [`text/unit_78730.c`](text/unit_78730.c) | the construction of a file's static objects | `0x78730`, `0x78788` | - | 104 | **byte-exact on the disc** |
| [`text/unit_78A30.c`](text/unit_78A30.c) | the construction of a file's static objects | `0x78A30`, `0x78A88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_79058.c`](text/unit_79058.c) | the construction of a file's static objects | `0x79058`, `0x790B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_79658.c`](text/unit_79658.c) | the construction of a file's static objects | `0x79658`, `0x796B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_79C90.c`](text/unit_79C90.c) | the construction of a file's static objects | `0x79C90`, `0x79CE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_79E38.c`](text/unit_79E38.c) | the construction of a file's static objects | `0x79E38`, `0x79E90` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7A398.c`](text/unit_7A398.c) | the construction of a file's static objects | `0x7A398`, `0x7A3F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7A988.c`](text/unit_7A988.c) | the construction of a file's static objects | `0x7A988`, `0x7A9E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7C2D8.c`](text/unit_7C2D8.c) | the construction of a file's static objects | `0x7C2D8`, `0x7C330` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7E718.c`](text/unit_7E718.c) | the construction of a file's static objects | `0x7E718`, `0x7E770` | - | 104 | **byte-exact on the disc** |
| [`text/unit_BB9F0.c`](text/unit_BB9F0.c) | the construction of a file's static objects | `0xBB9F0`, `0xBBA48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_BBEA0.c`](text/unit_BBEA0.c) | the construction of a file's static objects | `0xBBEA0`, `0xBBEF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_BE0B0.c`](text/unit_BE0B0.c) | the construction of a file's static objects | `0xBE0B0`, `0xBE108` | - | 104 | **byte-exact on the disc** |
| [`text/unit_BE4C8.c`](text/unit_BE4C8.c) | the construction of a file's static objects | `0xBE4C8`, `0xBE520` | - | 104 | **byte-exact on the disc** |
| [`text/unit_C7858.c`](text/unit_C7858.c) | the construction of a file's static objects | `0xC7858`, `0xC78B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_C81A8.c`](text/unit_C81A8.c) | the construction of a file's static objects | `0xC81A8`, `0xC8200` | - | 104 | **byte-exact on the disc** |
| [`text/unit_DD6C8.c`](text/unit_DD6C8.c) | the construction of a file's static objects | `0xDD6C8`, `0xDD720` | - | 104 | **byte-exact on the disc** |
| [`text/sub_7C2D0.c`](text/sub_7C2D0.c) | an accessor | `0x7C2D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_18DBD0.c`](text/sub_18DBD0.c) | a leaf | `0x18DBD0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_244658.c`](text/sub_244658.c) | an accessor | `0x244658` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2448E0.c`](text/sub_2448E0.c) | an accessor | `0x2448E0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_247E10.c`](text/sub_247E10.c) | a wrapper | `0x247E10` | - | 48 | **byte-exact on the disc** |
| [`text/sub_247E40.c`](text/sub_247E40.c) | a wrapper | `0x247E40` | - | 52 | **byte-exact on the disc** |
| [`text/sub_24EAC8.c`](text/sub_24EAC8.c) | a routine of two calls | `0x24EAC8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_35E710.c`](text/sub_35E710.c) | a routine of two calls | `0x35E710` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5A1878.c`](text/sub_5A1878.c) | a setter | `0x5A1878` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5A1990.c`](text/sub_5A1990.c) | a setter | `0x5A1990` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5A19C0.c`](text/sub_5A19C0.c) | a setter | `0x5A19C0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_693740.c`](text/sub_693740.c) | a wrapper | `0x693740` | - | 72 | **byte-exact on the disc** |
| [`text/sub_693828.c`](text/sub_693828.c) | a wrapper | `0x693828` | - | 72 | **byte-exact on the disc** |
| [`text/sub_694438.c`](text/sub_694438.c) | a setter | `0x694438` | - | 68 | **byte-exact on the disc** |
| [`text/sub_703810.c`](text/sub_703810.c) | an accessor | `0x703810` | - | 16 | **byte-exact on the disc** |
| [`text/sub_70E57C.c`](text/sub_70E57C.c) | a setter | `0x70E57C` | - | 28 | **byte-exact on the disc** |
| [`text/sub_75A854.c`](text/sub_75A854.c) | an accessor | `0x75A854` | - | 52 | **byte-exact on the disc** |
| [`text/sub_75ED68.c`](text/sub_75ED68.c) | an accessor | `0x75ED68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_75F10C.c`](text/sub_75F10C.c) | an accessor | `0x75F10C` | - | 28 | **byte-exact on the disc** |
| [`text/sub_75F128.c`](text/sub_75F128.c) | an accessor | `0x75F128` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3A3A8.c`](text/sub_3A3A8.c) | an accessor with one test | `0x3A3A8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3A778.c`](text/sub_3A778.c) | an accessor with one test | `0x3A778` | - | 48 | **byte-exact on the disc** |
| [`text/sub_618A0.c`](text/sub_618A0.c) | an accessor with one test | `0x618A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_BE140.c`](text/sub_BE140.c) | an accessor with one test | `0xBE140` | - | 48 | **byte-exact on the disc** |
| [`text/sub_1C4180.c`](text/sub_1C4180.c) | a routine with one test | `0x1C4180` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1E6B38.c`](text/sub_1E6B38.c) | an accessor with one test | `0x1E6B38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_220078.c`](text/sub_220078.c) | a routine with one test | `0x220078` | - | 56 | **byte-exact on the disc** |
| [`text/sub_23A1E0.c`](text/sub_23A1E0.c) | an accessor with one test | `0x23A1E0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_26D198.c`](text/sub_26D198.c) | a routine with one test | `0x26D198` | - | 92 | **byte-exact on the disc** |
| [`text/sub_2F21D0.c`](text/sub_2F21D0.c) | an accessor with one test | `0x2F21D0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_34DAE0.c`](text/sub_34DAE0.c) | an accessor with one test | `0x34DAE0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3896D8.c`](text/sub_3896D8.c) | an accessor with one test | `0x3896D8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_389918.c`](text/sub_389918.c) | an accessor with one test | `0x389918` | - | 48 | **byte-exact on the disc** |
| [`text/sub_389C10.c`](text/sub_389C10.c) | an accessor with one test | `0x389C10` | - | 48 | **byte-exact on the disc** |
| [`text/sub_38A1A0.c`](text/sub_38A1A0.c) | an accessor with one test | `0x38A1A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_39DE50.c`](text/sub_39DE50.c) | an accessor with one test | `0x39DE50` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5D1538.c`](text/sub_5D1538.c) | an accessor with one test | `0x5D1538` | - | 36 | **byte-exact on the disc** |
| [`text/sub_61B730.c`](text/sub_61B730.c) | an accessor with one test | `0x61B730` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6519A0.c`](text/sub_6519A0.c) | an accessor with one test | `0x6519A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_69B7D0.c`](text/sub_69B7D0.c) | a setter with two tests | `0x69B7D0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5AD618.c`](text/sub_5AD618.c) | a setter with a loop and one test | `0x5AD618` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5D34F0.c`](text/sub_5D34F0.c) | a wrapper | `0x5D34F0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5D36A0.c`](text/sub_5D36A0.c) | a wrapper | `0x5D36A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_79A74C.c`](text/sub_79A74C.c) | a wrapper | `0x79A74C` | - | 48 | **byte-exact on the disc** |
| [`text/sub_826330.c`](text/sub_826330.c) | a wrapper | `0x826330` | - | 48 | **byte-exact on the disc** |
| [`text/sub_828B28.c`](text/sub_828B28.c) | a routine of two calls | `0x828B28` | - | 116 | **byte-exact on the disc** |
| [`text/sub_82ED38.c`](text/sub_82ED38.c) | a routine of two calls | `0x82ED38` | - | 116 | **byte-exact on the disc** |
| [`text/sub_14BF0.c`](text/sub_14BF0.c) | a routine of two calls | `0x14BF0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1AA68.c`](text/sub_1AA68.c) | a wrapper | `0x1AA68` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3BFA0.c`](text/sub_3BFA0.c) | a routine of three calls | `0x3BFA0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_618D0.c`](text/sub_618D0.c) | a wrapper | `0x618D0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A080.c`](text/sub_6A080.c) | a wrapper | `0x6A080` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A0C8.c`](text/sub_6A0C8.c) | a wrapper | `0x6A0C8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A110.c`](text/sub_6A110.c) | a wrapper | `0x6A110` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A158.c`](text/sub_6A158.c) | a wrapper | `0x6A158` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6A1A0.c`](text/sub_6A1A0.c) | a wrapper | `0x6A1A0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6B918.c`](text/sub_6B918.c) | a wrapper | `0x6B918` | - | 68 | **byte-exact on the disc** |
| [`text/sub_72168.c`](text/sub_72168.c) | a wrapper | `0x72168` | - | 68 | **byte-exact on the disc** |
| [`text/sub_728D0.c`](text/sub_728D0.c) | a wrapper | `0x728D0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_79010.c`](text/sub_79010.c) | a wrapper | `0x79010` | - | 68 | **byte-exact on the disc** |
| [`text/sub_79610.c`](text/sub_79610.c) | a wrapper | `0x79610` | - | 68 | **byte-exact on the disc** |
| [`text/sub_79DF0.c`](text/sub_79DF0.c) | a wrapper | `0x79DF0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_7AA98.c`](text/sub_7AA98.c) | a routine of two calls | `0x7AA98` | - | 124 | **byte-exact on the disc** |
| [`text/sub_DC918.c`](text/sub_DC918.c) | a wrapper | `0xDC918` | - | 68 | **byte-exact on the disc** |
| [`text/sub_E8E78.c`](text/sub_E8E78.c) | a wrapper | `0xE8E78` | - | 68 | **byte-exact on the disc** |
| [`text/sub_11B9F8.c`](text/sub_11B9F8.c) | a wrapper | `0x11B9F8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_19BE68.c`](text/sub_19BE68.c) | a wrapper | `0x19BE68` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1A97F8.c`](text/sub_1A97F8.c) | a wrapper | `0x1A97F8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1AB898.c`](text/sub_1AB898.c) | a wrapper | `0x1AB898` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1F1200.c`](text/sub_1F1200.c) | a wrapper | `0x1F1200` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1F1F28.c`](text/sub_1F1F28.c) | a routine of two calls | `0x1F1F28` | - | 128 | **byte-exact on the disc** |
| [`text/sub_1F5CD8.c`](text/sub_1F5CD8.c) | a routine of three calls | `0x1F5CD8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_1F5D48.c`](text/sub_1F5D48.c) | a routine of three calls | `0x1F5D48` | - | 108 | **byte-exact on the disc** |
| [`text/sub_230AD8.c`](text/sub_230AD8.c) | a routine of four calls | `0x230AD8` | - | 148 | **byte-exact on the disc** |
| [`text/sub_233198.c`](text/sub_233198.c) | a wrapper | `0x233198` | - | 76 | **byte-exact on the disc** |
| [`text/sub_2E9A98.c`](text/sub_2E9A98.c) | a wrapper | `0x2E9A98` | - | 72 | **byte-exact on the disc** |
| [`text/sub_2FFCA0.c`](text/sub_2FFCA0.c) | a wrapper | `0x2FFCA0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_319220.c`](text/sub_319220.c) | a wrapper | `0x319220` | - | 68 | **byte-exact on the disc** |
| [`text/sub_330D28.c`](text/sub_330D28.c) | a wrapper | `0x330D28` | - | 68 | **byte-exact on the disc** |
| [`text/sub_340DF8.c`](text/sub_340DF8.c) | a wrapper | `0x340DF8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_366B28.c`](text/sub_366B28.c) | a routine of two calls | `0x366B28` | - | 116 | **byte-exact on the disc** |
| [`text/sub_366BF8.c`](text/sub_366BF8.c) | a routine of two calls | `0x366BF8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_3841B0.c`](text/sub_3841B0.c) | a wrapper | `0x3841B0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_384940.c`](text/sub_384940.c) | a routine of two calls | `0x384940` | - | 104 | **byte-exact on the disc** |
| [`text/sub_384BE8.c`](text/sub_384BE8.c) | a routine of two calls | `0x384BE8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_388240.c`](text/sub_388240.c) | a routine of two calls | `0x388240` | - | 132 | **byte-exact on the disc** |
| [`text/sub_3883D0.c`](text/sub_3883D0.c) | a routine of two calls | `0x3883D0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_3ABF40.c`](text/sub_3ABF40.c) | a wrapper | `0x3ABF40` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3C7218.c`](text/sub_3C7218.c) | a routine of two calls | `0x3C7218` | - | 108 | **byte-exact on the disc** |
| [`text/sub_3C7540.c`](text/sub_3C7540.c) | a wrapper | `0x3C7540` | - | 72 | **byte-exact on the disc** |
| [`text/sub_433B30.c`](text/sub_433B30.c) | a wrapper | `0x433B30` | - | 92 | **byte-exact on the disc** |
| [`text/sub_494B50.c`](text/sub_494B50.c) | a wrapper | `0x494B50` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5A69D8.c`](text/sub_5A69D8.c) | a wrapper | `0x5A69D8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5B5BE8.c`](text/sub_5B5BE8.c) | a wrapper | `0x5B5BE8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5B5DB0.c`](text/sub_5B5DB0.c) | a wrapper | `0x5B5DB0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5B6430.c`](text/sub_5B6430.c) | a wrapper | `0x5B6430` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5B65F8.c`](text/sub_5B65F8.c) | a wrapper | `0x5B65F8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6172E8.c`](text/sub_6172E8.c) | a routine of two calls | `0x6172E8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_617358.c`](text/sub_617358.c) | a routine of two calls | `0x617358` | - | 112 | **byte-exact on the disc** |
| [`text/sub_638CE0.c`](text/sub_638CE0.c) | a routine of two calls | `0x638CE0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_638D38.c`](text/sub_638D38.c) | a routine of two calls | `0x638D38` | - | 96 | **byte-exact on the disc** |
| [`text/sub_638D98.c`](text/sub_638D98.c) | a routine of two calls | `0x638D98` | - | 96 | **byte-exact on the disc** |
| [`text/sub_638DF8.c`](text/sub_638DF8.c) | a routine of two calls | `0x638DF8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6392B0.c`](text/sub_6392B0.c) | a routine of two calls | `0x6392B0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_639300.c`](text/sub_639300.c) | a routine of two calls | `0x639300` | - | 76 | **byte-exact on the disc** |
| [`text/sub_639350.c`](text/sub_639350.c) | a routine of two calls | `0x639350` | - | 76 | **byte-exact on the disc** |
| [`text/sub_63BBA0.c`](text/sub_63BBA0.c) | a routine of two calls | `0x63BBA0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_63C578.c`](text/sub_63C578.c) | a routine of two calls | `0x63C578` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6418E0.c`](text/sub_6418E0.c) | a wrapper | `0x6418E0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_658D80.c`](text/sub_658D80.c) | a routine of two calls | `0x658D80` | - | 100 | **byte-exact on the disc** |
| [`text/sub_658DE8.c`](text/sub_658DE8.c) | a routine of two calls | `0x658DE8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_658E48.c`](text/sub_658E48.c) | a routine of three calls | `0x658E48` | - | 112 | **byte-exact on the disc** |
| [`text/sub_6591A0.c`](text/sub_6591A0.c) | a wrapper | `0x6591A0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6597A8.c`](text/sub_6597A8.c) | a routine of two calls | `0x6597A8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6597F8.c`](text/sub_6597F8.c) | a routine of two calls | `0x6597F8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_659848.c`](text/sub_659848.c) | a routine of two calls | `0x659848` | - | 76 | **byte-exact on the disc** |
| [`text/sub_659898.c`](text/sub_659898.c) | a routine of two calls | `0x659898` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6598E8.c`](text/sub_6598E8.c) | a routine of two calls | `0x6598E8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6671B8.c`](text/sub_6671B8.c) | a routine of two calls | `0x6671B8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_667218.c`](text/sub_667218.c) | a routine of three calls | `0x667218` | - | 116 | **byte-exact on the disc** |
| [`text/sub_6674C0.c`](text/sub_6674C0.c) | a wrapper | `0x6674C0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_68D920.c`](text/sub_68D920.c) | a wrapper | `0x68D920` | - | 68 | **byte-exact on the disc** |
| [`text/sub_68EB30.c`](text/sub_68EB30.c) | a wrapper | `0x68EB30` | - | 80 | **byte-exact on the disc** |
| [`text/sub_68EBE8.c`](text/sub_68EBE8.c) | a wrapper | `0x68EBE8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_68EC38.c`](text/sub_68EC38.c) | a wrapper | `0x68EC38` | - | 76 | **byte-exact on the disc** |
| [`text/sub_68EF30.c`](text/sub_68EF30.c) | a routine of two calls | `0x68EF30` | - | 88 | **byte-exact on the disc** |
| [`text/sub_68FFA0.c`](text/sub_68FFA0.c) | a wrapper | `0x68FFA0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6906A0.c`](text/sub_6906A0.c) | a routine of four calls | `0x6906A0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_694910.c`](text/sub_694910.c) | a wrapper | `0x694910` | - | 72 | **byte-exact on the disc** |
| [`text/sub_694958.c`](text/sub_694958.c) | a wrapper | `0x694958` | - | 72 | **byte-exact on the disc** |
| [`text/sub_7B4F98.c`](text/sub_7B4F98.c) | a wrapper | `0x7B4F98` | - | 68 | **byte-exact on the disc** |
| [`text/sub_7EE008.c`](text/sub_7EE008.c) | a wrapper | `0x7EE008` | - | 96 | **byte-exact on the disc** |
| [`text/sub_14C48.c`](text/sub_14C48.c) | a routine with two tests | `0x14C48` | - | 320 | **byte-exact on the disc** |
| [`text/sub_17850.c`](text/sub_17850.c) | a routine with one test | `0x17850` | - | 140 | **byte-exact on the disc** |
| [`text/sub_17DC8.c`](text/sub_17DC8.c) | a routine with one test | `0x17DC8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_18438.c`](text/sub_18438.c) | a routine with one test | `0x18438` | - | 144 | **byte-exact on the disc** |
| [`text/sub_1E3C0.c`](text/sub_1E3C0.c) | a routine with one test | `0x1E3C0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_1FB98.c`](text/sub_1FB98.c) | a routine with one test | `0x1FB98` | - | 152 | **byte-exact on the disc** |
| [`text/sub_219D8.c`](text/sub_219D8.c) | a routine with one test | `0x219D8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_21A60.c`](text/sub_21A60.c) | a routine with one test | `0x21A60` | - | 136 | **byte-exact on the disc** |
| [`text/sub_23880.c`](text/sub_23880.c) | a routine with one test | `0x23880` | - | 128 | **byte-exact on the disc** |
| [`text/sub_26938.c`](text/sub_26938.c) | a routine with one test | `0x26938` | - | 108 | **byte-exact on the disc** |
| [`text/sub_353B0.c`](text/sub_353B0.c) | a routine with one test | `0x353B0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_39DC0.c`](text/sub_39DC0.c) | a routine with one test | `0x39DC0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_72F00.c`](text/sub_72F00.c) | a routine with one test | `0x72F00` | - | 136 | **byte-exact on the disc** |
| [`text/sub_77F20.c`](text/sub_77F20.c) | a routine with one test | `0x77F20` | - | 168 | **byte-exact on the disc** |
| [`text/sub_79848.c`](text/sub_79848.c) | a routine with one test | `0x79848` | - | 144 | **byte-exact on the disc** |
| [`text/sub_7A9F0.c`](text/sub_7A9F0.c) | a routine with one test | `0x7A9F0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_BEE48.c`](text/sub_BEE48.c) | a routine with two tests | `0xBEE48` | - | 392 | **byte-exact on the disc** |
| [`text/sub_BF178.c`](text/sub_BF178.c) | a routine with two tests | `0xBF178` | - | 180 | **byte-exact on the disc** |
| [`text/sub_C2690.c`](text/sub_C2690.c) | a routine with two tests | `0xC2690` | - | 192 | **byte-exact on the disc** |
| [`text/sub_DA650.c`](text/sub_DA650.c) | a routine with one test | `0xDA650` | - | 148 | **byte-exact on the disc** |
| [`text/sub_DB960.c`](text/sub_DB960.c) | a routine with one test | `0xDB960` | - | 140 | **byte-exact on the disc** |
| [`text/sub_DD650.c`](text/sub_DD650.c) | a routine with one test | `0xDD650` | - | 120 | **byte-exact on the disc** |
| [`text/sub_DDC88.c`](text/sub_DDC88.c) | a routine with one test | `0xDDC88` | - | 88 | **byte-exact on the disc** |
| [`text/sub_E2990.c`](text/sub_E2990.c) | a routine with one test | `0xE2990` | - | 128 | **byte-exact on the disc** |
| [`text/sub_E3A40.c`](text/sub_E3A40.c) | a routine with one test | `0xE3A40` | - | 144 | **byte-exact on the disc** |
| [`text/sub_EE4C0.c`](text/sub_EE4C0.c) | a routine with one test | `0xEE4C0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_F45F0.c`](text/sub_F45F0.c) | a routine with one test | `0xF45F0` | - | 140 | **byte-exact on the disc** |
| [`text/sub_FA580.c`](text/sub_FA580.c) | a routine with one test | `0xFA580` | - | 148 | **byte-exact on the disc** |
| [`text/sub_FC680.c`](text/sub_FC680.c) | a routine with one test | `0xFC680` | - | 148 | **byte-exact on the disc** |
| [`text/sub_105FB8.c`](text/sub_105FB8.c) | a routine with one test | `0x105FB8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_109B48.c`](text/sub_109B48.c) | a routine with one test | `0x109B48` | - | 140 | **byte-exact on the disc** |
| [`text/sub_10AA98.c`](text/sub_10AA98.c) | a routine with one test | `0x10AA98` | - | 156 | **byte-exact on the disc** |
| [`text/sub_10BCE8.c`](text/sub_10BCE8.c) | a routine with one test | `0x10BCE8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_10CD78.c`](text/sub_10CD78.c) | a routine with one test | `0x10CD78` | - | 144 | **byte-exact on the disc** |
| [`text/sub_10DC40.c`](text/sub_10DC40.c) | a routine with one test | `0x10DC40` | - | 152 | **byte-exact on the disc** |
| [`text/sub_10FC80.c`](text/sub_10FC80.c) | a routine with one test | `0x10FC80` | - | 152 | **byte-exact on the disc** |
| [`text/sub_110BB0.c`](text/sub_110BB0.c) | a routine with two tests | `0x110BB0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_1125C8.c`](text/sub_1125C8.c) | a routine with one test | `0x1125C8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_119E08.c`](text/sub_119E08.c) | a routine with two tests | `0x119E08` | - | 184 | **byte-exact on the disc** |
| [`text/sub_120168.c`](text/sub_120168.c) | a routine with two tests | `0x120168` | - | 184 | **byte-exact on the disc** |
| [`text/sub_127710.c`](text/sub_127710.c) | a routine with two tests | `0x127710` | - | 168 | **byte-exact on the disc** |
| [`text/sub_12DFE8.c`](text/sub_12DFE8.c) | a routine with one test | `0x12DFE8` | - | 148 | **byte-exact on the disc** |
| [`text/sub_12E558.c`](text/sub_12E558.c) | a routine with one test | `0x12E558` | - | 108 | **byte-exact on the disc** |
| [`text/sub_130628.c`](text/sub_130628.c) | a routine with one test | `0x130628` | - | 124 | **byte-exact on the disc** |
| [`text/sub_133EE8.c`](text/sub_133EE8.c) | a routine with one test | `0x133EE8` | - | 128 | **byte-exact on the disc** |
| [`text/sub_134F28.c`](text/sub_134F28.c) | a routine with two tests | `0x134F28` | - | 184 | **byte-exact on the disc** |
| [`text/sub_135520.c`](text/sub_135520.c) | a routine with one test | `0x135520` | - | 152 | **byte-exact on the disc** |
| [`text/sub_136738.c`](text/sub_136738.c) | a routine with one test | `0x136738` | - | 128 | **byte-exact on the disc** |
| [`text/sub_136C90.c`](text/sub_136C90.c) | a routine with two tests | `0x136C90` | - | 184 | **byte-exact on the disc** |
| [`text/sub_139360.c`](text/sub_139360.c) | a routine with one test | `0x139360` | - | 96 | **byte-exact on the disc** |
| [`text/sub_13A3F0.c`](text/sub_13A3F0.c) | a routine with one test | `0x13A3F0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_13F7B0.c`](text/sub_13F7B0.c) | a routine with one test | `0x13F7B0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_142A48.c`](text/sub_142A48.c) | a routine with one test | `0x142A48` | - | 128 | **byte-exact on the disc** |
| [`text/sub_143830.c`](text/sub_143830.c) | a routine with two tests | `0x143830` | - | 184 | **byte-exact on the disc** |
| [`text/sub_14A460.c`](text/sub_14A460.c) | a routine with one test | `0x14A460` | - | 128 | **byte-exact on the disc** |
| [`text/sub_14B188.c`](text/sub_14B188.c) | a routine with two tests | `0x14B188` | - | 184 | **byte-exact on the disc** |
| [`text/sub_152428.c`](text/sub_152428.c) | a routine with one test | `0x152428` | - | 156 | **byte-exact on the disc** |
| [`text/sub_157180.c`](text/sub_157180.c) | a routine with one test | `0x157180` | - | 132 | **byte-exact on the disc** |
| [`text/sub_1581F0.c`](text/sub_1581F0.c) | a routine with one test | `0x1581F0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_15B360.c`](text/sub_15B360.c) | a routine with two tests | `0x15B360` | - | 184 | **byte-exact on the disc** |
| [`text/sub_15C380.c`](text/sub_15C380.c) | a routine with one test | `0x15C380` | - | 128 | **byte-exact on the disc** |
| [`text/sub_163020.c`](text/sub_163020.c) | a routine with one test | `0x163020` | - | 128 | **byte-exact on the disc** |
| [`text/sub_163DB0.c`](text/sub_163DB0.c) | a routine with two tests | `0x163DB0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_164EA8.c`](text/sub_164EA8.c) | a routine with one test | `0x164EA8` | - | 128 | **byte-exact on the disc** |
| [`text/sub_165728.c`](text/sub_165728.c) | a routine with two tests | `0x165728` | - | 184 | **byte-exact on the disc** |
| [`text/sub_1666F0.c`](text/sub_1666F0.c) | a routine with two tests | `0x1666F0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_168C28.c`](text/sub_168C28.c) | a routine with one test | `0x168C28` | - | 128 | **byte-exact on the disc** |
| [`text/sub_16A230.c`](text/sub_16A230.c) | a routine with one test | `0x16A230` | - | 128 | **byte-exact on the disc** |
| [`text/sub_16B340.c`](text/sub_16B340.c) | a routine with two tests | `0x16B340` | - | 184 | **byte-exact on the disc** |
| [`text/sub_16D330.c`](text/sub_16D330.c) | a routine with one test | `0x16D330` | - | 152 | **byte-exact on the disc** |
| [`text/sub_16D8D0.c`](text/sub_16D8D0.c) | a routine with one test | `0x16D8D0` | - | 156 | **byte-exact on the disc** |
| [`text/sub_170C18.c`](text/sub_170C18.c) | a routine with two tests | `0x170C18` | - | 184 | **byte-exact on the disc** |
| [`text/sub_179400.c`](text/sub_179400.c) | a routine with three tests | `0x179400` | - | 224 | **byte-exact on the disc** |
| [`text/sub_1F1250.c`](text/sub_1F1250.c) | a routine with one test | `0x1F1250` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1F1EB0.c`](text/sub_1F1EB0.c) | a routine with one test | `0x1F1EB0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1F4408.c`](text/sub_1F4408.c) | a routine with one test | `0x1F4408` | - | 168 | **byte-exact on the disc** |
| [`text/sub_1F4A30.c`](text/sub_1F4A30.c) | a routine with four tests | `0x1F4A30` | - | 232 | **byte-exact on the disc** |
| [`text/sub_1F4B18.c`](text/sub_1F4B18.c) | a routine with four tests | `0x1F4B18` | - | 232 | **byte-exact on the disc** |
| [`text/sub_1F6E50.c`](text/sub_1F6E50.c) | a routine with one test | `0x1F6E50` | - | 120 | **byte-exact on the disc** |
| [`text/sub_201A60.c`](text/sub_201A60.c) | a routine with one test | `0x201A60` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2027F0.c`](text/sub_2027F0.c) | a routine with one test | `0x2027F0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_202EE8.c`](text/sub_202EE8.c) | a routine with one test | `0x202EE8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_20D778.c`](text/sub_20D778.c) | a routine with one test | `0x20D778` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2289D0.c`](text/sub_2289D0.c) | a routine with one test | `0x2289D0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_22BA28.c`](text/sub_22BA28.c) | a routine with one test | `0x22BA28` | - | 120 | **byte-exact on the disc** |
| [`text/sub_22FCE0.c`](text/sub_22FCE0.c) | a routine with one test | `0x22FCE0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_233090.c`](text/sub_233090.c) | a routine with one test | `0x233090` | - | 96 | **byte-exact on the disc** |
| [`text/sub_2330F8.c`](text/sub_2330F8.c) | a routine with one test | `0x2330F8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_233E98.c`](text/sub_233E98.c) | a routine with one test | `0x233E98` | - | 96 | **byte-exact on the disc** |
| [`text/sub_2388E0.c`](text/sub_2388E0.c) | a routine with one test | `0x2388E0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_238960.c`](text/sub_238960.c) | a routine with one test | `0x238960` | - | 120 | **byte-exact on the disc** |
| [`text/sub_246838.c`](text/sub_246838.c) | a routine with one test | `0x246838` | - | 172 | **byte-exact on the disc** |
| [`text/sub_2468E8.c`](text/sub_2468E8.c) | a routine with one test | `0x2468E8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_293A20.c`](text/sub_293A20.c) | a routine with one test | `0x293A20` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2E5730.c`](text/sub_2E5730.c) | a routine with one test | `0x2E5730` | - | 152 | **byte-exact on the disc** |
| [`text/sub_2E57C8.c`](text/sub_2E57C8.c) | a routine with one test | `0x2E57C8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_2EC1A8.c`](text/sub_2EC1A8.c) | a routine with one test | `0x2EC1A8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2FB720.c`](text/sub_2FB720.c) | a routine with two tests | `0x2FB720` | - | 176 | **byte-exact on the disc** |
| [`text/sub_305218.c`](text/sub_305218.c) | a routine with one test | `0x305218` | - | 136 | **byte-exact on the disc** |
| [`text/sub_3182D0.c`](text/sub_3182D0.c) | a routine with one test | `0x3182D0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_319920.c`](text/sub_319920.c) | a routine with one test | `0x319920` | - | 112 | **byte-exact on the disc** |
| [`text/sub_3696F0.c`](text/sub_3696F0.c) | a routine with two tests | `0x3696F0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_3853D8.c`](text/sub_3853D8.c) | a routine with two tests | `0x3853D8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_385778.c`](text/sub_385778.c) | a routine with one test | `0x385778` | - | 136 | **byte-exact on the disc** |
| [`text/sub_39DCC8.c`](text/sub_39DCC8.c) | a routine with one test | `0x39DCC8` | - | 128 | **byte-exact on the disc** |
| [`text/sub_3ADE50.c`](text/sub_3ADE50.c) | a routine with one test | `0x3ADE50` | - | 88 | **byte-exact on the disc** |
| [`text/sub_3D46A0.c`](text/sub_3D46A0.c) | a routine with one test | `0x3D46A0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_461150.c`](text/sub_461150.c) | a routine with one test | `0x461150` | - | 148 | **byte-exact on the disc** |
| [`text/sub_5B3EE0.c`](text/sub_5B3EE0.c) | a routine with two tests | `0x5B3EE0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_5B3F80.c`](text/sub_5B3F80.c) | a routine with two tests | `0x5B3F80` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5B4010.c`](text/sub_5B4010.c) | a routine with two tests | `0x5B4010` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5B40A0.c`](text/sub_5B40A0.c) | a routine with two tests | `0x5B40A0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5B5C30.c`](text/sub_5B5C30.c) | a routine with two tests | `0x5B5C30` | - | 120 | **byte-exact on the disc** |
| [`text/sub_5B5D10.c`](text/sub_5B5D10.c) | a routine with one test | `0x5B5D10` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5B5D60.c`](text/sub_5B5D60.c) | a routine with one test | `0x5B5D60` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5B60E8.c`](text/sub_5B60E8.c) | a routine with one test | `0x5B60E8` | - | 116 | **byte-exact on the disc** |
| [`text/sub_5B6478.c`](text/sub_5B6478.c) | a routine with two tests | `0x5B6478` | - | 120 | **byte-exact on the disc** |
| [`text/sub_5B6558.c`](text/sub_5B6558.c) | a routine with one test | `0x5B6558` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5B65A8.c`](text/sub_5B65A8.c) | a routine with one test | `0x5B65A8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5B6640.c`](text/sub_5B6640.c) | a routine with one test | `0x5B6640` | - | 140 | **byte-exact on the disc** |
| [`text/sub_5B6B80.c`](text/sub_5B6B80.c) | a routine with one test | `0x5B6B80` | - | 116 | **byte-exact on the disc** |
| [`text/sub_5B7D38.c`](text/sub_5B7D38.c) | a routine with three tests | `0x5B7D38` | - | 216 | **byte-exact on the disc** |
| [`text/sub_5B9320.c`](text/sub_5B9320.c) | a routine with one test | `0x5B9320` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5F8728.c`](text/sub_5F8728.c) | a routine with one test | `0x5F8728` | - | 76 | **byte-exact on the disc** |
| [`text/sub_61AD70.c`](text/sub_61AD70.c) | a routine with one test | `0x61AD70` | - | 96 | **byte-exact on the disc** |
| [`text/sub_61ADD0.c`](text/sub_61ADD0.c) | a routine with one test | `0x61ADD0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_61AE60.c`](text/sub_61AE60.c) | a routine with three tests | `0x61AE60` | - | 240 | **byte-exact on the disc** |
| [`text/sub_61BF70.c`](text/sub_61BF70.c) | a routine with one test | `0x61BF70` | - | 88 | **byte-exact on the disc** |
| [`text/sub_61E2C0.c`](text/sub_61E2C0.c) | a routine with one test | `0x61E2C0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_639400.c`](text/sub_639400.c) | a routine with one test | `0x639400` | - | 96 | **byte-exact on the disc** |
| [`text/sub_639460.c`](text/sub_639460.c) | a routine with three tests | `0x639460` | - | 192 | **byte-exact on the disc** |
| [`text/sub_639588.c`](text/sub_639588.c) | a routine with three tests | `0x639588` | - | 180 | **byte-exact on the disc** |
| [`text/sub_641A88.c`](text/sub_641A88.c) | a routine with one test | `0x641A88` | - | 120 | **byte-exact on the disc** |
| [`text/sub_688E08.c`](text/sub_688E08.c) | a routine with three tests | `0x688E08` | - | 152 | **byte-exact on the disc** |
| [`text/sub_68DD60.c`](text/sub_68DD60.c) | a routine with one test | `0x68DD60` | - | 88 | **byte-exact on the disc** |
| [`text/sub_7EFD68.c`](text/sub_7EFD68.c) | a routine with two tests | `0x7EFD68` | - | 128 | **byte-exact on the disc** |
| [`text/sub_7F5B08.c`](text/sub_7F5B08.c) | a routine with three tests | `0x7F5B08` | - | 176 | **byte-exact on the disc** |
| [`text/sub_8345D8.c`](text/sub_8345D8.c) | a routine with one test | `0x8345D8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_8349F8.c`](text/sub_8349F8.c) | a routine with one test | `0x8349F8` | - | 68 | **byte-exact on the disc** |
| [`text/unit_112C00.c`](text/unit_112C00.c) | two functions of one source file | `0x112C00`, `0x112C98` | - | 188 | **byte-exact on the disc** |
| [`text/unit_116FF0.c`](text/unit_116FF0.c) | two functions of one source file | `0x116FF0`, `0x1174D0` | - | 48 | **byte-exact on the disc** |
| [`text/unit_13AB58.c`](text/unit_13AB58.c) | two functions of one source file | `0x13AB58`, `0x13AC10` | - | 220 | **byte-exact on the disc** |
| [`text/unit_13CCD0.c`](text/unit_13CCD0.c) | two functions of one source file | `0x13CCD0`, `0x13CD88` | - | 220 | **byte-exact on the disc** |
| [`text/unit_13F080.c`](text/unit_13F080.c) | two functions of one source file | `0x13F080`, `0x13F100` | - | 160 | **byte-exact on the disc** |
| [`text/unit_142190.c`](text/unit_142190.c) | two functions of one source file | `0x142190`, `0x1426E0` | - | 48 | **byte-exact on the disc** |
| [`text/unit_1744D0.c`](text/unit_1744D0.c) | three functions of one source file | `0x1744D0`, `0x174588`, `0x174640` | - | 444 | **byte-exact on the disc** |
| [`text/unit_176DB0.c`](text/unit_176DB0.c) | two functions of one source file | `0x176DB0`, `0x176E68` | - | 220 | **byte-exact on the disc** |
| [`text/unit_177B28.c`](text/unit_177B28.c) | three functions of one source file | `0x177B28`, `0x177BC0`, `0x177C78` | - | 412 | **byte-exact on the disc** |
| [`text/unit_D7DB0.c`](text/unit_D7DB0.c) | two functions of one source file | `0xD7DB0`, `0xD7E48` | - | 188 | **byte-exact on the disc** |
| [`text/unit_DB1C0.c`](text/unit_DB1C0.c) | two functions of one source file | `0xDB1C0`, `0xDB260` | - | 196 | **byte-exact on the disc** |
| [`text/unit_E3AD0.c`](text/unit_E3AD0.c) | two functions of one source file | `0xE3AD0`, `0xE3B88` | - | 304 | **byte-exact on the disc** |
| [`text/unit_E4108.c`](text/unit_E4108.c) | three functions of one source file | `0xE4108`, `0xE4220`, `0xE42D8` | - | 444 | **byte-exact on the disc** |
| [`text/unit_F49F0.c`](text/unit_F49F0.c) | two functions of one source file | `0xF49F0`, `0xF4AA8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_6A528.c`](text/sub_6A528.c) | a routine of two calls | `0x6A528` | - | 96 | **byte-exact on the disc** |
| [`text/sub_78798.c`](text/sub_78798.c) | a routine of three calls | `0x78798` | - | 116 | **byte-exact on the disc** |
| [`text/sub_DB288.c`](text/sub_DB288.c) | a wrapper | `0xDB288` | - | 52 | **byte-exact on the disc** |
| [`text/sub_DBDA8.c`](text/sub_DBDA8.c) | a routine of two calls | `0xDBDA8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_DD200.c`](text/sub_DD200.c) | a wrapper | `0xDD200` | - | 52 | **byte-exact on the disc** |
| [`text/sub_DFEA8.c`](text/sub_DFEA8.c) | a wrapper | `0xDFEA8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1084B0.c`](text/sub_1084B0.c) | a wrapper | `0x1084B0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_111C48.c`](text/sub_111C48.c) | a routine of two calls | `0x111C48` | - | 76 | **byte-exact on the disc** |
| [`text/sub_112538.c`](text/sub_112538.c) | a wrapper | `0x112538` | - | 64 | **byte-exact on the disc** |
| [`text/sub_126810.c`](text/sub_126810.c) | a wrapper | `0x126810` | - | 48 | **byte-exact on the disc** |
| [`text/sub_127438.c`](text/sub_127438.c) | a routine of two calls | `0x127438` | - | 80 | **byte-exact on the disc** |
| [`text/sub_128958.c`](text/sub_128958.c) | a wrapper | `0x128958` | - | 56 | **byte-exact on the disc** |
| [`text/sub_18C298.c`](text/sub_18C298.c) | a routine of two calls | `0x18C298` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1945E8.c`](text/sub_1945E8.c) | a wrapper | `0x1945E8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1AA0F0.c`](text/sub_1AA0F0.c) | a routine of three calls | `0x1AA0F0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1ABA88.c`](text/sub_1ABA88.c) | a routine of three calls | `0x1ABA88` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1B3D30.c`](text/sub_1B3D30.c) | a wrapper | `0x1B3D30` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1C2E88.c`](text/sub_1C2E88.c) | a wrapper | `0x1C2E88` | - | 72 | **byte-exact on the disc** |
| [`text/sub_20B400.c`](text/sub_20B400.c) | a routine of two calls | `0x20B400` | - | 76 | **byte-exact on the disc** |
| [`text/sub_22C488.c`](text/sub_22C488.c) | a routine of two calls | `0x22C488` | - | 64 | **byte-exact on the disc** |
| [`text/sub_238780.c`](text/sub_238780.c) | a routine of two calls | `0x238780` | - | 72 | **byte-exact on the disc** |
| [`text/sub_277610.c`](text/sub_277610.c) | a wrapper | `0x277610` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277638.c`](text/sub_277638.c) | a wrapper | `0x277638` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277660.c`](text/sub_277660.c) | a wrapper | `0x277660` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277688.c`](text/sub_277688.c) | a wrapper | `0x277688` | - | 40 | **byte-exact on the disc** |
| [`text/sub_278580.c`](text/sub_278580.c) | a wrapper | `0x278580` | - | 52 | **byte-exact on the disc** |
| [`text/sub_2FF128.c`](text/sub_2FF128.c) | a routine of two calls | `0x2FF128` | - | 92 | **byte-exact on the disc** |
| [`text/sub_32FC98.c`](text/sub_32FC98.c) | a routine of five calls | `0x32FC98` | - | 172 | **byte-exact on the disc** |
| [`text/sub_384570.c`](text/sub_384570.c) | a wrapper | `0x384570` | - | 84 | **byte-exact on the disc** |
| [`text/sub_38A278.c`](text/sub_38A278.c) | a wrapper | `0x38A278` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3CD900.c`](text/sub_3CD900.c) | a routine of two calls | `0x3CD900` | - | 100 | **byte-exact on the disc** |
| [`text/sub_44A698.c`](text/sub_44A698.c) | a wrapper | `0x44A698` | - | 64 | **byte-exact on the disc** |
| [`text/sub_462848.c`](text/sub_462848.c) | a routine of five calls | `0x462848` | - | 140 | **byte-exact on the disc** |
| [`text/sub_465D88.c`](text/sub_465D88.c) | a wrapper | `0x465D88` | - | 56 | **byte-exact on the disc** |
| [`text/sub_492FB0.c`](text/sub_492FB0.c) | a routine of four calls | `0x492FB0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_493410.c`](text/sub_493410.c) | a routine of two calls | `0x493410` | - | 84 | **byte-exact on the disc** |
| [`text/sub_493F50.c`](text/sub_493F50.c) | a routine of six calls | `0x493F50` | - | 168 | **byte-exact on the disc** |
| [`text/sub_5F8D20.c`](text/sub_5F8D20.c) | a wrapper | `0x5F8D20` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6476B0.c`](text/sub_6476B0.c) | a wrapper | `0x6476B0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_662E68.c`](text/sub_662E68.c) | a wrapper | `0x662E68` | - | 52 | **byte-exact on the disc** |
| [`text/sub_662EF8.c`](text/sub_662EF8.c) | a wrapper | `0x662EF8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_662F30.c`](text/sub_662F30.c) | a wrapper | `0x662F30` | - | 52 | **byte-exact on the disc** |
| [`text/sub_662F68.c`](text/sub_662F68.c) | a wrapper | `0x662F68` | - | 52 | **byte-exact on the disc** |
| [`text/sub_665790.c`](text/sub_665790.c) | a routine of two calls | `0x665790` | - | 52 | **byte-exact on the disc** |
| [`text/sub_668130.c`](text/sub_668130.c) | a routine of three calls | `0x668130` | - | 92 | **byte-exact on the disc** |
| [`text/sub_68C258.c`](text/sub_68C258.c) | a wrapper | `0x68C258` | - | 84 | **byte-exact on the disc** |
| [`text/sub_6A7CC0.c`](text/sub_6A7CC0.c) | a routine of three calls | `0x6A7CC0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_6AAD60.c`](text/sub_6AAD60.c) | a wrapper | `0x6AAD60` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6AAE38.c`](text/sub_6AAE38.c) | a wrapper | `0x6AAE38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6AAE68.c`](text/sub_6AAE68.c) | a wrapper | `0x6AAE68` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6AAE98.c`](text/sub_6AAE98.c) | a wrapper | `0x6AAE98` | - | 48 | **byte-exact on the disc** |
| [`text/sub_16188.c`](text/sub_16188.c) | a wrapper | `0x16188` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1253F0.c`](text/sub_1253F0.c) | a routine of three calls | `0x1253F0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_128220.c`](text/sub_128220.c) | a routine with one test | `0x128220` | - | 156 | **byte-exact on the disc** |
| [`text/sub_184340.c`](text/sub_184340.c) | a setter | `0x184340` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1EF330.c`](text/sub_1EF330.c) | a setter | `0x1EF330` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1F9990.c`](text/sub_1F9990.c) | a routine of eight calls | `0x1F9990` | - | 296 | **byte-exact on the disc** |
| [`text/sub_1F9D28.c`](text/sub_1F9D28.c) | a routine of eight calls | `0x1F9D28` | - | 296 | **byte-exact on the disc** |
| [`text/sub_1FA070.c`](text/sub_1FA070.c) | a routine of eight calls | `0x1FA070` | - | 284 | **byte-exact on the disc** |
| [`text/sub_2116A0.c`](text/sub_2116A0.c) | a setter | `0x2116A0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_2253A0.c`](text/sub_2253A0.c) | an accessor with one test | `0x2253A0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_22B9A0.c`](text/sub_22B9A0.c) | a setter | `0x22B9A0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_235430.c`](text/sub_235430.c) | a wrapper | `0x235430` | - | 68 | **byte-exact on the disc** |
| [`text/sub_235628.c`](text/sub_235628.c) | a wrapper | `0x235628` | - | 68 | **byte-exact on the disc** |
| [`text/sub_235CB0.c`](text/sub_235CB0.c) | a setter | `0x235CB0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_25FE70.c`](text/sub_25FE70.c) | a routine with one test | `0x25FE70` | - | 88 | **byte-exact on the disc** |
| [`text/sub_2D8C28.c`](text/sub_2D8C28.c) | a routine of two calls | `0x2D8C28` | - | 88 | **byte-exact on the disc** |
| [`text/sub_304688.c`](text/sub_304688.c) | a routine of two calls | `0x304688` | - | 96 | **byte-exact on the disc** |
| [`text/sub_307490.c`](text/sub_307490.c) | a routine of three calls | `0x307490` | - | 100 | **byte-exact on the disc** |
| [`text/sub_361D10.c`](text/sub_361D10.c) | a setter | `0x361D10` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3884A8.c`](text/sub_3884A8.c) | a routine with one test | `0x3884A8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_39D940.c`](text/sub_39D940.c) | an accessor | `0x39D940` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5CB280.c`](text/sub_5CB280.c) | a setter with one test | `0x5CB280` | - | 64 | **byte-exact on the disc** |
| [`text/sub_69AF68.c`](text/sub_69AF68.c) | a setter with two tests | `0x69AF68` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6F4D94.c`](text/sub_6F4D94.c) | an initialiser | `0x6F4D94` | - | 76 | **byte-exact on the disc** |
| [`text/sub_15770.c`](text/sub_15770.c) | a setter | `0x15770` | - | 12 | **byte-exact on the disc** |
| [`text/sub_43E90.c`](text/sub_43E90.c) | a setter | `0x43E90` | - | 12 | **byte-exact on the disc** |
| [`text/sub_807C8.c`](text/sub_807C8.c) | a wrapper | `0x807C8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_80808.c`](text/sub_80808.c) | a wrapper | `0x80808` | - | 60 | **byte-exact on the disc** |
| [`text/sub_26C220.c`](text/sub_26C220.c) | a routine of three calls | `0x26C220` | - | 112 | **byte-exact on the disc** |
| [`text/sub_26C290.c`](text/sub_26C290.c) | a routine of three calls | `0x26C290` | - | 112 | **byte-exact on the disc** |
| [`text/sub_273D70.c`](text/sub_273D70.c) | a routine of two calls | `0x273D70` | - | 84 | **byte-exact on the disc** |
| [`text/sub_273DC8.c`](text/sub_273DC8.c) | a routine of two calls | `0x273DC8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3909F0.c`](text/sub_3909F0.c) | a setter | `0x3909F0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3C7060.c`](text/sub_3C7060.c) | a setter | `0x3C7060` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3C7588.c`](text/sub_3C7588.c) | a setter | `0x3C7588` | - | 12 | **byte-exact on the disc** |
| [`text/sub_467AF0.c`](text/sub_467AF0.c) | a setter | `0x467AF0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5B41C0.c`](text/sub_5B41C0.c) | a setter | `0x5B41C0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5B41D0.c`](text/sub_5B41D0.c) | a setter | `0x5B41D0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5B4218.c`](text/sub_5B4218.c) | a setter | `0x5B4218` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5B4228.c`](text/sub_5B4228.c) | a setter | `0x5B4228` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5B6390.c`](text/sub_5B6390.c) | a wrapper | `0x5B6390` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B63E0.c`](text/sub_5B63E0.c) | a wrapper | `0x5B63E0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B7CA8.c`](text/sub_5B7CA8.c) | a wrapper | `0x5B7CA8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5B7CF0.c`](text/sub_5B7CF0.c) | a wrapper | `0x5B7CF0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5B8580.c`](text/sub_5B8580.c) | a wrapper | `0x5B8580` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5B85D0.c`](text/sub_5B85D0.c) | a wrapper | `0x5B85D0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5BB708.c`](text/sub_5BB708.c) | a wrapper | `0x5BB708` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5BB748.c`](text/sub_5BB748.c) | a wrapper | `0x5BB748` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5C5940.c`](text/sub_5C5940.c) | a setter | `0x5C5940` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C5A70.c`](text/sub_5C5A70.c) | a routine of two calls | `0x5C5A70` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5F57C8.c`](text/sub_5F57C8.c) | a setter | `0x5F57C8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_61B7A8.c`](text/sub_61B7A8.c) | a setter | `0x61B7A8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_61C028.c`](text/sub_61C028.c) | a setter | `0x61C028` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B8C8.c`](text/sub_62B8C8.c) | a setter | `0x62B8C8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_636818.c`](text/sub_636818.c) | a wrapper | `0x636818` | - | 76 | **byte-exact on the disc** |
| [`text/sub_636868.c`](text/sub_636868.c) | a wrapper | `0x636868` | - | 76 | **byte-exact on the disc** |
| [`text/sub_636E88.c`](text/sub_636E88.c) | a setter | `0x636E88` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63C368.c`](text/sub_63C368.c) | a setter | `0x63C368` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6590B8.c`](text/sub_6590B8.c) | a setter | `0x6590B8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_65E808.c`](text/sub_65E808.c) | a setter | `0x65E808` | - | 12 | **byte-exact on the disc** |
| [`text/sub_661DA8.c`](text/sub_661DA8.c) | a routine of two calls | `0x661DA8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_661DF8.c`](text/sub_661DF8.c) | a routine of two calls | `0x661DF8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_667360.c`](text/sub_667360.c) | a setter | `0x667360` | - | 12 | **byte-exact on the disc** |
| [`text/sub_667B68.c`](text/sub_667B68.c) | a setter | `0x667B68` | - | 12 | **byte-exact on the disc** |
| [`text/sub_68FF40.c`](text/sub_68FF40.c) | a setter | `0x68FF40` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6907E0.c`](text/sub_6907E0.c) | a setter | `0x6907E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_691768.c`](text/sub_691768.c) | a routine of two calls | `0x691768` | - | 80 | **byte-exact on the disc** |
| [`text/sub_6917B8.c`](text/sub_6917B8.c) | a routine of three calls | `0x6917B8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_694A50.c`](text/sub_694A50.c) | an accessor | `0x694A50` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6950B8.c`](text/sub_6950B8.c) | a routine of two calls | `0x6950B8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_80678.c`](text/sub_80678.c) | an accessor | `0x80678` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5A64D0.c`](text/sub_5A64D0.c) | an accessor | `0x5A64D0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_5AB170.c`](text/sub_5AB170.c) | an accessor with one test | `0x5AB170` | - | 40 | **byte-exact on the disc** |
| [`text/sub_643708.c`](text/sub_643708.c) | a wrapper | `0x643708` | - | 56 | **byte-exact on the disc** |
| [`text/sub_666E00.c`](text/sub_666E00.c) | a routine with one test | `0x666E00` | - | 184 | **byte-exact on the disc** |
| [`text/sub_6687E0.c`](text/sub_6687E0.c) | an accessor | `0x6687E0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_66EAC8.c`](text/sub_66EAC8.c) | a routine of five calls | `0x66EAC8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_66F7A0.c`](text/sub_66F7A0.c) | a routine with one test | `0x66F7A0` | - | 136 | **byte-exact on the disc** |
| [`text/sub_67F2F8.c`](text/sub_67F2F8.c) | a wrapper | `0x67F2F8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6849E0.c`](text/sub_6849E0.c) | a wrapper | `0x6849E0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6A6228.c`](text/sub_6A6228.c) | a routine with two tests | `0x6A6228` | - | 232 | **byte-exact on the disc** |
| [`text/sub_6A7838.c`](text/sub_6A7838.c) | a routine of three calls | `0x6A7838` | - | 88 | **byte-exact on the disc** |
| [`text/sub_6A7C90.c`](text/sub_6A7C90.c) | a wrapper | `0x6A7C90` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6AB540.c`](text/sub_6AB540.c) | a routine with one test | `0x6AB540` | - | 116 | **byte-exact on the disc** |
| [`text/sub_6C8B60.c`](text/sub_6C8B60.c) | a routine with one test | `0x6C8B60` | - | 276 | **byte-exact on the disc** |
| [`text/sub_702FC4.c`](text/sub_702FC4.c) | an accessor | `0x702FC4` | - | 8 | **byte-exact on the disc** |
| [`text/sub_7E3EA8.c`](text/sub_7E3EA8.c) | a routine with one test | `0x7E3EA8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_7E49F0.c`](text/sub_7E49F0.c) | a wrapper | `0x7E49F0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7E4F30.c`](text/sub_7E4F30.c) | a wrapper | `0x7E4F30` | - | 52 | **byte-exact on the disc** |
| [`text/sub_810430.c`](text/sub_810430.c) | a wrapper | `0x810430` | - | 52 | **byte-exact on the disc** |
| [`text/sub_811738.c`](text/sub_811738.c) | a wrapper | `0x811738` | - | 44 | **byte-exact on the disc** |
| [`text/sub_619C8.c`](text/sub_619C8.c) | a routine with one test | `0x619C8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_6D880.c`](text/sub_6D880.c) | a routine with one test | `0x6D880` | - | 112 | **byte-exact on the disc** |
| [`text/sub_CC820.c`](text/sub_CC820.c) | a routine with two tests | `0xCC820` | - | 128 | **byte-exact on the disc** |
| [`text/sub_D7F28.c`](text/sub_D7F28.c) | a routine with one test | `0xD7F28` | - | 80 | **byte-exact on the disc** |
| [`text/sub_283B8.c`](text/sub_283B8.c) | a routine with one test | `0x283B8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_2F88B8.c`](text/sub_2F88B8.c) | a routine of two calls | `0x2F88B8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3A2530.c`](text/sub_3A2530.c) | a wrapper | `0x3A2530` | - | 68 | **byte-exact on the disc** |
| [`text/sub_48F500.c`](text/sub_48F500.c) | a setter | `0x48F500` | - | 12 | **byte-exact on the disc** |
| [`text/sub_48F518.c`](text/sub_48F518.c) | a setter | `0x48F518` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5CE030.c`](text/sub_5CE030.c) | a setter with one test | `0x5CE030` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5F8A50.c`](text/sub_5F8A50.c) | a wrapper | `0x5F8A50` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5FBE68.c`](text/sub_5FBE68.c) | a setter | `0x5FBE68` | - | 12 | **byte-exact on the disc** |
| [`text/sub_605018.c`](text/sub_605018.c) | a setter | `0x605018` | - | 12 | **byte-exact on the disc** |
| [`text/sub_668DF8.c`](text/sub_668DF8.c) | a wrapper | `0x668DF8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_66BAC0.c`](text/sub_66BAC0.c) | a wrapper | `0x66BAC0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_68F4D8.c`](text/sub_68F4D8.c) | a routine of two calls | `0x68F4D8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6952D8.c`](text/sub_6952D8.c) | a routine of two calls | `0x6952D8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_695350.c`](text/sub_695350.c) | a routine of two calls | `0x695350` | - | 120 | **byte-exact on the disc** |
| [`text/sub_6C75D8.c`](text/sub_6C75D8.c) | a wrapper | `0x6C75D8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6C7798.c`](text/sub_6C7798.c) | a wrapper | `0x6C7798` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6C77E0.c`](text/sub_6C77E0.c) | a wrapper | `0x6C77E0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6C7828.c`](text/sub_6C7828.c) | a wrapper | `0x6C7828` | - | 72 | **byte-exact on the disc** |
| [`text/sub_810650.c`](text/sub_810650.c) | a routine of four calls | `0x810650` | - | 120 | **byte-exact on the disc** |
| [`text/sub_81F770.c`](text/sub_81F770.c) | a routine of three calls | `0x81F770` | - | 116 | **byte-exact on the disc** |
| [`text/sub_81F858.c`](text/sub_81F858.c) | a routine of three calls | `0x81F858` | - | 120 | **byte-exact on the disc** |
| [`text/sub_81FA30.c`](text/sub_81FA30.c) | a routine with one test | `0x81FA30` | - | 92 | **byte-exact on the disc** |
| [`text/sub_821358.c`](text/sub_821358.c) | a wrapper | `0x821358` | - | 40 | **byte-exact on the disc** |
| [`text/unit_238610.c`](text/unit_238610.c) | the construction of a file's static objects | `0x238610`, `0x238640` | - | 60 | **byte-exact on the disc** |
| [`text/sub_70E604.c`](text/sub_70E604.c) | an accessor | `0x70E604` | - | 12 | **byte-exact on the disc** |
| [`text/sub_70E610.c`](text/sub_70E610.c) | an accessor | `0x70E610` | - | 12 | **byte-exact on the disc** |
| [`text/sub_728970.c`](text/sub_728970.c) | a setter | `0x728970` | - | 24 | **byte-exact on the disc** |
| [`text/sub_728988.c`](text/sub_728988.c) | a wrapper | `0x728988` | - | 56 | **byte-exact on the disc** |
| [`text/sub_7390E8.c`](text/sub_7390E8.c) | an accessor | `0x7390E8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_73EF14.c`](text/sub_73EF14.c) | an accessor | `0x73EF14` | - | 20 | **byte-exact on the disc** |
| [`text/sub_741D74.c`](text/sub_741D74.c) | a setter | `0x741D74` | - | 24 | **byte-exact on the disc** |
| [`text/sub_741D8C.c`](text/sub_741D8C.c) | a wrapper | `0x741D8C` | - | 56 | **byte-exact on the disc** |
| [`text/sub_76F524.c`](text/sub_76F524.c) | an accessor | `0x76F524` | - | 20 | **byte-exact on the disc** |
| [`text/sub_7A58A0.c`](text/sub_7A58A0.c) | an accessor | `0x7A58A0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_7AD604.c`](text/sub_7AD604.c) | a setter | `0x7AD604` | - | 32 | **byte-exact on the disc** |
| [`text/sub_7AD624.c`](text/sub_7AD624.c) | a setter | `0x7AD624` | - | 32 | **byte-exact on the disc** |
| [`text/sub_7AD644.c`](text/sub_7AD644.c) | a setter | `0x7AD644` | - | 24 | **byte-exact on the disc** |
| [`text/sub_7AD65C.c`](text/sub_7AD65C.c) | a setter | `0x7AD65C` | - | 24 | **byte-exact on the disc** |
| [`text/sub_1C888.c`](text/sub_1C888.c) | a wrapper | `0x1C888` | - | 68 | **byte-exact on the disc** |
| [`text/sub_274E8.c`](text/sub_274E8.c) | a wrapper | `0x274E8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_27528.c`](text/sub_27528.c) | a wrapper | `0x27528` | - | 64 | **byte-exact on the disc** |
| [`text/sub_3C010.c`](text/sub_3C010.c) | a routine of two calls | `0x3C010` | - | 128 | **byte-exact on the disc** |
| [`text/sub_D5C78.c`](text/sub_D5C78.c) | a routine of three calls | `0xD5C78` | - | 124 | **byte-exact on the disc** |
| [`text/sub_DE6A8.c`](text/sub_DE6A8.c) | a wrapper | `0xDE6A8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_11E910.c`](text/sub_11E910.c) | a wrapper | `0x11E910` | - | 76 | **byte-exact on the disc** |
| [`text/sub_17ADD0.c`](text/sub_17ADD0.c) | a routine of two calls | `0x17ADD0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_17DE90.c`](text/sub_17DE90.c) | a wrapper | `0x17DE90` | - | 60 | **byte-exact on the disc** |
| [`text/sub_17E638.c`](text/sub_17E638.c) | a routine of two calls | `0x17E638` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1A6E20.c`](text/sub_1A6E20.c) | a routine of two calls | `0x1A6E20` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1AD9D8.c`](text/sub_1AD9D8.c) | a routine of three calls | `0x1AD9D8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_1ADD08.c`](text/sub_1ADD08.c) | a routine of two calls | `0x1ADD08` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1B8FF8.c`](text/sub_1B8FF8.c) | a routine of two calls | `0x1B8FF8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1BEDA0.c`](text/sub_1BEDA0.c) | a routine of two calls | `0x1BEDA0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1C07B0.c`](text/sub_1C07B0.c) | a routine of two calls | `0x1C07B0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1C41E0.c`](text/sub_1C41E0.c) | a routine of three calls | `0x1C41E0` | - | 132 | **byte-exact on the disc** |
| [`text/sub_1C7628.c`](text/sub_1C7628.c) | a wrapper | `0x1C7628` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1DC0B0.c`](text/sub_1DC0B0.c) | a routine of three calls | `0x1DC0B0` | - | 116 | **byte-exact on the disc** |
| [`text/sub_1DDB78.c`](text/sub_1DDB78.c) | a routine of three calls | `0x1DDB78` | - | 116 | **byte-exact on the disc** |
| [`text/sub_1DDC48.c`](text/sub_1DDC48.c) | a routine of three calls | `0x1DDC48` | - | 116 | **byte-exact on the disc** |
| [`text/sub_1F7D80.c`](text/sub_1F7D80.c) | a wrapper | `0x1F7D80` | - | 60 | **byte-exact on the disc** |
| [`text/sub_2350A8.c`](text/sub_2350A8.c) | a wrapper | `0x2350A8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_242BD8.c`](text/sub_242BD8.c) | a wrapper | `0x242BD8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_2531C8.c`](text/sub_2531C8.c) | a routine of five calls | `0x2531C8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_26CA08.c`](text/sub_26CA08.c) | a wrapper | `0x26CA08` | - | 72 | **byte-exact on the disc** |
| [`text/sub_272668.c`](text/sub_272668.c) | a routine of six calls | `0x272668` | - | 148 | **byte-exact on the disc** |
| [`text/sub_272700.c`](text/sub_272700.c) | a routine of six calls | `0x272700` | - | 148 | **byte-exact on the disc** |
| [`text/sub_273CF0.c`](text/sub_273CF0.c) | a routine of three calls | `0x273CF0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_300190.c`](text/sub_300190.c) | a routine of three calls | `0x300190` | - | 132 | **byte-exact on the disc** |
| [`text/sub_361188.c`](text/sub_361188.c) | a wrapper | `0x361188` | - | 80 | **byte-exact on the disc** |
| [`text/sub_3765B8.c`](text/sub_3765B8.c) | a routine of three calls | `0x3765B8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_376A48.c`](text/sub_376A48.c) | a routine of two calls | `0x376A48` | - | 120 | **byte-exact on the disc** |
| [`text/sub_377670.c`](text/sub_377670.c) | a routine of two calls | `0x377670` | - | 120 | **byte-exact on the disc** |
| [`text/sub_37B848.c`](text/sub_37B848.c) | a routine of three calls | `0x37B848` | - | 140 | **byte-exact on the disc** |
| [`text/sub_37BBD8.c`](text/sub_37BBD8.c) | a routine of four calls | `0x37BBD8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_37FB08.c`](text/sub_37FB08.c) | a routine of four calls | `0x37FB08` | - | 136 | **byte-exact on the disc** |
| [`text/sub_3840F0.c`](text/sub_3840F0.c) | a routine of three calls | `0x3840F0` | - | 116 | **byte-exact on the disc** |
| [`text/sub_384A48.c`](text/sub_384A48.c) | a routine of three calls | `0x384A48` | - | 140 | **byte-exact on the disc** |
| [`text/sub_384E00.c`](text/sub_384E00.c) | a routine of four calls | `0x384E00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_3A12A8.c`](text/sub_3A12A8.c) | a routine of two calls | `0x3A12A8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_3C5638.c`](text/sub_3C5638.c) | a routine of two calls | `0x3C5638` | - | 120 | **byte-exact on the disc** |
| [`text/sub_3C5890.c`](text/sub_3C5890.c) | a routine of two calls | `0x3C5890` | - | 112 | **byte-exact on the disc** |
| [`text/sub_4343F8.c`](text/sub_4343F8.c) | a routine of three calls | `0x4343F8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_436880.c`](text/sub_436880.c) | a routine of two calls | `0x436880` | - | 128 | **byte-exact on the disc** |
| [`text/sub_43B230.c`](text/sub_43B230.c) | a routine of three calls | `0x43B230` | - | 116 | **byte-exact on the disc** |
| [`text/sub_443918.c`](text/sub_443918.c) | a routine of two calls | `0x443918` | - | 116 | **byte-exact on the disc** |
| [`text/sub_446188.c`](text/sub_446188.c) | a routine of three calls | `0x446188` | - | 132 | **byte-exact on the disc** |
| [`text/sub_451058.c`](text/sub_451058.c) | a routine of three calls | `0x451058` | - | 124 | **byte-exact on the disc** |
| [`text/sub_457C48.c`](text/sub_457C48.c) | a routine of three calls | `0x457C48` | - | 132 | **byte-exact on the disc** |
| [`text/sub_45B770.c`](text/sub_45B770.c) | a wrapper | `0x45B770` | - | 72 | **byte-exact on the disc** |
| [`text/sub_45BFD8.c`](text/sub_45BFD8.c) | a wrapper | `0x45BFD8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_45C020.c`](text/sub_45C020.c) | a wrapper | `0x45C020` | - | 72 | **byte-exact on the disc** |
| [`text/sub_45C068.c`](text/sub_45C068.c) | a wrapper | `0x45C068` | - | 72 | **byte-exact on the disc** |
| [`text/sub_4612F8.c`](text/sub_4612F8.c) | a routine of three calls | `0x4612F8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_471250.c`](text/sub_471250.c) | a wrapper | `0x471250` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5547B8.c`](text/sub_5547B8.c) | a wrapper | `0x5547B8` | - | 204 | **byte-exact on the disc** |
| [`text/sub_5BADC0.c`](text/sub_5BADC0.c) | a routine of two calls | `0x5BADC0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BAE10.c`](text/sub_5BAE10.c) | a wrapper | `0x5BAE10` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BAE48.c`](text/sub_5BAE48.c) | a wrapper | `0x5BAE48` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BB368.c`](text/sub_5BB368.c) | a routine of two calls | `0x5BB368` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BB3B8.c`](text/sub_5BB3B8.c) | a wrapper | `0x5BB3B8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BB648.c`](text/sub_5BB648.c) | a routine of two calls | `0x5BB648` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BB698.c`](text/sub_5BB698.c) | a wrapper | `0x5BB698` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BB6D0.c`](text/sub_5BB6D0.c) | a wrapper | `0x5BB6D0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BE9F8.c`](text/sub_5BE9F8.c) | a wrapper | `0x5BE9F8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_5C06D8.c`](text/sub_5C06D8.c) | a wrapper | `0x5C06D8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5C0780.c`](text/sub_5C0780.c) | a wrapper | `0x5C0780` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5C59E8.c`](text/sub_5C59E8.c) | a routine of three calls | `0x5C59E8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_5F2A78.c`](text/sub_5F2A78.c) | a wrapper | `0x5F2A78` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5F2AC8.c`](text/sub_5F2AC8.c) | a wrapper | `0x5F2AC8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_61E310.c`](text/sub_61E310.c) | a wrapper | `0x61E310` | - | 72 | **byte-exact on the disc** |
| [`text/sub_667758.c`](text/sub_667758.c) | a routine of four calls | `0x667758` | - | 204 | **byte-exact on the disc** |
| [`text/sub_6E289C.c`](text/sub_6E289C.c) | a wrapper | `0x6E289C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_7A6820.c`](text/sub_7A6820.c) | a wrapper | `0x7A6820` | - | 52 | **byte-exact on the disc** |
| [`text/unit_1E31E8.c`](text/unit_1E31E8.c) | two functions of one source file | `0x1E31E8`, `0x1E6998` | - | 288 | **byte-exact on the disc** |
| [`text/unit_33A628.c`](text/unit_33A628.c) | two functions of one source file | `0x33A628`, `0x33ACE0` | - | 148 | **byte-exact on the disc** |
| [`text/sub_253158.c`](text/sub_253158.c) | an empty function | `0x253158` | - | 4 | **byte-exact on the disc** |
| [`text/sub_253248.c`](text/sub_253248.c) | a routine of five calls | `0x253248` | - | 124 | **byte-exact on the disc** |
| [`text/sub_25AC78.c`](text/sub_25AC78.c) | an empty function | `0x25AC78` | - | 4 | **byte-exact on the disc** |
| [`text/sub_25AC80.c`](text/sub_25AC80.c) | an empty function | `0x25AC80` | - | 4 | **byte-exact on the disc** |
| [`text/sub_25AC88.c`](text/sub_25AC88.c) | an empty function | `0x25AC88` | - | 4 | **byte-exact on the disc** |
| [`text/sub_25AC90.c`](text/sub_25AC90.c) | an empty function | `0x25AC90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_25FE00.c`](text/sub_25FE00.c) | an empty function | `0x25FE00` | - | 4 | **byte-exact on the disc** |
| [`text/sub_261528.c`](text/sub_261528.c) | an empty function | `0x261528` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2624A8.c`](text/sub_2624A8.c) | an empty function | `0x2624A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_262D38.c`](text/sub_262D38.c) | an empty function | `0x262D38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_263DE0.c`](text/sub_263DE0.c) | a setter | `0x263DE0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_264FC8.c`](text/sub_264FC8.c) | an empty function | `0x264FC8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2666B0.c`](text/sub_2666B0.c) | an empty function | `0x2666B0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_26A220.c`](text/sub_26A220.c) | a setter | `0x26A220` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2715B8.c`](text/sub_2715B8.c) | a wrapper | `0x2715B8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_273F40.c`](text/sub_273F40.c) | a setter | `0x273F40` | - | 8 | **byte-exact on the disc** |
| [`text/sub_274778.c`](text/sub_274778.c) | a routine of two calls | `0x274778` | - | 104 | **byte-exact on the disc** |
| [`text/sub_275240.c`](text/sub_275240.c) | a wrapper | `0x275240` | - | 40 | **byte-exact on the disc** |
| [`text/sub_276C58.c`](text/sub_276C58.c) | an accessor | `0x276C58` | - | 8 | **byte-exact on the disc** |
| [`text/sub_276CA8.c`](text/sub_276CA8.c) | a setter | `0x276CA8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2DD4D8.c`](text/sub_2DD4D8.c) | a wrapper | `0x2DD4D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2DEDD8.c`](text/sub_2DEDD8.c) | an empty function | `0x2DEDD8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2E05E0.c`](text/sub_2E05E0.c) | a routine of three calls | `0x2E05E0` | - | 148 | **byte-exact on the disc** |
| [`text/sub_2E1C98.c`](text/sub_2E1C98.c) | an empty function | `0x2E1C98` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2E1CA0.c`](text/sub_2E1CA0.c) | a wrapper | `0x2E1CA0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2EBF30.c`](text/sub_2EBF30.c) | an empty function | `0x2EBF30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2EBF38.c`](text/sub_2EBF38.c) | an empty function | `0x2EBF38` | - | 4 | **byte-exact on the disc** |
| [`text/sub_2F9AD0.c`](text/sub_2F9AD0.c) | a setter | `0x2F9AD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2FB7D0.c`](text/sub_2FB7D0.c) | a wrapper | `0x2FB7D0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FB7F8.c`](text/sub_2FB7F8.c) | a wrapper | `0x2FB7F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2FD300.c`](text/sub_2FD300.c) | a wrapper | `0x2FD300` | - | 60 | **byte-exact on the disc** |
| [`text/sub_2FFD68.c`](text/sub_2FFD68.c) | a setter | `0x2FFD68` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3028E8.c`](text/sub_3028E8.c) | an empty function | `0x3028E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_303108.c`](text/sub_303108.c) | an empty function | `0x303108` | - | 4 | **byte-exact on the disc** |
| [`text/sub_303558.c`](text/sub_303558.c) | an accessor | `0x303558` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3044A8.c`](text/sub_3044A8.c) | an empty function | `0x3044A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3047D0.c`](text/sub_3047D0.c) | an empty function | `0x3047D0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3047D8.c`](text/sub_3047D8.c) | an empty function | `0x3047D8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_305818.c`](text/sub_305818.c) | an empty function | `0x305818` | - | 4 | **byte-exact on the disc** |
| [`text/sub_306CA8.c`](text/sub_306CA8.c) | an empty function | `0x306CA8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_307380.c`](text/sub_307380.c) | an empty function | `0x307380` | - | 4 | **byte-exact on the disc** |
| [`text/sub_308000.c`](text/sub_308000.c) | an empty function | `0x308000` | - | 4 | **byte-exact on the disc** |
| [`text/sub_308100.c`](text/sub_308100.c) | a wrapper | `0x308100` | - | 60 | **byte-exact on the disc** |
| [`text/sub_308610.c`](text/sub_308610.c) | an empty function | `0x308610` | - | 4 | **byte-exact on the disc** |
| [`text/sub_33CC08.c`](text/sub_33CC08.c) | an empty function | `0x33CC08` | - | 4 | **byte-exact on the disc** |
| [`text/sub_33EA48.c`](text/sub_33EA48.c) | an empty function | `0x33EA48` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3412F8.c`](text/sub_3412F8.c) | a routine of three calls | `0x3412F8` | - | 116 | **byte-exact on the disc** |
| [`text/sub_342070.c`](text/sub_342070.c) | a routine of three calls | `0x342070` | - | 112 | **byte-exact on the disc** |
| [`text/sub_35E240.c`](text/sub_35E240.c) | a wrapper | `0x35E240` | - | 40 | **byte-exact on the disc** |
| [`text/sub_361E50.c`](text/sub_361E50.c) | a setter | `0x361E50` | - | 12 | **byte-exact on the disc** |
| [`text/sub_364E90.c`](text/sub_364E90.c) | a setter | `0x364E90` | - | 24 | **byte-exact on the disc** |
| [`text/sub_364EF8.c`](text/sub_364EF8.c) | a wrapper | `0x364EF8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_368F90.c`](text/sub_368F90.c) | a routine of two calls | `0x368F90` | - | 128 | **byte-exact on the disc** |
| [`text/sub_369210.c`](text/sub_369210.c) | a routine of two calls | `0x369210` | - | 88 | **byte-exact on the disc** |
| [`text/sub_3697C8.c`](text/sub_3697C8.c) | a routine of two calls | `0x3697C8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_370B10.c`](text/sub_370B10.c) | a wrapper | `0x370B10` | - | 68 | **byte-exact on the disc** |
| [`text/sub_375E10.c`](text/sub_375E10.c) | an initialiser | `0x375E10` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3854B0.c`](text/sub_3854B0.c) | a routine of two calls | `0x3854B0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_385870.c`](text/sub_385870.c) | a wrapper | `0x385870` | - | 68 | **byte-exact on the disc** |
| [`text/sub_38A2F8.c`](text/sub_38A2F8.c) | an accessor | `0x38A2F8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_38AC38.c`](text/sub_38AC38.c) | a setter | `0x38AC38` | - | 8 | **byte-exact on the disc** |
| [`text/sub_39B2E0.c`](text/sub_39B2E0.c) | an empty function | `0x39B2E0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39DE10.c`](text/sub_39DE10.c) | an initialiser | `0x39DE10` | - | 32 | **byte-exact on the disc** |
| [`text/sub_39EE20.c`](text/sub_39EE20.c) | an empty function | `0x39EE20` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39EE28.c`](text/sub_39EE28.c) | an empty function | `0x39EE28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39EE30.c`](text/sub_39EE30.c) | an empty function | `0x39EE30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39EE38.c`](text/sub_39EE38.c) | a wrapper | `0x39EE38` | - | 72 | **byte-exact on the disc** |
| [`text/sub_39EE80.c`](text/sub_39EE80.c) | a setter | `0x39EE80` | - | 12 | **byte-exact on the disc** |
| [`text/sub_39EE90.c`](text/sub_39EE90.c) | an empty function | `0x39EE90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39EE98.c`](text/sub_39EE98.c) | an empty function | `0x39EE98` | - | 4 | **byte-exact on the disc** |
| [`text/sub_39EEA0.c`](text/sub_39EEA0.c) | a setter | `0x39EEA0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_39EEF0.c`](text/sub_39EEF0.c) | a setter | `0x39EEF0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A01A8.c`](text/sub_3A01A8.c) | an empty function | `0x3A01A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A01B0.c`](text/sub_3A01B0.c) | an empty function | `0x3A01B0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A22B0.c`](text/sub_3A22B0.c) | an empty function | `0x3A22B0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3A22B8.c`](text/sub_3A22B8.c) | a wrapper | `0x3A22B8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A2728.c`](text/sub_3A2728.c) | a setter | `0x3A2728` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3A2730.c`](text/sub_3A2730.c) | a setter | `0x3A2730` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3AAA10.c`](text/sub_3AAA10.c) | a setter | `0x3AAA10` | - | 16 | **byte-exact on the disc** |
| [`text/sub_3B1268.c`](text/sub_3B1268.c) | a setter | `0x3B1268` | - | 8 | **byte-exact on the disc** |
| [`text/sub_3BEA00.c`](text/sub_3BEA00.c) | a setter | `0x3BEA00` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3BEA78.c`](text/sub_3BEA78.c) | a wrapper | `0x3BEA78` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3C2FB0.c`](text/sub_3C2FB0.c) | an empty function | `0x3C2FB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3C4F80.c`](text/sub_3C4F80.c) | a setter | `0x3C4F80` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3CB220.c`](text/sub_3CB220.c) | a wrapper | `0x3CB220` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3CCF10.c`](text/sub_3CCF10.c) | a wrapper | `0x3CCF10` | - | 80 | **byte-exact on the disc** |
| [`text/sub_3D20E8.c`](text/sub_3D20E8.c) | an empty function | `0x3D20E8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3D20F0.c`](text/sub_3D20F0.c) | an empty function | `0x3D20F0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_3D2100.c`](text/sub_3D2100.c) | an accessor | `0x3D2100` | - | 8 | **byte-exact on the disc** |
| [`text/sub_429614.c`](text/sub_429614.c) | a setter | `0x429614` | - | 16 | **byte-exact on the disc** |
| [`text/sub_429684.c`](text/sub_429684.c) | a setter | `0x429684` | - | 12 | **byte-exact on the disc** |
| [`text/sub_42DAB0.c`](text/sub_42DAB0.c) | an empty function | `0x42DAB0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_42DB20.c`](text/sub_42DB20.c) | a wrapper | `0x42DB20` | - | 36 | **byte-exact on the disc** |
| [`text/sub_42DB90.c`](text/sub_42DB90.c) | an empty function | `0x42DB90` | - | 4 | **byte-exact on the disc** |
| [`text/sub_42DC00.c`](text/sub_42DC00.c) | a wrapper | `0x42DC00` | - | 36 | **byte-exact on the disc** |
| [`text/sub_42DC70.c`](text/sub_42DC70.c) | an empty function | `0x42DC70` | - | 4 | **byte-exact on the disc** |
| [`text/sub_441748.c`](text/sub_441748.c) | a wrapper | `0x441748` | - | 84 | **byte-exact on the disc** |
| [`text/sub_4417F8.c`](text/sub_4417F8.c) | a wrapper | `0x4417F8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_4440E8.c`](text/sub_4440E8.c) | a wrapper | `0x4440E8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_446E18.c`](text/sub_446E18.c) | a wrapper | `0x446E18` | - | 76 | **byte-exact on the disc** |
| [`text/sub_447D68.c`](text/sub_447D68.c) | an empty function | `0x447D68` | - | 4 | **byte-exact on the disc** |
| [`text/sub_448F38.c`](text/sub_448F38.c) | a setter | `0x448F38` | - | 12 | **byte-exact on the disc** |
| [`text/sub_448F60.c`](text/sub_448F60.c) | an empty function | `0x448F60` | - | 4 | **byte-exact on the disc** |
| [`text/sub_448FD0.c`](text/sub_448FD0.c) | a wrapper | `0x448FD0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_44B610.c`](text/sub_44B610.c) | a wrapper | `0x44B610` | - | 44 | **byte-exact on the disc** |
| [`text/sub_44CD08.c`](text/sub_44CD08.c) | an empty function | `0x44CD08` | - | 4 | **byte-exact on the disc** |
| [`text/sub_44CD10.c`](text/sub_44CD10.c) | an empty function | `0x44CD10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_44D900.c`](text/sub_44D900.c) | a setter | `0x44D900` | - | 8 | **byte-exact on the disc** |
| [`text/sub_44FED0.c`](text/sub_44FED0.c) | a wrapper | `0x44FED0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_453C28.c`](text/sub_453C28.c) | an empty function | `0x453C28` | - | 4 | **byte-exact on the disc** |
| [`text/sub_454370.c`](text/sub_454370.c) | an empty function | `0x454370` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4543C0.c`](text/sub_4543C0.c) | an empty function | `0x4543C0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_454648.c`](text/sub_454648.c) | an accessor | `0x454648` | - | 8 | **byte-exact on the disc** |
| [`text/sub_456260.c`](text/sub_456260.c) | an empty function | `0x456260` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4563A8.c`](text/sub_4563A8.c) | an empty function | `0x4563A8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4563B0.c`](text/sub_4563B0.c) | a wrapper | `0x4563B0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4583B8.c`](text/sub_4583B8.c) | a setter | `0x4583B8` | - | 8 | **byte-exact on the disc** |
| [`text/sub_459DE0.c`](text/sub_459DE0.c) | a setter | `0x459DE0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_45A490.c`](text/sub_45A490.c) | a setter | `0x45A490` | - | 12 | **byte-exact on the disc** |
| [`text/sub_46A668.c`](text/sub_46A668.c) | an accessor | `0x46A668` | - | 12 | **byte-exact on the disc** |
| [`text/sub_46AAF8.c`](text/sub_46AAF8.c) | a wrapper | `0x46AAF8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_4727A0.c`](text/sub_4727A0.c) | a routine of two calls | `0x4727A0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_473EF8.c`](text/sub_473EF8.c) | a wrapper | `0x473EF8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_47A2A0.c`](text/sub_47A2A0.c) | an empty function | `0x47A2A0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_47AAF0.c`](text/sub_47AAF0.c) | a routine of three calls | `0x47AAF0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_47EEF0.c`](text/sub_47EEF0.c) | an empty function | `0x47EEF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_489C18.c`](text/sub_489C18.c) | an empty function | `0x489C18` | - | 4 | **byte-exact on the disc** |
| [`text/sub_48D740.c`](text/sub_48D740.c) | an empty function | `0x48D740` | - | 4 | **byte-exact on the disc** |
| [`text/sub_491BF0.c`](text/sub_491BF0.c) | an accessor | `0x491BF0` | - | 8 | **byte-exact on the disc** |
| [`text/sub_491BF8.c`](text/sub_491BF8.c) | an empty function | `0x491BF8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_495220.c`](text/sub_495220.c) | a setter | `0x495220` | - | 8 | **byte-exact on the disc** |
| [`text/sub_49D958.c`](text/sub_49D958.c) | an empty function | `0x49D958` | - | 4 | **byte-exact on the disc** |
| [`text/sub_49D960.c`](text/sub_49D960.c) | an empty function | `0x49D960` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4BDFF8.c`](text/sub_4BDFF8.c) | an empty function | `0x4BDFF8` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4BE1E0.c`](text/sub_4BE1E0.c) | a routine of four calls | `0x4BE1E0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_4EE890.c`](text/sub_4EE890.c) | an empty function | `0x4EE890` | - | 4 | **byte-exact on the disc** |
| [`text/sub_4F32B0.c`](text/sub_4F32B0.c) | a wrapper | `0x4F32B0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_4F4268.c`](text/sub_4F4268.c) | an accessor | `0x4F4268` | - | 12 | **byte-exact on the disc** |
| [`text/sub_53B418.c`](text/sub_53B418.c) | a setter | `0x53B418` | - | 44 | **byte-exact on the disc** |
| [`text/sub_542280.c`](text/sub_542280.c) | an empty function | `0x542280` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5A0788.c`](text/sub_5A0788.c) | a setter | `0x5A0788` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5A0818.c`](text/sub_5A0818.c) | a setter | `0x5A0818` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5A0858.c`](text/sub_5A0858.c) | a setter | `0x5A0858` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5A09A0.c`](text/sub_5A09A0.c) | a setter | `0x5A09A0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5A0A08.c`](text/sub_5A0A08.c) | a setter | `0x5A0A08` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5A0AC0.c`](text/sub_5A0AC0.c) | a setter | `0x5A0AC0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5A0B68.c`](text/sub_5A0B68.c) | a setter | `0x5A0B68` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5A0CC8.c`](text/sub_5A0CC8.c) | a setter | `0x5A0CC8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5BB928.c`](text/sub_5BB928.c) | a wrapper | `0x5BB928` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5BBB30.c`](text/sub_5BBB30.c) | an empty function | `0x5BBB30` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BBBA0.c`](text/sub_5BBBA0.c) | a routine of two calls | `0x5BBBA0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BBBF0.c`](text/sub_5BBBF0.c) | a wrapper | `0x5BBBF0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BBC60.c`](text/sub_5BBC60.c) | a setter | `0x5BBC60` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5BC158.c`](text/sub_5BC158.c) | an empty function | `0x5BC158` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BE308.c`](text/sub_5BE308.c) | an empty function | `0x5BE308` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5BE310.c`](text/sub_5BE310.c) | an empty function | `0x5BE310` | - | 4 | **byte-exact on the disc** |
| [`text/sub_5FBEF0.c`](text/sub_5FBEF0.c) | an empty function | `0x5FBEF0` | - | 4 | **byte-exact on the disc** |
| [`text/sub_61E018.c`](text/sub_61E018.c) | a setter | `0x61E018` | - | 12 | **byte-exact on the disc** |
| [`text/sub_61E1D8.c`](text/sub_61E1D8.c) | an initialiser | `0x61E1D8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_61E200.c`](text/sub_61E200.c) | an initialiser | `0x61E200` | - | 36 | **byte-exact on the disc** |
| [`text/sub_61E228.c`](text/sub_61E228.c) | an accessor | `0x61E228` | - | 8 | **byte-exact on the disc** |
| [`text/sub_62DD10.c`](text/sub_62DD10.c) | an empty function | `0x62DD10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_63BC88.c`](text/sub_63BC88.c) | a wrapper | `0x63BC88` | - | 40 | **byte-exact on the disc** |
| [`text/sub_63BD18.c`](text/sub_63BD18.c) | a routine of two calls | `0x63BD18` | - | 96 | **byte-exact on the disc** |
| [`text/sub_63BFF0.c`](text/sub_63BFF0.c) | a setter | `0x63BFF0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63C000.c`](text/sub_63C000.c) | a setter | `0x63C000` | - | 16 | **byte-exact on the disc** |
| [`text/sub_63C3E8.c`](text/sub_63C3E8.c) | an accessor | `0x63C3E8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63C460.c`](text/sub_63C460.c) | a routine of three calls | `0x63C460` | - | 128 | **byte-exact on the disc** |
| [`text/sub_641E40.c`](text/sub_641E40.c) | an empty function | `0x641E40` | - | 4 | **byte-exact on the disc** |
| [`text/sub_658D10.c`](text/sub_658D10.c) | an empty function | `0x658D10` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6590F0.c`](text/sub_6590F0.c) | a wrapper | `0x6590F0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_690488.c`](text/sub_690488.c) | an accessor | `0x690488` | - | 8 | **byte-exact on the disc** |
| [`text/sub_693E90.c`](text/sub_693E90.c) | a wrapper | `0x693E90` | - | 44 | **byte-exact on the disc** |
| [`text/sub_694C80.c`](text/sub_694C80.c) | a wrapper | `0x694C80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_6B7A60.c`](text/sub_6B7A60.c) | a setter | `0x6B7A60` | - | 8 | **byte-exact on the disc** |
| [`text/sub_6B7A68.c`](text/sub_6B7A68.c) | an empty function | `0x6B7A68` | - | 4 | **byte-exact on the disc** |
| [`text/sub_6B7A70.c`](text/sub_6B7A70.c) | a setter | `0x6B7A70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6B7B08.c`](text/sub_6B7B08.c) | a wrapper | `0x6B7B08` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6BF740.c`](text/sub_6BF740.c) | an accessor | `0x6BF740` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6ED168.c`](text/sub_6ED168.c) | a setter | `0x6ED168` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6ED1E0.c`](text/sub_6ED1E0.c) | an accessor | `0x6ED1E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6F29BC.c`](text/sub_6F29BC.c) | a wrapper | `0x6F29BC` | - | 40 | **byte-exact on the disc** |
| [`text/sub_73ED28.c`](text/sub_73ED28.c) | a setter | `0x73ED28` | - | 24 | **byte-exact on the disc** |
| [`text/sub_73ED40.c`](text/sub_73ED40.c) | a wrapper | `0x73ED40` | - | 56 | **byte-exact on the disc** |
| [`text/sub_78AB64.c`](text/sub_78AB64.c) | a setter | `0x78AB64` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7ABC2C.c`](text/sub_7ABC2C.c) | a setter | `0x7ABC2C` | - | 20 | **byte-exact on the disc** |
| [`text/sub_81E540.c`](text/sub_81E540.c) | a wrapper | `0x81E540` | - | 64 | **byte-exact on the disc** |
| [`text/sub_8306D8.c`](text/sub_8306D8.c) | a setter | `0x8306D8` | - | 12 | **byte-exact on the disc** |
| [`text/unit_39D960.c`](text/unit_39D960.c) | two functions of one source file | `0x39D960`, `0x39D9B0` | - | 84 | **byte-exact on the disc** |
| [`text/unit_832970.c`](text/unit_832970.c) | ten functions of one source file | `0x832970`, `0x832980`, `0x8329C8`, `0x8329E0`, `0x8329F8`, `0x832A40`, `0x832A58`, `0x832A70`, `0x832AB8`, `0x832AD0` | - | 348 | **byte-exact on the disc** |
| [`text/sub_265448.c`](text/sub_265448.c) | a setter with one test | `0x265448` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2654D8.c`](text/sub_2654D8.c) | a routine with one test | `0x2654D8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_2685A0.c`](text/sub_2685A0.c) | an accessor with one test | `0x2685A0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_277418.c`](text/sub_277418.c) | an accessor with one test | `0x277418` | - | 56 | **byte-exact on the disc** |
| [`text/sub_2E4768.c`](text/sub_2E4768.c) | a routine with one test | `0x2E4768` | - | 196 | **byte-exact on the disc** |
| [`text/sub_2F25C8.c`](text/sub_2F25C8.c) | a routine with one test | `0x2F25C8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_2F3C60.c`](text/sub_2F3C60.c) | an accessor with one test | `0x2F3C60` | - | 28 | **byte-exact on the disc** |
| [`text/sub_308570.c`](text/sub_308570.c) | a routine with one test | `0x308570` | - | 68 | **byte-exact on the disc** |
| [`text/sub_349208.c`](text/sub_349208.c) | an accessor with one test | `0x349208` | - | 48 | **byte-exact on the disc** |
| [`text/sub_34C030.c`](text/sub_34C030.c) | an accessor with one test | `0x34C030` | - | 40 | **byte-exact on the disc** |
| [`text/sub_3574D0.c`](text/sub_3574D0.c) | an accessor with one test | `0x3574D0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_35D480.c`](text/sub_35D480.c) | a setter with a loop and one test | `0x35D480` | - | 56 | **byte-exact on the disc** |
| [`text/sub_35DE08.c`](text/sub_35DE08.c) | an accessor with two tests | `0x35DE08` | - | 64 | **byte-exact on the disc** |
| [`text/sub_35E070.c`](text/sub_35E070.c) | a setter with a loop | `0x35E070` | - | 56 | **byte-exact on the disc** |
| [`text/sub_35E268.c`](text/sub_35E268.c) | a routine with two tests | `0x35E268` | - | 96 | **byte-exact on the disc** |
| [`text/sub_364EA8.c`](text/sub_364EA8.c) | a setter with two tests | `0x364EA8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_364F40.c`](text/sub_364F40.c) | an accessor with one test | `0x364F40` | - | 32 | **byte-exact on the disc** |
| [`text/sub_369188.c`](text/sub_369188.c) | a routine with one test | `0x369188` | - | 64 | **byte-exact on the disc** |
| [`text/sub_369B48.c`](text/sub_369B48.c) | a setter with one test | `0x369B48` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3769C0.c`](text/sub_3769C0.c) | an accessor with one test | `0x3769C0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3841F8.c`](text/sub_3841F8.c) | a routine with one test | `0x3841F8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_392FF0.c`](text/sub_392FF0.c) | a setter with one test | `0x392FF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_398738.c`](text/sub_398738.c) | a routine with one test | `0x398738` | - | 128 | **byte-exact on the disc** |
| [`text/sub_39DD48.c`](text/sub_39DD48.c) | a routine with one test | `0x39DD48` | - | 128 | **byte-exact on the disc** |
| [`text/sub_3A2708.c`](text/sub_3A2708.c) | an accessor with one test | `0x3A2708` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3A2748.c`](text/sub_3A2748.c) | an accessor with one test | `0x3A2748` | - | 32 | **byte-exact on the disc** |
| [`text/sub_3A3710.c`](text/sub_3A3710.c) | an accessor with one test | `0x3A3710` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3B5BD0.c`](text/sub_3B5BD0.c) | an accessor with one test | `0x3B5BD0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3BAD48.c`](text/sub_3BAD48.c) | an accessor with two tests | `0x3BAD48` | - | 48 | **byte-exact on the disc** |
| [`text/sub_3CB3F8.c`](text/sub_3CB3F8.c) | a setter with one test | `0x3CB3F8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3D1FF0.c`](text/sub_3D1FF0.c) | an accessor with one test | `0x3D1FF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_433568.c`](text/sub_433568.c) | an accessor with one test | `0x433568` | - | 28 | **byte-exact on the disc** |
| [`text/sub_449050.c`](text/sub_449050.c) | a routine with one test | `0x449050` | - | 240 | **byte-exact on the disc** |
| [`text/sub_453028.c`](text/sub_453028.c) | a routine with one test | `0x453028` | - | 152 | **byte-exact on the disc** |
| [`text/sub_4536D0.c`](text/sub_4536D0.c) | a routine with one test | `0x4536D0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_454920.c`](text/sub_454920.c) | an accessor with one test | `0x454920` | - | 40 | **byte-exact on the disc** |
| [`text/sub_462F10.c`](text/sub_462F10.c) | an accessor with two tests | `0x462F10` | - | 64 | **byte-exact on the disc** |
| [`text/sub_4704B0.c`](text/sub_4704B0.c) | a routine with one test | `0x4704B0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_483758.c`](text/sub_483758.c) | an accessor with one test | `0x483758` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5C41F8.c`](text/sub_5C41F8.c) | a routine with one test | `0x5C41F8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5C99C8.c`](text/sub_5C99C8.c) | a routine with one test | `0x5C99C8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_639890.c`](text/sub_639890.c) | a routine with one test | `0x639890` | - | 80 | **byte-exact on the disc** |
| [`text/sub_63BD78.c`](text/sub_63BD78.c) | an accessor with one test | `0x63BD78` | - | 28 | **byte-exact on the disc** |
| [`text/sub_692C70.c`](text/sub_692C70.c) | an accessor with one test | `0x692C70` | - | 36 | **byte-exact on the disc** |
| [`text/sub_693F28.c`](text/sub_693F28.c) | an accessor with one test | `0x693F28` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6B7918.c`](text/sub_6B7918.c) | a routine with one test | `0x6B7918` | - | 312 | **byte-exact on the disc** |
| [`text/unit_253160.c`](text/unit_253160.c) | the construction of a file's static objects | `0x253160`, `0x2531B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_253EB0.c`](text/unit_253EB0.c) | the construction of a file's static objects | `0x253EB0`, `0x253F08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2556F8.c`](text/unit_2556F8.c) | the construction of a file's static objects | `0x2556F8`, `0x255750` | - | 104 | **byte-exact on the disc** |
| [`text/unit_257570.c`](text/unit_257570.c) | the construction of a file's static objects | `0x257570`, `0x2575C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2594B0.c`](text/unit_2594B0.c) | the construction of a file's static objects | `0x2594B0`, `0x259508` | - | 104 | **byte-exact on the disc** |
| [`text/unit_25A7B8.c`](text/unit_25A7B8.c) | the construction of a file's static objects | `0x25A7B8`, `0x25A810` | - | 104 | **byte-exact on the disc** |
| [`text/unit_25AC98.c`](text/unit_25AC98.c) | the construction of a file's static objects | `0x25AC98`, `0x25ACF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_25E8D0.c`](text/unit_25E8D0.c) | the construction of a file's static objects | `0x25E8D0`, `0x25E928` | - | 104 | **byte-exact on the disc** |
| [`text/unit_25EAC8.c`](text/unit_25EAC8.c) | the construction of a file's static objects | `0x25EAC8`, `0x25EB20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_25FE08.c`](text/unit_25FE08.c) | the construction of a file's static objects | `0x25FE08`, `0x25FE60` | - | 104 | **byte-exact on the disc** |
| [`text/unit_261558.c`](text/unit_261558.c) | the construction of a file's static objects | `0x261558`, `0x2615B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2624B0.c`](text/unit_2624B0.c) | the construction of a file's static objects | `0x2624B0`, `0x262508` | - | 104 | **byte-exact on the disc** |
| [`text/unit_262818.c`](text/unit_262818.c) | the construction of a file's static objects | `0x262818`, `0x262870` | - | 104 | **byte-exact on the disc** |
| [`text/unit_262D40.c`](text/unit_262D40.c) | the construction of a file's static objects | `0x262D40`, `0x262D98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_263DE8.c`](text/unit_263DE8.c) | the construction of a file's static objects | `0x263DE8`, `0x263E40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_264FD0.c`](text/unit_264FD0.c) | the construction of a file's static objects | `0x264FD0`, `0x265028` | - | 104 | **byte-exact on the disc** |
| [`text/unit_265470.c`](text/unit_265470.c) | the construction of a file's static objects | `0x265470`, `0x2654C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_265EA8.c`](text/unit_265EA8.c) | the construction of a file's static objects | `0x265EA8`, `0x265F00` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2666B8.c`](text/unit_2666B8.c) | the construction of a file's static objects | `0x2666B8`, `0x266710` | - | 104 | **byte-exact on the disc** |
| [`text/unit_267940.c`](text/unit_267940.c) | the construction of a file's static objects | `0x267940`, `0x267998` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2685C0.c`](text/unit_2685C0.c) | the construction of a file's static objects | `0x2685C0`, `0x268618` | - | 104 | **byte-exact on the disc** |
| [`text/unit_26A2D0.c`](text/unit_26A2D0.c) | the construction of a file's static objects | `0x26A2D0`, `0x26A328` | - | 104 | **byte-exact on the disc** |
| [`text/unit_26C1B8.c`](text/unit_26C1B8.c) | the construction of a file's static objects | `0x26C1B8`, `0x26C210` | - | 104 | **byte-exact on the disc** |
| [`text/unit_26C9A0.c`](text/unit_26C9A0.c) | the construction of a file's static objects | `0x26C9A0`, `0x26C9F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_271550.c`](text/unit_271550.c) | the construction of a file's static objects | `0x271550`, `0x2715A8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_273F48.c`](text/unit_273F48.c) | the construction of a file's static objects | `0x273F48`, `0x273FA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2746A8.c`](text/unit_2746A8.c) | the construction of a file's static objects | `0x2746A8`, `0x274700` | - | 104 | **byte-exact on the disc** |
| [`text/unit_274A88.c`](text/unit_274A88.c) | the construction of a file's static objects | `0x274A88`, `0x274AE0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2751D8.c`](text/unit_2751D8.c) | the construction of a file's static objects | `0x2751D8`, `0x275230` | - | 104 | **byte-exact on the disc** |
| [`text/unit_294E28.c`](text/unit_294E28.c) | the construction of a file's static objects | `0x294E28`, `0x294E80` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2CDB48.c`](text/unit_2CDB48.c) | the construction of a file's static objects | `0x2CDB48`, `0x2CDBA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2CE910.c`](text/unit_2CE910.c) | the construction of a file's static objects | `0x2CE910`, `0x2CE968` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2D1280.c`](text/unit_2D1280.c) | the construction of a file's static objects | `0x2D1280`, `0x2D12D8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2D1560.c`](text/unit_2D1560.c) | the construction of a file's static objects | `0x2D1560`, `0x2D15B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2D1CB0.c`](text/unit_2D1CB0.c) | the construction of a file's static objects | `0x2D1CB0`, `0x2D1D08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2D3898.c`](text/unit_2D3898.c) | the construction of a file's static objects | `0x2D3898`, `0x2D38F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2DBC20.c`](text/unit_2DBC20.c) | the construction of a file's static objects | `0x2DBC20`, `0x2DBC78` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2DD520.c`](text/unit_2DD520.c) | the construction of a file's static objects | `0x2DD520`, `0x2DD578` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2DEDE0.c`](text/unit_2DEDE0.c) | the construction of a file's static objects | `0x2DEDE0`, `0x2DEE38` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E0210.c`](text/unit_2E0210.c) | the construction of a file's static objects | `0x2E0210`, `0x2E0268` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E06E0.c`](text/unit_2E06E0.c) | the construction of a file's static objects | `0x2E06E0`, `0x2E0738` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E4700.c`](text/unit_2E4700.c) | the construction of a file's static objects | `0x2E4700`, `0x2E4758` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E4BC0.c`](text/unit_2E4BC0.c) | the construction of a file's static objects | `0x2E4BC0`, `0x2E4C18` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E54C8.c`](text/unit_2E54C8.c) | the construction of a file's static objects | `0x2E54C8`, `0x2E5520` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E6948.c`](text/unit_2E6948.c) | the construction of a file's static objects | `0x2E6948`, `0x2E69A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2E9BF8.c`](text/unit_2E9BF8.c) | the construction of a file's static objects | `0x2E9BF8`, `0x2E9C50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2EA5E0.c`](text/unit_2EA5E0.c) | the construction of a file's static objects | `0x2EA5E0`, `0x2EA638` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2EB7D0.c`](text/unit_2EB7D0.c) | the construction of a file's static objects | `0x2EB7D0`, `0x2EB828` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2EFB10.c`](text/unit_2EFB10.c) | the construction of a file's static objects | `0x2EFB10`, `0x2EFB68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2F3C80.c`](text/unit_2F3C80.c) | the construction of a file's static objects | `0x2F3C80`, `0x2F3CD8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2F4178.c`](text/unit_2F4178.c) | the construction of a file's static objects | `0x2F4178`, `0x2F41D0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2F76B8.c`](text/unit_2F76B8.c) | the construction of a file's static objects | `0x2F76B8`, `0x2F7710` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2F78C8.c`](text/unit_2F78C8.c) | the construction of a file's static objects | `0x2F78C8`, `0x2F7920` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2FB668.c`](text/unit_2FB668.c) | the construction of a file's static objects | `0x2FB668`, `0x2FB6C0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2FDFB8.c`](text/unit_2FDFB8.c) | the construction of a file's static objects | `0x2FDFB8`, `0x2FE010` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2FF098.c`](text/unit_2FF098.c) | the construction of a file's static objects | `0x2FF098`, `0x2FF0F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_302218.c`](text/unit_302218.c) | the construction of a file's static objects | `0x302218`, `0x302270` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3028F0.c`](text/unit_3028F0.c) | the construction of a file's static objects | `0x3028F0`, `0x302948` | - | 104 | **byte-exact on the disc** |
| [`text/unit_303110.c`](text/unit_303110.c) | the construction of a file's static objects | `0x303110`, `0x303168` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3044B0.c`](text/unit_3044B0.c) | the construction of a file's static objects | `0x3044B0`, `0x304508` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3047E0.c`](text/unit_3047E0.c) | the construction of a file's static objects | `0x3047E0`, `0x304838` | - | 104 | **byte-exact on the disc** |
| [`text/unit_304ED0.c`](text/unit_304ED0.c) | the construction of a file's static objects | `0x304ED0`, `0x304F28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_305820.c`](text/unit_305820.c) | the construction of a file's static objects | `0x305820`, `0x305878` | - | 104 | **byte-exact on the disc** |
| [`text/unit_305F68.c`](text/unit_305F68.c) | the construction of a file's static objects | `0x305F68`, `0x305FC0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_306CB0.c`](text/unit_306CB0.c) | the construction of a file's static objects | `0x306CB0`, `0x306D08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_307388.c`](text/unit_307388.c) | the construction of a file's static objects | `0x307388`, `0x3073E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_307760.c`](text/unit_307760.c) | the construction of a file's static objects | `0x307760`, `0x3077B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_308008.c`](text/unit_308008.c) | the construction of a file's static objects | `0x308008`, `0x308060` | - | 104 | **byte-exact on the disc** |
| [`text/unit_308618.c`](text/unit_308618.c) | the construction of a file's static objects | `0x308618`, `0x308670` | - | 104 | **byte-exact on the disc** |
| [`text/unit_309400.c`](text/unit_309400.c) | the construction of a file's static objects | `0x309400`, `0x309458` | - | 104 | **byte-exact on the disc** |
| [`text/unit_311A58.c`](text/unit_311A58.c) | the construction of a file's static objects | `0x311A58`, `0x311AB0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3177B0.c`](text/unit_3177B0.c) | the construction of a file's static objects | `0x3177B0`, `0x317808` | - | 104 | **byte-exact on the disc** |
| [`text/unit_319330.c`](text/unit_319330.c) | the construction of a file's static objects | `0x319330`, `0x319388` | - | 104 | **byte-exact on the disc** |
| [`text/unit_31AA98.c`](text/unit_31AA98.c) | the construction of a file's static objects | `0x31AA98`, `0x31AAF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_320980.c`](text/unit_320980.c) | three functions of one source file | `0x320980`, `0x320A08`, `0x320A18` | - | 168 | **byte-exact on the disc** |
| [`text/unit_3237D8.c`](text/unit_3237D8.c) | the construction of a file's static objects | `0x3237D8`, `0x323830` | - | 104 | **byte-exact on the disc** |
| [`text/unit_32FC30.c`](text/unit_32FC30.c) | the construction of a file's static objects | `0x32FC30`, `0x32FC88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_33CC10.c`](text/unit_33CC10.c) | the construction of a file's static objects | `0x33CC10`, `0x33CC68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_33EA50.c`](text/unit_33EA50.c) | the construction of a file's static objects | `0x33EA50`, `0x33EAA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3411F8.c`](text/unit_3411F8.c) | the construction of a file's static objects | `0x3411F8`, `0x341250` | - | 104 | **byte-exact on the disc** |
| [`text/unit_342BF0.c`](text/unit_342BF0.c) | the construction of a file's static objects | `0x342BF0`, `0x342C48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_34F6B8.c`](text/unit_34F6B8.c) | the construction of a file's static objects | `0x34F6B8`, `0x34F710` | - | 104 | **byte-exact on the disc** |
| [`text/unit_353638.c`](text/unit_353638.c) | the construction of a file's static objects | `0x353638`, `0x353690` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3574E8.c`](text/unit_3574E8.c) | the construction of a file's static objects | `0x3574E8`, `0x357540` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35BBD8.c`](text/unit_35BBD8.c) | the construction of a file's static objects | `0x35BBD8`, `0x35BC30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35CED8.c`](text/unit_35CED8.c) | the construction of a file's static objects | `0x35CED8`, `0x35CF30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35D4B8.c`](text/unit_35D4B8.c) | the construction of a file's static objects | `0x35D4B8`, `0x35D510` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35DC18.c`](text/unit_35DC18.c) | the construction of a file's static objects | `0x35DC18`, `0x35DC70` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35DE48.c`](text/unit_35DE48.c) | the construction of a file's static objects | `0x35DE48`, `0x35DEA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35E0A8.c`](text/unit_35E0A8.c) | the construction of a file's static objects | `0x35E0A8`, `0x35E100` | - | 104 | **byte-exact on the disc** |
| [`text/unit_35E1D8.c`](text/unit_35E1D8.c) | the construction of a file's static objects | `0x35E1D8`, `0x35E230` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3600F8.c`](text/unit_3600F8.c) | the construction of a file's static objects | `0x3600F8`, `0x360150` | - | 104 | **byte-exact on the disc** |
| [`text/unit_361E60.c`](text/unit_361E60.c) | the construction of a file's static objects | `0x361E60`, `0x361EB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_364FF8.c`](text/unit_364FF8.c) | the construction of a file's static objects | `0x364FF8`, `0x365050` | - | 104 | **byte-exact on the disc** |
| [`text/unit_366DC8.c`](text/unit_366DC8.c) | the construction of a file's static objects | `0x366DC8`, `0x366E20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_368F00.c`](text/unit_368F00.c) | the construction of a file's static objects | `0x368F00`, `0x368F58` | - | 104 | **byte-exact on the disc** |
| [`text/unit_369068.c`](text/unit_369068.c) | the construction of a file's static objects | `0x369068`, `0x3690C0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3695B8.c`](text/unit_3695B8.c) | the construction of a file's static objects | `0x3695B8`, `0x369610` | - | 104 | **byte-exact on the disc** |
| [`text/unit_370B58.c`](text/unit_370B58.c) | the construction of a file's static objects | `0x370B58`, `0x370BB0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_374498.c`](text/unit_374498.c) | the construction of a file's static objects | `0x374498`, `0x3744F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_375E30.c`](text/unit_375E30.c) | the construction of a file's static objects | `0x375E30`, `0x375E88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3769E0.c`](text/unit_3769E0.c) | the construction of a file's static objects | `0x3769E0`, `0x376A38` | - | 104 | **byte-exact on the disc** |
| [`text/unit_37AC80.c`](text/unit_37AC80.c) | the construction of a file's static objects | `0x37AC80`, `0x37ACD8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_37E9C8.c`](text/unit_37E9C8.c) | the construction of a file's static objects | `0x37E9C8`, `0x37EA20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_384250.c`](text/unit_384250.c) | the construction of a file's static objects | `0x384250`, `0x3842A8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_385210.c`](text/unit_385210.c) | the construction of a file's static objects | `0x385210`, `0x385268` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3858B8.c`](text/unit_3858B8.c) | the construction of a file's static objects | `0x3858B8`, `0x385910` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3875F8.c`](text/unit_3875F8.c) | the construction of a file's static objects | `0x3875F8`, `0x387650` | - | 104 | **byte-exact on the disc** |
| [`text/unit_38A300.c`](text/unit_38A300.c) | the construction of a file's static objects | `0x38A300`, `0x38A358` | - | 104 | **byte-exact on the disc** |
| [`text/unit_38AC40.c`](text/unit_38AC40.c) | the construction of a file's static objects | `0x38AC40`, `0x38AC98` | - | 104 | **byte-exact on the disc** |
| [`text/unit_390BB8.c`](text/unit_390BB8.c) | the construction of a file's static objects | `0x390BB8`, `0x390C10` | - | 104 | **byte-exact on the disc** |
| [`text/unit_398B50.c`](text/unit_398B50.c) | the construction of a file's static objects | `0x398B50`, `0x398BA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_39B748.c`](text/unit_39B748.c) | the construction of a file's static objects | `0x39B748`, `0x39B7A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A01B8.c`](text/unit_3A01B8.c) | the construction of a file's static objects | `0x3A01B8`, `0x3A0210` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A1DD0.c`](text/unit_3A1DD0.c) | the construction of a file's static objects | `0x3A1DD0`, `0x3A1E28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A2BA8.c`](text/unit_3A2BA8.c) | the construction of a file's static objects | `0x3A2BA8`, `0x3A2C00` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A4CE8.c`](text/unit_3A4CE8.c) | the construction of a file's static objects | `0x3A4CE8`, `0x3A4D40` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3B1270.c`](text/unit_3B1270.c) | the construction of a file's static objects | `0x3B1270`, `0x3B12C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3B3338.c`](text/unit_3B3338.c) | the construction of a file's static objects | `0x3B3338`, `0x3B3390` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3B4588.c`](text/unit_3B4588.c) | the construction of a file's static objects | `0x3B4588`, `0x3B45E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3B5BF0.c`](text/unit_3B5BF0.c) | the construction of a file's static objects | `0x3B5BF0`, `0x3B5C48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3BA1E8.c`](text/unit_3BA1E8.c) | the construction of a file's static objects | `0x3BA1E8`, `0x3BA240` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3BEA10.c`](text/unit_3BEA10.c) | the construction of a file's static objects | `0x3BEA10`, `0x3BEA68` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3C0FE8.c`](text/unit_3C0FE8.c) | the construction of a file's static objects | `0x3C0FE8`, `0x3C1040` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3C2FB8.c`](text/unit_3C2FB8.c) | the construction of a file's static objects | `0x3C2FB8`, `0x3C3010` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3C4F90.c`](text/unit_3C4F90.c) | the construction of a file's static objects | `0x3C4F90`, `0x3C4FE8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3C7C60.c`](text/unit_3C7C60.c) | the construction of a file's static objects | `0x3C7C60`, `0x3C7CB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3CD758.c`](text/unit_3CD758.c) | the construction of a file's static objects | `0x3CD758`, `0x3CD7B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3CDE48.c`](text/unit_3CDE48.c) | the construction of a file's static objects | `0x3CDE48`, `0x3CDEA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3CECD8.c`](text/unit_3CECD8.c) | the construction of a file's static objects | `0x3CECD8`, `0x3CED30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3CFED0.c`](text/unit_3CFED0.c) | the construction of a file's static objects | `0x3CFED0`, `0x3CFF28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3D2108.c`](text/unit_3D2108.c) | the construction of a file's static objects | `0x3D2108`, `0x3D2160` | - | 104 | **byte-exact on the disc** |
| [`text/unit_429E28.c`](text/unit_429E28.c) | the construction of a file's static objects | `0x429E28`, `0x429E80` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42A8A0.c`](text/unit_42A8A0.c) | the construction of a file's static objects | `0x42A8A0`, `0x42A8F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42CDC8.c`](text/unit_42CDC8.c) | the construction of a file's static objects | `0x42CDC8`, `0x42CE20` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42DAB8.c`](text/unit_42DAB8.c) | the construction of a file's static objects | `0x42DAB8`, `0x42DB10` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42DB98.c`](text/unit_42DB98.c) | the construction of a file's static objects | `0x42DB98`, `0x42DBF0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42DC78.c`](text/unit_42DC78.c) | the construction of a file's static objects | `0x42DC78`, `0x42DCD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42F360.c`](text/unit_42F360.c) | the construction of a file's static objects | `0x42F360`, `0x42F3B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4317A0.c`](text/unit_4317A0.c) | the construction of a file's static objects | `0x4317A0`, `0x4317F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4320B0.c`](text/unit_4320B0.c) | the construction of a file's static objects | `0x4320B0`, `0x432108` | - | 104 | **byte-exact on the disc** |
| [`text/unit_432498.c`](text/unit_432498.c) | the construction of a file's static objects | `0x432498`, `0x4324F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_433188.c`](text/unit_433188.c) | the construction of a file's static objects | `0x433188`, `0x4331E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_433860.c`](text/unit_433860.c) | the construction of a file's static objects | `0x433860`, `0x4338B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_43A2E8.c`](text/unit_43A2E8.c) | the construction of a file's static objects | `0x43A2E8`, `0x43A340` | - | 104 | **byte-exact on the disc** |
| [`text/unit_43C830.c`](text/unit_43C830.c) | the construction of a file's static objects | `0x43C830`, `0x43C888` | - | 104 | **byte-exact on the disc** |
| [`text/unit_43F570.c`](text/unit_43F570.c) | the construction of a file's static objects | `0x43F570`, `0x43F5C8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4400C8.c`](text/unit_4400C8.c) | the construction of a file's static objects | `0x4400C8`, `0x440120` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4413F8.c`](text/unit_4413F8.c) | the construction of a file's static objects | `0x4413F8`, `0x441450` | - | 104 | **byte-exact on the disc** |
| [`text/unit_446D30.c`](text/unit_446D30.c) | the construction of a file's static objects | `0x446D30`, `0x446D88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_447108.c`](text/unit_447108.c) | the construction of a file's static objects | `0x447108`, `0x447160` | - | 104 | **byte-exact on the disc** |
| [`text/unit_447AA0.c`](text/unit_447AA0.c) | the construction of a file's static objects | `0x447AA0`, `0x447AF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_448F68.c`](text/unit_448F68.c) | the construction of a file's static objects | `0x448F68`, `0x448FC0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_44A5D0.c`](text/unit_44A5D0.c) | the construction of a file's static objects | `0x44A5D0`, `0x44A628` | - | 104 | **byte-exact on the disc** |
| [`text/unit_44B560.c`](text/unit_44B560.c) | the construction of a file's static objects | `0x44B560`, `0x44B5B8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_44CD18.c`](text/unit_44CD18.c) | the construction of a file's static objects | `0x44CD18`, `0x44CD70` | - | 104 | **byte-exact on the disc** |
| [`text/unit_44D908.c`](text/unit_44D908.c) | the construction of a file's static objects | `0x44D908`, `0x44D960` | - | 104 | **byte-exact on the disc** |
| [`text/unit_450FF0.c`](text/unit_450FF0.c) | the construction of a file's static objects | `0x450FF0`, `0x451048` | - | 104 | **byte-exact on the disc** |
| [`text/unit_451398.c`](text/unit_451398.c) | the construction of a file's static objects | `0x451398`, `0x4513F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4524E0.c`](text/unit_4524E0.c) | the construction of a file's static objects | `0x4524E0`, `0x452538` | - | 104 | **byte-exact on the disc** |
| [`text/unit_452858.c`](text/unit_452858.c) | the construction of a file's static objects | `0x452858`, `0x4528B0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_452E58.c`](text/unit_452E58.c) | the construction of a file's static objects | `0x452E58`, `0x452EB0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_453108.c`](text/unit_453108.c) | the construction of a file's static objects | `0x453108`, `0x453160` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4534F0.c`](text/unit_4534F0.c) | the construction of a file's static objects | `0x4534F0`, `0x453548` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4537B0.c`](text/unit_4537B0.c) | the construction of a file's static objects | `0x4537B0`, `0x453808` | - | 104 | **byte-exact on the disc** |
| [`text/unit_453C30.c`](text/unit_453C30.c) | the construction of a file's static objects | `0x453C30`, `0x453C88` | - | 104 | **byte-exact on the disc** |
| [`text/unit_453DA0.c`](text/unit_453DA0.c) | the construction of a file's static objects | `0x453DA0`, `0x453DF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4543C8.c`](text/unit_4543C8.c) | the construction of a file's static objects | `0x4543C8`, `0x454420` | - | 104 | **byte-exact on the disc** |
| [`text/unit_454948.c`](text/unit_454948.c) | the construction of a file's static objects | `0x454948`, `0x4549A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_455120.c`](text/unit_455120.c) | the construction of a file's static objects | `0x455120`, `0x455178` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4583C0.c`](text/unit_4583C0.c) | the construction of a file's static objects | `0x4583C0`, `0x458418` | - | 104 | **byte-exact on the disc** |
| [`text/unit_459DF0.c`](text/unit_459DF0.c) | the construction of a file's static objects | `0x459DF0`, `0x459E48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_45A4A0.c`](text/unit_45A4A0.c) | the construction of a file's static objects | `0x45A4A0`, `0x45A4F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_45E040.c`](text/unit_45E040.c) | the construction of a file's static objects | `0x45E040`, `0x45E098` | - | 104 | **byte-exact on the disc** |
| [`text/unit_4669F8.c`](text/unit_4669F8.c) | the construction of a file's static objects | `0x4669F8`, `0x466A50` | - | 104 | **byte-exact on the disc** |
| [`text/unit_489C20.c`](text/unit_489C20.c) | the construction of a file's static objects | `0x489C20`, `0x489C78` | - | 104 | **byte-exact on the disc** |
| [`text/unit_48A028.c`](text/unit_48A028.c) | the construction of a file's static objects | `0x48A028`, `0x48A080` | - | 104 | **byte-exact on the disc** |
| [`text/unit_501208.c`](text/unit_501208.c) | the construction of a file's static objects | `0x501208`, `0x501260` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5A71D0.c`](text/unit_5A71D0.c) | the construction of a file's static objects | `0x5A71D0`, `0x5A7200` | - | 60 | **byte-exact on the disc** |
| [`text/unit_5D0C60.c`](text/unit_5D0C60.c) | the construction of a file's static objects | `0x5D0C60`, `0x5D0C88` | - | 56 | **byte-exact on the disc** |
| [`text/unit_5F4C20.c`](text/unit_5F4C20.c) | the construction of a file's static objects | `0x5F4C20`, `0x5F4C48` | - | 56 | **byte-exact on the disc** |
| [`text/unit_601AB0.c`](text/unit_601AB0.c) | the construction of a file's static objects | `0x601AB0`, `0x601AE0` | - | 64 | **byte-exact on the disc** |
| [`text/unit_60B3E0.c`](text/unit_60B3E0.c) | the construction of a file's static objects | `0x60B3E0`, `0x60B408` | - | 56 | **byte-exact on the disc** |
| [`text/unit_61CF28.c`](text/unit_61CF28.c) | the construction of a file's static objects | `0x61CF28`, `0x61CF88` | - | 112 | **byte-exact on the disc** |
| [`text/unit_638C78.c`](text/unit_638C78.c) | the construction of a file's static objects | `0x638C78`, `0x638CD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_639248.c`](text/unit_639248.c) | the construction of a file's static objects | `0x639248`, `0x6392A0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6398E0.c`](text/unit_6398E0.c) | the construction of a file's static objects | `0x6398E0`, `0x639938` | - | 104 | **byte-exact on the disc** |
| [`text/unit_63BCB0.c`](text/unit_63BCB0.c) | the construction of a file's static objects | `0x63BCB0`, `0x63BD08` | - | 104 | **byte-exact on the disc** |
| [`text/unit_63BDA0.c`](text/unit_63BDA0.c) | the construction of a file's static objects | `0x63BDA0`, `0x63BDF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_63C3F8.c`](text/unit_63C3F8.c) | the construction of a file's static objects | `0x63C3F8`, `0x63C450` | - | 104 | **byte-exact on the disc** |
| [`text/unit_641E48.c`](text/unit_641E48.c) | the construction of a file's static objects | `0x641E48`, `0x641EA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_641FF8.c`](text/unit_641FF8.c) | the construction of a file's static objects | `0x641FF8`, `0x642050` | - | 104 | **byte-exact on the disc** |
| [`text/unit_6426D8.c`](text/unit_6426D8.c) | the construction of a file's static objects | `0x6426D8`, `0x642730` | - | 104 | **byte-exact on the disc** |
| [`text/unit_642AF0.c`](text/unit_642AF0.c) | the construction of a file's static objects | `0x642AF0`, `0x642B48` | - | 104 | **byte-exact on the disc** |
| [`text/unit_658D18.c`](text/unit_658D18.c) | the construction of a file's static objects | `0x658D18`, `0x658D70` | - | 104 | **byte-exact on the disc** |
| [`text/unit_658FA8.c`](text/unit_658FA8.c) | the construction of a file's static objects | `0x658FA8`, `0x659000` | - | 104 | **byte-exact on the disc** |
| [`text/unit_659138.c`](text/unit_659138.c) | the construction of a file's static objects | `0x659138`, `0x659190` | - | 104 | **byte-exact on the disc** |
| [`text/unit_659988.c`](text/unit_659988.c) | the construction of a file's static objects | `0x659988`, `0x6599E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_68D988.c`](text/unit_68D988.c) | the construction of a file's static objects | `0x68D988`, `0x68D9E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_690490.c`](text/unit_690490.c) | the construction of a file's static objects | `0x690490`, `0x6904E8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_693EC0.c`](text/unit_693EC0.c) | the construction of a file's static objects | `0x693EC0`, `0x693F18` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7BF188.c`](text/unit_7BF188.c) | two functions of one source file | `0x7BF188`, `0x7BF1B8` | - | 64 | **byte-exact on the disc** |
| [`text/unit_7C09C4.c`](text/unit_7C09C4.c) | two functions of one source file | `0x7C09C4`, `0x7C09EC` | - | 56 | **byte-exact on the disc** |
| [`text/unit_7C3324.c`](text/unit_7C3324.c) | two functions of one source file | `0x7C3324`, `0x7C3354` | - | 64 | **byte-exact on the disc** |
| [`text/unit_7CFD80.c`](text/unit_7CFD80.c) | two functions of one source file | `0x7CFD80`, `0x7CFDA8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_17A70.c`](text/sub_17A70.c) | a routine with one test | `0x17A70` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2B7F0.c`](text/sub_2B7F0.c) | a routine with one test | `0x2B7F0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2B990.c`](text/sub_2B990.c) | a routine with one test | `0x2B990` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BBE8.c`](text/sub_2BBE8.c) | a routine with one test | `0x2BBE8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BE00.c`](text/sub_2BE00.c) | a routine with one test | `0x2BE00` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BF60.c`](text/sub_2BF60.c) | a routine with one test | `0x2BF60` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C0B0.c`](text/sub_2C0B0.c) | a routine with one test | `0x2C0B0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C210.c`](text/sub_2C210.c) | a routine with one test | `0x2C210` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C370.c`](text/sub_2C370.c) | a routine with one test | `0x2C370` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C670.c`](text/sub_2C670.c) | a routine with one test | `0x2C670` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C878.c`](text/sub_2C878.c) | a routine with one test | `0x2C878` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C9D8.c`](text/sub_2C9D8.c) | a routine with one test | `0x2C9D8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CB38.c`](text/sub_2CB38.c) | a routine with one test | `0x2CB38` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CC98.c`](text/sub_2CC98.c) | a routine with one test | `0x2CC98` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CDE8.c`](text/sub_2CDE8.c) | a routine with one test | `0x2CDE8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2D088.c`](text/sub_2D088.c) | a routine with one test | `0x2D088` | - | 168 | **byte-exact on the disc** |
| [`text/sub_31360.c`](text/sub_31360.c) | a routine with one test | `0x31360` | - | 168 | **byte-exact on the disc** |
| [`text/sub_34D30.c`](text/sub_34D30.c) | a routine with one test | `0x34D30` | - | 144 | **byte-exact on the disc** |
| [`text/sub_35188.c`](text/sub_35188.c) | a routine with one test | `0x35188` | - | 144 | **byte-exact on the disc** |
| [`text/sub_584A0.c`](text/sub_584A0.c) | a routine with one test | `0x584A0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5B240.c`](text/sub_5B240.c) | a routine with one test | `0x5B240` | - | 96 | **byte-exact on the disc** |
| [`text/sub_61B18.c`](text/sub_61B18.c) | a routine with two tests | `0x61B18` | - | 144 | **byte-exact on the disc** |
| [`text/sub_C1158.c`](text/sub_C1158.c) | a routine with one test | `0xC1158` | - | 136 | **byte-exact on the disc** |
| [`text/sub_CC8A0.c`](text/sub_CC8A0.c) | a routine with one test | `0xCC8A0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_ED848.c`](text/sub_ED848.c) | a routine with one test | `0xED848` | - | 76 | **byte-exact on the disc** |
| [`text/sub_EDF48.c`](text/sub_EDF48.c) | a routine with one test | `0xEDF48` | - | 104 | **byte-exact on the disc** |
| [`text/sub_103A08.c`](text/sub_103A08.c) | a routine with three tests | `0x103A08` | - | 128 | **byte-exact on the disc** |
| [`text/sub_10CCD8.c`](text/sub_10CCD8.c) | a routine with one test | `0x10CCD8` | - | 160 | **byte-exact on the disc** |
| [`text/sub_1416E0.c`](text/sub_1416E0.c) | a routine with one test | `0x1416E0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_17CF90.c`](text/sub_17CF90.c) | a routine with one test | `0x17CF90` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1938E8.c`](text/sub_1938E8.c) | a routine with one test | `0x1938E8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_19C718.c`](text/sub_19C718.c) | a routine with one test | `0x19C718` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1AD0E8.c`](text/sub_1AD0E8.c) | a routine with one test | `0x1AD0E8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1CD8E8.c`](text/sub_1CD8E8.c) | a routine with one test | `0x1CD8E8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1EA4A8.c`](text/sub_1EA4A8.c) | a routine with one test | `0x1EA4A8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_1FDCC8.c`](text/sub_1FDCC8.c) | a routine with one test | `0x1FDCC8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1FEA50.c`](text/sub_1FEA50.c) | a routine with one test | `0x1FEA50` | - | 96 | **byte-exact on the disc** |
| [`text/sub_20C818.c`](text/sub_20C818.c) | a routine with one test | `0x20C818` | - | 92 | **byte-exact on the disc** |
| [`text/sub_20DEB0.c`](text/sub_20DEB0.c) | a routine with one test | `0x20DEB0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_2116B8.c`](text/sub_2116B8.c) | a routine with one test | `0x2116B8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_21A298.c`](text/sub_21A298.c) | a routine with one test | `0x21A298` | - | 96 | **byte-exact on the disc** |
| [`text/sub_227738.c`](text/sub_227738.c) | a routine with one test | `0x227738` | - | 148 | **byte-exact on the disc** |
| [`text/sub_229E78.c`](text/sub_229E78.c) | a routine with one test | `0x229E78` | - | 124 | **byte-exact on the disc** |
| [`text/sub_22A818.c`](text/sub_22A818.c) | a routine with one test | `0x22A818` | - | 92 | **byte-exact on the disc** |
| [`text/sub_22EC68.c`](text/sub_22EC68.c) | a routine with two tests | `0x22EC68` | - | 160 | **byte-exact on the disc** |
| [`text/sub_2326C8.c`](text/sub_2326C8.c) | a routine with two tests | `0x2326C8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_234748.c`](text/sub_234748.c) | a routine with one test | `0x234748` | - | 120 | **byte-exact on the disc** |
| [`text/sub_234880.c`](text/sub_234880.c) | a routine with one test | `0x234880` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2349B0.c`](text/sub_2349B0.c) | a routine with one test | `0x2349B0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_234C20.c`](text/sub_234C20.c) | a routine with one test | `0x234C20` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2351C8.c`](text/sub_2351C8.c) | a routine with one test | `0x2351C8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_238B50.c`](text/sub_238B50.c) | a routine with two tests | `0x238B50` | - | 192 | **byte-exact on the disc** |
| [`text/sub_239028.c`](text/sub_239028.c) | a routine with two tests | `0x239028` | - | 192 | **byte-exact on the disc** |
| [`text/sub_2445F8.c`](text/sub_2445F8.c) | a routine with one test | `0x2445F8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_24DAB8.c`](text/sub_24DAB8.c) | a routine with one test | `0x24DAB8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2A4880.c`](text/sub_2A4880.c) | a routine with one test | `0x2A4880` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A5698.c`](text/sub_2A5698.c) | a routine with one test | `0x2A5698` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2A6710.c`](text/sub_2A6710.c) | a routine with one test | `0x2A6710` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A6A18.c`](text/sub_2A6A18.c) | a routine with one test | `0x2A6A18` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2AE458.c`](text/sub_2AE458.c) | a routine with one test | `0x2AE458` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2AE6F8.c`](text/sub_2AE6F8.c) | a routine with one test | `0x2AE6F8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2B5208.c`](text/sub_2B5208.c) | a routine with one test | `0x2B5208` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BCCF8.c`](text/sub_2BCCF8.c) | a routine with one test | `0x2BCCF8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BEB90.c`](text/sub_2BEB90.c) | a routine with one test | `0x2BEB90` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2BEC38.c`](text/sub_2BEC38.c) | a routine with one test | `0x2BEC38` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C8550.c`](text/sub_2C8550.c) | a routine with one test | `0x2C8550` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CB210.c`](text/sub_2CB210.c) | a routine with one test | `0x2CB210` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2F42E8.c`](text/sub_2F42E8.c) | a routine with one test | `0x2F42E8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3847F0.c`](text/sub_3847F0.c) | a routine with one test | `0x3847F0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_39C4C8.c`](text/sub_39C4C8.c) | a routine with one test | `0x39C4C8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39C778.c`](text/sub_39C778.c) | a routine with one test | `0x39C778` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39CC40.c`](text/sub_39CC40.c) | a routine with one test | `0x39CC40` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39CF00.c`](text/sub_39CF00.c) | a routine with one test | `0x39CF00` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D060.c`](text/sub_39D060.c) | a routine with one test | `0x39D060` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D450.c`](text/sub_39D450.c) | a routine with one test | `0x39D450` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D588.c`](text/sub_39D588.c) | a routine with one test | `0x39D588` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D6D8.c`](text/sub_39D6D8.c) | a routine with one test | `0x39D6D8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_3A9420.c`](text/sub_3A9420.c) | a routine with one test | `0x3A9420` | - | 92 | **byte-exact on the disc** |
| [`text/sub_3ADD58.c`](text/sub_3ADD58.c) | a routine with one test | `0x3ADD58` | - | 160 | **byte-exact on the disc** |
| [`text/sub_453818.c`](text/sub_453818.c) | a routine with one test | `0x453818` | - | 200 | **byte-exact on the disc** |
| [`text/sub_4570E0.c`](text/sub_4570E0.c) | a routine with one test | `0x4570E0` | - | 148 | **byte-exact on the disc** |
| [`text/sub_465D00.c`](text/sub_465D00.c) | a routine with one test | `0x465D00` | - | 132 | **byte-exact on the disc** |
| [`text/sub_5BAC20.c`](text/sub_5BAC20.c) | a routine with one test | `0x5BAC20` | - | 164 | **byte-exact on the disc** |
| [`text/sub_634B18.c`](text/sub_634B18.c) | a routine with one test | `0x634B18` | - | 144 | **byte-exact on the disc** |
| [`text/sub_635D98.c`](text/sub_635D98.c) | a routine with one test | `0x635D98` | - | 168 | **byte-exact on the disc** |
| [`text/sub_642F38.c`](text/sub_642F38.c) | a routine with four tests | `0x642F38` | - | 176 | **byte-exact on the disc** |
| [`text/sub_6AA808.c`](text/sub_6AA808.c) | a routine with a loop and one test | `0x6AA808` | - | 128 | **byte-exact on the disc** |
| [`text/sub_1C728.c`](text/sub_1C728.c) | a routine with one test | `0x1C728` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2BA38.c`](text/sub_2BA38.c) | a routine with one test | `0x2BA38` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2BAC8.c`](text/sub_2BAC8.c) | a routine with one test | `0x2BAC8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2BB58.c`](text/sub_2BB58.c) | a routine with one test | `0x2BB58` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2CF38.c`](text/sub_2CF38.c) | a routine with one test | `0x2CF38` | - | 168 | **byte-exact on the disc** |
| [`text/sub_312D0.c`](text/sub_312D0.c) | a routine with one test | `0x312D0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_38328.c`](text/sub_38328.c) | a routine with one test | `0x38328` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5A560.c`](text/sub_5A560.c) | a routine with one test | `0x5A560` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5EEC8.c`](text/sub_5EEC8.c) | a routine with one test | `0x5EEC8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_5F100.c`](text/sub_5F100.c) | a routine with one test | `0x5F100` | - | 100 | **byte-exact on the disc** |
| [`text/sub_125368.c`](text/sub_125368.c) | a routine with two tests | `0x125368` | - | 136 | **byte-exact on the disc** |
| [`text/sub_14C498.c`](text/sub_14C498.c) | a routine with one test | `0x14C498` | - | 152 | **byte-exact on the disc** |
| [`text/sub_1A2BF0.c`](text/sub_1A2BF0.c) | a routine with one test | `0x1A2BF0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1AE378.c`](text/sub_1AE378.c) | a routine with one test | `0x1AE378` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1E3CE0.c`](text/sub_1E3CE0.c) | a routine with two tests | `0x1E3CE0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_203480.c`](text/sub_203480.c) | a routine with two tests | `0x203480` | - | 144 | **byte-exact on the disc** |
| [`text/sub_219A70.c`](text/sub_219A70.c) | a routine with one test | `0x219A70` | - | 204 | **byte-exact on the disc** |
| [`text/sub_220BE8.c`](text/sub_220BE8.c) | a routine with one test | `0x220BE8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_226B18.c`](text/sub_226B18.c) | a routine with one test | `0x226B18` | - | 104 | **byte-exact on the disc** |
| [`text/sub_230408.c`](text/sub_230408.c) | a routine with one test | `0x230408` | - | 140 | **byte-exact on the disc** |
| [`text/sub_25EB30.c`](text/sub_25EB30.c) | a routine with two tests | `0x25EB30` | - | 104 | **byte-exact on the disc** |
| [`text/sub_2615C0.c`](text/sub_2615C0.c) | a routine with one test | `0x2615C0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2A4928.c`](text/sub_2A4928.c) | a routine with one test | `0x2A4928` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2A6668.c`](text/sub_2A6668.c) | a routine with one test | `0x2A6668` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A6870.c`](text/sub_2A6870.c) | a routine with one test | `0x2A6870` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2A74C0.c`](text/sub_2A74C0.c) | a routine with one test | `0x2A74C0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_362BA8.c`](text/sub_362BA8.c) | a routine with one test | `0x362BA8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_3881B0.c`](text/sub_3881B0.c) | a routine with one test | `0x3881B0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_39B7F8.c`](text/sub_39B7F8.c) | a routine with one test | `0x39B7F8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_39C150.c`](text/sub_39C150.c) | a routine with one test | `0x39C150` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39C368.c`](text/sub_39C368.c) | a routine with one test | `0x39C368` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39C618.c`](text/sub_39C618.c) | a routine with one test | `0x39C618` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39C8D8.c`](text/sub_39C8D8.c) | a routine with one test | `0x39C8D8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39CA38.c`](text/sub_39CA38.c) | a routine with one test | `0x39CA38` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39CDA0.c`](text/sub_39CDA0.c) | a routine with one test | `0x39CDA0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D1B0.c`](text/sub_39D1B0.c) | a routine with one test | `0x39D1B0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D300.c`](text/sub_39D300.c) | a routine with one test | `0x39D300` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D4F8.c`](text/sub_39D4F8.c) | a routine with one test | `0x39D4F8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_39D768.c`](text/sub_39D768.c) | a routine with one test | `0x39D768` | - | 144 | **byte-exact on the disc** |
| [`text/sub_39F938.c`](text/sub_39F938.c) | a routine with one test | `0x39F938` | - | 120 | **byte-exact on the disc** |
| [`text/sub_44E308.c`](text/sub_44E308.c) | a routine with two tests | `0x44E308` | - | 192 | **byte-exact on the disc** |
| [`text/sub_5A6A30.c`](text/sub_5A6A30.c) | a routine with one test | `0x5A6A30` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5B18C0.c`](text/sub_5B18C0.c) | a routine with a loop and two tests | `0x5B18C0` | - | 136 | **byte-exact on the disc** |
| [`text/sub_6342F0.c`](text/sub_6342F0.c) | a routine with one test | `0x6342F0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_635CF0.c`](text/sub_635CF0.c) | a routine with one test | `0x635CF0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_668CC8.c`](text/sub_668CC8.c) | a routine with one test | `0x668CC8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_684D38.c`](text/sub_684D38.c) | a routine with one test | `0x684D38` | - | 264 | **byte-exact on the disc** |
| [`text/sub_690338.c`](text/sub_690338.c) | a routine with one test | `0x690338` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6949D0.c`](text/sub_6949D0.c) | a routine with a loop | `0x6949D0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_69B508.c`](text/sub_69B508.c) | an accessor with one test | `0x69B508` | - | 72 | **byte-exact on the disc** |
| [`text/sub_69B550.c`](text/sub_69B550.c) | an accessor with one test | `0x69B550` | - | 76 | **byte-exact on the disc** |
| [`text/sub_69B908.c`](text/sub_69B908.c) | an accessor with one test | `0x69B908` | - | 72 | **byte-exact on the disc** |
| [`text/sub_69B950.c`](text/sub_69B950.c) | an accessor with one test | `0x69B950` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6AA888.c`](text/sub_6AA888.c) | a routine with a loop and one test | `0x6AA888` | - | 152 | **byte-exact on the disc** |
| [`text/sub_6AA920.c`](text/sub_6AA920.c) | a routine with a loop and one test | `0x6AA920` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1364E0.c`](text/sub_1364E0.c) | an accessor with one test | `0x1364E0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_15BC58.c`](text/sub_15BC58.c) | an accessor with one test | `0x15BC58` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1697C0.c`](text/sub_1697C0.c) | an accessor with one test | `0x1697C0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1CD5F8.c`](text/sub_1CD5F8.c) | a routine with one test | `0x1CD5F8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_580E0.c`](text/sub_580E0.c) | a routine with one test | `0x580E0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_124938.c`](text/sub_124938.c) | a routine with one test | `0x124938` | - | 84 | **byte-exact on the disc** |
| [`text/sub_189080.c`](text/sub_189080.c) | a routine with one test | `0x189080` | - | 176 | **byte-exact on the disc** |
| [`text/sub_18C2E8.c`](text/sub_18C2E8.c) | a routine with one test | `0x18C2E8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_190120.c`](text/sub_190120.c) | a routine with one test | `0x190120` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1E3F30.c`](text/sub_1E3F30.c) | an accessor with one test | `0x1E3F30` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1F1330.c`](text/sub_1F1330.c) | a routine with one test | `0x1F1330` | - | 128 | **byte-exact on the disc** |
| [`text/sub_1F7CD0.c`](text/sub_1F7CD0.c) | a routine with two tests | `0x1F7CD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_220B78.c`](text/sub_220B78.c) | a routine with one test | `0x220B78` | - | 112 | **byte-exact on the disc** |
| [`text/sub_22CBE0.c`](text/sub_22CBE0.c) | a routine with one test | `0x22CBE0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_22EA20.c`](text/sub_22EA20.c) | a routine with one test | `0x22EA20` | - | 128 | **byte-exact on the disc** |
| [`text/sub_2391D0.c`](text/sub_2391D0.c) | a routine with two tests | `0x2391D0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_261630.c`](text/sub_261630.c) | a routine with one test | `0x261630` | - | 116 | **byte-exact on the disc** |
| [`text/sub_266720.c`](text/sub_266720.c) | a routine with one test | `0x266720` | - | 116 | **byte-exact on the disc** |
| [`text/sub_26CD60.c`](text/sub_26CD60.c) | a routine with one test | `0x26CD60` | - | 76 | **byte-exact on the disc** |
| [`text/sub_276DE8.c`](text/sub_276DE8.c) | an accessor with one test | `0x276DE8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2B0450.c`](text/sub_2B0450.c) | a routine with one test | `0x2B0450` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2B50A8.c`](text/sub_2B50A8.c) | a routine with one test | `0x2B50A8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2FDF58.c`](text/sub_2FDF58.c) | a setter with one test | `0x2FDF58` | - | 92 | **byte-exact on the disc** |
| [`text/sub_398E30.c`](text/sub_398E30.c) | a routine with one test | `0x398E30` | - | 160 | **byte-exact on the disc** |
| [`text/sub_46A3C8.c`](text/sub_46A3C8.c) | an accessor with one test | `0x46A3C8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_4A88B0.c`](text/sub_4A88B0.c) | a routine with one test | `0x4A88B0` | - | 132 | **byte-exact on the disc** |
| [`text/sub_599D00.c`](text/sub_599D00.c) | an accessor with one test | `0x599D00` | - | 92 | **byte-exact on the disc** |
| [`text/sub_5BE468.c`](text/sub_5BE468.c) | an accessor | `0x5BE468` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BE490.c`](text/sub_5BE490.c) | an accessor | `0x5BE490` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5BE4C0.c`](text/sub_5BE4C0.c) | a wrapper | `0x5BE4C0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5BE580.c`](text/sub_5BE580.c) | a wrapper | `0x5BE580` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5BE6D8.c`](text/sub_5BE6D8.c) | a wrapper | `0x5BE6D8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5BE7B0.c`](text/sub_5BE7B0.c) | a wrapper | `0x5BE7B0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5BE848.c`](text/sub_5BE848.c) | a wrapper | `0x5BE848` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5BE8A0.c`](text/sub_5BE8A0.c) | a wrapper | `0x5BE8A0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5BE8E0.c`](text/sub_5BE8E0.c) | a wrapper | `0x5BE8E0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_634D20.c`](text/sub_634D20.c) | a routine with one test | `0x634D20` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6358B8.c`](text/sub_6358B8.c) | a routine with one test | `0x6358B8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_64FA40.c`](text/sub_64FA40.c) | an accessor with one test | `0x64FA40` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6624A8.c`](text/sub_6624A8.c) | an accessor with one test | `0x6624A8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_667390.c`](text/sub_667390.c) | a wrapper | `0x667390` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6673E0.c`](text/sub_6673E0.c) | a wrapper | `0x6673E0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_66E5F8.c`](text/sub_66E5F8.c) | a routine with one test | `0x66E5F8` | - | 164 | **byte-exact on the disc** |
| [`text/sub_69B810.c`](text/sub_69B810.c) | a setter with one test | `0x69B810` | - | 64 | **byte-exact on the disc** |
| [`text/sub_6EBDC0.c`](text/sub_6EBDC0.c) | an accessor | `0x6EBDC0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_259A0.c`](text/sub_259A0.c) | a routine with one test | `0x259A0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_25DF0.c`](text/sub_25DF0.c) | a routine with one test | `0x25DF0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_25E80.c`](text/sub_25E80.c) | a routine with one test | `0x25E80` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3DDA8.c`](text/sub_3DDA8.c) | an accessor | `0x3DDA8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3DDB8.c`](text/sub_3DDB8.c) | an accessor | `0x3DDB8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3DDC8.c`](text/sub_3DDC8.c) | an accessor | `0x3DDC8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3DE18.c`](text/sub_3DE18.c) | an accessor | `0x3DE18` | - | 12 | **byte-exact on the disc** |
| [`text/sub_CBBF0.c`](text/sub_CBBF0.c) | a leaf | `0xCBBF0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_DFEE0.c`](text/sub_DFEE0.c) | a setter | `0xDFEE0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_E4090.c`](text/sub_E4090.c) | a leaf | `0xE4090` | - | 76 | **byte-exact on the disc** |
| [`text/sub_1001B8.c`](text/sub_1001B8.c) | a setter | `0x1001B8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_13DF38.c`](text/sub_13DF38.c) | a wrapper | `0x13DF38` | - | 132 | **byte-exact on the disc** |
| [`text/sub_179820.c`](text/sub_179820.c) | an accessor | `0x179820` | - | 12 | **byte-exact on the disc** |
| [`text/sub_18DB90.c`](text/sub_18DB90.c) | a leaf | `0x18DB90` | - | 60 | **byte-exact on the disc** |
| [`text/sub_18ED50.c`](text/sub_18ED50.c) | a routine with one test | `0x18ED50` | - | 104 | **byte-exact on the disc** |
| [`text/sub_18EDB8.c`](text/sub_18EDB8.c) | a routine with one test | `0x18EDB8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_19BEE8.c`](text/sub_19BEE8.c) | an accessor | `0x19BEE8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_19C138.c`](text/sub_19C138.c) | an accessor | `0x19C138` | - | 12 | **byte-exact on the disc** |
| [`text/sub_19C148.c`](text/sub_19C148.c) | a setter with one test | `0x19C148` | - | 48 | **byte-exact on the disc** |
| [`text/sub_1A2690.c`](text/sub_1A2690.c) | an accessor | `0x1A2690` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1ADE98.c`](text/sub_1ADE98.c) | an accessor | `0x1ADE98` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1E8548.c`](text/sub_1E8548.c) | a setter with one test | `0x1E8548` | - | 44 | **byte-exact on the disc** |
| [`text/sub_225368.c`](text/sub_225368.c) | a leaf | `0x225368` | - | 56 | **byte-exact on the disc** |
| [`text/sub_277200.c`](text/sub_277200.c) | a leaf | `0x277200` | - | 80 | **byte-exact on the disc** |
| [`text/sub_33CBE8.c`](text/sub_33CBE8.c) | an accessor | `0x33CBE8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_349190.c`](text/sub_349190.c) | a setter | `0x349190` | - | 116 | **byte-exact on the disc** |
| [`text/sub_34DB10.c`](text/sub_34DB10.c) | a setter | `0x34DB10` | - | 116 | **byte-exact on the disc** |
| [`text/sub_38A068.c`](text/sub_38A068.c) | a wrapper | `0x38A068` | - | 236 | **byte-exact on the disc** |
| [`text/sub_3B5120.c`](text/sub_3B5120.c) | an accessor | `0x3B5120` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3C12D8.c`](text/sub_3C12D8.c) | a routine with one test | `0x3C12D8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_3C7910.c`](text/sub_3C7910.c) | a setter with one test | `0x3C7910` | - | 100 | **byte-exact on the disc** |
| [`text/sub_3C7978.c`](text/sub_3C7978.c) | a setter with one test | `0x3C7978` | - | 100 | **byte-exact on the disc** |
| [`text/sub_3D1610.c`](text/sub_3D1610.c) | a setter | `0x3D1610` | - | 88 | **byte-exact on the disc** |
| [`text/sub_537350.c`](text/sub_537350.c) | an accessor | `0x537350` | - | 40 | **byte-exact on the disc** |
| [`text/sub_5B39D8.c`](text/sub_5B39D8.c) | a setter with one test | `0x5B39D8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5BB2E8.c`](text/sub_5BB2E8.c) | an accessor | `0x5BB2E8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5BB328.c`](text/sub_5BB328.c) | an accessor | `0x5BB328` | - | 64 | **byte-exact on the disc** |
| [`text/sub_6419B0.c`](text/sub_6419B0.c) | a routine with one test | `0x6419B0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_6687C0.c`](text/sub_6687C0.c) | an accessor | `0x6687C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6687D0.c`](text/sub_6687D0.c) | an accessor | `0x6687D0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_66E6A0.c`](text/sub_66E6A0.c) | a routine of four calls | `0x66E6A0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_684E40.c`](text/sub_684E40.c) | a routine of three calls | `0x684E40` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6915F0.c`](text/sub_6915F0.c) | a setter | `0x6915F0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_69BA58.c`](text/sub_69BA58.c) | an accessor with one test | `0x69BA58` | - | 36 | **byte-exact on the disc** |
| [`text/sub_6A8E40.c`](text/sub_6A8E40.c) | a routine of three calls | `0x6A8E40` | - | 160 | **byte-exact on the disc** |
| [`text/sub_6A8F08.c`](text/sub_6A8F08.c) | a routine of three calls | `0x6A8F08` | - | 160 | **byte-exact on the disc** |
| [`text/sub_6A9588.c`](text/sub_6A9588.c) | a routine of three calls | `0x6A9588` | - | 156 | **byte-exact on the disc** |
| [`text/sub_7ADE8C.c`](text/sub_7ADE8C.c) | an accessor | `0x7ADE8C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2D930.c`](text/sub_2D930.c) | a routine with one test | `0x2D930` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2DC80.c`](text/sub_2DC80.c) | a routine with one test | `0x2DC80` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2EA30.c`](text/sub_2EA30.c) | a routine with one test | `0x2EA30` | - | 224 | **byte-exact on the disc** |
| [`text/sub_308F8.c`](text/sub_308F8.c) | a routine with one test | `0x308F8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_31408.c`](text/sub_31408.c) | a routine with one test | `0x31408` | - | 224 | **byte-exact on the disc** |
| [`text/sub_34018.c`](text/sub_34018.c) | a routine with one test | `0x34018` | - | 224 | **byte-exact on the disc** |
| [`text/sub_A8960.c`](text/sub_A8960.c) | a routine with one test | `0xA8960` | - | 184 | **byte-exact on the disc** |
| [`text/sub_A8AE8.c`](text/sub_A8AE8.c) | a routine with one test | `0xA8AE8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_B5070.c`](text/sub_B5070.c) | a routine with one test | `0xB5070` | - | 184 | **byte-exact on the disc** |
| [`text/sub_17B28.c`](text/sub_17B28.c) | a routine with no tests | `0x17B28` | - | 68 | **byte-exact on the disc** |
| [`text/sub_17D80.c`](text/sub_17D80.c) | a routine with no tests | `0x17D80` | - | 68 | **byte-exact on the disc** |
| [`text/sub_183F0.c`](text/sub_183F0.c) | a routine with no tests | `0x183F0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_18700.c`](text/sub_18700.c) | a routine with no tests | `0x18700` | - | 68 | **byte-exact on the disc** |
| [`text/sub_25260.c`](text/sub_25260.c) | a routine with no tests | `0x25260` | - | 60 | **byte-exact on the disc** |
| [`text/sub_44148.c`](text/sub_44148.c) | a setter with no tests | `0x44148` | - | 24 | **byte-exact on the disc** |
| [`text/sub_44170.c`](text/sub_44170.c) | a setter with no tests | `0x44170` | - | 28 | **byte-exact on the disc** |
| [`text/sub_44488.c`](text/sub_44488.c) | a routine with no tests | `0x44488` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5F308.c`](text/sub_5F308.c) | a routine with no tests | `0x5F308` | - | 96 | **byte-exact on the disc** |
| [`text/sub_DDCE0.c`](text/sub_DDCE0.c) | a routine with no tests | `0xDDCE0` | - | 164 | **byte-exact on the disc** |
| [`text/sub_E6F30.c`](text/sub_E6F30.c) | a setter with no tests | `0xE6F30` | - | 36 | **byte-exact on the disc** |
| [`text/sub_E9120.c`](text/sub_E9120.c) | a routine with no tests | `0xE9120` | - | 116 | **byte-exact on the disc** |
| [`text/sub_10AA50.c`](text/sub_10AA50.c) | a routine with no tests | `0x10AA50` | - | 72 | **byte-exact on the disc** |
| [`text/sub_128A60.c`](text/sub_128A60.c) | a routine with no tests | `0x128A60` | - | 164 | **byte-exact on the disc** |
| [`text/sub_1448E0.c`](text/sub_1448E0.c) | a setter with no tests | `0x1448E0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_1523E0.c`](text/sub_1523E0.c) | a routine with no tests | `0x1523E0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1A2580.c`](text/sub_1A2580.c) | a setter with no tests | `0x1A2580` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1B4DE8.c`](text/sub_1B4DE8.c) | a routine with no tests | `0x1B4DE8` | - | 148 | **byte-exact on the disc** |
| [`text/sub_1BEB70.c`](text/sub_1BEB70.c) | a routine with no tests | `0x1BEB70` | - | 100 | **byte-exact on the disc** |
| [`text/sub_1F5570.c`](text/sub_1F5570.c) | a routine with no tests | `0x1F5570` | - | 80 | **byte-exact on the disc** |
| [`text/sub_1F5F10.c`](text/sub_1F5F10.c) | a setter with no tests | `0x1F5F10` | - | 32 | **byte-exact on the disc** |
| [`text/sub_23D810.c`](text/sub_23D810.c) | a setter with no tests | `0x23D810` | - | 44 | **byte-exact on the disc** |
| [`text/sub_23D840.c`](text/sub_23D840.c) | a setter with no tests | `0x23D840` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2ECA60.c`](text/sub_2ECA60.c) | a routine with no tests | `0x2ECA60` | - | 68 | **byte-exact on the disc** |
| [`text/sub_33EA18.c`](text/sub_33EA18.c) | a setter with no tests | `0x33EA18` | - | 16 | **byte-exact on the disc** |
| [`text/sub_33EA30.c`](text/sub_33EA30.c) | a setter with no tests | `0x33EA30` | - | 20 | **byte-exact on the disc** |
| [`text/sub_361E28.c`](text/sub_361E28.c) | a setter with no tests | `0x361E28` | - | 24 | **byte-exact on the disc** |
| [`text/sub_3727A0.c`](text/sub_3727A0.c) | a routine with no tests | `0x3727A0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_399028.c`](text/sub_399028.c) | a routine with no tests | `0x399028` | - | 120 | **byte-exact on the disc** |
| [`text/sub_43BFE8.c`](text/sub_43BFE8.c) | a routine with no tests | `0x43BFE8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_462E80.c`](text/sub_462E80.c) | a setter with no tests | `0x462E80` | - | 20 | **byte-exact on the disc** |
| [`text/sub_48B490.c`](text/sub_48B490.c) | a setter with no tests | `0x48B490` | - | 24 | **byte-exact on the disc** |
| [`text/sub_494EE0.c`](text/sub_494EE0.c) | a setter with no tests | `0x494EE0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_4E8968.c`](text/sub_4E8968.c) | a setter with no tests | `0x4E8968` | - | 20 | **byte-exact on the disc** |
| [`text/sub_542268.c`](text/sub_542268.c) | a setter with no tests | `0x542268` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5BAD08.c`](text/sub_5BAD08.c) | a routine with no tests | `0x5BAD08` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5BE0C0.c`](text/sub_5BE0C0.c) | a setter with no tests | `0x5BE0C0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5CE0D8.c`](text/sub_5CE0D8.c) | a setter with no tests | `0x5CE0D8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5CE160.c`](text/sub_5CE160.c) | a setter with no tests | `0x5CE160` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5CE1E8.c`](text/sub_5CE1E8.c) | a setter with no tests | `0x5CE1E8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5D3338.c`](text/sub_5D3338.c) | a setter with no tests | `0x5D3338` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5D3360.c`](text/sub_5D3360.c) | a setter with no tests | `0x5D3360` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5D33B8.c`](text/sub_5D33B8.c) | a setter with no tests | `0x5D33B8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5D5498.c`](text/sub_5D5498.c) | a setter with no tests | `0x5D5498` | - | 28 | **byte-exact on the disc** |
| [`text/sub_615CB0.c`](text/sub_615CB0.c) | a setter with no tests | `0x615CB0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_61B760.c`](text/sub_61B760.c) | a setter with no tests | `0x61B760` | - | 16 | **byte-exact on the disc** |
| [`text/sub_61CE20.c`](text/sub_61CE20.c) | a setter with no tests | `0x61CE20` | - | 20 | **byte-exact on the disc** |
| [`text/sub_61F620.c`](text/sub_61F620.c) | a routine with no tests | `0x61F620` | - | 68 | **byte-exact on the disc** |
| [`text/sub_6263C0.c`](text/sub_6263C0.c) | a setter with no tests | `0x6263C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6263D0.c`](text/sub_6263D0.c) | a setter with no tests | `0x6263D0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_643CE8.c`](text/sub_643CE8.c) | a setter with no tests | `0x643CE8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_644310.c`](text/sub_644310.c) | a routine with no tests | `0x644310` | - | 64 | **byte-exact on the disc** |
| [`text/sub_644350.c`](text/sub_644350.c) | a routine with no tests | `0x644350` | - | 148 | **byte-exact on the disc** |
| [`text/sub_64F998.c`](text/sub_64F998.c) | a routine with no tests | `0x64F998` | - | 92 | **byte-exact on the disc** |
| [`text/sub_65A5B0.c`](text/sub_65A5B0.c) | a setter with no tests | `0x65A5B0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_65EBA8.c`](text/sub_65EBA8.c) | a setter with no tests | `0x65EBA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_65ECE0.c`](text/sub_65ECE0.c) | a setter with no tests | `0x65ECE0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_668668.c`](text/sub_668668.c) | a setter with no tests | `0x668668` | - | 20 | **byte-exact on the disc** |
| [`text/sub_668730.c`](text/sub_668730.c) | a setter with no tests | `0x668730` | - | 28 | **byte-exact on the disc** |
| [`text/sub_67EDA0.c`](text/sub_67EDA0.c) | a routine with no tests | `0x67EDA0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6909C0.c`](text/sub_6909C0.c) | a setter with no tests | `0x6909C0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_696470.c`](text/sub_696470.c) | a setter with no tests | `0x696470` | - | 20 | **byte-exact on the disc** |
| [`text/sub_697FC0.c`](text/sub_697FC0.c) | a setter with no tests | `0x697FC0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_69B850.c`](text/sub_69B850.c) | a setter with no tests | `0x69B850` | - | 24 | **byte-exact on the disc** |
| [`text/sub_69BA38.c`](text/sub_69BA38.c) | a setter with no tests | `0x69BA38` | - | 16 | **byte-exact on the disc** |
| [`text/sub_69BA48.c`](text/sub_69BA48.c) | a setter with no tests | `0x69BA48` | - | 16 | **byte-exact on the disc** |
| [`text/sub_746CD0.c`](text/sub_746CD0.c) | a routine with no tests | `0x746CD0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_746D28.c`](text/sub_746D28.c) | a routine with no tests | `0x746D28` | - | 88 | **byte-exact on the disc** |
| [`text/sub_746D80.c`](text/sub_746D80.c) | a routine with no tests | `0x746D80` | - | 92 | **byte-exact on the disc** |
| [`text/sub_746DDC.c`](text/sub_746DDC.c) | a routine with no tests | `0x746DDC` | - | 92 | **byte-exact on the disc** |
| [`text/sub_7474B0.c`](text/sub_7474B0.c) | a routine with no tests | `0x7474B0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_747508.c`](text/sub_747508.c) | a routine with no tests | `0x747508` | - | 88 | **byte-exact on the disc** |
| [`text/sub_747560.c`](text/sub_747560.c) | a routine with no tests | `0x747560` | - | 92 | **byte-exact on the disc** |
| [`text/sub_7475BC.c`](text/sub_7475BC.c) | a routine with no tests | `0x7475BC` | - | 92 | **byte-exact on the disc** |
| [`text/sub_747618.c`](text/sub_747618.c) | a routine with no tests | `0x747618` | - | 92 | **byte-exact on the disc** |
| [`text/sub_747674.c`](text/sub_747674.c) | a routine with no tests | `0x747674` | - | 92 | **byte-exact on the disc** |
| [`text/sub_747830.c`](text/sub_747830.c) | a routine with no tests | `0x747830` | - | 96 | **byte-exact on the disc** |
| [`text/sub_747890.c`](text/sub_747890.c) | a routine with no tests | `0x747890` | - | 96 | **byte-exact on the disc** |
| [`text/sub_7478F0.c`](text/sub_7478F0.c) | a routine with no tests | `0x7478F0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_74794C.c`](text/sub_74794C.c) | a routine with no tests | `0x74794C` | - | 92 | **byte-exact on the disc** |
| [`text/sub_75A820.c`](text/sub_75A820.c) | a setter with no tests | `0x75A820` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7BF040.c`](text/sub_7BF040.c) | a routine with no tests | `0x7BF040` | - | 72 | **byte-exact on the disc** |
| [`text/sub_7E4410.c`](text/sub_7E4410.c) | a setter with no tests | `0x7E4410` | - | 24 | **byte-exact on the disc** |
| [`text/sub_7E4428.c`](text/sub_7E4428.c) | a setter with no tests | `0x7E4428` | - | 24 | **byte-exact on the disc** |
| [`text/sub_7E44A8.c`](text/sub_7E44A8.c) | a setter with no tests | `0x7E44A8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_7E7C48.c`](text/sub_7E7C48.c) | a setter with no tests | `0x7E7C48` | - | 24 | **byte-exact on the disc** |
| [`text/sub_68948.c`](text/sub_68948.c) | a routine with no tests | `0x68948` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1DEDD8.c`](text/sub_1DEDD8.c) | a routine with no tests | `0x1DEDD8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_21F098.c`](text/sub_21F098.c) | a routine with no tests | `0x21F098` | - | 64 | **byte-exact on the disc** |
| [`text/sub_322330.c`](text/sub_322330.c) | a routine with no tests | `0x322330` | - | 88 | **byte-exact on the disc** |
| [`text/sub_3C7070.c`](text/sub_3C7070.c) | a routine with no tests | `0x3C7070` | - | 72 | **byte-exact on the disc** |
| [`text/sub_452548.c`](text/sub_452548.c) | a routine with no tests | `0x452548` | - | 172 | **byte-exact on the disc** |
| [`text/sub_462E60.c`](text/sub_462E60.c) | a setter with no tests | `0x462E60` | - | 16 | **byte-exact on the disc** |
| [`text/sub_501B20.c`](text/sub_501B20.c) | an accessor with no tests | `0x501B20` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5D16F0.c`](text/sub_5D16F0.c) | a setter with no tests | `0x5D16F0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_636F70.c`](text/sub_636F70.c) | an accessor with no tests | `0x636F70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_72F32C.c`](text/sub_72F32C.c) | a routine with no tests | `0x72F32C` | - | 140 | **byte-exact on the disc** |
| [`text/sub_14398.c`](text/sub_14398.c) | an accessor with no tests | `0x14398` | - | 12 | **byte-exact on the disc** |
| [`text/sub_15738.c`](text/sub_15738.c) | a routine with no tests | `0x15738` | - | 52 | **byte-exact on the disc** |
| [`text/sub_186B0.c`](text/sub_186B0.c) | a setter with no tests | `0x186B0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1B768.c`](text/sub_1B768.c) | a routine with no tests | `0x1B768` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1EAE0.c`](text/sub_1EAE0.c) | a routine with no tests | `0x1EAE0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_20598.c`](text/sub_20598.c) | a routine with no tests | `0x20598` | - | 248 | **byte-exact on the disc** |
| [`text/sub_23900.c`](text/sub_23900.c) | a routine with no tests | `0x23900` | - | 92 | **byte-exact on the disc** |
| [`text/sub_24A70.c`](text/sub_24A70.c) | an accessor with no tests | `0x24A70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_25F18.c`](text/sub_25F18.c) | a routine with no tests | `0x25F18` | - | 48 | **byte-exact on the disc** |
| [`text/sub_26048.c`](text/sub_26048.c) | a routine with no tests | `0x26048` | - | 60 | **byte-exact on the disc** |
| [`text/sub_26FB0.c`](text/sub_26FB0.c) | an accessor with no tests | `0x26FB0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_352D0.c`](text/sub_352D0.c) | an accessor with no tests | `0x352D0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A558.c`](text/sub_3A558.c) | a routine with no tests | `0x3A558` | - | 72 | **byte-exact on the disc** |
| [`text/sub_43E58.c`](text/sub_43E58.c) | a routine with no tests | `0x43E58` | - | 52 | **byte-exact on the disc** |
| [`text/sub_57428.c`](text/sub_57428.c) | a routine with no tests | `0x57428` | - | 72 | **byte-exact on the disc** |
| [`text/sub_61218.c`](text/sub_61218.c) | a routine with no tests | `0x61218` | - | 88 | **byte-exact on the disc** |
| [`text/sub_62920.c`](text/sub_62920.c) | a setter with no tests | `0x62920` | - | 40 | **byte-exact on the disc** |
| [`text/sub_67520.c`](text/sub_67520.c) | a routine with no tests | `0x67520` | - | 84 | **byte-exact on the disc** |
| [`text/sub_68500.c`](text/sub_68500.c) | a routine with no tests | `0x68500` | - | 116 | **byte-exact on the disc** |
| [`text/sub_68718.c`](text/sub_68718.c) | a routine with no tests | `0x68718` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68750.c`](text/sub_68750.c) | a routine with no tests | `0x68750` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68788.c`](text/sub_68788.c) | a routine with no tests | `0x68788` | - | 52 | **byte-exact on the disc** |
| [`text/sub_687C0.c`](text/sub_687C0.c) | a routine with no tests | `0x687C0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_687F8.c`](text/sub_687F8.c) | a routine with no tests | `0x687F8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68868.c`](text/sub_68868.c) | a routine with no tests | `0x68868` | - | 52 | **byte-exact on the disc** |
| [`text/sub_688D8.c`](text/sub_688D8.c) | a routine with no tests | `0x688D8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68910.c`](text/sub_68910.c) | a routine with no tests | `0x68910` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68980.c`](text/sub_68980.c) | a routine with no tests | `0x68980` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68A28.c`](text/sub_68A28.c) | a routine with no tests | `0x68A28` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68A60.c`](text/sub_68A60.c) | a routine with no tests | `0x68A60` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68A98.c`](text/sub_68A98.c) | a routine with no tests | `0x68A98` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68AD0.c`](text/sub_68AD0.c) | a routine with no tests | `0x68AD0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68B08.c`](text/sub_68B08.c) | a routine with no tests | `0x68B08` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68B78.c`](text/sub_68B78.c) | a routine with no tests | `0x68B78` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68BB0.c`](text/sub_68BB0.c) | a routine with no tests | `0x68BB0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68BE8.c`](text/sub_68BE8.c) | a routine with no tests | `0x68BE8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68C20.c`](text/sub_68C20.c) | a routine with no tests | `0x68C20` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68C58.c`](text/sub_68C58.c) | a routine with no tests | `0x68C58` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68CE8.c`](text/sub_68CE8.c) | a routine with no tests | `0x68CE8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68D20.c`](text/sub_68D20.c) | a routine with no tests | `0x68D20` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68D58.c`](text/sub_68D58.c) | a routine with no tests | `0x68D58` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68D90.c`](text/sub_68D90.c) | a routine with no tests | `0x68D90` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68DC8.c`](text/sub_68DC8.c) | a routine with no tests | `0x68DC8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7C248.c`](text/sub_7C248.c) | a setter with no tests | `0x7C248` | - | 132 | **byte-exact on the disc** |
| [`text/sub_7D718.c`](text/sub_7D718.c) | a setter with no tests | `0x7D718` | - | 44 | **byte-exact on the disc** |
| [`text/sub_CB4C0.c`](text/sub_CB4C0.c) | a routine with no tests | `0xCB4C0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_E8EE0.c`](text/sub_E8EE0.c) | a routine with no tests | `0xE8EE0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_F5A58.c`](text/sub_F5A58.c) | a setter with no tests | `0xF5A58` | - | 40 | **byte-exact on the disc** |
| [`text/sub_F5A88.c`](text/sub_F5A88.c) | a routine with no tests | `0xF5A88` | - | 108 | **byte-exact on the disc** |
| [`text/sub_112B20.c`](text/sub_112B20.c) | a routine with no tests | `0x112B20` | - | 56 | **byte-exact on the disc** |
| [`text/sub_112B58.c`](text/sub_112B58.c) | a routine with no tests | `0x112B58` | - | 76 | **byte-exact on the disc** |
| [`text/sub_118358.c`](text/sub_118358.c) | a routine with no tests | `0x118358` | - | 108 | **byte-exact on the disc** |
| [`text/sub_11D370.c`](text/sub_11D370.c) | a routine with no tests | `0x11D370` | - | 120 | **byte-exact on the disc** |
| [`text/sub_120220.c`](text/sub_120220.c) | a routine with no tests | `0x120220` | - | 108 | **byte-exact on the disc** |
| [`text/sub_1367B8.c`](text/sub_1367B8.c) | a routine with no tests | `0x1367B8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_13AAB8.c`](text/sub_13AAB8.c) | a setter with no tests | `0x13AAB8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_13CC30.c`](text/sub_13CC30.c) | a setter with no tests | `0x13CC30` | - | 48 | **byte-exact on the disc** |
| [`text/sub_13E9E8.c`](text/sub_13E9E8.c) | a routine with no tests | `0x13E9E8` | - | 208 | **byte-exact on the disc** |
| [`text/sub_147D48.c`](text/sub_147D48.c) | a routine with no tests | `0x147D48` | - | 108 | **byte-exact on the disc** |
| [`text/sub_14A4E0.c`](text/sub_14A4E0.c) | a routine with no tests | `0x14A4E0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_157070.c`](text/sub_157070.c) | a routine with no tests | `0x157070` | - | 108 | **byte-exact on the disc** |
| [`text/sub_15C400.c`](text/sub_15C400.c) | a routine with no tests | `0x15C400` | - | 108 | **byte-exact on the disc** |
| [`text/sub_161BE0.c`](text/sub_161BE0.c) | a setter with no tests | `0x161BE0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1668A0.c`](text/sub_1668A0.c) | a routine with no tests | `0x1668A0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_16A2B0.c`](text/sub_16A2B0.c) | a routine with no tests | `0x16A2B0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_177CC8.c`](text/sub_177CC8.c) | a routine with no tests | `0x177CC8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_179698.c`](text/sub_179698.c) | a setter with no tests | `0x179698` | - | 20 | **byte-exact on the disc** |
| [`text/sub_179840.c`](text/sub_179840.c) | a setter with no tests | `0x179840` | - | 20 | **byte-exact on the disc** |
| [`text/sub_17A4C8.c`](text/sub_17A4C8.c) | a routine with no tests | `0x17A4C8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_18EE40.c`](text/sub_18EE40.c) | a setter with no tests | `0x18EE40` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1945A0.c`](text/sub_1945A0.c) | a routine with no tests | `0x1945A0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_19BEB0.c`](text/sub_19BEB0.c) | a setter with no tests | `0x19BEB0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_19C1C0.c`](text/sub_19C1C0.c) | a setter with no tests | `0x19C1C0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1A2BA8.c`](text/sub_1A2BA8.c) | a routine with no tests | `0x1A2BA8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1A9BB0.c`](text/sub_1A9BB0.c) | a routine with no tests | `0x1A9BB0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1AB8F8.c`](text/sub_1AB8F8.c) | a routine with no tests | `0x1AB8F8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1ADEA8.c`](text/sub_1ADEA8.c) | a setter with no tests | `0x1ADEA8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1D2210.c`](text/sub_1D2210.c) | a routine with no tests | `0x1D2210` | - | 88 | **byte-exact on the disc** |
| [`text/sub_1E0498.c`](text/sub_1E0498.c) | an accessor with no tests | `0x1E0498` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1E1A70.c`](text/sub_1E1A70.c) | an accessor with no tests | `0x1E1A70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_1E2698.c`](text/sub_1E2698.c) | a routine with no tests | `0x1E2698` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1E4558.c`](text/sub_1E4558.c) | a routine with no tests | `0x1E4558` | - | 136 | **byte-exact on the disc** |
| [`text/sub_1F9948.c`](text/sub_1F9948.c) | a routine with no tests | `0x1F9948` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1F9CE0.c`](text/sub_1F9CE0.c) | a routine with no tests | `0x1F9CE0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1FA028.c`](text/sub_1FA028.c) | a routine with no tests | `0x1FA028` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1FCF50.c`](text/sub_1FCF50.c) | a routine with no tests | `0x1FCF50` | - | 100 | **byte-exact on the disc** |
| [`text/sub_1FE1A8.c`](text/sub_1FE1A8.c) | a routine with no tests | `0x1FE1A8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_202868.c`](text/sub_202868.c) | a routine with no tests | `0x202868` | - | 124 | **byte-exact on the disc** |
| [`text/sub_20D7F0.c`](text/sub_20D7F0.c) | a routine with no tests | `0x20D7F0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_20E840.c`](text/sub_20E840.c) | a routine with no tests | `0x20E840` | - | 100 | **byte-exact on the disc** |
| [`text/sub_20FDE8.c`](text/sub_20FDE8.c) | a routine with no tests | `0x20FDE8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_21B608.c`](text/sub_21B608.c) | a setter with no tests | `0x21B608` | - | 40 | **byte-exact on the disc** |
| [`text/sub_22A2F0.c`](text/sub_22A2F0.c) | a routine with no tests | `0x22A2F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_235238.c`](text/sub_235238.c) | a routine with no tests | `0x235238` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2352A8.c`](text/sub_2352A8.c) | a routine with no tests | `0x2352A8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_235B28.c`](text/sub_235B28.c) | a routine with no tests | `0x235B28` | - | 64 | **byte-exact on the disc** |
| [`text/sub_23C060.c`](text/sub_23C060.c) | a routine with no tests | `0x23C060` | - | 120 | **byte-exact on the disc** |
| [`text/sub_23C458.c`](text/sub_23C458.c) | a routine with no tests | `0x23C458` | - | 120 | **byte-exact on the disc** |
| [`text/sub_23C6F0.c`](text/sub_23C6F0.c) | a routine with no tests | `0x23C6F0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_23E540.c`](text/sub_23E540.c) | a routine with no tests | `0x23E540` | - | 76 | **byte-exact on the disc** |
| [`text/sub_2445C0.c`](text/sub_2445C0.c) | a routine with no tests | `0x2445C0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_244A30.c`](text/sub_244A30.c) | an accessor with no tests | `0x244A30` | - | 12 | **byte-exact on the disc** |
| [`text/sub_24D3F8.c`](text/sub_24D3F8.c) | a setter with no tests | `0x24D3F8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_24D488.c`](text/sub_24D488.c) | a routine with no tests | `0x24D488` | - | 48 | **byte-exact on the disc** |
| [`text/sub_24D538.c`](text/sub_24D538.c) | an accessor with no tests | `0x24D538` | - | 56 | **byte-exact on the disc** |
| [`text/sub_253FA0.c`](text/sub_253FA0.c) | a routine with no tests | `0x253FA0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_2577E0.c`](text/sub_2577E0.c) | a routine with no tests | `0x2577E0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_26A338.c`](text/sub_26A338.c) | a routine with no tests | `0x26A338` | - | 52 | **byte-exact on the disc** |
| [`text/sub_26A510.c`](text/sub_26A510.c) | a setter with no tests | `0x26A510` | - | 40 | **byte-exact on the disc** |
| [`text/sub_277360.c`](text/sub_277360.c) | an accessor with no tests | `0x277360` | - | 12 | **byte-exact on the disc** |
| [`text/sub_277370.c`](text/sub_277370.c) | an accessor with no tests | `0x277370` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2773E8.c`](text/sub_2773E8.c) | a setter with no tests | `0x2773E8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2773F8.c`](text/sub_2773F8.c) | a setter with no tests | `0x2773F8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_27AC38.c`](text/sub_27AC38.c) | a setter with no tests | `0x27AC38` | - | 28 | **byte-exact on the disc** |
| [`text/sub_27BF58.c`](text/sub_27BF58.c) | a setter with no tests | `0x27BF58` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2D1C00.c`](text/sub_2D1C00.c) | an accessor with no tests | `0x2D1C00` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2D2430.c`](text/sub_2D2430.c) | an accessor with no tests | `0x2D2430` | - | 12 | **byte-exact on the disc** |
| [`text/sub_2D47A0.c`](text/sub_2D47A0.c) | a setter with no tests | `0x2D47A0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2DB278.c`](text/sub_2DB278.c) | a setter with no tests | `0x2DB278` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2DB2A0.c`](text/sub_2DB2A0.c) | a setter with no tests | `0x2DB2A0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2E8358.c`](text/sub_2E8358.c) | a routine with no tests | `0x2E8358` | - | 92 | **byte-exact on the disc** |
| [`text/sub_2EC990.c`](text/sub_2EC990.c) | a routine with no tests | `0x2EC990` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2ED4F8.c`](text/sub_2ED4F8.c) | a routine with no tests | `0x2ED4F8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_2FB828.c`](text/sub_2FB828.c) | a setter with no tests | `0x2FB828` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2FEE70.c`](text/sub_2FEE70.c) | a setter with no tests | `0x2FEE70` | - | 24 | **byte-exact on the disc** |
| [`text/sub_2FFF10.c`](text/sub_2FFF10.c) | a setter with no tests | `0x2FFF10` | - | 20 | **byte-exact on the disc** |
| [`text/sub_3039B8.c`](text/sub_3039B8.c) | a routine with no tests | `0x3039B8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3059D8.c`](text/sub_3059D8.c) | a routine with no tests | `0x3059D8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_306E60.c`](text/sub_306E60.c) | a routine with no tests | `0x306E60` | - | 140 | **byte-exact on the disc** |
| [`text/sub_308D98.c`](text/sub_308D98.c) | a routine with no tests | `0x308D98` | - | 88 | **byte-exact on the disc** |
| [`text/sub_309CC8.c`](text/sub_309CC8.c) | a setter with no tests | `0x309CC8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_32D470.c`](text/sub_32D470.c) | a routine with no tests | `0x32D470` | - | 88 | **byte-exact on the disc** |
| [`text/sub_32E848.c`](text/sub_32E848.c) | a routine with no tests | `0x32E848` | - | 88 | **byte-exact on the disc** |
| [`text/sub_32FD48.c`](text/sub_32FD48.c) | a routine with no tests | `0x32FD48` | - | 88 | **byte-exact on the disc** |
| [`text/sub_356F80.c`](text/sub_356F80.c) | a routine with no tests | `0x356F80` | - | 152 | **byte-exact on the disc** |
| [`text/sub_35BAD8.c`](text/sub_35BAD8.c) | a routine with no tests | `0x35BAD8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_362098.c`](text/sub_362098.c) | a routine with no tests | `0x362098` | - | 56 | **byte-exact on the disc** |
| [`text/sub_375D20.c`](text/sub_375D20.c) | a routine with no tests | `0x375D20` | - | 152 | **byte-exact on the disc** |
| [`text/sub_3760B0.c`](text/sub_3760B0.c) | a routine with no tests | `0x3760B0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_376B08.c`](text/sub_376B08.c) | a routine with no tests | `0x376B08` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3775B8.c`](text/sub_3775B8.c) | a routine with no tests | `0x3775B8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_383290.c`](text/sub_383290.c) | a routine with no tests | `0x383290` | - | 180 | **byte-exact on the disc** |
| [`text/sub_383548.c`](text/sub_383548.c) | a routine with no tests | `0x383548` | - | 152 | **byte-exact on the disc** |
| [`text/sub_3843F0.c`](text/sub_3843F0.c) | a routine with no tests | `0x3843F0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_384AD8.c`](text/sub_384AD8.c) | a routine with no tests | `0x384AD8` | - | 160 | **byte-exact on the disc** |
| [`text/sub_384CA8.c`](text/sub_384CA8.c) | a routine with no tests | `0x384CA8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_384EB0.c`](text/sub_384EB0.c) | a routine with no tests | `0x384EB0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_385320.c`](text/sub_385320.c) | a routine with no tests | `0x385320` | - | 184 | **byte-exact on the disc** |
| [`text/sub_385828.c`](text/sub_385828.c) | a routine with no tests | `0x385828` | - | 72 | **byte-exact on the disc** |
| [`text/sub_38E450.c`](text/sub_38E450.c) | a setter with no tests | `0x38E450` | - | 16 | **byte-exact on the disc** |
| [`text/sub_38E7E0.c`](text/sub_38E7E0.c) | a routine with no tests | `0x38E7E0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_3909A8.c`](text/sub_3909A8.c) | an accessor with no tests | `0x3909A8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3909B8.c`](text/sub_3909B8.c) | a routine with no tests | `0x3909B8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_390B30.c`](text/sub_390B30.c) | a setter with no tests | `0x390B30` | - | 132 | **byte-exact on the disc** |
| [`text/sub_39DE90.c`](text/sub_39DE90.c) | a setter with no tests | `0x39DE90` | - | 24 | **byte-exact on the disc** |
| [`text/sub_39DEA8.c`](text/sub_39DEA8.c) | a setter with no tests | `0x39DEA8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39EEB8.c`](text/sub_39EEB8.c) | a routine with no tests | `0x39EEB8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_39F9F8.c`](text/sub_39F9F8.c) | a routine with no tests | `0x39F9F8` | - | 116 | **byte-exact on the disc** |
| [`text/sub_3A0A28.c`](text/sub_3A0A28.c) | a setter with no tests | `0x3A0A28` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A0A38.c`](text/sub_3A0A38.c) | an accessor with no tests | `0x3A0A38` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A4BA8.c`](text/sub_3A4BA8.c) | an accessor with no tests | `0x3A4BA8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A4BB8.c`](text/sub_3A4BB8.c) | an accessor with no tests | `0x3A4BB8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_3A4ED0.c`](text/sub_3A4ED0.c) | a routine with no tests | `0x3A4ED0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3A4F88.c`](text/sub_3A4F88.c) | a routine with no tests | `0x3A4F88` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3A52D8.c`](text/sub_3A52D8.c) | a routine with no tests | `0x3A52D8` | - | 148 | **byte-exact on the disc** |
| [`text/sub_3A6EF0.c`](text/sub_3A6EF0.c) | a setter with no tests | `0x3A6EF0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_3BA1B0.c`](text/sub_3BA1B0.c) | a setter with no tests | `0x3BA1B0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3CE368.c`](text/sub_3CE368.c) | a routine with no tests | `0x3CE368` | - | 88 | **byte-exact on the disc** |
| [`text/sub_42B340.c`](text/sub_42B340.c) | a setter with no tests | `0x42B340` | - | 24 | **byte-exact on the disc** |
| [`text/sub_42B368.c`](text/sub_42B368.c) | a setter with no tests | `0x42B368` | - | 12 | **byte-exact on the disc** |
| [`text/sub_431700.c`](text/sub_431700.c) | a routine with no tests | `0x431700` | - | 88 | **byte-exact on the disc** |
| [`text/sub_431E70.c`](text/sub_431E70.c) | a routine with no tests | `0x431E70` | - | 96 | **byte-exact on the disc** |
| [`text/sub_434C80.c`](text/sub_434C80.c) | a routine with no tests | `0x434C80` | - | 140 | **byte-exact on the disc** |
| [`text/sub_43A000.c`](text/sub_43A000.c) | a setter with no tests | `0x43A000` | - | 40 | **byte-exact on the disc** |
| [`text/sub_43C098.c`](text/sub_43C098.c) | a routine with no tests | `0x43C098` | - | 88 | **byte-exact on the disc** |
| [`text/sub_454610.c`](text/sub_454610.c) | a setter with no tests | `0x454610` | - | 16 | **byte-exact on the disc** |
| [`text/sub_455068.c`](text/sub_455068.c) | a setter with no tests | `0x455068` | - | 40 | **byte-exact on the disc** |
| [`text/sub_4550B8.c`](text/sub_4550B8.c) | a setter with no tests | `0x4550B8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_45B7B8.c`](text/sub_45B7B8.c) | a routine with no tests | `0x45B7B8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_45DE68.c`](text/sub_45DE68.c) | a setter with no tests | `0x45DE68` | - | 40 | **byte-exact on the disc** |
| [`text/sub_462E50.c`](text/sub_462E50.c) | an accessor with no tests | `0x462E50` | - | 12 | **byte-exact on the disc** |
| [`text/sub_462E70.c`](text/sub_462E70.c) | an accessor with no tests | `0x462E70` | - | 12 | **byte-exact on the disc** |
| [`text/sub_462E98.c`](text/sub_462E98.c) | a setter with no tests | `0x462E98` | - | 16 | **byte-exact on the disc** |
| [`text/sub_462ED0.c`](text/sub_462ED0.c) | an accessor with no tests | `0x462ED0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_467170.c`](text/sub_467170.c) | a setter with no tests | `0x467170` | - | 40 | **byte-exact on the disc** |
| [`text/sub_4678E0.c`](text/sub_4678E0.c) | a setter with no tests | `0x4678E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_467AB8.c`](text/sub_467AB8.c) | a routine with no tests | `0x467AB8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_46B528.c`](text/sub_46B528.c) | a routine with no tests | `0x46B528` | - | 120 | **byte-exact on the disc** |
| [`text/sub_47A728.c`](text/sub_47A728.c) | a routine with no tests | `0x47A728` | - | 56 | **byte-exact on the disc** |
| [`text/sub_488060.c`](text/sub_488060.c) | an accessor with no tests | `0x488060` | - | 12 | **byte-exact on the disc** |
| [`text/sub_488070.c`](text/sub_488070.c) | an accessor with no tests | `0x488070` | - | 12 | **byte-exact on the disc** |
| [`text/sub_48B4C8.c`](text/sub_48B4C8.c) | an accessor with no tests | `0x48B4C8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_48B568.c`](text/sub_48B568.c) | a setter with no tests | `0x48B568` | - | 16 | **byte-exact on the disc** |
| [`text/sub_493490.c`](text/sub_493490.c) | a routine with no tests | `0x493490` | - | 184 | **byte-exact on the disc** |
| [`text/sub_493EC8.c`](text/sub_493EC8.c) | a routine with no tests | `0x493EC8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_4A6988.c`](text/sub_4A6988.c) | a setter with no tests | `0x4A6988` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4A8300.c`](text/sub_4A8300.c) | a setter with no tests | `0x4A8300` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4BA618.c`](text/sub_4BA618.c) | a setter with no tests | `0x4BA618` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4C0BA0.c`](text/sub_4C0BA0.c) | a setter with no tests | `0x4C0BA0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_4F40A8.c`](text/sub_4F40A8.c) | a setter with no tests | `0x4F40A8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_4F40C8.c`](text/sub_4F40C8.c) | a setter with no tests | `0x4F40C8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4F8000.c`](text/sub_4F8000.c) | a setter with no tests | `0x4F8000` | - | 40 | **byte-exact on the disc** |
| [`text/sub_4F8028.c`](text/sub_4F8028.c) | a setter with no tests | `0x4F8028` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5019D0.c`](text/sub_5019D0.c) | a setter with no tests | `0x5019D0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_51EE20.c`](text/sub_51EE20.c) | a setter with no tests | `0x51EE20` | - | 16 | **byte-exact on the disc** |
| [`text/sub_51F578.c`](text/sub_51F578.c) | a setter with no tests | `0x51F578` | - | 16 | **byte-exact on the disc** |
| [`text/sub_51F678.c`](text/sub_51F678.c) | a setter with no tests | `0x51F678` | - | 12 | **byte-exact on the disc** |
| [`text/sub_51F688.c`](text/sub_51F688.c) | a setter with no tests | `0x51F688` | - | 12 | **byte-exact on the disc** |
| [`text/sub_536940.c`](text/sub_536940.c) | a setter with no tests | `0x536940` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5372A0.c`](text/sub_5372A0.c) | a setter with no tests | `0x5372A0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_539C90.c`](text/sub_539C90.c) | a setter with no tests | `0x539C90` | - | 16 | **byte-exact on the disc** |
| [`text/sub_540800.c`](text/sub_540800.c) | a setter with no tests | `0x540800` | - | 28 | **byte-exact on the disc** |
| [`text/sub_595278.c`](text/sub_595278.c) | a setter with no tests | `0x595278` | - | 36 | **byte-exact on the disc** |
| [`text/sub_59CCF8.c`](text/sub_59CCF8.c) | an accessor with no tests | `0x59CCF8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_59EB80.c`](text/sub_59EB80.c) | a setter with no tests | `0x59EB80` | - | 136 | **byte-exact on the disc** |
| [`text/sub_5B4188.c`](text/sub_5B4188.c) | a routine with no tests | `0x5B4188` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B62D0.c`](text/sub_5B62D0.c) | a routine with no tests | `0x5B62D0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B6320.c`](text/sub_5B6320.c) | a routine with no tests | `0x5B6320` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B6358.c`](text/sub_5B6358.c) | a routine with no tests | `0x5B6358` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B6D68.c`](text/sub_5B6D68.c) | a routine with no tests | `0x5B6D68` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B6DF0.c`](text/sub_5B6DF0.c) | a routine with no tests | `0x5B6DF0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B7BE8.c`](text/sub_5B7BE8.c) | a routine with no tests | `0x5B7BE8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B7C38.c`](text/sub_5B7C38.c) | a routine with no tests | `0x5B7C38` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B84C0.c`](text/sub_5B84C0.c) | a routine with no tests | `0x5B84C0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5B8510.c`](text/sub_5B8510.c) | a routine with no tests | `0x5B8510` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BB268.c`](text/sub_5BB268.c) | a setter with no tests | `0x5BB268` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5BBE48.c`](text/sub_5BBE48.c) | a setter with no tests | `0x5BBE48` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5BC140.c`](text/sub_5BC140.c) | a setter with no tests | `0x5BC140` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5BEC40.c`](text/sub_5BEC40.c) | a routine with no tests | `0x5BEC40` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5BEF58.c`](text/sub_5BEF58.c) | a setter with no tests | `0x5BEF58` | - | 164 | **byte-exact on the disc** |
| [`text/sub_5BFE50.c`](text/sub_5BFE50.c) | a setter with no tests | `0x5BFE50` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C3A68.c`](text/sub_5C3A68.c) | an accessor with no tests | `0x5C3A68` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C3A78.c`](text/sub_5C3A78.c) | an accessor with no tests | `0x5C3A78` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C3A88.c`](text/sub_5C3A88.c) | an accessor with no tests | `0x5C3A88` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C5908.c`](text/sub_5C5908.c) | a routine with no tests | `0x5C5908` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5C5AC8.c`](text/sub_5C5AC8.c) | a routine with no tests | `0x5C5AC8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5C62A8.c`](text/sub_5C62A8.c) | a setter with no tests | `0x5C62A8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5C98D0.c`](text/sub_5C98D0.c) | an accessor with no tests | `0x5C98D0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5C98E0.c`](text/sub_5C98E0.c) | an accessor with no tests | `0x5C98E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5CB678.c`](text/sub_5CB678.c) | a setter with no tests | `0x5CB678` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5D16B0.c`](text/sub_5D16B0.c) | a setter with no tests | `0x5D16B0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5D16C0.c`](text/sub_5D16C0.c) | a setter with no tests | `0x5D16C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5D16D0.c`](text/sub_5D16D0.c) | a setter with no tests | `0x5D16D0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5D16E0.c`](text/sub_5D16E0.c) | a setter with no tests | `0x5D16E0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5E66C8.c`](text/sub_5E66C8.c) | a routine with no tests | `0x5E66C8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5E9BC8.c`](text/sub_5E9BC8.c) | a routine with no tests | `0x5E9BC8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5F3CF0.c`](text/sub_5F3CF0.c) | a setter with no tests | `0x5F3CF0` | - | 172 | **byte-exact on the disc** |
| [`text/sub_5F5790.c`](text/sub_5F5790.c) | a routine with no tests | `0x5F5790` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5F5AF8.c`](text/sub_5F5AF8.c) | a setter with no tests | `0x5F5AF8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5F5B08.c`](text/sub_5F5B08.c) | a setter with no tests | `0x5F5B08` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5F5B18.c`](text/sub_5F5B18.c) | a setter with no tests | `0x5F5B18` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5F5B28.c`](text/sub_5F5B28.c) | a setter with no tests | `0x5F5B28` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5F5D10.c`](text/sub_5F5D10.c) | a routine with no tests | `0x5F5D10` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5F6958.c`](text/sub_5F6958.c) | a setter with no tests | `0x5F6958` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5F6970.c`](text/sub_5F6970.c) | a setter with no tests | `0x5F6970` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5F69E0.c`](text/sub_5F69E0.c) | a setter with no tests | `0x5F69E0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5F6A30.c`](text/sub_5F6A30.c) | a setter with no tests | `0x5F6A30` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5F6EB8.c`](text/sub_5F6EB8.c) | a routine with no tests | `0x5F6EB8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_5F6F28.c`](text/sub_5F6F28.c) | a routine with no tests | `0x5F6F28` | - | 112 | **byte-exact on the disc** |
| [`text/sub_5F6F98.c`](text/sub_5F6F98.c) | a routine with no tests | `0x5F6F98` | - | 128 | **byte-exact on the disc** |
| [`text/sub_5FA870.c`](text/sub_5FA870.c) | a setter with no tests | `0x5FA870` | - | 12 | **byte-exact on the disc** |
| [`text/sub_60A830.c`](text/sub_60A830.c) | an accessor with no tests | `0x60A830` | - | 12 | **byte-exact on the disc** |
| [`text/sub_60AEF8.c`](text/sub_60AEF8.c) | a setter with no tests | `0x60AEF8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_60B7D0.c`](text/sub_60B7D0.c) | a setter with no tests | `0x60B7D0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_60D118.c`](text/sub_60D118.c) | a setter with no tests | `0x60D118` | - | 32 | **byte-exact on the disc** |
| [`text/sub_61B770.c`](text/sub_61B770.c) | a routine with no tests | `0x61B770` | - | 52 | **byte-exact on the disc** |
| [`text/sub_61BFF0.c`](text/sub_61BFF0.c) | a routine with no tests | `0x61BFF0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_62B890.c`](text/sub_62B890.c) | a routine with no tests | `0x62B890` | - | 52 | **byte-exact on the disc** |
| [`text/sub_62B980.c`](text/sub_62B980.c) | an accessor with no tests | `0x62B980` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B990.c`](text/sub_62B990.c) | an accessor with no tests | `0x62B990` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B9B0.c`](text/sub_62B9B0.c) | an accessor with no tests | `0x62B9B0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B9C0.c`](text/sub_62B9C0.c) | an accessor with no tests | `0x62B9C0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B9D0.c`](text/sub_62B9D0.c) | an accessor with no tests | `0x62B9D0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62DDA8.c`](text/sub_62DDA8.c) | an accessor with no tests | `0x62DDA8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_632720.c`](text/sub_632720.c) | a setter with no tests | `0x632720` | - | 20 | **byte-exact on the disc** |
| [`text/sub_636EF0.c`](text/sub_636EF0.c) | a setter with no tests | `0x636EF0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_636F00.c`](text/sub_636F00.c) | a setter with no tests | `0x636F00` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63BF30.c`](text/sub_63BF30.c) | an accessor with no tests | `0x63BF30` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63BF40.c`](text/sub_63BF40.c) | an accessor with no tests | `0x63BF40` | - | 12 | **byte-exact on the disc** |
| [`text/sub_63BFB8.c`](text/sub_63BFB8.c) | a routine with no tests | `0x63BFB8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_63C330.c`](text/sub_63C330.c) | a routine with no tests | `0x63C330` | - | 52 | **byte-exact on the disc** |
| [`text/sub_644170.c`](text/sub_644170.c) | a setter with no tests | `0x644170` | - | 20 | **byte-exact on the disc** |
| [`text/sub_644188.c`](text/sub_644188.c) | a setter with no tests | `0x644188` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6441B0.c`](text/sub_6441B0.c) | an accessor with no tests | `0x6441B0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6441C0.c`](text/sub_6441C0.c) | an accessor with no tests | `0x6441C0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_651428.c`](text/sub_651428.c) | an accessor with no tests | `0x651428` | - | 12 | **byte-exact on the disc** |
| [`text/sub_659080.c`](text/sub_659080.c) | a routine with no tests | `0x659080` | - | 52 | **byte-exact on the disc** |
| [`text/sub_65A530.c`](text/sub_65A530.c) | a setter with no tests | `0x65A530` | - | 28 | **byte-exact on the disc** |
| [`text/sub_667328.c`](text/sub_667328.c) | a routine with no tests | `0x667328` | - | 52 | **byte-exact on the disc** |
| [`text/sub_667B30.c`](text/sub_667B30.c) | a routine with no tests | `0x667B30` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68FF08.c`](text/sub_68FF08.c) | a routine with no tests | `0x68FF08` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6907A8.c`](text/sub_6907A8.c) | a routine with no tests | `0x6907A8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6929A8.c`](text/sub_6929A8.c) | a routine with no tests | `0x6929A8` | - | 180 | **byte-exact on the disc** |
| [`text/sub_6937C8.c`](text/sub_6937C8.c) | a routine with no tests | `0x6937C8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_695108.c`](text/sub_695108.c) | a routine with no tests | `0x695108` | - | 56 | **byte-exact on the disc** |
| [`text/sub_696428.c`](text/sub_696428.c) | an accessor with no tests | `0x696428` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6965E8.c`](text/sub_6965E8.c) | a routine with no tests | `0x6965E8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_6971A0.c`](text/sub_6971A0.c) | a routine with no tests | `0x6971A0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_699BA0.c`](text/sub_699BA0.c) | a routine with no tests | `0x699BA0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_699F60.c`](text/sub_699F60.c) | an accessor with no tests | `0x699F60` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6B7A80.c`](text/sub_6B7A80.c) | a setter with no tests | `0x6B7A80` | - | 24 | **byte-exact on the disc** |
| [`text/sub_6C9610.c`](text/sub_6C9610.c) | an accessor with no tests | `0x6C9610` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6C9620.c`](text/sub_6C9620.c) | an accessor with no tests | `0x6C9620` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6CD478.c`](text/sub_6CD478.c) | a setter with no tests | `0x6CD478` | - | 12 | **byte-exact on the disc** |
| [`text/sub_72F2C0.c`](text/sub_72F2C0.c) | a routine with no tests | `0x72F2C0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_747C1C.c`](text/sub_747C1C.c) | a setter with no tests | `0x747C1C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_747C2C.c`](text/sub_747C2C.c) | a setter with no tests | `0x747C2C` | - | 16 | **byte-exact on the disc** |
| [`text/sub_747C80.c`](text/sub_747C80.c) | a setter with no tests | `0x747C80` | - | 16 | **byte-exact on the disc** |
| [`text/sub_747C90.c`](text/sub_747C90.c) | a setter with no tests | `0x747C90` | - | 20 | **byte-exact on the disc** |
| [`text/sub_75F0A0.c`](text/sub_75F0A0.c) | an accessor with no tests | `0x75F0A0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_75F0D4.c`](text/sub_75F0D4.c) | an accessor with no tests | `0x75F0D4` | - | 56 | **byte-exact on the disc** |
| [`text/sub_75F5F8.c`](text/sub_75F5F8.c) | an accessor with no tests | `0x75F5F8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_7EDD38.c`](text/sub_7EDD38.c) | a setter with no tests | `0x7EDD38` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7EDD58.c`](text/sub_7EDD58.c) | a setter with no tests | `0x7EDD58` | - | 12 | **byte-exact on the disc** |
| [`text/sub_7F1020.c`](text/sub_7F1020.c) | a routine with no tests | `0x7F1020` | - | 56 | **byte-exact on the disc** |
| [`text/sub_7F1058.c`](text/sub_7F1058.c) | a routine with no tests | `0x7F1058` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7F12F0.c`](text/sub_7F12F0.c) | a routine with no tests | `0x7F12F0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7F6AD0.c`](text/sub_7F6AD0.c) | a setter with no tests | `0x7F6AD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7F6D88.c`](text/sub_7F6D88.c) | a routine with no tests | `0x7F6D88` | - | 204 | **byte-exact on the disc** |
| [`text/sub_7F6E58.c`](text/sub_7F6E58.c) | a routine with no tests | `0x7F6E58` | - | 204 | **byte-exact on the disc** |
| [`text/sub_7F7150.c`](text/sub_7F7150.c) | a setter with no tests | `0x7F7150` | - | 16 | **byte-exact on the disc** |
| [`text/sub_816C20.c`](text/sub_816C20.c) | an accessor with no tests | `0x816C20` | - | 12 | **byte-exact on the disc** |
| [`text/sub_24D60.c`](text/sub_24D60.c) | a routine with no tests | `0x24D60` | - | 48 | **byte-exact on the disc** |
| [`text/sub_26088.c`](text/sub_26088.c) | a routine with no tests | `0x26088` | - | 76 | **byte-exact on the disc** |
| [`text/sub_26FA0.c`](text/sub_26FA0.c) | an accessor with no tests | `0x26FA0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_642C8.c`](text/sub_642C8.c) | a routine with no tests | `0x642C8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_686E0.c`](text/sub_686E0.c) | a routine with no tests | `0x686E0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68830.c`](text/sub_68830.c) | a routine with no tests | `0x68830` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68B40.c`](text/sub_68B40.c) | a routine with no tests | `0x68B40` | - | 52 | **byte-exact on the disc** |
| [`text/sub_68C90.c`](text/sub_68C90.c) | a routine with no tests | `0x68C90` | - | 84 | **byte-exact on the disc** |
| [`text/sub_68E00.c`](text/sub_68E00.c) | a routine with no tests | `0x68E00` | - | 52 | **byte-exact on the disc** |
| [`text/sub_C67A0.c`](text/sub_C67A0.c) | a setter with no tests | `0xC67A0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_D91E0.c`](text/sub_D91E0.c) | a routine with no tests | `0xD91E0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_168CA8.c`](text/sub_168CA8.c) | a routine with no tests | `0x168CA8` | - | 108 | **byte-exact on the disc** |
| [`text/sub_170CD0.c`](text/sub_170CD0.c) | a routine with no tests | `0x170CD0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_1759F8.c`](text/sub_1759F8.c) | a routine with no tests | `0x1759F8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_1871D8.c`](text/sub_1871D8.c) | a routine with no tests | `0x1871D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1B4BA8.c`](text/sub_1B4BA8.c) | a routine with no tests | `0x1B4BA8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_20A238.c`](text/sub_20A238.c) | a routine with no tests | `0x20A238` | - | 68 | **byte-exact on the disc** |
| [`text/sub_219BC8.c`](text/sub_219BC8.c) | a routine with no tests | `0x219BC8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_21F2D8.c`](text/sub_21F2D8.c) | a routine with no tests | `0x21F2D8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_24D410.c`](text/sub_24D410.c) | an accessor with no tests | `0x24D410` | - | 12 | **byte-exact on the disc** |
| [`text/sub_277350.c`](text/sub_277350.c) | a setter with no tests | `0x277350` | - | 12 | **byte-exact on the disc** |
| [`text/sub_277408.c`](text/sub_277408.c) | a setter with no tests | `0x277408` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2CDBB0.c`](text/sub_2CDBB0.c) | a setter with no tests | `0x2CDBB0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2E3BC8.c`](text/sub_2E3BC8.c) | a routine with no tests | `0x2E3BC8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_384890.c`](text/sub_384890.c) | a routine with no tests | `0x384890` | - | 176 | **byte-exact on the disc** |
| [`text/sub_39F1E0.c`](text/sub_39F1E0.c) | a routine with no tests | `0x39F1E0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_429650.c`](text/sub_429650.c) | a routine with no tests | `0x429650` | - | 52 | **byte-exact on the disc** |
| [`text/sub_42B358.c`](text/sub_42B358.c) | a setter with no tests | `0x42B358` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4550E0.c`](text/sub_4550E0.c) | a setter with no tests | `0x4550E0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_491E18.c`](text/sub_491E18.c) | a setter with no tests | `0x491E18` | - | 28 | **byte-exact on the disc** |
| [`text/sub_493FF8.c`](text/sub_493FF8.c) | a routine with no tests | `0x493FF8` | - | 172 | **byte-exact on the disc** |
| [`text/sub_4A8450.c`](text/sub_4A8450.c) | a setter with no tests | `0x4A8450` | - | 16 | **byte-exact on the disc** |
| [`text/sub_4AB628.c`](text/sub_4AB628.c) | a setter with no tests | `0x4AB628` | - | 12 | **byte-exact on the disc** |
| [`text/sub_4C0CA8.c`](text/sub_4C0CA8.c) | an accessor with no tests | `0x4C0CA8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_4F40B8.c`](text/sub_4F40B8.c) | a setter with no tests | `0x4F40B8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_4F7FE8.c`](text/sub_4F7FE8.c) | a setter with no tests | `0x4F7FE8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_51F560.c`](text/sub_51F560.c) | a setter with no tests | `0x51F560` | - | 20 | **byte-exact on the disc** |
| [`text/sub_539C78.c`](text/sub_539C78.c) | a setter with no tests | `0x539C78` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5B41E0.c`](text/sub_5B41E0.c) | a routine with no tests | `0x5B41E0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B6DB8.c`](text/sub_5B6DB8.c) | a routine with no tests | `0x5B6DB8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B7C70.c`](text/sub_5B7C70.c) | a routine with no tests | `0x5B7C70` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5B8548.c`](text/sub_5B8548.c) | a routine with no tests | `0x5B8548` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BBC28.c`](text/sub_5BBC28.c) | a routine with no tests | `0x5BBC28` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5BFE40.c`](text/sub_5BFE40.c) | an accessor with no tests | `0x5BFE40` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C3A18.c`](text/sub_5C3A18.c) | a setter with no tests | `0x5C3A18` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C60A8.c`](text/sub_5C60A8.c) | a setter with no tests | `0x5C60A8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5F69C8.c`](text/sub_5F69C8.c) | a setter with no tests | `0x5F69C8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_608C20.c`](text/sub_608C20.c) | a routine with no tests | `0x608C20` | - | 148 | **byte-exact on the disc** |
| [`text/sub_62B9A0.c`](text/sub_62B9A0.c) | an accessor with no tests | `0x62B9A0` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62DD18.c`](text/sub_62DD18.c) | a setter with no tests | `0x62DD18` | - | 24 | **byte-exact on the disc** |
| [`text/sub_636E50.c`](text/sub_636E50.c) | a routine with no tests | `0x636E50` | - | 52 | **byte-exact on the disc** |
| [`text/sub_644198.c`](text/sub_644198.c) | a setter with no tests | `0x644198` | - | 16 | **byte-exact on the disc** |
| [`text/sub_651438.c`](text/sub_651438.c) | a setter with no tests | `0x651438` | - | 20 | **byte-exact on the disc** |
| [`text/sub_65E7D0.c`](text/sub_65E7D0.c) | a routine with no tests | `0x65E7D0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_6936E0.c`](text/sub_6936E0.c) | a routine with no tests | `0x6936E0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_6970B0.c`](text/sub_6970B0.c) | an accessor with no tests | `0x6970B0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_747CA4.c`](text/sub_747CA4.c) | a setter with no tests | `0x747CA4` | - | 16 | **byte-exact on the disc** |
| [`text/sub_7EDD48.c`](text/sub_7EDD48.c) | a setter with no tests | `0x7EDD48` | - | 12 | **byte-exact on the disc** |
| [`text/unit_2EA440.c`](text/unit_2EA440.c) | two functions of one source file | `0x2EA440`, `0x2EA5A8` | - | 36 | **byte-exact on the disc** |
| [`text/unit_DC980.c`](text/unit_DC980.c) | two functions of one source file | `0xDC980`, `0xDC9F0` | - | 144 | **byte-exact on the disc** |
| [`text/class_84A578.cpp`](text/class_84A578.cpp) | the destructors of a class (C++) | `0x1F9888`, `0x1F98A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A5A8.cpp`](text/class_84A5A8.cpp) | the destructors of a class (C++) | `0x1F9C60`, `0x1F9C20` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A5D8.cpp`](text/class_84A5D8.cpp) | the destructors of a class (C++) | `0x1F9FA8`, `0x1F9F68` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A608.cpp`](text/class_84A608.cpp) | the destructors of a class (C++) | `0x1FA388`, `0x1FA3A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A758.cpp`](text/class_84A758.cpp) | the destructors of a class (C++) | `0x1FE4D8`, `0x1FE4F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A788.cpp`](text/class_84A788.cpp) | the destructors of a class (C++) | `0x1FE970`, `0x1FE930` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A8E8.cpp`](text/class_84A8E8.cpp) | the destructors of a class (C++) | `0x2044A8`, `0x2044C0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A928.cpp`](text/class_84A928.cpp) | the destructors of a class (C++) | `0x204750`, `0x204768` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A968.cpp`](text/class_84A968.cpp) | the destructors of a class (C++) | `0x205F20`, `0x205F38` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A9B0.cpp`](text/class_84A9B0.cpp) | the destructors of a class (C++) | `0x2065C8`, `0x2065E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84A9F0.cpp`](text/class_84A9F0.cpp) | the destructors of a class (C++) | `0x206F88`, `0x206FA0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AB40.cpp`](text/class_84AB40.cpp) | the destructors of a class (C++) | `0x2099B0`, `0x2099C8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AB80.cpp`](text/class_84AB80.cpp) | the destructors of a class (C++) | `0x209DF8`, `0x209DB8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84ABC0.cpp`](text/class_84ABC0.cpp) | the destructors of a class (C++) | `0x20A280`, `0x20A298` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AC00.cpp`](text/class_84AC00.cpp) | the destructors of a class (C++) | `0x20A368`, `0x20A380` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AC40.cpp`](text/class_84AC40.cpp) | the destructors of a class (C++) | `0x20A990`, `0x20A9A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AC80.cpp`](text/class_84AC80.cpp) | the destructors of a class (C++) | `0x20B068`, `0x20B028` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AD80.cpp`](text/class_84AD80.cpp) | the destructors of a class (C++) | `0x20C598`, `0x20C5B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84ADC0.cpp`](text/class_84ADC0.cpp) | the destructors of a class (C++) | `0x20C978`, `0x20C938` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AE00.cpp`](text/class_84AE00.cpp) | the destructors of a class (C++) | `0x20CF50`, `0x20CF10` | - | 88 | **byte-exact on the disc** |
| [`text/class_84AE40.cpp`](text/class_84AE40.cpp) | the destructors of a class (C++) | `0x20D6B8`, `0x20D6D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B020.cpp`](text/class_84B020.cpp) | the destructors of a class (C++) | `0x219C50`, `0x219C68` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B140.cpp`](text/class_84B140.cpp) | the destructors of a class (C++) | `0x220AF8`, `0x220AB8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B2F0.cpp`](text/class_84B2F0.cpp) | the destructors of a class (C++) | `0x22A3B8`, `0x22A3D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B410.cpp`](text/class_84B410.cpp) | the destructors of a class (C++) | `0x22C938`, `0x22C950` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B440.cpp`](text/class_84B440.cpp) | the destructors of a class (C++) | `0x22CB20`, `0x22CB38` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B4A0.cpp`](text/class_84B4A0.cpp) | the destructors of a class (C++) | `0x22D378`, `0x22D390` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B4D0.cpp`](text/class_84B4D0.cpp) | the destructors of a class (C++) | `0x22D6C0`, `0x22D6D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B530.cpp`](text/class_84B530.cpp) | the destructors of a class (C++) | `0x22E960`, `0x22E978` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B5C0.cpp`](text/class_84B5C0.cpp) | the destructors of a class (C++) | `0x22FAF0`, `0x22FB08` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B5F0.cpp`](text/class_84B5F0.cpp) | the destructors of a class (C++) | `0x22FD40`, `0x22FD58` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B620.cpp`](text/class_84B620.cpp) | the destructors of a class (C++) | `0x230238`, `0x230250` | - | 88 | **byte-exact on the disc** |
| [`text/class_84B650.cpp`](text/class_84B650.cpp) | the destructors of a class (C++) | `0x2304D8`, `0x230498` | - | 88 | **byte-exact on the disc** |
| [`text/class_84CC88.cpp`](text/class_84CC88.cpp) | the destructors of a class (C++) | `0x276C98`, `0x276C60` | - | 64 | **byte-exact on the disc** |
| [`text/class_84CF00.cpp`](text/class_84CF00.cpp) | the destructors of a class (C++) | `0x2DC878`, `0x2DC888` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D1A8.cpp`](text/class_84D1A8.cpp) | the destructors of a class (C++) | `0x2E0678`, `0x2E0688` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D1F8.cpp`](text/class_84D1F8.cpp) | the destructors of a class (C++) | `0x2E1C50`, `0x2E1C60` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D298.cpp`](text/class_84D298.cpp) | the destructors of a class (C++) | `0x2E2AE0`, `0x2E2AF0` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D360.cpp`](text/class_84D360.cpp) | the destructors of a class (C++) | `0x2E3A10`, `0x2E3A28` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D478.cpp`](text/class_84D478.cpp) | the destructors of a class (C++) | `0x2E4BA8`, `0x2E4B68` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D568.cpp`](text/class_84D568.cpp) | the destructors of a class (C++) | `0x2E6190`, `0x2E61A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D5E0.cpp`](text/class_84D5E0.cpp) | the destructors of a class (C++) | `0x2E68F0`, `0x2E6908` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D8D8.cpp`](text/class_84D8D8.cpp) | the destructors of a class (C++) | `0x2EB7B8`, `0x2EB778` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D950.cpp`](text/class_84D950.cpp) | the destructors of a class (C++) | `0x2EBEE8`, `0x2EBEF8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84D9A0.cpp`](text/class_84D9A0.cpp) | the destructors of a class (C++) | `0x2EC378`, `0x2EC388` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DBF8.cpp`](text/class_84DBF8.cpp) | the destructors of a class (C++) | `0x2EFAC8`, `0x2EFAD8` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DC48.cpp`](text/class_84DC48.cpp) | the destructors of a class (C++) | `0x2F18B8`, `0x2F1878` | - | 88 | **byte-exact on the disc** |
| [`text/class_84DCB8.cpp`](text/class_84DCB8.cpp) | the destructors of a class (C++) | `0x2F1C98`, `0x2F1C60` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DD08.cpp`](text/class_84DD08.cpp) | the destructors of a class (C++) | `0x2F1D48`, `0x2F1D58` | - | 64 | **byte-exact on the disc** |
| [`text/class_84DFE8.cpp`](text/class_84DFE8.cpp) | the destructors of a class (C++) | `0x2FD2E8`, `0x2FD2A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E040.cpp`](text/class_84E040.cpp) | the destructors of a class (C++) | `0x2FD340`, `0x2FD358` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E348.cpp`](text/class_84E348.cpp) | the destructors of a class (C++) | `0x3030B0`, `0x3030C8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E3B8.cpp`](text/class_84E3B8.cpp) | the destructors of a class (C++) | `0x3035B0`, `0x303570` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E498.cpp`](text/class_84E498.cpp) | the destructors of a class (C++) | `0x304778`, `0x304790` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E508.cpp`](text/class_84E508.cpp) | the destructors of a class (C++) | `0x304E78`, `0x304E90` | - | 88 | **byte-exact on the disc** |
| [`text/class_84E818.cpp`](text/class_84E818.cpp) | the destructors of a class (C++) | `0x3085B8`, `0x3085D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84F750.cpp`](text/class_84F750.cpp) | the destructors of a class (C++) | `0x342058`, `0x342018` | - | 88 | **byte-exact on the disc** |
| [`text/class_8502B0.cpp`](text/class_8502B0.cpp) | the destructors of a class (C++) | `0x370A28`, `0x370A40` | - | 88 | **byte-exact on the disc** |
| [`text/class_8512F8.cpp`](text/class_8512F8.cpp) | the destructors of a class (C++) | `0x392FA8`, `0x392FB8` | - | 64 | **byte-exact on the disc** |
| [`text/class_851388.cpp`](text/class_851388.cpp) | the destructors of a class (C++) | `0x398498`, `0x3984A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_851448.cpp`](text/class_851448.cpp) | the destructors of a class (C++) | `0x39DCB8`, `0x39DC80` | - | 64 | **byte-exact on the disc** |
| [`text/class_851498.cpp`](text/class_851498.cpp) | the destructors of a class (C++) | `0x39DDC8`, `0x39DDD8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8514E8.cpp`](text/class_8514E8.cpp) | the destructors of a class (C++) | `0x39EF10`, `0x39F900` | - | 64 | **byte-exact on the disc** |
| [`text/class_851530.cpp`](text/class_851530.cpp) | the destructors of a class (C++) | `0x39F828`, `0x39F7F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_851570.cpp`](text/class_851570.cpp) | the destructors of a class (C++) | `0x39F870`, `0x39F838` | - | 64 | **byte-exact on the disc** |
| [`text/class_851590.cpp`](text/class_851590.cpp) | the destructors of a class (C++) | `0x39F8B8`, `0x39F880` | - | 64 | **byte-exact on the disc** |
| [`text/class_8515B0.cpp`](text/class_8515B0.cpp) | the destructors of a class (C++) | `0x39EF00`, `0x39F8C8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8515D0.cpp`](text/class_8515D0.cpp) | the destructors of a class (C++) | `0x39F7E0`, `0x39F7A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_851640.cpp`](text/class_851640.cpp) | the destructors of a class (C++) | `0x3A0198`, `0x3A0160` | - | 64 | **byte-exact on the disc** |
| [`text/class_851788.cpp`](text/class_851788.cpp) | the destructors of a class (C++) | `0x3A22E0`, `0x3A22F0` | - | 64 | **byte-exact on the disc** |
| [`text/class_851900.cpp`](text/class_851900.cpp) | the destructors of a class (C++) | `0x3A36C8`, `0x3A36D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_851E18.cpp`](text/class_851E18.cpp) | the destructors of a class (C++) | `0x3BAC28`, `0x3BAC38` | - | 64 | **byte-exact on the disc** |
| [`text/class_851FA8.cpp`](text/class_851FA8.cpp) | the destructors of a class (C++) | `0x3C2B98`, `0x3C2BA8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8523A0.cpp`](text/class_8523A0.cpp) | the destructors of a class (C++) | `0x3CD710`, `0x3CD720` | - | 64 | **byte-exact on the disc** |
| [`text/class_852728.cpp`](text/class_852728.cpp) | the destructors of a class (C++) | `0x42969C`, `0x42971C` | - | 64 | **byte-exact on the disc** |
| [`text/class_852738.cpp`](text/class_852738.cpp) | the destructors of a class (C++) | `0x4298B4`, `0x429880` | - | 64 | **byte-exact on the disc** |
| [`text/class_852748.cpp`](text/class_852748.cpp) | the destructors of a class (C++) | `0x429874`, `0x429840` | - | 64 | **byte-exact on the disc** |
| [`text/class_8527D0.cpp`](text/class_8527D0.cpp) | the destructors of a class (C++) | `0x429644`, `0x4296E8` | - | 64 | **byte-exact on the disc** |
| [`text/class_8527E8.cpp`](text/class_8527E8.cpp) | the destructors of a class (C++) | `0x4296DC`, `0x4296A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_852800.cpp`](text/class_852800.cpp) | the destructors of a class (C++) | `0x429690`, `0x42980C` | - | 64 | **byte-exact on the disc** |
| [`text/class_852938.cpp`](text/class_852938.cpp) | the destructors of a class (C++) | `0x429B78`, `0x429B44` | - | 64 | **byte-exact on the disc** |
| [`text/class_8529D8.cpp`](text/class_8529D8.cpp) | the destructors of a class (C++) | `0x429AF8`, `0x429B90` | - | 64 | **byte-exact on the disc** |
| [`text/class_852A28.cpp`](text/class_852A28.cpp) | the destructors of a class (C++) | `0x429B84`, `0x429BC4` | - | 64 | **byte-exact on the disc** |
| [`text/class_852A78.cpp`](text/class_852A78.cpp) | the destructors of a class (C++) | `0x429AEC`, `0x429A30` | - | 64 | **byte-exact on the disc** |
| [`text/class_852E18.cpp`](text/class_852E18.cpp) | the destructors of a class (C++) | `0x42DB48`, `0x42DB58` | - | 64 | **byte-exact on the disc** |
| [`text/class_852E68.cpp`](text/class_852E68.cpp) | the destructors of a class (C++) | `0x42DC28`, `0x42DC38` | - | 64 | **byte-exact on the disc** |
| [`text/class_852FF8.cpp`](text/class_852FF8.cpp) | the destructors of a class (C++) | `0x431DA8`, `0x431DC0` | - | 88 | **byte-exact on the disc** |
| [`text/class_853050.cpp`](text/class_853050.cpp) | the destructors of a class (C++) | `0x432068`, `0x432078` | - | 64 | **byte-exact on the disc** |
| [`text/class_8531A8.cpp`](text/class_8531A8.cpp) | the destructors of a class (C++) | `0x433550`, `0x433510` | - | 88 | **byte-exact on the disc** |
| [`text/class_853F80.cpp`](text/class_853F80.cpp) | the destructors of a class (C++) | `0x4417A0`, `0x4417B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_853FD8.cpp`](text/class_853FD8.cpp) | the destructors of a class (C++) | `0x441850`, `0x441868` | - | 88 | **byte-exact on the disc** |
| [`text/class_854030.cpp`](text/class_854030.cpp) | the destructors of a class (C++) | `0x441CC0`, `0x441CD8` | - | 88 | **byte-exact on the disc** |
| [`text/class_854258.cpp`](text/class_854258.cpp) | the destructors of a class (C++) | `0x4440D0`, `0x444090` | - | 88 | **byte-exact on the disc** |
| [`text/class_8543B8.cpp`](text/class_8543B8.cpp) | the destructors of a class (C++) | `0x446060`, `0x446070` | - | 64 | **byte-exact on the disc** |
| [`text/class_8545B0.cpp`](text/class_8545B0.cpp) | the destructors of a class (C++) | `0x448EF0`, `0x448F00` | - | 64 | **byte-exact on the disc** |
| [`text/class_8546D0.cpp`](text/class_8546D0.cpp) | the destructors of a class (C++) | `0x44CCF8`, `0x44CCC0` | - | 64 | **byte-exact on the disc** |
| [`text/class_854770.cpp`](text/class_854770.cpp) | the destructors of a class (C++) | `0x44FEC0`, `0x44FE88` | - | 64 | **byte-exact on the disc** |
| [`text/class_854870.cpp`](text/class_854870.cpp) | the destructors of a class (C++) | `0x451350`, `0x451360` | - | 64 | **byte-exact on the disc** |
| [`text/class_854910.cpp`](text/class_854910.cpp) | the destructors of a class (C++) | `0x452498`, `0x4524A8` | - | 64 | **byte-exact on the disc** |
| [`text/class_854960.cpp`](text/class_854960.cpp) | the destructors of a class (C++) | `0x452810`, `0x452820` | - | 64 | **byte-exact on the disc** |
| [`text/class_854A08.cpp`](text/class_854A08.cpp) | the destructors of a class (C++) | `0x4530F8`, `0x4530C0` | - | 64 | **byte-exact on the disc** |
| [`text/class_854A58.cpp`](text/class_854A58.cpp) | the destructors of a class (C++) | `0x4534A8`, `0x4534B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_854AA8.cpp`](text/class_854AA8.cpp) | the destructors of a class (C++) | `0x4537A0`, `0x453768` | - | 64 | **byte-exact on the disc** |
| [`text/class_854AF8.cpp`](text/class_854AF8.cpp) | the destructors of a class (C++) | `0x453C18`, `0x453BE0` | - | 64 | **byte-exact on the disc** |
| [`text/class_854B48.cpp`](text/class_854B48.cpp) | the destructors of a class (C++) | `0x453D58`, `0x453D68` | - | 64 | **byte-exact on the disc** |
| [`text/class_854B98.cpp`](text/class_854B98.cpp) | the destructors of a class (C++) | `0x454378`, `0x454388` | - | 64 | **byte-exact on the disc** |
| [`text/class_854BE8.cpp`](text/class_854BE8.cpp) | the destructors of a class (C++) | `0x4545C8`, `0x4545D8` | - | 64 | **byte-exact on the disc** |
| [`text/class_854CE8.cpp`](text/class_854CE8.cpp) | the destructors of a class (C++) | `0x456218`, `0x456228` | - | 64 | **byte-exact on the disc** |
| [`text/class_854EC8.cpp`](text/class_854EC8.cpp) | the destructors of a class (C++) | `0x45B488`, `0x45B4A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_855230.cpp`](text/class_855230.cpp) | the destructors of a class (C++) | `0x470958`, `0x470918` | - | 88 | **byte-exact on the disc** |
| [`text/class_8552B0.cpp`](text/class_8552B0.cpp) | the destructors of a class (C++) | `0x470FF8`, `0x471010` | - | 88 | **byte-exact on the disc** |
| [`text/class_855430.cpp`](text/class_855430.cpp) | the destructors of a class (C++) | `0x474340`, `0x474358` | - | 88 | **byte-exact on the disc** |
| [`text/class_8555B0.cpp`](text/class_8555B0.cpp) | the destructors of a class (C++) | `0x475E80`, `0x475E98` | - | 88 | **byte-exact on the disc** |
| [`text/class_855630.cpp`](text/class_855630.cpp) | the destructors of a class (C++) | `0x476BA0`, `0x476BB8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8556B0.cpp`](text/class_8556B0.cpp) | the destructors of a class (C++) | `0x4778C0`, `0x4778D8` | - | 88 | **byte-exact on the disc** |
| [`text/class_855730.cpp`](text/class_855730.cpp) | the destructors of a class (C++) | `0x478528`, `0x478540` | - | 88 | **byte-exact on the disc** |
| [`text/class_8557B0.cpp`](text/class_8557B0.cpp) | the destructors of a class (C++) | `0x47A248`, `0x47A260` | - | 88 | **byte-exact on the disc** |
| [`text/class_855930.cpp`](text/class_855930.cpp) | the destructors of a class (C++) | `0x47E6C0`, `0x47E680` | - | 88 | **byte-exact on the disc** |
| [`text/class_8559B0.cpp`](text/class_8559B0.cpp) | the destructors of a class (C++) | `0x47EE98`, `0x47EEB0` | - | 88 | **byte-exact on the disc** |
| [`text/class_855AB0.cpp`](text/class_855AB0.cpp) | the destructors of a class (C++) | `0x481F30`, `0x481F48` | - | 88 | **byte-exact on the disc** |
| [`text/class_856370.cpp`](text/class_856370.cpp) | the destructors of a class (C++) | `0x61E028`, `0x61E148` | - | 64 | **byte-exact on the disc** |
| [`text/class_856398.cpp`](text/class_856398.cpp) | the destructors of a class (C++) | `0x61E138`, `0x61E100` | - | 64 | **byte-exact on the disc** |
| [`text/class_8563C0.cpp`](text/class_8563C0.cpp) | the destructors of a class (C++) | `0x61E1B8`, `0x61E080` | - | 64 | **byte-exact on the disc** |
| [`text/class_8563E8.cpp`](text/class_8563E8.cpp) | the destructors of a class (C++) | `0x61E0F0`, `0x61E0B8` | - | 64 | **byte-exact on the disc** |
| [`text/class_856410.cpp`](text/class_856410.cpp) | the destructors of a class (C++) | `0x61E1C8`, `0x61E180` | - | 64 | **byte-exact on the disc** |
| [`text/class_856438.cpp`](text/class_856438.cpp) | the destructors of a class (C++) | `0x61E070`, `0x61E038` | - | 64 | **byte-exact on the disc** |
| [`text/class_8566C0.cpp`](text/class_8566C0.cpp) | the destructors of a class (C++) | `0x642638`, `0x642648` | - | 64 | **byte-exact on the disc** |
| [`text/class_856700.cpp`](text/class_856700.cpp) | the destructors of a class (C++) | `0x642AA0`, `0x642AB0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_251C0.c`](text/sub_251C0.c) | a routine with two tests | `0x251C0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_674D8.c`](text/sub_674D8.c) | a routine with one test | `0x674D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_A87E0.c`](text/sub_A87E0.c) | a routine with one test | `0xA87E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8890.c`](text/sub_A8890.c) | a routine with one test | `0xA8890` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A8A18.c`](text/sub_A8A18.c) | a routine with one test | `0xA8A18` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A8BA0.c`](text/sub_A8BA0.c) | a routine with one test | `0xA8BA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8C50.c`](text/sub_A8C50.c) | a routine with one test | `0xA8C50` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8D00.c`](text/sub_A8D00.c) | a routine with one test | `0xA8D00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8DB0.c`](text/sub_A8DB0.c) | a routine with one test | `0xA8DB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8E60.c`](text/sub_A8E60.c) | a routine with one test | `0xA8E60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A8F10.c`](text/sub_A8F10.c) | a routine with one test | `0xA8F10` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A8FE0.c`](text/sub_A8FE0.c) | a routine with one test | `0xA8FE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9090.c`](text/sub_A9090.c) | a routine with one test | `0xA9090` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9140.c`](text/sub_A9140.c) | a routine with one test | `0xA9140` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A91F0.c`](text/sub_A91F0.c) | a routine with one test | `0xA91F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A92A0.c`](text/sub_A92A0.c) | a routine with one test | `0xA92A0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A9370.c`](text/sub_A9370.c) | a routine with one test | `0xA9370` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9420.c`](text/sub_A9420.c) | a routine with one test | `0xA9420` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A94D0.c`](text/sub_A94D0.c) | a routine with one test | `0xA94D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9580.c`](text/sub_A9580.c) | a routine with one test | `0xA9580` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9630.c`](text/sub_A9630.c) | a routine with one test | `0xA9630` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A9700.c`](text/sub_A9700.c) | a routine with one test | `0xA9700` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A97B0.c`](text/sub_A97B0.c) | a routine with one test | `0xA97B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9860.c`](text/sub_A9860.c) | a routine with one test | `0xA9860` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9910.c`](text/sub_A9910.c) | a routine with one test | `0xA9910` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A99C0.c`](text/sub_A99C0.c) | a routine with one test | `0xA99C0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A9A90.c`](text/sub_A9A90.c) | a routine with one test | `0xA9A90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9B40.c`](text/sub_A9B40.c) | a routine with one test | `0xA9B40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9BF0.c`](text/sub_A9BF0.c) | a routine with one test | `0xA9BF0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9CA0.c`](text/sub_A9CA0.c) | a routine with one test | `0xA9CA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9D50.c`](text/sub_A9D50.c) | a routine with one test | `0xA9D50` | - | 208 | **byte-exact on the disc** |
| [`text/sub_A9E20.c`](text/sub_A9E20.c) | a routine with one test | `0xA9E20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9ED0.c`](text/sub_A9ED0.c) | a routine with one test | `0xA9ED0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_A9F80.c`](text/sub_A9F80.c) | a routine with one test | `0xA9F80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA030.c`](text/sub_AA030.c) | a routine with one test | `0xAA030` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA0E0.c`](text/sub_AA0E0.c) | a routine with one test | `0xAA0E0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AA1B0.c`](text/sub_AA1B0.c) | a routine with one test | `0xAA1B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA260.c`](text/sub_AA260.c) | a routine with one test | `0xAA260` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA310.c`](text/sub_AA310.c) | a routine with one test | `0xAA310` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA3C0.c`](text/sub_AA3C0.c) | a routine with one test | `0xAA3C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA470.c`](text/sub_AA470.c) | a routine with one test | `0xAA470` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AA540.c`](text/sub_AA540.c) | a routine with one test | `0xAA540` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA5F0.c`](text/sub_AA5F0.c) | a routine with one test | `0xAA5F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA6A0.c`](text/sub_AA6A0.c) | a routine with one test | `0xAA6A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA750.c`](text/sub_AA750.c) | a routine with one test | `0xAA750` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA800.c`](text/sub_AA800.c) | a routine with one test | `0xAA800` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AA8D0.c`](text/sub_AA8D0.c) | a routine with one test | `0xAA8D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AA980.c`](text/sub_AA980.c) | a routine with one test | `0xAA980` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAA30.c`](text/sub_AAA30.c) | a routine with one test | `0xAAA30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAAE0.c`](text/sub_AAAE0.c) | a routine with one test | `0xAAAE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAB90.c`](text/sub_AAB90.c) | a routine with one test | `0xAAB90` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AAC60.c`](text/sub_AAC60.c) | a routine with one test | `0xAAC60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAD10.c`](text/sub_AAD10.c) | a routine with one test | `0xAAD10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AADC0.c`](text/sub_AADC0.c) | a routine with one test | `0xAADC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAE70.c`](text/sub_AAE70.c) | a routine with one test | `0xAAE70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AAF20.c`](text/sub_AAF20.c) | a routine with one test | `0xAAF20` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AAFF0.c`](text/sub_AAFF0.c) | a routine with one test | `0xAAFF0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AB0C0.c`](text/sub_AB0C0.c) | a routine with one test | `0xAB0C0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AB190.c`](text/sub_AB190.c) | a routine with one test | `0xAB190` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB240.c`](text/sub_AB240.c) | a routine with one test | `0xAB240` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB2F0.c`](text/sub_AB2F0.c) | a routine with one test | `0xAB2F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB3A0.c`](text/sub_AB3A0.c) | a routine with one test | `0xAB3A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB450.c`](text/sub_AB450.c) | a routine with one test | `0xAB450` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB500.c`](text/sub_AB500.c) | a routine with one test | `0xAB500` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB5B0.c`](text/sub_AB5B0.c) | a routine with one test | `0xAB5B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB660.c`](text/sub_AB660.c) | a routine with one test | `0xAB660` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB710.c`](text/sub_AB710.c) | a routine with one test | `0xAB710` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB7C0.c`](text/sub_AB7C0.c) | a routine with one test | `0xAB7C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB870.c`](text/sub_AB870.c) | a routine with one test | `0xAB870` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AB920.c`](text/sub_AB920.c) | a routine with one test | `0xAB920` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AB9F0.c`](text/sub_AB9F0.c) | a routine with one test | `0xAB9F0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_ABAC0.c`](text/sub_ABAC0.c) | a routine with one test | `0xABAC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABB70.c`](text/sub_ABB70.c) | a routine with one test | `0xABB70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABC20.c`](text/sub_ABC20.c) | a routine with one test | `0xABC20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABCD0.c`](text/sub_ABCD0.c) | a routine with one test | `0xABCD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABD80.c`](text/sub_ABD80.c) | a routine with one test | `0xABD80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABE30.c`](text/sub_ABE30.c) | a routine with one test | `0xABE30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABEE0.c`](text/sub_ABEE0.c) | a routine with one test | `0xABEE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ABF90.c`](text/sub_ABF90.c) | a routine with one test | `0xABF90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC040.c`](text/sub_AC040.c) | a routine with one test | `0xAC040` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC0F0.c`](text/sub_AC0F0.c) | a routine with one test | `0xAC0F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC1A0.c`](text/sub_AC1A0.c) | a routine with one test | `0xAC1A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC250.c`](text/sub_AC250.c) | a routine with one test | `0xAC250` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AC320.c`](text/sub_AC320.c) | a routine with one test | `0xAC320` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AC3F0.c`](text/sub_AC3F0.c) | a routine with one test | `0xAC3F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC4A0.c`](text/sub_AC4A0.c) | a routine with one test | `0xAC4A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC550.c`](text/sub_AC550.c) | a routine with one test | `0xAC550` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC600.c`](text/sub_AC600.c) | a routine with one test | `0xAC600` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC6B0.c`](text/sub_AC6B0.c) | a routine with one test | `0xAC6B0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AC780.c`](text/sub_AC780.c) | a routine with one test | `0xAC780` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC830.c`](text/sub_AC830.c) | a routine with one test | `0xAC830` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC8E0.c`](text/sub_AC8E0.c) | a routine with one test | `0xAC8E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AC990.c`](text/sub_AC990.c) | a routine with one test | `0xAC990` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACA40.c`](text/sub_ACA40.c) | a routine with one test | `0xACA40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACAF0.c`](text/sub_ACAF0.c) | a routine with one test | `0xACAF0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_ACBC0.c`](text/sub_ACBC0.c) | a routine with one test | `0xACBC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACC70.c`](text/sub_ACC70.c) | a routine with one test | `0xACC70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACD20.c`](text/sub_ACD20.c) | a routine with one test | `0xACD20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACDD0.c`](text/sub_ACDD0.c) | a routine with one test | `0xACDD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACE80.c`](text/sub_ACE80.c) | a routine with one test | `0xACE80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ACF30.c`](text/sub_ACF30.c) | a routine with one test | `0xACF30` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AD000.c`](text/sub_AD000.c) | a routine with one test | `0xAD000` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AD0D0.c`](text/sub_AD0D0.c) | a routine with one test | `0xAD0D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD180.c`](text/sub_AD180.c) | a routine with one test | `0xAD180` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD230.c`](text/sub_AD230.c) | a routine with one test | `0xAD230` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD2E0.c`](text/sub_AD2E0.c) | a routine with one test | `0xAD2E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD390.c`](text/sub_AD390.c) | a routine with one test | `0xAD390` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AD460.c`](text/sub_AD460.c) | a routine with one test | `0xAD460` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD510.c`](text/sub_AD510.c) | a routine with one test | `0xAD510` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD5C0.c`](text/sub_AD5C0.c) | a routine with one test | `0xAD5C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD670.c`](text/sub_AD670.c) | a routine with one test | `0xAD670` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD720.c`](text/sub_AD720.c) | a routine with one test | `0xAD720` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD7D0.c`](text/sub_AD7D0.c) | a routine with one test | `0xAD7D0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AD8A0.c`](text/sub_AD8A0.c) | a routine with one test | `0xAD8A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AD950.c`](text/sub_AD950.c) | a routine with one test | `0xAD950` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADA00.c`](text/sub_ADA00.c) | a routine with one test | `0xADA00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADAB0.c`](text/sub_ADAB0.c) | a routine with one test | `0xADAB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADB60.c`](text/sub_ADB60.c) | a routine with one test | `0xADB60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADC10.c`](text/sub_ADC10.c) | a routine with one test | `0xADC10` | - | 208 | **byte-exact on the disc** |
| [`text/sub_ADCE0.c`](text/sub_ADCE0.c) | a routine with one test | `0xADCE0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_ADDB0.c`](text/sub_ADDB0.c) | a routine with one test | `0xADDB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADE60.c`](text/sub_ADE60.c) | a routine with one test | `0xADE60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADF10.c`](text/sub_ADF10.c) | a routine with one test | `0xADF10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_ADFC0.c`](text/sub_ADFC0.c) | a routine with one test | `0xADFC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE070.c`](text/sub_AE070.c) | a routine with one test | `0xAE070` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AE140.c`](text/sub_AE140.c) | a routine with one test | `0xAE140` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE1F0.c`](text/sub_AE1F0.c) | a routine with one test | `0xAE1F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE2A0.c`](text/sub_AE2A0.c) | a routine with one test | `0xAE2A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE350.c`](text/sub_AE350.c) | a routine with one test | `0xAE350` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE400.c`](text/sub_AE400.c) | a routine with one test | `0xAE400` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE4B0.c`](text/sub_AE4B0.c) | a routine with one test | `0xAE4B0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AE580.c`](text/sub_AE580.c) | a routine with one test | `0xAE580` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE630.c`](text/sub_AE630.c) | a routine with one test | `0xAE630` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE6E0.c`](text/sub_AE6E0.c) | a routine with one test | `0xAE6E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE790.c`](text/sub_AE790.c) | a routine with one test | `0xAE790` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE840.c`](text/sub_AE840.c) | a routine with one test | `0xAE840` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE8F0.c`](text/sub_AE8F0.c) | a routine with one test | `0xAE8F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AE9A0.c`](text/sub_AE9A0.c) | a routine with one test | `0xAE9A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEA50.c`](text/sub_AEA50.c) | a routine with one test | `0xAEA50` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEB00.c`](text/sub_AEB00.c) | a routine with one test | `0xAEB00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEBB0.c`](text/sub_AEBB0.c) | a routine with one test | `0xAEBB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEC60.c`](text/sub_AEC60.c) | a routine with one test | `0xAEC60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AED10.c`](text/sub_AED10.c) | a routine with one test | `0xAED10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEDC0.c`](text/sub_AEDC0.c) | a routine with one test | `0xAEDC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEE70.c`](text/sub_AEE70.c) | a routine with one test | `0xAEE70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEF20.c`](text/sub_AEF20.c) | a routine with one test | `0xAEF20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AEFD0.c`](text/sub_AEFD0.c) | a routine with one test | `0xAEFD0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AF0A0.c`](text/sub_AF0A0.c) | a routine with one test | `0xAF0A0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AF170.c`](text/sub_AF170.c) | a routine with one test | `0xAF170` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF220.c`](text/sub_AF220.c) | a routine with one test | `0xAF220` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF2D0.c`](text/sub_AF2D0.c) | a routine with one test | `0xAF2D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF380.c`](text/sub_AF380.c) | a routine with one test | `0xAF380` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF430.c`](text/sub_AF430.c) | a routine with one test | `0xAF430` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF4E0.c`](text/sub_AF4E0.c) | a routine with one test | `0xAF4E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF590.c`](text/sub_AF590.c) | a routine with one test | `0xAF590` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF640.c`](text/sub_AF640.c) | a routine with one test | `0xAF640` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF6F0.c`](text/sub_AF6F0.c) | a routine with one test | `0xAF6F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF7A0.c`](text/sub_AF7A0.c) | a routine with one test | `0xAF7A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF850.c`](text/sub_AF850.c) | a routine with one test | `0xAF850` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF900.c`](text/sub_AF900.c) | a routine with one test | `0xAF900` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AF9B0.c`](text/sub_AF9B0.c) | a routine with one test | `0xAF9B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AFA60.c`](text/sub_AFA60.c) | a routine with one test | `0xAFA60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AFB10.c`](text/sub_AFB10.c) | a routine with one test | `0xAFB10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AFBC0.c`](text/sub_AFBC0.c) | a routine with one test | `0xAFBC0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AFC90.c`](text/sub_AFC90.c) | a routine with one test | `0xAFC90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AFD40.c`](text/sub_AFD40.c) | a routine with one test | `0xAFD40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_AFDF0.c`](text/sub_AFDF0.c) | a routine with one test | `0xAFDF0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AFEC0.c`](text/sub_AFEC0.c) | a routine with one test | `0xAFEC0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_AFF90.c`](text/sub_AFF90.c) | a routine with one test | `0xAFF90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0040.c`](text/sub_B0040.c) | a routine with one test | `0xB0040` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B00F0.c`](text/sub_B00F0.c) | a routine with one test | `0xB00F0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B01C0.c`](text/sub_B01C0.c) | a routine with one test | `0xB01C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0270.c`](text/sub_B0270.c) | a routine with one test | `0xB0270` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0320.c`](text/sub_B0320.c) | a routine with one test | `0xB0320` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B03F0.c`](text/sub_B03F0.c) | a routine with one test | `0xB03F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B04A0.c`](text/sub_B04A0.c) | a routine with one test | `0xB04A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0550.c`](text/sub_B0550.c) | a routine with one test | `0xB0550` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0600.c`](text/sub_B0600.c) | a routine with one test | `0xB0600` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B06B0.c`](text/sub_B06B0.c) | a routine with one test | `0xB06B0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B0780.c`](text/sub_B0780.c) | a routine with one test | `0xB0780` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B0850.c`](text/sub_B0850.c) | a routine with one test | `0xB0850` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0900.c`](text/sub_B0900.c) | a routine with one test | `0xB0900` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B09B0.c`](text/sub_B09B0.c) | a routine with one test | `0xB09B0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B0A80.c`](text/sub_B0A80.c) | a routine with one test | `0xB0A80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0B30.c`](text/sub_B0B30.c) | a routine with one test | `0xB0B30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0BE0.c`](text/sub_B0BE0.c) | a routine with one test | `0xB0BE0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B0CB0.c`](text/sub_B0CB0.c) | a routine with one test | `0xB0CB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0D60.c`](text/sub_B0D60.c) | a routine with one test | `0xB0D60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0E10.c`](text/sub_B0E10.c) | a routine with one test | `0xB0E10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0EC0.c`](text/sub_B0EC0.c) | a routine with one test | `0xB0EC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B0F70.c`](text/sub_B0F70.c) | a routine with one test | `0xB0F70` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1040.c`](text/sub_B1040.c) | a routine with one test | `0xB1040` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1110.c`](text/sub_B1110.c) | a routine with one test | `0xB1110` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B11C0.c`](text/sub_B11C0.c) | a routine with one test | `0xB11C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1270.c`](text/sub_B1270.c) | a routine with one test | `0xB1270` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1340.c`](text/sub_B1340.c) | a routine with one test | `0xB1340` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B13F0.c`](text/sub_B13F0.c) | a routine with one test | `0xB13F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B14A0.c`](text/sub_B14A0.c) | a routine with one test | `0xB14A0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1570.c`](text/sub_B1570.c) | a routine with one test | `0xB1570` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1620.c`](text/sub_B1620.c) | a routine with one test | `0xB1620` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B16D0.c`](text/sub_B16D0.c) | a routine with one test | `0xB16D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1780.c`](text/sub_B1780.c) | a routine with one test | `0xB1780` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1830.c`](text/sub_B1830.c) | a routine with one test | `0xB1830` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B18E0.c`](text/sub_B18E0.c) | a routine with one test | `0xB18E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1990.c`](text/sub_B1990.c) | a routine with one test | `0xB1990` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1A40.c`](text/sub_B1A40.c) | a routine with one test | `0xB1A40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1AF0.c`](text/sub_B1AF0.c) | a routine with one test | `0xB1AF0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1BA0.c`](text/sub_B1BA0.c) | a routine with one test | `0xB1BA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1C50.c`](text/sub_B1C50.c) | a routine with one test | `0xB1C50` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1D20.c`](text/sub_B1D20.c) | a routine with one test | `0xB1D20` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B1DF0.c`](text/sub_B1DF0.c) | a routine with one test | `0xB1DF0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1EA0.c`](text/sub_B1EA0.c) | a routine with one test | `0xB1EA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B1F50.c`](text/sub_B1F50.c) | a routine with one test | `0xB1F50` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2000.c`](text/sub_B2000.c) | a routine with one test | `0xB2000` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B20B0.c`](text/sub_B20B0.c) | a routine with one test | `0xB20B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2160.c`](text/sub_B2160.c) | a routine with one test | `0xB2160` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2210.c`](text/sub_B2210.c) | a routine with one test | `0xB2210` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B22C0.c`](text/sub_B22C0.c) | a routine with one test | `0xB22C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2370.c`](text/sub_B2370.c) | a routine with one test | `0xB2370` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2420.c`](text/sub_B2420.c) | a routine with one test | `0xB2420` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B24F0.c`](text/sub_B24F0.c) | a routine with one test | `0xB24F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B25A0.c`](text/sub_B25A0.c) | a routine with one test | `0xB25A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2650.c`](text/sub_B2650.c) | a routine with one test | `0xB2650` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2700.c`](text/sub_B2700.c) | a routine with one test | `0xB2700` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B27B0.c`](text/sub_B27B0.c) | a routine with one test | `0xB27B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2860.c`](text/sub_B2860.c) | a routine with one test | `0xB2860` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B2930.c`](text/sub_B2930.c) | a routine with one test | `0xB2930` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B2A00.c`](text/sub_B2A00.c) | a routine with one test | `0xB2A00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2AB0.c`](text/sub_B2AB0.c) | a routine with one test | `0xB2AB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2B60.c`](text/sub_B2B60.c) | a routine with one test | `0xB2B60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2C10.c`](text/sub_B2C10.c) | a routine with one test | `0xB2C10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2CC0.c`](text/sub_B2CC0.c) | a routine with one test | `0xB2CC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2D70.c`](text/sub_B2D70.c) | a routine with one test | `0xB2D70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B2E20.c`](text/sub_B2E20.c) | a routine with one test | `0xB2E20` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B2EF0.c`](text/sub_B2EF0.c) | a routine with one test | `0xB2EF0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B2FC0.c`](text/sub_B2FC0.c) | a routine with one test | `0xB2FC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3070.c`](text/sub_B3070.c) | a routine with one test | `0xB3070` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3120.c`](text/sub_B3120.c) | a routine with one test | `0xB3120` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B31D0.c`](text/sub_B31D0.c) | a routine with one test | `0xB31D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3280.c`](text/sub_B3280.c) | a routine with one test | `0xB3280` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3330.c`](text/sub_B3330.c) | a routine with one test | `0xB3330` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B33E0.c`](text/sub_B33E0.c) | a routine with one test | `0xB33E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3490.c`](text/sub_B3490.c) | a routine with one test | `0xB3490` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3540.c`](text/sub_B3540.c) | a routine with one test | `0xB3540` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B35F0.c`](text/sub_B35F0.c) | a routine with one test | `0xB35F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B36A0.c`](text/sub_B36A0.c) | a routine with one test | `0xB36A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3750.c`](text/sub_B3750.c) | a routine with one test | `0xB3750` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3800.c`](text/sub_B3800.c) | a routine with one test | `0xB3800` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B38B0.c`](text/sub_B38B0.c) | a routine with one test | `0xB38B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3960.c`](text/sub_B3960.c) | a routine with one test | `0xB3960` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3A10.c`](text/sub_B3A10.c) | a routine with one test | `0xB3A10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3AC0.c`](text/sub_B3AC0.c) | a routine with one test | `0xB3AC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3B70.c`](text/sub_B3B70.c) | a routine with one test | `0xB3B70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3C20.c`](text/sub_B3C20.c) | a routine with one test | `0xB3C20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3CD0.c`](text/sub_B3CD0.c) | a routine with one test | `0xB3CD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3D80.c`](text/sub_B3D80.c) | a routine with one test | `0xB3D80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3E30.c`](text/sub_B3E30.c) | a routine with one test | `0xB3E30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3EE0.c`](text/sub_B3EE0.c) | a routine with one test | `0xB3EE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B3F90.c`](text/sub_B3F90.c) | a routine with one test | `0xB3F90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4040.c`](text/sub_B4040.c) | a routine with one test | `0xB4040` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4110.c`](text/sub_B4110.c) | a routine with one test | `0xB4110` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B41E0.c`](text/sub_B41E0.c) | a routine with one test | `0xB41E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4290.c`](text/sub_B4290.c) | a routine with one test | `0xB4290` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4340.c`](text/sub_B4340.c) | a routine with one test | `0xB4340` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B43F0.c`](text/sub_B43F0.c) | a routine with one test | `0xB43F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B44A0.c`](text/sub_B44A0.c) | a routine with one test | `0xB44A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4550.c`](text/sub_B4550.c) | a routine with one test | `0xB4550` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4600.c`](text/sub_B4600.c) | a routine with one test | `0xB4600` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B46D0.c`](text/sub_B46D0.c) | a routine with one test | `0xB46D0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B47A0.c`](text/sub_B47A0.c) | a routine with one test | `0xB47A0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4870.c`](text/sub_B4870.c) | a routine with one test | `0xB4870` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4940.c`](text/sub_B4940.c) | a routine with one test | `0xB4940` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4A10.c`](text/sub_B4A10.c) | a routine with one test | `0xB4A10` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4AE0.c`](text/sub_B4AE0.c) | a routine with one test | `0xB4AE0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4BB0.c`](text/sub_B4BB0.c) | a routine with one test | `0xB4BB0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4C80.c`](text/sub_B4C80.c) | a routine with one test | `0xB4C80` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4D50.c`](text/sub_B4D50.c) | a routine with one test | `0xB4D50` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4E20.c`](text/sub_B4E20.c) | a routine with one test | `0xB4E20` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B4EF0.c`](text/sub_B4EF0.c) | a routine with one test | `0xB4EF0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B4FA0.c`](text/sub_B4FA0.c) | a routine with one test | `0xB4FA0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B5128.c`](text/sub_B5128.c) | a routine with one test | `0xB5128` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B51F8.c`](text/sub_B51F8.c) | a routine with one test | `0xB51F8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B52A8.c`](text/sub_B52A8.c) | a routine with one test | `0xB52A8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5358.c`](text/sub_B5358.c) | a routine with one test | `0xB5358` | - | 208 | **byte-exact on the disc** |
| [`text/sub_B5428.c`](text/sub_B5428.c) | a routine with one test | `0xB5428` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B54D8.c`](text/sub_B54D8.c) | a routine with one test | `0xB54D8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5588.c`](text/sub_B5588.c) | a routine with one test | `0xB5588` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5638.c`](text/sub_B5638.c) | a routine with one test | `0xB5638` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B56E8.c`](text/sub_B56E8.c) | a routine with one test | `0xB56E8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5798.c`](text/sub_B5798.c) | a routine with one test | `0xB5798` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5848.c`](text/sub_B5848.c) | a routine with one test | `0xB5848` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B58F8.c`](text/sub_B58F8.c) | a routine with one test | `0xB58F8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B59A8.c`](text/sub_B59A8.c) | a routine with one test | `0xB59A8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B5A58.c`](text/sub_B5A58.c) | a routine with one test | `0xB5A58` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B68B0.c`](text/sub_B68B0.c) | a routine with one test | `0xB68B0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_B6AE0.c`](text/sub_B6AE0.c) | a routine with one test | `0xB6AE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_BEDB0.c`](text/sub_BEDB0.c) | a routine with three tests | `0xBEDB0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_19B468.c`](text/sub_19B468.c) | a routine with one test | `0x19B468` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1B5950.c`](text/sub_1B5950.c) | a routine with one test | `0x1B5950` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1C3D60.c`](text/sub_1C3D60.c) | a routine with one test | `0x1C3D60` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1D04B8.c`](text/sub_1D04B8.c) | a routine with one test | `0x1D04B8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1E3380.c`](text/sub_1E3380.c) | a routine with one test | `0x1E3380` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1F5240.c`](text/sub_1F5240.c) | a routine with two tests | `0x1F5240` | - | 168 | **byte-exact on the disc** |
| [`text/sub_1FCF10.c`](text/sub_1FCF10.c) | a routine with one test | `0x1FCF10` | - | 60 | **byte-exact on the disc** |
| [`text/sub_20BD60.c`](text/sub_20BD60.c) | a routine with one test | `0x20BD60` | - | 112 | **byte-exact on the disc** |
| [`text/sub_20C1D8.c`](text/sub_20C1D8.c) | a routine with two tests | `0x20C1D8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_233660.c`](text/sub_233660.c) | a routine with two tests | `0x233660` | - | 184 | **byte-exact on the disc** |
| [`text/sub_23B770.c`](text/sub_23B770.c) | a routine with four tests | `0x23B770` | - | 168 | **byte-exact on the disc** |
| [`text/sub_276DA0.c`](text/sub_276DA0.c) | a setter with one test | `0x276DA0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_27C0F0.c`](text/sub_27C0F0.c) | a setter with one test | `0x27C0F0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_2A6328.c`](text/sub_2A6328.c) | a routine with one test | `0x2A6328` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2A63D8.c`](text/sub_2A63D8.c) | a routine with one test | `0x2A63D8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2A6488.c`](text/sub_2A6488.c) | a routine with one test | `0x2A6488` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2E5558.c`](text/sub_2E5558.c) | a routine with one test | `0x2E5558` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2E6F80.c`](text/sub_2E6F80.c) | a routine with one test | `0x2E6F80` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2EA6F8.c`](text/sub_2EA6F8.c) | a routine with one test | `0x2EA6F8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_365278.c`](text/sub_365278.c) | a routine with one test | `0x365278` | - | 68 | **byte-exact on the disc** |
| [`text/sub_366D30.c`](text/sub_366D30.c) | an accessor with three tests | `0x366D30` | - | 72 | **byte-exact on the disc** |
| [`text/sub_383348.c`](text/sub_383348.c) | a routine with one test | `0x383348` | - | 68 | **byte-exact on the disc** |
| [`text/sub_385170.c`](text/sub_385170.c) | a routine with one test | `0x385170` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3C2EE0.c`](text/sub_3C2EE0.c) | a setter with three tests | `0x3C2EE0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_42C5C0.c`](text/sub_42C5C0.c) | a routine with two tests | `0x42C5C0` | - | 664 | **byte-exact on the disc** |
| [`text/sub_433000.c`](text/sub_433000.c) | a routine with one test | `0x433000` | - | 104 | **byte-exact on the disc** |
| [`text/sub_43BB48.c`](text/sub_43BB48.c) | a routine with one test | `0x43BB48` | - | 68 | **byte-exact on the disc** |
| [`text/sub_43E540.c`](text/sub_43E540.c) | a routine with one test | `0x43E540` | - | 68 | **byte-exact on the disc** |
| [`text/sub_459918.c`](text/sub_459918.c) | a routine with one test | `0x459918` | - | 68 | **byte-exact on the disc** |
| [`text/sub_45A160.c`](text/sub_45A160.c) | a routine with one test | `0x45A160` | - | 68 | **byte-exact on the disc** |
| [`text/sub_45AD28.c`](text/sub_45AD28.c) | a routine with one test | `0x45AD28` | - | 68 | **byte-exact on the disc** |
| [`text/sub_474718.c`](text/sub_474718.c) | a routine with one test | `0x474718` | - | 184 | **byte-exact on the disc** |
| [`text/sub_476038.c`](text/sub_476038.c) | a routine with one test | `0x476038` | - | 184 | **byte-exact on the disc** |
| [`text/sub_476D58.c`](text/sub_476D58.c) | a routine with one test | `0x476D58` | - | 184 | **byte-exact on the disc** |
| [`text/sub_477A58.c`](text/sub_477A58.c) | a routine with one test | `0x477A58` | - | 184 | **byte-exact on the disc** |
| [`text/sub_51F618.c`](text/sub_51F618.c) | a setter with three tests | `0x51F618` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5C0328.c`](text/sub_5C0328.c) | a routine with one test | `0x5C0328` | - | 176 | **byte-exact on the disc** |
| [`text/sub_5F8D50.c`](text/sub_5F8D50.c) | a routine with one test | `0x5F8D50` | - | 128 | **byte-exact on the disc** |
| [`text/sub_642EA0.c`](text/sub_642EA0.c) | a routine with five tests | `0x642EA0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_664D10.c`](text/sub_664D10.c) | a setter with two tests | `0x664D10` | - | 88 | **byte-exact on the disc** |
| [`text/sub_6689F8.c`](text/sub_6689F8.c) | a routine with two tests | `0x6689F8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_66EC88.c`](text/sub_66EC88.c) | a routine with a loop and one test | `0x66EC88` | - | 176 | **byte-exact on the disc** |
| [`text/sub_6C8660.c`](text/sub_6C8660.c) | a routine with two tests | `0x6C8660` | - | 208 | **byte-exact on the disc** |
| [`text/sub_6C88A8.c`](text/sub_6C88A8.c) | a routine with two tests | `0x6C88A8` | - | 240 | **byte-exact on the disc** |
| [`text/sub_81D678.c`](text/sub_81D678.c) | a routine with two tests | `0x81D678` | - | 96 | **byte-exact on the disc** |
| [`text/sub_535020.c`](text/sub_535020.c) | a setter with four tests | `0x535020` | - | 244 | **byte-exact on the disc** |
| [`text/sub_733728.c`](text/sub_733728.c) | a routine of three calls | `0x733728` | - | 116 | **byte-exact on the disc** |
| [`text/sub_73379C.c`](text/sub_73379C.c) | a routine of three calls | `0x73379C` | - | 116 | **byte-exact on the disc** |
| [`text/sub_81FC18.c`](text/sub_81FC18.c) | an accessor | `0x81FC18` | - | 8 | **byte-exact on the disc** |
| [`text/sub_683B8.c`](text/sub_683B8.c) | an accessor with a loop and one test | `0x683B8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_6DE46C.c`](text/sub_6DE46C.c) | a setter with one test | `0x6DE46C` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5BB290.c`](text/sub_5BB290.c) | a setter | `0x5BB290` | - | 16 | **byte-exact on the disc** |
| [`text/sub_261E0.c`](text/sub_261E0.c) | a routine of two calls | `0x261E0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_100218.c`](text/sub_100218.c) | a routine with one test | `0x100218` | - | 108 | **byte-exact on the disc** |
| [`text/sub_1124B0.c`](text/sub_1124B0.c) | a routine with one test | `0x1124B0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_112CC0.c`](text/sub_112CC0.c) | a routine with one test | `0x112CC0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_13F1F8.c`](text/sub_13F1F8.c) | a routine with two tests | `0x13F1F8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_140D80.c`](text/sub_140D80.c) | a routine with two tests | `0x140D80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_1DE3A8.c`](text/sub_1DE3A8.c) | a routine with one test | `0x1DE3A8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1FDF70.c`](text/sub_1FDF70.c) | a routine with two tests | `0x1FDF70` | - | 192 | **byte-exact on the disc** |
| [`text/sub_225A10.c`](text/sub_225A10.c) | a routine with two tests | `0x225A10` | - | 116 | **byte-exact on the disc** |
| [`text/sub_22A230.c`](text/sub_22A230.c) | a routine with one test | `0x22A230` | - | 120 | **byte-exact on the disc** |
| [`text/sub_22C810.c`](text/sub_22C810.c) | a routine with one test | `0x22C810` | - | 292 | **byte-exact on the disc** |
| [`text/sub_22C9F8.c`](text/sub_22C9F8.c) | a routine with one test | `0x22C9F8` | - | 292 | **byte-exact on the disc** |
| [`text/sub_234AE8.c`](text/sub_234AE8.c) | a routine with one test | `0x234AE8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_238C10.c`](text/sub_238C10.c) | a routine with one test | `0x238C10` | - | 140 | **byte-exact on the disc** |
| [`text/sub_2785B8.c`](text/sub_2785B8.c) | a routine with one test | `0x2785B8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_27DEC0.c`](text/sub_27DEC0.c) | a routine with one test | `0x27DEC0` | - | 136 | **byte-exact on the disc** |
| [`text/sub_304610.c`](text/sub_304610.c) | a routine with two tests | `0x304610` | - | 120 | **byte-exact on the disc** |
| [`text/sub_307418.c`](text/sub_307418.c) | a routine with two tests | `0x307418` | - | 120 | **byte-exact on the disc** |
| [`text/sub_3758E8.c`](text/sub_3758E8.c) | a routine with one test | `0x3758E8` | - | 160 | **byte-exact on the disc** |
| [`text/sub_3CD890.c`](text/sub_3CD890.c) | a routine with one test | `0x3CD890` | - | 56 | **byte-exact on the disc** |
| [`text/sub_3CD8C8.c`](text/sub_3CD8C8.c) | a routine with one test | `0x3CD8C8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_444DA0.c`](text/sub_444DA0.c) | a routine with one test | `0x444DA0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_46AD80.c`](text/sub_46AD80.c) | a routine with one test | `0x46AD80` | - | 56 | **byte-exact on the disc** |
| [`text/sub_470AA0.c`](text/sub_470AA0.c) | a routine with one test | `0x470AA0` | - | 116 | **byte-exact on the disc** |
| [`text/sub_473E80.c`](text/sub_473E80.c) | a routine with one test | `0x473E80` | - | 116 | **byte-exact on the disc** |
| [`text/sub_47DE98.c`](text/sub_47DE98.c) | a routine with one test | `0x47DE98` | - | 116 | **byte-exact on the disc** |
| [`text/sub_481990.c`](text/sub_481990.c) | a routine with one test | `0x481990` | - | 116 | **byte-exact on the disc** |
| [`text/sub_487D90.c`](text/sub_487D90.c) | a routine with one test | `0x487D90` | - | 116 | **byte-exact on the disc** |
| [`text/sub_67F580.c`](text/sub_67F580.c) | a routine of two calls | `0x67F580` | - | 92 | **byte-exact on the disc** |
| [`text/sub_3C0F88.c`](text/sub_3C0F88.c) | an accessor with one test | `0x3C0F88` | - | 96 | **byte-exact on the disc** |
| [`text/sub_1F2140.c`](text/sub_1F2140.c) | a routine with one test | `0x1F2140` | - | 324 | **byte-exact on the disc** |
| [`text/sub_5BB228.c`](text/sub_5BB228.c) | a setter with no tests | `0x5BB228` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5BB3F0.c`](text/sub_5BB3F0.c) | a setter with no tests | `0x5BB3F0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5BB428.c`](text/sub_5BB428.c) | a setter with no tests | `0x5BB428` | - | 56 | **byte-exact on the disc** |
| [`text/sub_6A1390.c`](text/sub_6A1390.c) | a setter with a loop and two tests | `0x6A1390` | - | 136 | **byte-exact on the disc** |
| [`text/sub_6F2BE0.c`](text/sub_6F2BE0.c) | an accessor | `0x6F2BE0` | `0x71E250` | 28 | **byte-exact on both** |
| [`text/sub_775918.c`](text/sub_775918.c) | an accessor | `0x775918` | `0x7A0D54` | 36 | **byte-exact on both** |
| [`text/unit_10F300.c`](text/unit_10F300.c) | two functions of one source file | `0x10F300`, `0x10F370` | - | 196 | **byte-exact on the disc** |
| [`text/unit_14AE08.c`](text/unit_14AE08.c) | two functions of one source file | `0x14AE08`, `0x14AE30` | - | 180 | **byte-exact on the disc** |
| [`text/unit_156608.c`](text/unit_156608.c) | two functions of one source file | `0x156608`, `0x1568E0` | - | 196 | **byte-exact on the disc** |
| [`text/unit_15B0A8.c`](text/unit_15B0A8.c) | two functions of one source file | `0x15B0A8`, `0x15B0D0` | - | 148 | **byte-exact on the disc** |
| [`text/unit_166438.c`](text/unit_166438.c) | two functions of one source file | `0x166438`, `0x166460` | - | 148 | **byte-exact on the disc** |
| [`text/unit_174A70.c`](text/unit_174A70.c) | three functions of one source file | `0x174A70`, `0x174AF0`, `0x174B60` | - | 364 | **byte-exact on the disc** |
| [`text/unit_3192C8.c`](text/unit_3192C8.c) | two functions of one source file | `0x3192C8`, `0x319E90` | - | 136 | **byte-exact on the disc** |
| [`text/unit_3CD7C0.c`](text/unit_3CD7C0.c) | two functions of one source file | `0x3CD7C0`, `0x3CD968` | - | 332 | **byte-exact on the disc** |
| [`text/unit_44A638.c`](text/unit_44A638.c) | two functions of one source file | `0x44A638`, `0x44A6D8` | - | 220 | **byte-exact on the disc** |
| [`text/unit_DFDB8.c`](text/unit_DFDB8.c) | two functions of one source file | `0xDFDB8`, `0xDFE50` | - | 240 | **byte-exact on the disc** |
| [`text/sub_1DA520.c`](text/sub_1DA520.c) | a routine with one test | `0x1DA520` | - | 268 | **byte-exact on the disc** |
| [`text/sub_375A88.c`](text/sub_375A88.c) | a routine with one test | `0x375A88` | - | 264 | **byte-exact on the disc** |
| [`text/sub_6418A8.c`](text/sub_6418A8.c) | an accessor with no tests | `0x6418A8` | `0x6677B8` | 32 | **byte-exact on both** |
| [`text/sub_68EFA8.c`](text/sub_68EFA8.c) | an accessor with no tests | `0x68EFA8` | `0x6B5BE4` | 32 | **byte-exact on both** |
| [`text/sub_7E4440.c`](text/sub_7E4440.c) | a setter with no tests | `0x7E4440` | `0x80F878` | 36 | **byte-exact on both** |
| [`text/sub_7E4468.c`](text/sub_7E4468.c) | a setter with no tests | `0x7E4468` | `0x80F8A0` | 64 | **byte-exact on both** |
| [`text/sub_7E44C8.c`](text/sub_7E44C8.c) | a setter with no tests | `0x7E44C8` | `0x80F900` | 48 | **byte-exact on both** |
| [`text/sub_7E4640.c`](text/sub_7E4640.c) | a setter with no tests | `0x7E4640` | `0x80FA78` | 40 | **byte-exact on both** |
| [`text/unit_11F720.c`](text/unit_11F720.c) | two functions of one source file | `0x11F720`, `0x11F750` | - | 52 | **byte-exact on the disc** |
| [`text/unit_EE440.c`](text/unit_EE440.c) | two functions of one source file | `0xEE440`, `0xEE4B8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_1E1FE8.c`](text/sub_1E1FE8.c) | a wrapper | `0x1E1FE8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1E2060.c`](text/sub_1E2060.c) | a wrapper | `0x1E2060` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1E2098.c`](text/sub_1E2098.c) | a wrapper | `0x1E2098` | - | 48 | **byte-exact on the disc** |
| [`text/sub_274D28.c`](text/sub_274D28.c) | a routine of three calls | `0x274D28` | - | 76 | **byte-exact on the disc** |
| [`text/sub_274D78.c`](text/sub_274D78.c) | a routine of three calls | `0x274D78` | - | 76 | **byte-exact on the disc** |
| [`text/sub_35F490.c`](text/sub_35F490.c) | a wrapper | `0x35F490` | - | 44 | **byte-exact on the disc** |
| [`text/sub_398CC0.c`](text/sub_398CC0.c) | a wrapper | `0x398CC0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_4632D8.c`](text/sub_4632D8.c) | a wrapper | `0x4632D8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_48BF00.c`](text/sub_48BF00.c) | a routine with one test | `0x48BF00` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5954F8.c`](text/sub_5954F8.c) | a wrapper | `0x5954F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5C14A0.c`](text/sub_5C14A0.c) | a routine of two calls | `0x5C14A0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5EF660.c`](text/sub_5EF660.c) | a routine with one test | `0x5EF660` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5FB780.c`](text/sub_5FB780.c) | a routine with one test | `0x5FB780` | - | 72 | **byte-exact on the disc** |
| [`text/sub_607948.c`](text/sub_607948.c) | a wrapper | `0x607948` | - | 44 | **byte-exact on the disc** |
| [`text/sub_62B9E0.c`](text/sub_62B9E0.c) | a routine with one test | `0x62B9E0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_62BAB0.c`](text/sub_62BAB0.c) | a wrapper | `0x62BAB0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6625C0.c`](text/sub_6625C0.c) | a wrapper | `0x6625C0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6625F0.c`](text/sub_6625F0.c) | a wrapper | `0x6625F0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_662620.c`](text/sub_662620.c) | a wrapper | `0x662620` | - | 44 | **byte-exact on the disc** |
| [`text/sub_662650.c`](text/sub_662650.c) | a wrapper | `0x662650` | - | 44 | **byte-exact on the disc** |
| [`text/sub_8311A8.c`](text/sub_8311A8.c) | a wrapper | `0x8311A8` | - | 44 | **byte-exact on the disc** |
| [`text/unit_18F088.c`](text/unit_18F088.c) | the construction of a file's static objects | `0x18F088`, `0x18F0E0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1942A8.c`](text/unit_1942A8.c) | the construction of a file's static objects | `0x1942A8`, `0x194300` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1A26A0.c`](text/unit_1A26A0.c) | the construction of a file's static objects | `0x1A26A0`, `0x1A26F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1BFF60.c`](text/unit_1BFF60.c) | the construction of a file's static objects | `0x1BFF60`, `0x1BFFB8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_1E04A8.c`](text/unit_1E04A8.c) | the construction of a file's static objects | `0x1E04A8`, `0x1E0500` | - | 104 | **byte-exact on the disc** |
| [`text/unit_243340.c`](text/unit_243340.c) | the construction of a file's static objects | `0x243340`, `0x243398` | - | 104 | **byte-exact on the disc** |
| [`text/unit_244530.c`](text/unit_244530.c) | the construction of a file's static objects | `0x244530`, `0x2445B0` | - | 144 | **byte-exact on the disc** |
| [`text/unit_24CD0.c`](text/unit_24CD0.c) | the construction of a file's static objects | `0x24CD0`, `0x24D28` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2CDD70.c`](text/unit_2CDD70.c) | the construction of a file's static objects | `0x2CDD70`, `0x2CDDC8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2F9B70.c`](text/unit_2F9B70.c) | the construction of a file's static objects | `0x2F9B70`, `0x2F9BC8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_2FFD78.c`](text/unit_2FFD78.c) | the construction of a file's static objects | `0x2FFD78`, `0x2FFDD0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3036B0.c`](text/unit_3036B0.c) | the construction of a file's static objects | `0x3036B0`, `0x303708` | - | 104 | **byte-exact on the disc** |
| [`text/unit_352E0.c`](text/unit_352E0.c) | the construction of a file's static objects | `0x352E0`, `0x35360` | - | 144 | **byte-exact on the disc** |
| [`text/unit_3A0A58.c`](text/unit_3A0A58.c) | the construction of a file's static objects | `0x3A0A58`, `0x3A0AB0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A23A0.c`](text/unit_3A23A0.c) | the construction of a file's static objects | `0x3A23A0`, `0x3A23F8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3A6F48.c`](text/unit_3A6F48.c) | the construction of a file's static objects | `0x3A6F48`, `0x3A6FA0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3AAA0.c`](text/unit_3AAA0.c) | the construction of a file's static objects | `0x3AAA0`, `0x3AAF8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3AAA20.c`](text/unit_3AAA20.c) | the construction of a file's static objects | `0x3AAA20`, `0x3AAA78` | - | 104 | **byte-exact on the disc** |
| [`text/unit_42B3C8.c`](text/unit_42B3C8.c) | the construction of a file's static objects | `0x42B3C8`, `0x42B420` | - | 104 | **byte-exact on the disc** |
| [`text/unit_441C0.c`](text/unit_441C0.c) | the construction of a file's static objects | `0x441C0`, `0x44218` | - | 104 | **byte-exact on the disc** |
| [`text/unit_454650.c`](text/unit_454650.c) | the construction of a file's static objects | `0x454650`, `0x4546A8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_462F50.c`](text/unit_462F50.c) | the construction of a file's static objects | `0x462F50`, `0x462FA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_488080.c`](text/unit_488080.c) | the construction of a file's static objects | `0x488080`, `0x4880F0` | - | 128 | **byte-exact on the disc** |
| [`text/unit_48B578.c`](text/unit_48B578.c) | the construction of a file's static objects | `0x48B578`, `0x48B5E8` | - | 128 | **byte-exact on the disc** |
| [`text/unit_63BF50.c`](text/unit_63BF50.c) | the construction of a file's static objects | `0x63BF50`, `0x63BFA8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_64FB10.c`](text/unit_64FB10.c) | the construction of a file's static objects | `0x64FB10`, `0x64FB80` | - | 128 | **byte-exact on the disc** |
| [`text/unit_6BF750.c`](text/unit_6BF750.c) | the construction of a file's static objects | `0x6BF750`, `0x6BF7A8` | - | 104 | **byte-exact on the disc** |
| [`text/unit_7B980.c`](text/unit_7B980.c) | the construction of a file's static objects | `0x7B980`, `0x7BA08` | - | 152 | **byte-exact on the disc** |
| [`text/unit_7FC30.c`](text/unit_7FC30.c) | the construction of a file's static objects | `0x7FC30`, `0x7FC88` | - | 104 | **byte-exact on the disc** |
| [`text/sub_7B358.c`](text/sub_7B358.c) | an accessor | `0x7B358` | - | 12 | **byte-exact on the disc** |
| [`text/sub_186AB8.c`](text/sub_186AB8.c) | a routine of three calls | `0x186AB8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_18FE50.c`](text/sub_18FE50.c) | a routine of four calls | `0x18FE50` | - | 112 | **byte-exact on the disc** |
| [`text/sub_1AD140.c`](text/sub_1AD140.c) | a routine of three calls | `0x1AD140` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1B2E50.c`](text/sub_1B2E50.c) | a routine of three calls | `0x1B2E50` | - | 92 | **byte-exact on the disc** |
| [`text/sub_244520.c`](text/sub_244520.c) | an accessor | `0x244520` | - | 12 | **byte-exact on the disc** |
| [`text/sub_30F658.c`](text/sub_30F658.c) | a routine of three calls | `0x30F658` | - | 92 | **byte-exact on the disc** |
| [`text/sub_319270.c`](text/sub_319270.c) | a routine with one test | `0x319270` | - | 88 | **byte-exact on the disc** |
| [`text/sub_3321D0.c`](text/sub_3321D0.c) | a routine of three calls | `0x3321D0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_333BB0.c`](text/sub_333BB0.c) | a routine of three calls | `0x333BB0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_33B4B0.c`](text/sub_33B4B0.c) | a routine of three calls | `0x33B4B0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_33CE28.c`](text/sub_33CE28.c) | a routine of three calls | `0x33CE28` | - | 92 | **byte-exact on the disc** |
| [`text/sub_3492E0.c`](text/sub_3492E0.c) | a routine of three calls | `0x3492E0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_34C1C0.c`](text/sub_34C1C0.c) | a routine of three calls | `0x34C1C0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_361F20.c`](text/sub_361F20.c) | a wrapper | `0x361F20` | - | 60 | **byte-exact on the disc** |
| [`text/sub_37EF00.c`](text/sub_37EF00.c) | a routine of three calls | `0x37EF00` | - | 92 | **byte-exact on the disc** |
| [`text/sub_3C5090.c`](text/sub_3C5090.c) | a routine of four calls | `0x3C5090` | - | 112 | **byte-exact on the disc** |
| [`text/sub_478D10.c`](text/sub_478D10.c) | a routine of two calls | `0x478D10` | - | 108 | **byte-exact on the disc** |
| [`text/sub_48A9B8.c`](text/sub_48A9B8.c) | an accessor | `0x48A9B8` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5BB2A0.c`](text/sub_5BB2A0.c) | a setter | `0x5BB2A0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5C3A48.c`](text/sub_5C3A48.c) | an accessor | `0x5C3A48` | - | 12 | **byte-exact on the disc** |
| [`text/sub_5C3A58.c`](text/sub_5C3A58.c) | an accessor | `0x5C3A58` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B960.c`](text/sub_62B960.c) | an accessor | `0x62B960` | - | 12 | **byte-exact on the disc** |
| [`text/sub_62B970.c`](text/sub_62B970.c) | an accessor | `0x62B970` | - | 12 | **byte-exact on the disc** |
| [`text/sub_6BF210.c`](text/sub_6BF210.c) | a routine of four calls | `0x6BF210` | - | 160 | **byte-exact on the disc** |
| [`text/sub_6BF2B0.c`](text/sub_6BF2B0.c) | a routine of four calls | `0x6BF2B0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_7EFCC0.c`](text/sub_7EFCC0.c) | an accessor | `0x7EFCC0` | `0x81B0F8` | 12 | **byte-exact on both** |
| [`text/sub_26BB0.c`](text/sub_26BB0.c) | an accessor with no tests | `0x26BB0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26BC0.c`](text/sub_26BC0.c) | an accessor with no tests | `0x26BC0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26BD0.c`](text/sub_26BD0.c) | a setter with no tests | `0x26BD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26BE0.c`](text/sub_26BE0.c) | a setter with no tests | `0x26BE0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26BF0.c`](text/sub_26BF0.c) | an accessor with one test | `0x26BF0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_26C18.c`](text/sub_26C18.c) | a setter with no tests | `0x26C18` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26C28.c`](text/sub_26C28.c) | an accessor with one test | `0x26C28` | - | 36 | **byte-exact on the disc** |
| [`text/sub_26C50.c`](text/sub_26C50.c) | an accessor with no tests | `0x26C50` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26C60.c`](text/sub_26C60.c) | a setter with no tests | `0x26C60` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26C70.c`](text/sub_26C70.c) | an accessor with one test | `0x26C70` | - | 36 | **byte-exact on the disc** |
| [`text/sub_26C98.c`](text/sub_26C98.c) | a setter with no tests | `0x26C98` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26CA8.c`](text/sub_26CA8.c) | an accessor with one test | `0x26CA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_26CD0.c`](text/sub_26CD0.c) | a routine with no tests | `0x26CD0` | - | 52 | **byte-exact on the disc** |
| [`text/sub_26D08.c`](text/sub_26D08.c) | an accessor with no tests | `0x26D08` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26D68.c`](text/sub_26D68.c) | an accessor with no tests | `0x26D68` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26D78.c`](text/sub_26D78.c) | a setter with no tests | `0x26D78` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26D88.c`](text/sub_26D88.c) | an accessor with no tests | `0x26D88` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26D98.c`](text/sub_26D98.c) | a setter with no tests | `0x26D98` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26DA8.c`](text/sub_26DA8.c) | an accessor with no tests | `0x26DA8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26DF0.c`](text/sub_26DF0.c) | an accessor with no tests | `0x26DF0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26E00.c`](text/sub_26E00.c) | an accessor with no tests | `0x26E00` | - | 16 | **byte-exact on the disc** |
| [`text/sub_26E10.c`](text/sub_26E10.c) | an accessor with no tests | `0x26E10` | - | 16 | **byte-exact on the disc** |
| [`text/sub_271B0.c`](text/sub_271B0.c) | a routine with two tests | `0x271B0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_27220.c`](text/sub_27220.c) | an accessor with no tests | `0x27220` | `0x26EE4` | 20 | **byte-exact on both** |
| [`text/sub_27358.c`](text/sub_27358.c) | an accessor with no tests | `0x27358` | `0x26DAC` | 20 | **byte-exact on both** |
| [`text/sub_27370.c`](text/sub_27370.c) | an accessor with one test | `0x27370` | - | 48 | **byte-exact on the disc** |
| [`text/sub_36AF0.c`](text/sub_36AF0.c) | an accessor with no tests | `0x36AF0` | `0x371F8` | 16 | **byte-exact on both** |
| [`text/sub_37580.c`](text/sub_37580.c) | an accessor with one test | `0x37580` | - | 48 | **byte-exact on the disc** |
| [`text/sub_277308.c`](text/sub_277308.c) | an accessor with one test | `0x277308` | - | 48 | **byte-exact on the disc** |
| [`text/sub_27A5D8.c`](text/sub_27A5D8.c) | an accessor with one test | `0x27A5D8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_27A638.c`](text/sub_27A638.c) | a setter with no tests | `0x27A638` | `0x293A74` | 16 | **byte-exact on both** |
| [`text/sub_27A818.c`](text/sub_27A818.c) | a setter with no tests | `0x27A818` | `0x293990` | 16 | **byte-exact on both** |
| [`text/sub_27AF90.c`](text/sub_27AF90.c) | a setter with no tests | `0x27AF90` | `0x293D0C` | 32 | **byte-exact on both** |
| [`text/sub_27AFB0.c`](text/sub_27AFB0.c) | a setter with no tests | `0x27AFB0` | `0x293D2C` | 28 | **byte-exact on both** |
| [`text/sub_27BAD0.c`](text/sub_27BAD0.c) | a setter with no tests | `0x27BAD0` | `0x291DB8` | 16 | **byte-exact on both** |
| [`text/sub_27BFC0.c`](text/sub_27BFC0.c) | an accessor with no tests | `0x27BFC0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2D1490.c`](text/sub_2D1490.c) | an accessor with no tests | `0x2D1490` | `0x2EA684` | 16 | **byte-exact on both** |
| [`text/sub_2D14D0.c`](text/sub_2D14D0.c) | an accessor with no tests | `0x2D14D0` | `0x2EA7DC` | 16 | **byte-exact on both** |
| [`text/sub_2D1860.c`](text/sub_2D1860.c) | an accessor with one test | `0x2D1860` | - | 36 | **byte-exact on the disc** |
| [`text/sub_39B8D8.c`](text/sub_39B8D8.c) | an accessor with no tests | `0x39B8D8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B8E8.c`](text/sub_39B8E8.c) | an accessor with no tests | `0x39B8E8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B8F8.c`](text/sub_39B8F8.c) | a setter with no tests | `0x39B8F8` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B908.c`](text/sub_39B908.c) | a setter with no tests | `0x39B908` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B918.c`](text/sub_39B918.c) | an accessor with one test | `0x39B918` | - | 36 | **byte-exact on the disc** |
| [`text/sub_39B940.c`](text/sub_39B940.c) | a setter with no tests | `0x39B940` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B950.c`](text/sub_39B950.c) | an accessor with one test | `0x39B950` | - | 36 | **byte-exact on the disc** |
| [`text/sub_39B978.c`](text/sub_39B978.c) | an accessor with no tests | `0x39B978` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B988.c`](text/sub_39B988.c) | a setter with no tests | `0x39B988` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B998.c`](text/sub_39B998.c) | an accessor with one test | `0x39B998` | - | 36 | **byte-exact on the disc** |
| [`text/sub_39B9C0.c`](text/sub_39B9C0.c) | a setter with no tests | `0x39B9C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39B9D0.c`](text/sub_39B9D0.c) | an accessor with one test | `0x39B9D0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_39B9F8.c`](text/sub_39B9F8.c) | a routine with no tests | `0x39B9F8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_39BA30.c`](text/sub_39BA30.c) | an accessor with no tests | `0x39BA30` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BA90.c`](text/sub_39BA90.c) | an accessor with no tests | `0x39BA90` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BAA0.c`](text/sub_39BAA0.c) | a setter with no tests | `0x39BAA0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BAB0.c`](text/sub_39BAB0.c) | an accessor with no tests | `0x39BAB0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BAC0.c`](text/sub_39BAC0.c) | a setter with no tests | `0x39BAC0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BAD0.c`](text/sub_39BAD0.c) | an accessor with no tests | `0x39BAD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BAE0.c`](text/sub_39BAE0.c) | a setter with no tests | `0x39BAE0` | `0x3C8D8C` | 16 | **byte-exact on both** |
| [`text/sub_39BAF0.c`](text/sub_39BAF0.c) | an accessor with no tests | `0x39BAF0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BB00.c`](text/sub_39BB00.c) | an accessor with no tests | `0x39BB00` | - | 16 | **byte-exact on the disc** |
| [`text/sub_39BB10.c`](text/sub_39BB10.c) | an accessor with no tests | `0x39BB10` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5CFD58.c`](text/sub_5CFD58.c) | a routine with one test | `0x5CFD58` | - | 76 | **byte-exact on the disc** |
| [`text/sub_7FC98.c`](text/sub_7FC98.c) | a routine with no tests | `0x7FC98` | - | 92 | **byte-exact on the disc** |
| [`text/sub_26CF00.c`](text/sub_26CF00.c) | a routine with two tests | `0x26CF00` | - | 192 | **byte-exact on the disc** |
| [`text/sub_303220.c`](text/sub_303220.c) | a routine with no tests | `0x303220` | - | 64 | **byte-exact on the disc** |
| [`text/sub_35E508.c`](text/sub_35E508.c) | a routine with no tests | `0x35E508` | - | 156 | **byte-exact on the disc** |
| [`text/sub_375988.c`](text/sub_375988.c) | a routine with no tests | `0x375988` | - | 164 | **byte-exact on the disc** |
| [`text/sub_C6F38.c`](text/sub_C6F38.c) | an accessor | `0xC6F38` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2D0880.c`](text/sub_2D0880.c) | an accessor | `0x2D0880` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2D0898.c`](text/sub_2D0898.c) | an accessor | `0x2D0898` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2D12E8.c`](text/sub_2D12E8.c) | an accessor | `0x2D12E8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2D18B0.c`](text/sub_2D18B0.c) | an accessor | `0x2D18B0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4F4208.c`](text/sub_4F4208.c) | an accessor | `0x4F4208` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4F4278.c`](text/sub_4F4278.c) | an accessor | `0x4F4278` | - | 20 | **byte-exact on the disc** |
| [`text/sub_599AE0.c`](text/sub_599AE0.c) | a setter | `0x599AE0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5F4998.c`](text/sub_5F4998.c) | an accessor | `0x5F4998` | - | 20 | **byte-exact on the disc** |
| [`text/sub_64BE68.c`](text/sub_64BE68.c) | an accessor | `0x64BE68` | - | 20 | **byte-exact on the disc** |
| [`text/sub_696110.c`](text/sub_696110.c) | an accessor | `0x696110` | - | 20 | **byte-exact on the disc** |
| [`text/sub_7328C4.c`](text/sub_7328C4.c) | an accessor | `0x7328C4` | - | 32 | **byte-exact on the disc** |
| [`text/sub_6DBDF0.c`](text/sub_6DBDF0.c) | a wrapper | `0x6DBDF0` | - | 40 | **byte-exact on the disc** |
| [`text/unit_10D540.c`](text/unit_10D540.c) | two functions of one source file | `0x10D540`, `0x10D5D8` | - | 188 | **byte-exact on the disc** |
| [`text/unit_49DDF0.c`](text/unit_49DDF0.c) | the construction of a file's static objects | `0x49DDF0`, `0x49DE28` | - | 68 | **byte-exact on the disc** |
| [`text/unit_DD100.c`](text/unit_DD100.c) | two functions of one source file | `0xDD100`, `0xDD1D8` | - | 252 | **byte-exact on the disc** |
| [`text/unit_F7048.c`](text/unit_F7048.c) | two functions of one source file | `0xF7048`, `0xF70E0` | - | 188 | **byte-exact on the disc** |
| [`text/sub_6778C8.c`](text/sub_6778C8.c) | a routine of two calls | `0x6778C8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_67F760.c`](text/sub_67F760.c) | a routine of five calls | `0x67F760` | - | 132 | **byte-exact on the disc** |
| [`text/sub_459118.c`](text/sub_459118.c) | a routine of two calls | `0x459118` | - | 132 | **byte-exact on the disc** |
| [`text/sub_677918.c`](text/sub_677918.c) | a routine of two calls | `0x677918` | - | 76 | **byte-exact on the disc** |
| [`text/sub_6784A0.c`](text/sub_6784A0.c) | a routine of four calls | `0x6784A0` | - | 116 | **byte-exact on the disc** |
| [`text/sub_C6840.c`](text/sub_C6840.c) | a wrapper | `0xC6840` | - | 56 | **byte-exact on the disc** |
| [`text/sub_4591A0.c`](text/sub_4591A0.c) | a routine of two calls | `0x4591A0` | - | 132 | **byte-exact on the disc** |
| [`text/sub_677968.c`](text/sub_677968.c) | a routine of two calls | `0x677968` | - | 72 | **byte-exact on the disc** |
| [`text/sub_678120.c`](text/sub_678120.c) | a routine of four calls | `0x678120` | - | 116 | **byte-exact on the disc** |
| [`text/sub_6859B0.c`](text/sub_6859B0.c) | a leaf | `0x6859B0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_263D70.c`](text/sub_263D70.c) | a wrapper | `0x263D70` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5EF538.c`](text/sub_5EF538.c) | a setter | `0x5EF538` | - | 28 | **byte-exact on the disc** |
| [`text/sub_678238.c`](text/sub_678238.c) | a routine of four calls | `0x678238` | - | 116 | **byte-exact on the disc** |
| [`text/sub_61C390.c`](text/sub_61C390.c) | a wrapper | `0x61C390` | - | 56 | **byte-exact on the disc** |
| [`text/unit_20CFD0.c`](text/unit_20CFD0.c) | two functions of one source file | `0x20CFD0`, `0x20D190` | - | 444 | **byte-exact on the disc** |
| [`text/unit_463190.c`](text/unit_463190.c) | 20 functions of one source file | `0x463190`, `0x4631C8`, `0x4631F8`, `0x463220`, `0x463248`, `0x4632B0`, `0x463BB0`, `0x463BF8`, `0x463C28`, `0x463C70`, `0x463CB8`, `0x463D00`, `0x463D48`, `0x463D90`, `0x463E28`, `0x463E70`, `0x463EC0`, `0x463F08`, `0x463F50`, `0x463F98` | - | 1240 | **byte-exact on the disc** |
| [`text/unit_4A6508.cpp`](text/unit_4A6508.cpp) | the construction of a file's static objects, empty (C++) | `0x4A6508`, `0x4A6510` | - | 20 | **byte-exact on the disc** |
| [`text/unit_4AC308.cpp`](text/unit_4AC308.cpp) | the construction of a file's static objects, empty (C++) | `0x4AC308`, `0x4AC310` | - | 20 | **byte-exact on the disc** |
| [`text/unit_4C0CE0.cpp`](text/unit_4C0CE0.cpp) | the construction of a file's static objects, empty (C++) | `0x4C0CE0`, `0x4C0CE8` | - | 20 | **byte-exact on the disc** |
| [`text/unit_4F8338.cpp`](text/unit_4F8338.cpp) | the construction of a file's static objects, empty (C++) | `0x4F8338`, `0x4F8340` | - | 20 | **byte-exact on the disc** |
| [`text/unit_541478.cpp`](text/unit_541478.cpp) | the construction of a file's static objects, empty (C++) | `0x541478`, `0x541480` | - | 20 | **byte-exact on the disc** |
| [`text/unit_541B40.cpp`](text/unit_541B40.cpp) | the construction of a file's static objects, empty (C++) | `0x541B40`, `0x541B48` | - | 20 | **byte-exact on the disc** |
| [`text/unit_542288.cpp`](text/unit_542288.cpp) | the construction of a file's static objects, empty (C++) | `0x542288`, `0x542290` | - | 20 | **byte-exact on the disc** |
| [`text/unit_599DF0.cpp`](text/unit_599DF0.cpp) | the construction of a file's static objects, empty (C++) | `0x599DF0`, `0x599DF8` | - | 20 | **byte-exact on the disc** |
| [`text/unit_5D1878.cpp`](text/unit_5D1878.cpp) | the construction of a file's static objects, empty (C++) | `0x5D1878`, `0x5D1880` | - | 20 | **byte-exact on the disc** |
| [`text/unit_5E6990.cpp`](text/unit_5E6990.cpp) | the construction of a file's static objects, empty (C++) | `0x5E6990`, `0x5E6998` | - | 20 | **byte-exact on the disc** |
| [`text/unit_5FBEF8.cpp`](text/unit_5FBEF8.cpp) | the construction of a file's static objects, empty (C++) | `0x5FBEF8`, `0x5FBF00` | - | 20 | **byte-exact on the disc** |
| [`text/unit_636FF8.cpp`](text/unit_636FF8.cpp) | the construction of a file's static objects, empty (C++) | `0x636FF8`, `0x637000` | - | 20 | **byte-exact on the disc** |
| [`text/unit_641440.cpp`](text/unit_641440.cpp) | the construction of a file's static objects, empty (C++) | `0x641440`, `0x641448` | - | 20 | **byte-exact on the disc** |
| [`text/unit_692C58.cpp`](text/unit_692C58.cpp) | the construction of a file's static objects, empty (C++) | `0x692C58`, `0x692C60` | - | 20 | **byte-exact on the disc** |
| [`text/unit_8306E8.cpp`](text/unit_8306E8.cpp) | the construction of a file's static objects, empty (C++) | `0x8306E8`, `0x8306F0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_F3040.c`](text/sub_F3040.c) | a routine with no tests | `0xF3040` | - | 92 | **byte-exact on the disc** |
| [`text/sub_F6D68.c`](text/sub_F6D68.c) | a setter with no tests | `0xF6D68` | - | 72 | **byte-exact on the disc** |
| [`text/sub_10A0C0.c`](text/sub_10A0C0.c) | a setter with no tests | `0x10A0C0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_1196F8.c`](text/sub_1196F8.c) | a setter with no tests | `0x1196F8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_135EA8.c`](text/sub_135EA8.c) | a setter with no tests | `0x135EA8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_149270.c`](text/sub_149270.c) | a setter with no tests | `0x149270` | - | 36 | **byte-exact on the disc** |
| [`text/sub_15B6B8.c`](text/sub_15B6B8.c) | a setter with no tests | `0x15B6B8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_167C68.c`](text/sub_167C68.c) | a setter with no tests | `0x167C68` | - | 36 | **byte-exact on the disc** |
| [`text/sub_219D50.c`](text/sub_219D50.c) | a routine with no tests | `0x219D50` | - | 152 | **byte-exact on the disc** |
| [`text/sub_2202D8.c`](text/sub_2202D8.c) | a routine with no tests | `0x2202D8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_220590.c`](text/sub_220590.c) | a routine with no tests | `0x220590` | - | 132 | **byte-exact on the disc** |
| [`text/sub_22D718.c`](text/sub_22D718.c) | a setter with no tests | `0x22D718` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6909E0.c`](text/sub_6909E0.c) | a setter with no tests | `0x6909E0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_8314B0.c`](text/sub_8314B0.c) | an accessor with no tests | `0x8314B0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_5FB10.c`](text/sub_5FB10.c) | a setter with no tests | `0x5FB10` | - | 36 | **byte-exact on the disc** |
| [`text/sub_150B38.c`](text/sub_150B38.c) | a routine with no tests | `0x150B38` | - | 140 | **byte-exact on the disc** |
| [`text/sub_150F98.c`](text/sub_150F98.c) | a setter with no tests | `0x150F98` | - | 52 | **byte-exact on the disc** |
| [`text/sub_1D1DD8.c`](text/sub_1D1DD8.c) | a setter with no tests | `0x1D1DD8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_23CFA8.c`](text/sub_23CFA8.c) | a routine with no tests | `0x23CFA8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_312250.c`](text/sub_312250.c) | a routine with no tests | `0x312250` | - | 124 | **byte-exact on the disc** |
| [`text/sub_3A4E38.c`](text/sub_3A4E38.c) | a routine with no tests | `0x3A4E38` | - | 148 | **byte-exact on the disc** |
| [`text/sub_42CDA0.c`](text/sub_42CDA0.c) | a setter with no tests | `0x42CDA0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_38698.c`](text/sub_38698.c) | a routine with one test | `0x38698` | - | 144 | **byte-exact on the disc** |
| [`text/sub_3BCD0.c`](text/sub_3BCD0.c) | a routine with two tests | `0x3BCD0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_2AF348.c`](text/sub_2AF348.c) | a routine with one test | `0x2AF348` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2CA0B8.c`](text/sub_2CA0B8.c) | a routine with one test | `0x2CA0B8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_644990.c`](text/sub_644990.c) | a routine with two tests | `0x644990` | - | 172 | **byte-exact on the disc** |
| [`text/sub_39D30.c`](text/sub_39D30.c) | a routine with one test | `0x39D30` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2B4918.c`](text/sub_2B4918.c) | a routine with one test | `0x2B4918` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2CA148.c`](text/sub_2CA148.c) | a routine with one test | `0x2CA148` | - | 144 | **byte-exact on the disc** |
| [`text/sub_5D3400.c`](text/sub_5D3400.c) | a routine with one test | `0x5D3400` | - | 200 | **byte-exact on the disc** |
| [`text/sub_635C60.c`](text/sub_635C60.c) | a routine with one test | `0x635C60` | - | 144 | **byte-exact on the disc** |
| [`text/sub_642680.c`](text/sub_642680.c) | a setter with two tests | `0x642680` | - | 80 | **byte-exact on the disc** |
| [`text/sub_668190.c`](text/sub_668190.c) | a routine with one test | `0x668190` | - | 116 | **byte-exact on the disc** |
| [`text/sub_23B2D8.c`](text/sub_23B2D8.c) | a routine with three tests | `0x23B2D8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2418F0.c`](text/sub_2418F0.c) | a routine with six tests | `0x2418F0` | - | 256 | **byte-exact on the disc** |
| [`text/sub_2B49A8.c`](text/sub_2B49A8.c) | a routine with one test | `0x2B49A8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2CB578.c`](text/sub_2CB578.c) | a routine with one test | `0x2CB578` | - | 144 | **byte-exact on the disc** |
| [`text/sub_635EF8.c`](text/sub_635EF8.c) | a routine with one test | `0x635EF8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2B4CE0.c`](text/sub_2B4CE0.c) | a routine with one test | `0x2B4CE0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_669160.c`](text/sub_669160.c) | a routine with one test | `0x669160` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2B62F0.c`](text/sub_2B62F0.c) | a routine with one test | `0x2B62F0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_66F998.c`](text/sub_66F998.c) | a routine with one test | `0x66F998` | - | 124 | **byte-exact on the disc** |
| [`text/sub_2BB950.c`](text/sub_2BB950.c) | a routine with one test | `0x2BB950` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2E71F0.c`](text/sub_2E71F0.c) | a routine with two tests | `0x2E71F0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_F1C00.c`](text/sub_F1C00.c) | a routine with three tests | `0xF1C00` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2A4760.c`](text/sub_2A4760.c) | a routine with one test | `0x2A4760` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2BBC90.c`](text/sub_2BBC90.c) | a routine with one test | `0x2BBC90` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2E8140.c`](text/sub_2E8140.c) | a routine with two tests | `0x2E8140` | - | 160 | **byte-exact on the disc** |
| [`text/sub_3020A8.c`](text/sub_3020A8.c) | a routine with one test | `0x3020A8` | - | 276 | **byte-exact on the disc** |
| [`text/sub_4BA670.c`](text/sub_4BA670.c) | a routine with two tests | `0x4BA670` | - | 112 | **byte-exact on the disc** |
| [`text/sub_125450.c`](text/sub_125450.c) | a routine with one test | `0x125450` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1F6F30.c`](text/sub_1F6F30.c) | a routine with two tests | `0x1F6F30` | - | 184 | **byte-exact on the disc** |
| [`text/sub_22FBB8.c`](text/sub_22FBB8.c) | a routine with one test | `0x22FBB8` | - | 132 | **byte-exact on the disc** |
| [`text/sub_375E98.c`](text/sub_375E98.c) | a routine with one test | `0x375E98` | - | 92 | **byte-exact on the disc** |
| [`text/sub_4666D0.c`](text/sub_4666D0.c) | an accessor with one test | `0x4666D0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_11E960.c`](text/sub_11E960.c) | a routine with one test | `0x11E960` | - | 100 | **byte-exact on the disc** |
| [`text/sub_2A47F0.c`](text/sub_2A47F0.c) | a routine with one test | `0x2A47F0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2C91C0.c`](text/sub_2C91C0.c) | a routine with one test | `0x2C91C0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_66E548.c`](text/sub_66E548.c) | a routine with one test | `0x66E548` | - | 172 | **byte-exact on the disc** |
| [`text/sub_696488.c`](text/sub_696488.c) | a setter with a loop and one test | `0x696488` | - | 96 | **byte-exact on the disc** |
| [`text/unit_3651F0.c`](text/unit_3651F0.c) | three functions of one source file | `0x3651F0`, `0x365240`, `0x366220` | - | 340 | **byte-exact on the disc** |
| [`text/unit_3C2BE0.c`](text/unit_3C2BE0.c) | three functions of one source file | `0x3C2BE0`, `0x3C2C08`, `0x3C2C18` | - | 56 | **byte-exact on the disc** |
| [`text/unit_43E510.c`](text/unit_43E510.c) | two functions of one source file | `0x43E510`, `0x43E538` | - | 40 | **byte-exact on the disc** |
| [`text/unit_444CB0.c`](text/unit_444CB0.c) | two functions of one source file | `0x444CB0`, `0x444CD8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_70475C.c`](text/sub_70475C.c) | a setter | `0x70475C` | - | 20 | **byte-exact on the disc** |
| [`text/sub_1ACF0.c`](text/sub_1ACF0.c) | a routine with no tests | `0x1ACF0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_94400.c`](text/sub_94400.c) | a wrapper | `0x94400` | - | 48 | **byte-exact on the disc** |
| [`text/sub_27AE38.c`](text/sub_27AE38.c) | a wrapper | `0x27AE38` | - | 52 | **byte-exact on the disc** |
| [`text/sub_48AB50.c`](text/sub_48AB50.c) | a wrapper | `0x48AB50` | - | 56 | **byte-exact on the disc** |
| [`text/sub_661AB8.c`](text/sub_661AB8.c) | a wrapper | `0x661AB8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_692F40.c`](text/sub_692F40.c) | a routine of five calls | `0x692F40` | - | 128 | **byte-exact on the disc** |
| [`text/sub_20DFC8.c`](text/sub_20DFC8.c) | a wrapper | `0x20DFC8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_231BE8.c`](text/sub_231BE8.c) | a wrapper | `0x231BE8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_27AE70.c`](text/sub_27AE70.c) | a wrapper | `0x27AE70` | - | 52 | **byte-exact on the disc** |
| [`text/sub_3A3750.c`](text/sub_3A3750.c) | a wrapper | `0x3A3750` | - | 84 | **byte-exact on the disc** |
| [`text/sub_6C81E8.c`](text/sub_6C81E8.c) | a routine of six calls | `0x6C81E8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_21FD28.c`](text/sub_21FD28.c) | a routine of two calls | `0x21FD28` | - | 84 | **byte-exact on the disc** |
| [`text/sub_274B88.c`](text/sub_274B88.c) | a routine of two calls | `0x274B88` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3A3F90.c`](text/sub_3A3F90.c) | a wrapper | `0x3A3F90` | - | 92 | **byte-exact on the disc** |
| [`text/sub_488878.c`](text/sub_488878.c) | a routine of six calls | `0x488878` | - | 176 | **byte-exact on the disc** |
| [`text/sub_144A20.c`](text/sub_144A20.c) | a setter | `0x144A20` | - | 88 | **byte-exact on the disc** |
| [`text/sub_31B3C8.c`](text/sub_31B3C8.c) | a wrapper | `0x31B3C8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3A3FF0.c`](text/sub_3A3FF0.c) | a wrapper | `0x3A3FF0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_4F42D0.c`](text/sub_4F42D0.c) | a wrapper | `0x4F42D0` | - | 60 | **byte-exact on the disc** |
| [`text/sub_144A78.c`](text/sub_144A78.c) | a setter | `0x144A78` | - | 88 | **byte-exact on the disc** |
| [`text/sub_31A488.c`](text/sub_31A488.c) | a wrapper | `0x31A488` | - | 72 | **byte-exact on the disc** |
| [`text/sub_31B410.c`](text/sub_31B410.c) | a wrapper | `0x31B410` | - | 72 | **byte-exact on the disc** |
| [`text/sub_3A4050.c`](text/sub_3A4050.c) | a wrapper | `0x3A4050` | - | 92 | **byte-exact on the disc** |
| [`text/sub_42D670.c`](text/sub_42D670.c) | a routine of two calls | `0x42D670` | - | 96 | **byte-exact on the disc** |
| [`text/sub_810508.c`](text/sub_810508.c) | a routine of five calls | `0x810508` | - | 116 | **byte-exact on the disc** |
| [`text/sub_144AD0.c`](text/sub_144AD0.c) | a setter | `0x144AD0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_31A4D0.c`](text/sub_31A4D0.c) | a wrapper | `0x31A4D0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_48AA00.c`](text/sub_48AA00.c) | a wrapper | `0x48AA00` | - | 56 | **byte-exact on the disc** |
| [`text/sub_8C2F8.c`](text/sub_8C2F8.c) | a routine with two tests | `0x8C2F8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CAD0.c`](text/sub_8CAD0.c) | a routine with two tests | `0x8CAD0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8D1D0.c`](text/sub_8D1D0.c) | a routine with two tests | `0x8D1D0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F198.c`](text/sub_8F198.c) | a routine with two tests | `0x8F198` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F898.c`](text/sub_8F898.c) | a routine with two tests | `0x8F898` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95400.c`](text/sub_95400.c) | a routine with one test | `0x95400` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95A00.c`](text/sub_95A00.c) | a routine with one test | `0x95A00` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96000.c`](text/sub_96000.c) | a routine with one test | `0x96000` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96600.c`](text/sub_96600.c) | a routine with one test | `0x96600` | - | 192 | **byte-exact on the disc** |
| [`text/sub_9A3A0.c`](text/sub_9A3A0.c) | a routine with two tests | `0x9A3A0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9A928.c`](text/sub_9A928.c) | a routine with two tests | `0x9A928` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9AB90.c`](text/sub_9AB90.c) | a routine with two tests | `0x9AB90` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B380.c`](text/sub_9B380.c) | a routine with two tests | `0x9B380` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BB70.c`](text/sub_9BB70.c) | a routine with two tests | `0x9BB70` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C360.c`](text/sub_9C360.c) | a routine with two tests | `0x9C360` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C8E8.c`](text/sub_9C8E8.c) | a routine with two tests | `0x9C8E8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9CD00.c`](text/sub_9CD00.c) | a routine with two tests | `0x9CD00` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D340.c`](text/sub_9D340.c) | a routine with two tests | `0x9D340` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DB30.c`](text/sub_9DB30.c) | a routine with two tests | `0x9DB30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E3F8.c`](text/sub_9E3F8.c) | a routine with two tests | `0x9E3F8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E7E0.c`](text/sub_9E7E0.c) | a routine with two tests | `0x9E7E0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9EB10.c`](text/sub_9EB10.c) | a routine with two tests | `0x9EB10` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F3D8.c`](text/sub_9F3D8.c) | a routine with two tests | `0x9F3D8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FCA0.c`](text/sub_9FCA0.c) | a routine with two tests | `0x9FCA0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A03B8.c`](text/sub_A03B8.c) | a routine with two tests | `0xA03B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0480.c`](text/sub_A0480.c) | a routine with two tests | `0xA0480` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A0AD0.c`](text/sub_A0AD0.c) | a routine with two tests | `0xA0AD0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A12C0.c`](text/sub_A12C0.c) | a routine with two tests | `0xA12C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1900.c`](text/sub_A1900.c) | a routine with two tests | `0xA1900` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2018.c`](text/sub_A2018.c) | a routine with two tests | `0xA2018` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A29B8.c`](text/sub_A29B8.c) | a routine with two tests | `0xA29B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2A80.c`](text/sub_A2A80.c) | a routine with two tests | `0xA2A80` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3358.c`](text/sub_A3358.c) | a routine with two tests | `0xA3358` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3CF8.c`](text/sub_A3CF8.c) | a routine with two tests | `0xA3CF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4270.c`](text/sub_A4270.c) | a routine with two tests | `0xA4270` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A44E8.c`](text/sub_A44E8.c) | a routine with two tests | `0xA44E8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4C00.c`](text/sub_A4C00.c) | a routine with two tests | `0xA4C00` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A53F0.c`](text/sub_A53F0.c) | a routine with two tests | `0xA53F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5BE0.c`](text/sub_A5BE0.c) | a routine with two tests | `0xA5BE0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6220.c`](text/sub_A6220.c) | a routine with two tests | `0xA6220` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6860.c`](text/sub_A6860.c) | a routine with two tests | `0xA6860` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6B90.c`](text/sub_A6B90.c) | a routine with two tests | `0xA6B90` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7050.c`](text/sub_A7050.c) | a routine with two tests | `0xA7050` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A7700.c`](text/sub_A7700.c) | a routine with two tests | `0xA7700` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A8330.c`](text/sub_A8330.c) | a routine with two tests | `0xA8330` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2F31D8.c`](text/sub_2F31D8.c) | a routine with one test | `0x2F31D8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_37B9B8.c`](text/sub_37B9B8.c) | a routine with one test | `0x37B9B8` | - | 160 | **byte-exact on the disc** |
| [`text/sub_43C338.c`](text/sub_43C338.c) | a routine with one test | `0x43C338` | - | 112 | **byte-exact on the disc** |
| [`text/sub_8C3D8.c`](text/sub_8C3D8.c) | a routine with two tests | `0x8C3D8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CBB0.c`](text/sub_8CBB0.c) | a routine with two tests | `0x8CBB0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8D2B0.c`](text/sub_8D2B0.c) | a routine with two tests | `0x8D2B0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F278.c`](text/sub_8F278.c) | a routine with two tests | `0x8F278` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F978.c`](text/sub_8F978.c) | a routine with two tests | `0x8F978` | - | 220 | **byte-exact on the disc** |
| [`text/sub_954C0.c`](text/sub_954C0.c) | a routine with one test | `0x954C0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95AC0.c`](text/sub_95AC0.c) | a routine with one test | `0x95AC0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_960C0.c`](text/sub_960C0.c) | a routine with one test | `0x960C0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_966C0.c`](text/sub_966C0.c) | a routine with one test | `0x966C0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_9A468.c`](text/sub_9A468.c) | a routine with two tests | `0x9A468` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9AC58.c`](text/sub_9AC58.c) | a routine with two tests | `0x9AC58` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9AD20.c`](text/sub_9AD20.c) | a routine with two tests | `0x9AD20` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9B448.c`](text/sub_9B448.c) | a routine with two tests | `0x9B448` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BC38.c`](text/sub_9BC38.c) | a routine with two tests | `0x9BC38` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C428.c`](text/sub_9C428.c) | a routine with two tests | `0x9C428` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C9C0.c`](text/sub_9C9C0.c) | a routine with two tests | `0x9C9C0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9CDC8.c`](text/sub_9CDC8.c) | a routine with two tests | `0x9CDC8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D5B8.c`](text/sub_9D5B8.c) | a routine with two tests | `0x9D5B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DBF8.c`](text/sub_9DBF8.c) | a routine with two tests | `0x9DBF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E4C0.c`](text/sub_9E4C0.c) | a routine with two tests | `0x9E4C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9EBD8.c`](text/sub_9EBD8.c) | a routine with two tests | `0x9EBD8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9ECA0.c`](text/sub_9ECA0.c) | a routine with two tests | `0x9ECA0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9F4A0.c`](text/sub_9F4A0.c) | a routine with two tests | `0x9F4A0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FD68.c`](text/sub_9FD68.c) | a routine with two tests | `0x9FD68` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0558.c`](text/sub_A0558.c) | a routine with two tests | `0xA0558` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0B98.c`](text/sub_A0B98.c) | a routine with two tests | `0xA0B98` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1110.c`](text/sub_A1110.c) | a routine with two tests | `0xA1110` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A1388.c`](text/sub_A1388.c) | a routine with two tests | `0xA1388` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A19C8.c`](text/sub_A19C8.c) | a routine with two tests | `0xA19C8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2290.c`](text/sub_A2290.c) | a routine with two tests | `0xA2290` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2B58.c`](text/sub_A2B58.c) | a routine with two tests | `0xA2B58` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A2C30.c`](text/sub_A2C30.c) | a routine with two tests | `0xA2C30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A35D0.c`](text/sub_A35D0.c) | a routine with two tests | `0xA35D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3DC0.c`](text/sub_A3DC0.c) | a routine with two tests | `0xA3DC0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4348.c`](text/sub_A4348.c) | a routine with two tests | `0xA4348` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A45B0.c`](text/sub_A45B0.c) | a routine with two tests | `0xA45B0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4CC8.c`](text/sub_A4CC8.c) | a routine with two tests | `0xA4CC8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A54B8.c`](text/sub_A54B8.c) | a routine with two tests | `0xA54B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5CA8.c`](text/sub_A5CA8.c) | a routine with two tests | `0xA5CA8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A62E8.c`](text/sub_A62E8.c) | a routine with two tests | `0xA62E8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6928.c`](text/sub_A6928.c) | a routine with two tests | `0xA6928` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A7118.c`](text/sub_A7118.c) | a routine with two tests | `0xA7118` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A77D8.c`](text/sub_A77D8.c) | a routine with two tests | `0xA77D8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7A60.c`](text/sub_A7A60.c) | a routine with two tests | `0xA7A60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A83F8.c`](text/sub_A83F8.c) | a routine with two tests | `0xA83F8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2CE5D0.c`](text/sub_2CE5D0.c) | a routine with one test | `0x2CE5D0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_305028.c`](text/sub_305028.c) | a routine with three tests | `0x305028` | - | 160 | **byte-exact on the disc** |
| [`text/sub_37BB38.c`](text/sub_37BB38.c) | a routine with one test | `0x37BB38` | - | 160 | **byte-exact on the disc** |
| [`text/sub_43E0C0.c`](text/sub_43E0C0.c) | a setter with one test | `0x43E0C0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_43F1D0.c`](text/sub_43F1D0.c) | a routine with one test | `0x43F1D0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_8C4B8.c`](text/sub_8C4B8.c) | a routine with two tests | `0x8C4B8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CC90.c`](text/sub_8CC90.c) | a routine with two tests | `0x8CC90` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8D390.c`](text/sub_8D390.c) | a routine with two tests | `0x8D390` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F358.c`](text/sub_8F358.c) | a routine with two tests | `0x8F358` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8FA58.c`](text/sub_8FA58.c) | a routine with two tests | `0x8FA58` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95580.c`](text/sub_95580.c) | a routine with one test | `0x95580` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95B80.c`](text/sub_95B80.c) | a routine with one test | `0x95B80` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96180.c`](text/sub_96180.c) | a routine with one test | `0x96180` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96780.c`](text/sub_96780.c) | a routine with one test | `0x96780` | - | 192 | **byte-exact on the disc** |
| [`text/sub_9A608.c`](text/sub_9A608.c) | a routine with two tests | `0x9A608` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9ADF8.c`](text/sub_9ADF8.c) | a routine with two tests | `0x9ADF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B118.c`](text/sub_9B118.c) | a routine with two tests | `0x9B118` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9B5E8.c`](text/sub_9B5E8.c) | a routine with two tests | `0x9B5E8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BDD8.c`](text/sub_9BDD8.c) | a routine with two tests | `0x9BDD8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C5C8.c`](text/sub_9C5C8.c) | a routine with two tests | `0x9C5C8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9CA98.c`](text/sub_9CA98.c) | a routine with two tests | `0x9CA98` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9CE90.c`](text/sub_9CE90.c) | a routine with two tests | `0x9CE90` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D680.c`](text/sub_9D680.c) | a routine with two tests | `0x9D680` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DCC0.c`](text/sub_9DCC0.c) | a routine with two tests | `0x9DCC0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E588.c`](text/sub_9E588.c) | a routine with two tests | `0x9E588` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9ED78.c`](text/sub_9ED78.c) | a routine with two tests | `0x9ED78` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9EE50.c`](text/sub_9EE50.c) | a routine with two tests | `0x9EE50` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F568.c`](text/sub_9F568.c) | a routine with two tests | `0x9F568` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FE30.c`](text/sub_9FE30.c) | a routine with two tests | `0x9FE30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0620.c`](text/sub_A0620.c) | a routine with two tests | `0xA0620` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0C60.c`](text/sub_A0C60.c) | a routine with two tests | `0xA0C60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A11E8.c`](text/sub_A11E8.c) | a routine with two tests | `0xA11E8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A1450.c`](text/sub_A1450.c) | a routine with two tests | `0xA1450` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1A90.c`](text/sub_A1A90.c) | a routine with two tests | `0xA1A90` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2358.c`](text/sub_A2358.c) | a routine with two tests | `0xA2358` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2CF8.c`](text/sub_A2CF8.c) | a routine with two tests | `0xA2CF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2DC0.c`](text/sub_A2DC0.c) | a routine with two tests | `0xA2DC0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3698.c`](text/sub_A3698.c) | a routine with two tests | `0xA3698` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3E88.c`](text/sub_A3E88.c) | a routine with two tests | `0xA3E88` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4678.c`](text/sub_A4678.c) | a routine with two tests | `0xA4678` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4B28.c`](text/sub_A4B28.c) | a routine with two tests | `0xA4B28` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A4D90.c`](text/sub_A4D90.c) | a routine with two tests | `0xA4D90` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5580.c`](text/sub_A5580.c) | a routine with two tests | `0xA5580` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5D70.c`](text/sub_A5D70.c) | a routine with two tests | `0xA5D70` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A63B0.c`](text/sub_A63B0.c) | a routine with two tests | `0xA63B0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A69F0.c`](text/sub_A69F0.c) | a routine with two tests | `0xA69F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A71F0.c`](text/sub_A71F0.c) | a routine with two tests | `0xA71F0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A78B0.c`](text/sub_A78B0.c) | a routine with two tests | `0xA78B0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7C00.c`](text/sub_A7C00.c) | a routine with two tests | `0xA7C00` | - | 204 | **byte-exact on the disc** |
| [`text/sub_A7DA8.c`](text/sub_A7DA8.c) | a routine with two tests | `0xA7DA8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A84C0.c`](text/sub_A84C0.c) | a routine with two tests | `0xA84C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_1E1E58.c`](text/sub_1E1E58.c) | a routine with two tests | `0x1E1E58` | - | 120 | **byte-exact on the disc** |
| [`text/sub_232158.c`](text/sub_232158.c) | a routine with one test | `0x232158` | - | 100 | **byte-exact on the disc** |
| [`text/sub_278D48.c`](text/sub_278D48.c) | a routine with one test | `0x278D48` | - | 104 | **byte-exact on the disc** |
| [`text/sub_3CA0C8.c`](text/sub_3CA0C8.c) | a routine with one test | `0x3CA0C8` | - | 192 | **byte-exact on the disc** |
| [`text/sub_5C3D18.c`](text/sub_5C3D18.c) | a routine with one test | `0x5C3D18` | - | 72 | **byte-exact on the disc** |
| [`text/sub_449C8.c`](text/sub_449C8.c) | a routine with two tests | `0x449C8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_8C670.c`](text/sub_8C670.c) | a routine with two tests | `0x8C670` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CD70.c`](text/sub_8CD70.c) | a routine with two tests | `0x8CD70` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8ED38.c`](text/sub_8ED38.c) | a routine with two tests | `0x8ED38` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F438.c`](text/sub_8F438.c) | a routine with two tests | `0x8F438` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8FB38.c`](text/sub_8FB38.c) | a routine with two tests | `0x8FB38` | - | 220 | **byte-exact on the disc** |
| [`text/sub_94200.c`](text/sub_94200.c) | a routine with two tests | `0x94200` | - | 216 | **byte-exact on the disc** |
| [`text/sub_95640.c`](text/sub_95640.c) | a routine with one test | `0x95640` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95C40.c`](text/sub_95C40.c) | a routine with one test | `0x95C40` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96240.c`](text/sub_96240.c) | a routine with one test | `0x96240` | - | 192 | **byte-exact on the disc** |
| [`text/sub_9A6D0.c`](text/sub_9A6D0.c) | a routine with two tests | `0x9A6D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9AEC0.c`](text/sub_9AEC0.c) | a routine with two tests | `0x9AEC0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B510.c`](text/sub_9B510.c) | a routine with two tests | `0x9B510` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9B6B0.c`](text/sub_9B6B0.c) | a routine with two tests | `0x9B6B0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BEA0.c`](text/sub_9BEA0.c) | a routine with two tests | `0x9BEA0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C690.c`](text/sub_9C690.c) | a routine with two tests | `0x9C690` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9CF58.c`](text/sub_9CF58.c) | a routine with two tests | `0x9CF58` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D408.c`](text/sub_9D408.c) | a routine with two tests | `0x9D408` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9D748.c`](text/sub_9D748.c) | a routine with two tests | `0x9D748` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DD88.c`](text/sub_9DD88.c) | a routine with two tests | `0x9DD88` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E650.c`](text/sub_9E650.c) | a routine with two tests | `0x9E650` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9EF18.c`](text/sub_9EF18.c) | a routine with two tests | `0x9EF18` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F170.c`](text/sub_9F170.c) | a routine with two tests | `0x9F170` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9F708.c`](text/sub_9F708.c) | a routine with two tests | `0x9F708` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FEF8.c`](text/sub_9FEF8.c) | a routine with two tests | `0x9FEF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A06E8.c`](text/sub_A06E8.c) | a routine with two tests | `0xA06E8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0D28.c`](text/sub_A0D28.c) | a routine with two tests | `0xA0D28` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1518.c`](text/sub_A1518.c) | a routine with two tests | `0xA1518` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1B58.c`](text/sub_A1B58.c) | a routine with two tests | `0xA1B58` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1E78.c`](text/sub_A1E78.c) | a routine with two tests | `0xA1E78` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A24F8.c`](text/sub_A24F8.c) | a routine with two tests | `0xA24F8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2E98.c`](text/sub_A2E98.c) | a routine with two tests | `0xA2E98` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3028.c`](text/sub_A3028.c) | a routine with two tests | `0xA3028` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3838.c`](text/sub_A3838.c) | a routine with two tests | `0xA3838` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3F50.c`](text/sub_A3F50.c) | a routine with two tests | `0xA3F50` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4740.c`](text/sub_A4740.c) | a routine with two tests | `0xA4740` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4E58.c`](text/sub_A4E58.c) | a routine with two tests | `0xA4E58` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4FE8.c`](text/sub_A4FE8.c) | a routine with two tests | `0xA4FE8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A57F8.c`](text/sub_A57F8.c) | a routine with two tests | `0xA57F8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5E38.c`](text/sub_A5E38.c) | a routine with two tests | `0xA5E38` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6478.c`](text/sub_A6478.c) | a routine with two tests | `0xA6478` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6C68.c`](text/sub_A6C68.c) | a routine with two tests | `0xA6C68` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A72C8.c`](text/sub_A72C8.c) | a routine with two tests | `0xA72C8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7988.c`](text/sub_A7988.c) | a routine with two tests | `0xA7988` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7E70.c`](text/sub_A7E70.c) | a routine with two tests | `0xA7E70` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A8588.c`](text/sub_A8588.c) | a routine with two tests | `0xA8588` | - | 200 | **byte-exact on the disc** |
| [`text/sub_540820.c`](text/sub_540820.c) | a setter with one test | `0x540820` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5C3D60.c`](text/sub_5C3D60.c) | a routine with one test | `0x5C3D60` | - | 72 | **byte-exact on the disc** |
| [`text/sub_8C598.c`](text/sub_8C598.c) | a routine with two tests | `0x8C598` | - | 212 | **byte-exact on the disc** |
| [`text/sub_8C750.c`](text/sub_8C750.c) | a routine with two tests | `0x8C750` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CE50.c`](text/sub_8CE50.c) | a routine with two tests | `0x8CE50` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8EE18.c`](text/sub_8EE18.c) | a routine with two tests | `0x8EE18` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F518.c`](text/sub_8F518.c) | a routine with two tests | `0x8F518` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95700.c`](text/sub_95700.c) | a routine with one test | `0x95700` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95D00.c`](text/sub_95D00.c) | a routine with one test | `0x95D00` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96300.c`](text/sub_96300.c) | a routine with one test | `0x96300` | - | 192 | **byte-exact on the disc** |
| [`text/sub_99D30.c`](text/sub_99D30.c) | a routine with two tests | `0x99D30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9A798.c`](text/sub_9A798.c) | a routine with two tests | `0x9A798` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9AF88.c`](text/sub_9AF88.c) | a routine with two tests | `0x9AF88` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B778.c`](text/sub_9B778.c) | a routine with two tests | `0x9B778` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B908.c`](text/sub_9B908.c) | a routine with two tests | `0x9B908` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9BF68.c`](text/sub_9BF68.c) | a routine with two tests | `0x9BF68` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C758.c`](text/sub_9C758.c) | a routine with two tests | `0x9C758` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D020.c`](text/sub_9D020.c) | a routine with two tests | `0x9D020` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D4E0.c`](text/sub_9D4E0.c) | a routine with two tests | `0x9D4E0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9D810.c`](text/sub_9D810.c) | a routine with two tests | `0x9D810` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E000.c`](text/sub_9E000.c) | a routine with two tests | `0x9E000` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E718.c`](text/sub_9E718.c) | a routine with two tests | `0x9E718` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9EFE0.c`](text/sub_9EFE0.c) | a routine with two tests | `0x9EFE0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F630.c`](text/sub_9F630.c) | a routine with two tests | `0x9F630` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9F7D0.c`](text/sub_9F7D0.c) | a routine with two tests | `0x9F7D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0098.c`](text/sub_A0098.c) | a routine with two tests | `0xA0098` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A07B0.c`](text/sub_A07B0.c) | a routine with two tests | `0xA07B0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0DF0.c`](text/sub_A0DF0.c) | a routine with two tests | `0xA0DF0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A15E0.c`](text/sub_A15E0.c) | a routine with two tests | `0xA15E0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1C20.c`](text/sub_A1C20.c) | a routine with two tests | `0xA1C20` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A20E0.c`](text/sub_A20E0.c) | a routine with two tests | `0xA20E0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A25C0.c`](text/sub_A25C0.c) | a routine with two tests | `0xA25C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2F60.c`](text/sub_A2F60.c) | a routine with two tests | `0xA2F60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3420.c`](text/sub_A3420.c) | a routine with two tests | `0xA3420` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3900.c`](text/sub_A3900.c) | a routine with two tests | `0xA3900` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4018.c`](text/sub_A4018.c) | a routine with two tests | `0xA4018` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4808.c`](text/sub_A4808.c) | a routine with two tests | `0xA4808` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4F20.c`](text/sub_A4F20.c) | a routine with two tests | `0xA4F20` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A50C0.c`](text/sub_A50C0.c) | a routine with two tests | `0xA50C0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A58C0.c`](text/sub_A58C0.c) | a routine with two tests | `0xA58C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5F00.c`](text/sub_A5F00.c) | a routine with two tests | `0xA5F00` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6540.c`](text/sub_A6540.c) | a routine with two tests | `0xA6540` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6D30.c`](text/sub_A6D30.c) | a routine with two tests | `0xA6D30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A73A0.c`](text/sub_A73A0.c) | a routine with two tests | `0xA73A0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7B28.c`](text/sub_A7B28.c) | a routine with two tests | `0xA7B28` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A8010.c`](text/sub_A8010.c) | a routine with two tests | `0xA8010` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A8650.c`](text/sub_A8650.c) | a routine with two tests | `0xA8650` | - | 200 | **byte-exact on the disc** |
| [`text/sub_B63F0.c`](text/sub_B63F0.c) | a routine with two tests | `0xB63F0` | - | 216 | **byte-exact on the disc** |
| [`text/sub_D5460.c`](text/sub_D5460.c) | a routine with one test | `0xD5460` | - | 140 | **byte-exact on the disc** |
| [`text/sub_2096D0.c`](text/sub_2096D0.c) | a routine with one test | `0x2096D0` | - | 136 | **byte-exact on the disc** |
| [`text/sub_238E40.c`](text/sub_238E40.c) | a routine with one test | `0x238E40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2A4A60.c`](text/sub_2A4A60.c) | a routine with two tests | `0x2A4A60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_8C830.c`](text/sub_8C830.c) | a routine with two tests | `0x8C830` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8CF30.c`](text/sub_8CF30.c) | a routine with two tests | `0x8CF30` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8EEF8.c`](text/sub_8EEF8.c) | a routine with two tests | `0x8EEF8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F5F8.c`](text/sub_8F5F8.c) | a routine with two tests | `0x8F5F8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95350.c`](text/sub_95350.c) | a routine with one test | `0x95350` | - | 176 | **byte-exact on the disc** |
| [`text/sub_957C0.c`](text/sub_957C0.c) | a routine with one test | `0x957C0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95DC0.c`](text/sub_95DC0.c) | a routine with one test | `0x95DC0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_963C0.c`](text/sub_963C0.c) | a routine with one test | `0x963C0` | - | 192 | **byte-exact on the disc** |
| [`text/sub_99DF8.c`](text/sub_99DF8.c) | a routine with two tests | `0x99DF8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9A148.c`](text/sub_9A148.c) | a routine with two tests | `0x9A148` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9A860.c`](text/sub_9A860.c) | a routine with two tests | `0x9A860` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B050.c`](text/sub_9B050.c) | a routine with two tests | `0x9B050` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B840.c`](text/sub_9B840.c) | a routine with two tests | `0x9B840` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BD00.c`](text/sub_9BD00.c) | a routine with two tests | `0x9BD00` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9C030.c`](text/sub_9C030.c) | a routine with two tests | `0x9C030` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C820.c`](text/sub_9C820.c) | a routine with two tests | `0x9C820` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D0E8.c`](text/sub_9D0E8.c) | a routine with two tests | `0x9D0E8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D8D8.c`](text/sub_9D8D8.c) | a routine with two tests | `0x9D8D8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DE50.c`](text/sub_9DE50.c) | a routine with two tests | `0x9DE50` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9E0C8.c`](text/sub_9E0C8.c) | a routine with two tests | `0x9E0C8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E8B8.c`](text/sub_9E8B8.c) | a routine with two tests | `0x9E8B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F0A8.c`](text/sub_9F0A8.c) | a routine with two tests | `0x9F0A8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F898.c`](text/sub_9F898.c) | a routine with two tests | `0x9F898` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FAF0.c`](text/sub_9FAF0.c) | a routine with two tests | `0x9FAF0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A0160.c`](text/sub_A0160.c) | a routine with two tests | `0xA0160` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0878.c`](text/sub_A0878.c) | a routine with two tests | `0xA0878` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0EB8.c`](text/sub_A0EB8.c) | a routine with two tests | `0xA0EB8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A16A8.c`](text/sub_A16A8.c) | a routine with two tests | `0xA16A8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1CE8.c`](text/sub_A1CE8.c) | a routine with two tests | `0xA1CE8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A21B8.c`](text/sub_A21B8.c) | a routine with two tests | `0xA21B8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A2760.c`](text/sub_A2760.c) | a routine with two tests | `0xA2760` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3100.c`](text/sub_A3100.c) | a routine with two tests | `0xA3100` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A34F8.c`](text/sub_A34F8.c) | a routine with two tests | `0xA34F8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3AA0.c`](text/sub_A3AA0.c) | a routine with two tests | `0xA3AA0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A40E0.c`](text/sub_A40E0.c) | a routine with two tests | `0xA40E0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A48D0.c`](text/sub_A48D0.c) | a routine with two tests | `0xA48D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5198.c`](text/sub_A5198.c) | a routine with two tests | `0xA5198` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5648.c`](text/sub_A5648.c) | a routine with two tests | `0xA5648` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A5988.c`](text/sub_A5988.c) | a routine with two tests | `0xA5988` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5FC8.c`](text/sub_A5FC8.c) | a routine with two tests | `0xA5FC8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6608.c`](text/sub_A6608.c) | a routine with two tests | `0xA6608` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6DF8.c`](text/sub_A6DF8.c) | a routine with two tests | `0xA6DF8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A7478.c`](text/sub_A7478.c) | a routine with two tests | `0xA7478` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7CD0.c`](text/sub_A7CD0.c) | a routine with two tests | `0xA7CD0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A80D8.c`](text/sub_A80D8.c) | a routine with two tests | `0xA80D8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A8718.c`](text/sub_A8718.c) | a routine with two tests | `0xA8718` | - | 200 | **byte-exact on the disc** |
| [`text/sub_B64C8.c`](text/sub_B64C8.c) | a routine with two tests | `0xB64C8` | - | 216 | **byte-exact on the disc** |
| [`text/sub_11F618.c`](text/sub_11F618.c) | a routine with one test | `0x11F618` | - | 176 | **byte-exact on the disc** |
| [`text/sub_1F1CC0.c`](text/sub_1F1CC0.c) | a routine with one test | `0x1F1CC0` | - | 148 | **byte-exact on the disc** |
| [`text/sub_2A4B28.c`](text/sub_2A4B28.c) | a routine with two tests | `0x2A4B28` | - | 200 | **byte-exact on the disc** |
| [`text/sub_5C3DA8.c`](text/sub_5C3DA8.c) | a routine with one test | `0x5C3DA8` | - | 80 | **byte-exact on the disc** |
| [`text/sub_8C910.c`](text/sub_8C910.c) | a routine with two tests | `0x8C910` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8D010.c`](text/sub_8D010.c) | a routine with two tests | `0x8D010` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8EFD8.c`](text/sub_8EFD8.c) | a routine with two tests | `0x8EFD8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F6D8.c`](text/sub_8F6D8.c) | a routine with two tests | `0x8F6D8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95880.c`](text/sub_95880.c) | a routine with one test | `0x95880` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95E80.c`](text/sub_95E80.c) | a routine with one test | `0x95E80` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96480.c`](text/sub_96480.c) | a routine with one test | `0x96480` | - | 192 | **byte-exact on the disc** |
| [`text/sub_99A70.c`](text/sub_99A70.c) | a routine with one test | `0x99A70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99ED0.c`](text/sub_99ED0.c) | a routine with two tests | `0x99ED0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_99FA0.c`](text/sub_99FA0.c) | a routine with two tests | `0x99FA0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9A210.c`](text/sub_9A210.c) | a routine with two tests | `0x9A210` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9AA00.c`](text/sub_9AA00.c) | a routine with two tests | `0x9AA00` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B1F0.c`](text/sub_9B1F0.c) | a routine with two tests | `0x9B1F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B9E0.c`](text/sub_9B9E0.c) | a routine with two tests | `0x9B9E0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C0F8.c`](text/sub_9C0F8.c) | a routine with two tests | `0x9C0F8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9C1D0.c`](text/sub_9C1D0.c) | a routine with two tests | `0x9C1D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9CB70.c`](text/sub_9CB70.c) | a routine with two tests | `0x9CB70` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D1B0.c`](text/sub_9D1B0.c) | a routine with two tests | `0x9D1B0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D9A0.c`](text/sub_9D9A0.c) | a routine with two tests | `0x9D9A0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DF28.c`](text/sub_9DF28.c) | a routine with two tests | `0x9DF28` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9E190.c`](text/sub_9E190.c) | a routine with two tests | `0x9E190` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E980.c`](text/sub_9E980.c) | a routine with two tests | `0x9E980` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F248.c`](text/sub_9F248.c) | a routine with two tests | `0x9F248` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F960.c`](text/sub_9F960.c) | a routine with two tests | `0x9F960` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FBC8.c`](text/sub_9FBC8.c) | a routine with two tests | `0x9FBC8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A0228.c`](text/sub_A0228.c) | a routine with two tests | `0xA0228` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0940.c`](text/sub_A0940.c) | a routine with two tests | `0xA0940` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0F80.c`](text/sub_A0F80.c) | a routine with two tests | `0xA0F80` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1770.c`](text/sub_A1770.c) | a routine with two tests | `0xA1770` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1DB0.c`](text/sub_A1DB0.c) | a routine with two tests | `0xA1DB0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2420.c`](text/sub_A2420.c) | a routine with two tests | `0xA2420` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A2828.c`](text/sub_A2828.c) | a routine with two tests | `0xA2828` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A31C8.c`](text/sub_A31C8.c) | a routine with two tests | `0xA31C8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3760.c`](text/sub_A3760.c) | a routine with two tests | `0xA3760` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3B68.c`](text/sub_A3B68.c) | a routine with two tests | `0xA3B68` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A41A8.c`](text/sub_A41A8.c) | a routine with two tests | `0xA41A8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4998.c`](text/sub_A4998.c) | a routine with two tests | `0xA4998` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5260.c`](text/sub_A5260.c) | a routine with two tests | `0xA5260` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5720.c`](text/sub_A5720.c) | a routine with two tests | `0xA5720` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A5A50.c`](text/sub_A5A50.c) | a routine with two tests | `0xA5A50` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6090.c`](text/sub_A6090.c) | a routine with two tests | `0xA6090` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A66D0.c`](text/sub_A66D0.c) | a routine with two tests | `0xA66D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6EC0.c`](text/sub_A6EC0.c) | a routine with two tests | `0xA6EC0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A7550.c`](text/sub_A7550.c) | a routine with two tests | `0xA7550` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A7F38.c`](text/sub_A7F38.c) | a routine with two tests | `0xA7F38` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A81A0.c`](text/sub_A81A0.c) | a routine with two tests | `0xA81A0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_B6678.c`](text/sub_B6678.c) | a routine with two tests | `0xB6678` | - | 216 | **byte-exact on the disc** |
| [`text/sub_22C648.c`](text/sub_22C648.c) | a routine with two tests | `0x22C648` | - | 264 | **byte-exact on the disc** |
| [`text/sub_2A4BF0.c`](text/sub_2A4BF0.c) | a routine with two tests | `0x2A4BF0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_693650.c`](text/sub_693650.c) | a routine with one test | `0x693650` | - | 80 | **byte-exact on the disc** |
| [`text/sub_26B50.c`](text/sub_26B50.c) | a routine with one test | `0x26B50` | - | 92 | **byte-exact on the disc** |
| [`text/sub_8C048.c`](text/sub_8C048.c) | a routine with one test | `0x8C048` | - | 156 | **byte-exact on the disc** |
| [`text/sub_8C9F0.c`](text/sub_8C9F0.c) | a routine with two tests | `0x8C9F0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8D0F0.c`](text/sub_8D0F0.c) | a routine with two tests | `0x8D0F0` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F0B8.c`](text/sub_8F0B8.c) | a routine with two tests | `0x8F0B8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_8F7B8.c`](text/sub_8F7B8.c) | a routine with two tests | `0x8F7B8` | - | 220 | **byte-exact on the disc** |
| [`text/sub_95940.c`](text/sub_95940.c) | a routine with one test | `0x95940` | - | 192 | **byte-exact on the disc** |
| [`text/sub_95F40.c`](text/sub_95F40.c) | a routine with one test | `0x95F40` | - | 192 | **byte-exact on the disc** |
| [`text/sub_96540.c`](text/sub_96540.c) | a routine with one test | `0x96540` | - | 192 | **byte-exact on the disc** |
| [`text/sub_9A078.c`](text/sub_9A078.c) | a routine with two tests | `0x9A078` | - | 208 | **byte-exact on the disc** |
| [`text/sub_9A2D8.c`](text/sub_9A2D8.c) | a routine with two tests | `0x9A2D8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9A530.c`](text/sub_9A530.c) | a routine with two tests | `0x9A530` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9AAC8.c`](text/sub_9AAC8.c) | a routine with two tests | `0x9AAC8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9B2B8.c`](text/sub_9B2B8.c) | a routine with two tests | `0x9B2B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9BAA8.c`](text/sub_9BAA8.c) | a routine with two tests | `0x9BAA8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C298.c`](text/sub_9C298.c) | a routine with two tests | `0x9C298` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9C4F0.c`](text/sub_9C4F0.c) | a routine with two tests | `0x9C4F0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9CC38.c`](text/sub_9CC38.c) | a routine with two tests | `0x9CC38` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9D278.c`](text/sub_9D278.c) | a routine with two tests | `0x9D278` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9DA68.c`](text/sub_9DA68.c) | a routine with two tests | `0x9DA68` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E258.c`](text/sub_9E258.c) | a routine with two tests | `0x9E258` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9E320.c`](text/sub_9E320.c) | a routine with two tests | `0x9E320` | - | 212 | **byte-exact on the disc** |
| [`text/sub_9EA48.c`](text/sub_9EA48.c) | a routine with two tests | `0x9EA48` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9F310.c`](text/sub_9F310.c) | a routine with two tests | `0x9F310` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FA28.c`](text/sub_9FA28.c) | a routine with two tests | `0x9FA28` | - | 200 | **byte-exact on the disc** |
| [`text/sub_9FFC0.c`](text/sub_9FFC0.c) | a routine with two tests | `0x9FFC0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A02F0.c`](text/sub_A02F0.c) | a routine with two tests | `0xA02F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A0A08.c`](text/sub_A0A08.c) | a routine with two tests | `0xA0A08` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1048.c`](text/sub_A1048.c) | a routine with two tests | `0xA1048` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1838.c`](text/sub_A1838.c) | a routine with two tests | `0xA1838` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A1F50.c`](text/sub_A1F50.c) | a routine with two tests | `0xA1F50` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A2688.c`](text/sub_A2688.c) | a routine with two tests | `0xA2688` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A28F0.c`](text/sub_A28F0.c) | a routine with two tests | `0xA28F0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A3290.c`](text/sub_A3290.c) | a routine with two tests | `0xA3290` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A39C8.c`](text/sub_A39C8.c) | a routine with two tests | `0xA39C8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A3C30.c`](text/sub_A3C30.c) | a routine with two tests | `0xA3C30` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4420.c`](text/sub_A4420.c) | a routine with two tests | `0xA4420` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A4A60.c`](text/sub_A4A60.c) | a routine with two tests | `0xA4A60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5328.c`](text/sub_A5328.c) | a routine with two tests | `0xA5328` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A5B18.c`](text/sub_A5B18.c) | a routine with two tests | `0xA5B18` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6158.c`](text/sub_A6158.c) | a routine with two tests | `0xA6158` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6798.c`](text/sub_A6798.c) | a routine with two tests | `0xA6798` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A6AB8.c`](text/sub_A6AB8.c) | a routine with two tests | `0xA6AB8` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A6F88.c`](text/sub_A6F88.c) | a routine with two tests | `0xA6F88` | - | 200 | **byte-exact on the disc** |
| [`text/sub_A7628.c`](text/sub_A7628.c) | a routine with two tests | `0xA7628` | - | 212 | **byte-exact on the disc** |
| [`text/sub_A8268.c`](text/sub_A8268.c) | a routine with two tests | `0xA8268` | - | 200 | **byte-exact on the disc** |
| [`text/sub_B65A0.c`](text/sub_B65A0.c) | a routine with two tests | `0xB65A0` | - | 212 | **byte-exact on the disc** |
| [`text/sub_1D95C0.c`](text/sub_1D95C0.c) | a routine with one test | `0x1D95C0` | - | 128 | **byte-exact on the disc** |
| [`text/sub_2EE150.c`](text/sub_2EE150.c) | a routine with one test | `0x2EE150` | - | 112 | **byte-exact on the disc** |
| [`text/sub_369448.c`](text/sub_369448.c) | a routine with two tests | `0x369448` | - | 120 | **byte-exact on the disc** |
| [`text/sub_483AA0.c`](text/sub_483AA0.c) | a routine with one test | `0x483AA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_334F50.c`](text/sub_334F50.c) | a setter with a loop | `0x334F50` | - | 56 | **byte-exact on the disc** |
| [`text/sub_225A88.c`](text/sub_225A88.c) | a routine with one test | `0x225A88` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2F2DF0.c`](text/sub_2F2DF0.c) | a routine with one test | `0x2F2DF0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_53A670.c`](text/sub_53A670.c) | a setter with one test | `0x53A670` | - | 128 | **byte-exact on the disc** |
| [`text/sub_DFB78.c`](text/sub_DFB78.c) | a routine with one test | `0xDFB78` | - | 108 | **byte-exact on the disc** |
| [`text/sub_5C45E0.c`](text/sub_5C45E0.c) | a routine with one test | `0x5C45E0` | - | 124 | **byte-exact on the disc** |
| [`text/sub_68E38.c`](text/sub_68E38.c) | a setter with one test | `0x68E38` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5F6CD8.c`](text/sub_5F6CD8.c) | a setter with a loop | `0x5F6CD8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_431E00.c`](text/sub_431E00.c) | a routine with one test | `0x431E00` | - | 108 | **byte-exact on the disc** |
| [`text/sub_62E800.c`](text/sub_62E800.c) | a routine with one test | `0x62E800` | - | 216 | **byte-exact on the disc** |
| [`text/sub_46A980.c`](text/sub_46A980.c) | a routine with one test | `0x46A980` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5A13F0.c`](text/sub_5A13F0.c) | a setter with one test | `0x5A13F0` | - | 84 | **byte-exact on the disc** |
| [`text/sub_5A1810.c`](text/sub_5A1810.c) | a setter with one test | `0x5A1810` | - | 100 | **byte-exact on the disc** |
| [`text/sub_826380.c`](text/sub_826380.c) | a routine with two tests | `0x826380` | - | 96 | **byte-exact on the disc** |
| [`text/sub_22DCD0.c`](text/sub_22DCD0.c) | a routine with one test | `0x22DCD0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_379B0.c`](text/sub_379B0.c) | a routine of 85 calls | `0x379B0` | - | 1936 | **byte-exact on the disc** |
| [`text/sub_3A290.c`](text/sub_3A290.c) | a routine of five calls | `0x3A290` | - | 120 | **byte-exact on the disc** |
| [`text/sub_1E18D0.c`](text/sub_1E18D0.c) | a routine of two calls | `0x1E18D0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_39BC88.c`](text/sub_39BC88.c) | a routine of 60 calls | `0x39BC88` | - | 1220 | **byte-exact on the disc** |
| [`text/sub_48A9C8.c`](text/sub_48A9C8.c) | a wrapper | `0x48A9C8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_222EE8.c`](text/sub_222EE8.c) | a routine of two calls | `0x222EE8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_63CD78.c`](text/sub_63CD78.c) | a routine with one test | `0x63CD78` | - | 104 | **byte-exact on the disc** |
| [`text/sub_13DED8.c`](text/sub_13DED8.c) | a routine with one test | `0x13DED8` | - | 92 | **byte-exact on the disc** |
| [`text/sub_14868.c`](text/sub_14868.c) | an accessor with two tests | `0x14868` | - | 40 | **byte-exact on the disc** |
| [`text/sub_24BB8.c`](text/sub_24BB8.c) | an accessor with one test | `0x24BB8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_24C10.c`](text/sub_24C10.c) | an accessor with three tests | `0x24C10` | - | 56 | **byte-exact on the disc** |
| [`text/unit_121918.c`](text/unit_121918.c) | two functions of one source file | `0x121918`, `0x121CC8` | - | 188 | **byte-exact on the disc** |
| [`text/unit_126CD8.c`](text/unit_126CD8.c) | the construction of a file's static objects | `0x126CD8`, `0x126D18` | - | 76 | **byte-exact on the disc** |
| [`text/unit_1272B0.c`](text/unit_1272B0.c) | the construction of a file's static objects | `0x1272B0`, `0x1272F0` | - | 76 | **byte-exact on the disc** |
| [`text/unit_127580.c`](text/unit_127580.c) | the construction of a file's static objects | `0x127580`, `0x1275C0` | - | 76 | **byte-exact on the disc** |
| [`text/unit_128080.c`](text/unit_128080.c) | the construction of a file's static objects | `0x128080`, `0x1280C0` | - | 76 | **byte-exact on the disc** |
| [`text/unit_445140.c`](text/unit_445140.c) | the construction of a file's static objects | `0x445140`, `0x445178` | - | 72 | **byte-exact on the disc** |
| [`text/unit_447D70.c`](text/unit_447D70.c) | the construction of a file's static objects | `0x447D70`, `0x447DA8` | - | 68 | **byte-exact on the disc** |
| [`text/unit_4A95D8.c`](text/unit_4A95D8.c) | the construction of a file's static objects | `0x4A95D8`, `0x4A9610` | - | 72 | **byte-exact on the disc** |
| [`text/unit_4BA630.c`](text/unit_4BA630.c) | the construction of a file's static objects | `0x4BA630`, `0x4BA660` | - | 64 | **byte-exact on the disc** |
| [`text/unit_4EE898.c`](text/unit_4EE898.c) | the construction of a file's static objects | `0x4EE898`, `0x4EE8E0` | - | 84 | **byte-exact on the disc** |
| [`text/unit_596FE0.c`](text/unit_596FE0.c) | the construction of a file's static objects | `0x596FE0`, `0x597028` | - | 84 | **byte-exact on the disc** |
| [`text/unit_5A7A68.c`](text/unit_5A7A68.c) | the construction of a file's static objects | `0x5A7A68`, `0x5A7AC0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_5BE2C8.c`](text/unit_5BE2C8.c) | the construction of a file's static objects | `0x5BE2C8`, `0x5BE2F8` | - | 60 | **byte-exact on the disc** |
| [`text/unit_65E978.c`](text/unit_65E978.c) | three functions of one source file | `0x65E978`, `0x65E9A8`, `0x65E9B8` | - | 76 | **byte-exact on the disc** |
| [`text/unit_660C40.c`](text/unit_660C40.c) | the construction of a file's static objects | `0x660C40`, `0x660C78` | - | 68 | **byte-exact on the disc** |
| [`text/unit_7B430.c`](text/unit_7B430.c) | the construction of a file's static objects | `0x7B430`, `0x7B478` | - | 84 | **byte-exact on the disc** |
| [`text/unit_17AD10.c`](text/unit_17AD10.c) | three functions of one source file | `0x17AD10`, `0x17AD60`, `0x17ADB0` | - | 184 | **byte-exact on the disc** |
| [`text/unit_34DB88.c`](text/unit_34DB88.c) | the construction of a file's static objects | `0x34DB88`, `0x34DBC0` | - | 72 | **byte-exact on the disc** |
| [`text/unit_5BB980.c`](text/unit_5BB980.c) | three functions of one source file | `0x5BB980`, `0x5BB9E0`, `0x5BB9F0` | - | 128 | **byte-exact on the disc** |
| [`text/class_8498A8.cpp`](text/class_8498A8.cpp) | the destructors of a class (C++) | `0x1D1B90`, `0x1D1B38` | - | 88 | **byte-exact on the disc** |
| [`text/class_8499A8.cpp`](text/class_8499A8.cpp) | the destructors of a class (C++) | `0x1D1D80`, `0x1D1D98` | - | 88 | **byte-exact on the disc** |
| [`text/class_849A28.cpp`](text/class_849A28.cpp) | the destructors of a class (C++) | `0x1D26B8`, `0x1D26D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_849AA8.cpp`](text/class_849AA8.cpp) | the destructors of a class (C++) | `0x1D3098`, `0x1D3058` | - | 88 | **byte-exact on the disc** |
| [`text/class_849B28.cpp`](text/class_849B28.cpp) | the destructors of a class (C++) | `0x1D35B8`, `0x1D3578` | - | 88 | **byte-exact on the disc** |
| [`text/class_849BA8.cpp`](text/class_849BA8.cpp) | the destructors of a class (C++) | `0x1D38C8`, `0x1D3888` | - | 88 | **byte-exact on the disc** |
| [`text/class_849C28.cpp`](text/class_849C28.cpp) | the destructors of a class (C++) | `0x1D6A08`, `0x1D69B0` | - | 88 | **byte-exact on the disc** |
| [`text/class_849CD8.cpp`](text/class_849CD8.cpp) | the destructors of a class (C++) | `0x1D6FF8`, `0x1D7010` | - | 88 | **byte-exact on the disc** |
| [`text/class_849D58.cpp`](text/class_849D58.cpp) | the destructors of a class (C++) | `0x1D8CB0`, `0x1D8C70` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D150.cpp`](text/class_84D150.cpp) | the destructors of a class (C++) | `0x2E0190`, `0x2E0150` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D400.cpp`](text/class_84D400.cpp) | the destructors of a class (C++) | `0x2E46A0`, `0x2E4660` | - | 88 | **byte-exact on the disc** |
| [`text/class_84D720.cpp`](text/class_84D720.cpp) | the destructors of a class (C++) | `0x2E9230`, `0x2E9248` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EE50.cpp`](text/class_84EE50.cpp) | the destructors of a class (C++) | `0x3191C8`, `0x3191E0` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EEA8.cpp`](text/class_84EEA8.cpp) | the destructors of a class (C++) | `0x31A7F8`, `0x31A7B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_84EF00.cpp`](text/class_84EF00.cpp) | the destructors of a class (C++) | `0x31DB90`, `0x31DBA8` | - | 88 | **byte-exact on the disc** |
| [`text/class_850750.cpp`](text/class_850750.cpp) | the destructors of a class (C++) | `0x37A7F8`, `0x37A7A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8507A8.cpp`](text/class_8507A8.cpp) | the destructors of a class (C++) | `0x37E7A8`, `0x37E7D0` | - | 88 | **byte-exact on the disc** |
| [`text/class_8508A0.cpp`](text/class_8508A0.cpp) | the destructors of a class (C++) | `0x383240`, `0x3831A8` | - | 88 | **byte-exact on the disc** |
| [`text/class_851328.cpp`](text/class_851328.cpp) | the destructors of a class (C++) | `0x393D58`, `0x393DB8` | - | 88 | **byte-exact on the disc** |
| [`text/class_8513B8.cpp`](text/class_8513B8.cpp) | the destructors of a class (C++) | `0x398AF8`, `0x398B10` | - | 88 | **byte-exact on the disc** |
| [`text/class_8513E8.cpp`](text/class_8513E8.cpp) | the destructors of a class (C++) | `0x39B288`, `0x39B2A0` | - | 88 | **byte-exact on the disc** |
| [`text/class_851418.cpp`](text/class_851418.cpp) | the destructors of a class (C++) | `0x39B6A0`, `0x39B6B8` | - | 88 | **byte-exact on the disc** |
| [`text/class_852768.cpp`](text/class_852768.cpp) | the destructors of a class (C++) | `0x4297F4`, `0x429C10` | - | 88 | **byte-exact on the disc** |
| [`text/class_852778.cpp`](text/class_852778.cpp) | the destructors of a class (C++) | `0x429BF8`, `0x429958` | - | 88 | **byte-exact on the disc** |
| [`text/class_852798.cpp`](text/class_852798.cpp) | the destructors of a class (C++) | `0x429900`, `0x4299F0` | - | 88 | **byte-exact on the disc** |
| [`text/class_852888.cpp`](text/class_852888.cpp) | the destructors of a class (C++) | `0x429A7C`, `0x429C90` | - | 88 | **byte-exact on the disc** |
| [`text/class_8528E8.cpp`](text/class_8528E8.cpp) | the destructors of a class (C++) | `0x429A64`, `0x429C50` | - | 88 | **byte-exact on the disc** |
| [`text/sub_6E7B8.c`](text/sub_6E7B8.c) | a routine with no tests | `0x6E7B8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1911B0.c`](text/sub_1911B0.c) | a routine with no tests | `0x1911B0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_1D2648.c`](text/sub_1D2648.c) | a routine with no tests | `0x1D2648` | - | 108 | **byte-exact on the disc** |
| [`text/sub_235B68.c`](text/sub_235B68.c) | a routine with no tests | `0x235B68` | - | 76 | **byte-exact on the disc** |
| [`text/sub_23C730.c`](text/sub_23C730.c) | a routine with no tests | `0x23C730` | - | 76 | **byte-exact on the disc** |
| [`text/sub_2F9AE0.c`](text/sub_2F9AE0.c) | a setter with no tests | `0x2F9AE0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4689F8.c`](text/sub_4689F8.c) | a routine with no tests | `0x4689F8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_533F38.c`](text/sub_533F38.c) | a setter with no tests | `0x533F38` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5D1890.c`](text/sub_5D1890.c) | a routine with no tests | `0x5D1890` | - | 276 | **byte-exact on the disc** |
| [`text/sub_191218.c`](text/sub_191218.c) | a routine with no tests | `0x191218` | - | 100 | **byte-exact on the disc** |
| [`text/sub_237A00.c`](text/sub_237A00.c) | a routine with no tests | `0x237A00` | - | 168 | **byte-exact on the disc** |
| [`text/sub_24D420.c`](text/sub_24D420.c) | an accessor with no tests | `0x24D420` | - | 36 | **byte-exact on the disc** |
| [`text/sub_27BBA0.c`](text/sub_27BBA0.c) | a setter with no tests | `0x27BBA0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_2CDC60.c`](text/sub_2CDC60.c) | a setter with no tests | `0x2CDC60` | - | 20 | **byte-exact on the disc** |
| [`text/sub_342DB0.c`](text/sub_342DB0.c) | a routine with no tests | `0x342DB0` | - | 148 | **byte-exact on the disc** |
| [`text/sub_3767B0.c`](text/sub_3767B0.c) | a routine with no tests | `0x3767B0` | - | 152 | **byte-exact on the disc** |
| [`text/sub_38E860.c`](text/sub_38E860.c) | a routine with no tests | `0x38E860` | - | 204 | **byte-exact on the disc** |
| [`text/sub_393368.c`](text/sub_393368.c) | a routine with no tests | `0x393368` | - | 148 | **byte-exact on the disc** |
| [`text/sub_3A4DF0.c`](text/sub_3A4DF0.c) | a routine with no tests | `0x3A4DF0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_4A6918.c`](text/sub_4A6918.c) | a setter with no tests | `0x4A6918` | - | 28 | **byte-exact on the disc** |
| [`text/sub_4DEA40.c`](text/sub_4DEA40.c) | a routine with no tests | `0x4DEA40` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4F8060.c`](text/sub_4F8060.c) | a setter with no tests | `0x4F8060` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5212A0.c`](text/sub_5212A0.c) | a routine with no tests | `0x5212A0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_534FD8.c`](text/sub_534FD8.c) | a setter with no tests | `0x534FD8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5D5530.c`](text/sub_5D5530.c) | a setter with no tests | `0x5D5530` | - | 48 | **byte-exact on the disc** |
| [`text/sub_24D90.c`](text/sub_24D90.c) | a routine with no tests | `0x24D90` | - | 60 | **byte-exact on the disc** |
| [`text/sub_3BA58.c`](text/sub_3BA58.c) | a routine with no tests | `0x3BA58` | - | 72 | **byte-exact on the disc** |
| [`text/sub_44128.c`](text/sub_44128.c) | a setter with no tests | `0x44128` | - | 32 | **byte-exact on the disc** |
| [`text/sub_191280.c`](text/sub_191280.c) | a routine with no tests | `0x191280` | - | 100 | **byte-exact on the disc** |
| [`text/sub_1B3CE8.c`](text/sub_1B3CE8.c) | a routine with no tests | `0x1B3CE8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_23CD70.c`](text/sub_23CD70.c) | a routine with no tests | `0x23CD70` | - | 120 | **byte-exact on the disc** |
| [`text/sub_24D448.c`](text/sub_24D448.c) | a routine with no tests | `0x24D448` | - | 64 | **byte-exact on the disc** |
| [`text/sub_26A538.c`](text/sub_26A538.c) | a setter with no tests | `0x26A538` | - | 36 | **byte-exact on the disc** |
| [`text/sub_27BFD0.c`](text/sub_27BFD0.c) | a setter with no tests | `0x27BFD0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2D4C08.c`](text/sub_2D4C08.c) | a routine with no tests | `0x2D4C08` | - | 108 | **byte-exact on the disc** |
| [`text/sub_2D8F60.c`](text/sub_2D8F60.c) | a routine with no tests | `0x2D8F60` | - | 108 | **byte-exact on the disc** |
| [`text/sub_2E3C20.c`](text/sub_2E3C20.c) | a routine with no tests | `0x2E3C20` | - | 84 | **byte-exact on the disc** |
| [`text/sub_2FD9C8.c`](text/sub_2FD9C8.c) | a routine with no tests | `0x2FD9C8` | - | 104 | **byte-exact on the disc** |
| [`text/sub_340E40.c`](text/sub_340E40.c) | a routine with no tests | `0x340E40` | - | 100 | **byte-exact on the disc** |
| [`text/sub_4322F8.c`](text/sub_4322F8.c) | a setter with no tests | `0x4322F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_439FC8.c`](text/sub_439FC8.c) | a setter with no tests | `0x439FC8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_454620.c`](text/sub_454620.c) | a setter with no tests | `0x454620` | - | 36 | **byte-exact on the disc** |
| [`text/sub_4EEBE0.c`](text/sub_4EEBE0.c) | a setter with no tests | `0x4EEBE0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_4F8078.c`](text/sub_4F8078.c) | a setter with no tests | `0x4F8078` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5BD4C0.c`](text/sub_5BD4C0.c) | a setter with no tests | `0x5BD4C0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_62E0F8.c`](text/sub_62E0F8.c) | a setter with no tests | `0x62E0F8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_65A560.c`](text/sub_65A560.c) | a setter with no tests | `0x65A560` | - | 24 | **byte-exact on the disc** |
| [`text/sub_696588.c`](text/sub_696588.c) | an accessor with no tests | `0x696588` | - | 96 | **byte-exact on the disc** |
| [`text/sub_826C80.c`](text/sub_826C80.c) | a setter with no tests | `0x826C80` | - | 20 | **byte-exact on the disc** |
| [`text/sub_23960.c`](text/sub_23960.c) | a routine with no tests | `0x23960` | - | 100 | **byte-exact on the disc** |
| [`text/sub_C67C8.c`](text/sub_C67C8.c) | a setter with no tests | `0xC67C8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_18F7D0.c`](text/sub_18F7D0.c) | a routine with no tests | `0x18F7D0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_191150.c`](text/sub_191150.c) | a routine with no tests | `0x191150` | - | 92 | **byte-exact on the disc** |
| [`text/sub_1912E8.c`](text/sub_1912E8.c) | a routine with no tests | `0x1912E8` | - | 100 | **byte-exact on the disc** |
| [`text/sub_2E30A0.c`](text/sub_2E30A0.c) | a routine with no tests | `0x2E30A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_361D40.c`](text/sub_361D40.c) | a setter with no tests | `0x361D40` | - | 32 | **byte-exact on the disc** |
| [`text/sub_394730.c`](text/sub_394730.c) | a routine with no tests | `0x394730` | - | 104 | **byte-exact on the disc** |
| [`text/sub_439CB8.c`](text/sub_439CB8.c) | a setter with no tests | `0x439CB8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_49DAA0.c`](text/sub_49DAA0.c) | a routine with no tests | `0x49DAA0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4DE480.c`](text/sub_4DE480.c) | a setter with no tests | `0x4DE480` | - | 44 | **byte-exact on the disc** |
| [`text/sub_62E078.c`](text/sub_62E078.c) | a routine with no tests | `0x62E078` | - | 76 | **byte-exact on the disc** |
| [`text/sub_674F30.c`](text/sub_674F30.c) | a setter with no tests | `0x674F30` | - | 36 | **byte-exact on the disc** |
| [`text/sub_698AA8.c`](text/sub_698AA8.c) | a setter with no tests | `0x698AA8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_826CA0.c`](text/sub_826CA0.c) | a setter with no tests | `0x826CA0` | - | 116 | **byte-exact on the disc** |
| [`text/unit_170E18.c`](text/unit_170E18.c) | two functions of one source file | `0x170E18`, `0x170E20` | - | 208 | **byte-exact on the disc** |
| [`text/unit_1E20F8.c`](text/unit_1E20F8.c) | two functions of one source file | `0x1E20F8`, `0x1E68E0` | - | 224 | **byte-exact on the disc** |
| [`text/unit_45DEE0.c`](text/unit_45DEE0.c) | two functions of one source file | `0x45DEE0`, `0x45F060` | - | 252 | **byte-exact on the disc** |
| [`text/sub_3DDF0.c`](text/sub_3DDF0.c) | a setter with no tests | `0x3DDF0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_62890.c`](text/sub_62890.c) | a routine with no tests | `0x62890` | - | 144 | **byte-exact on the disc** |
| [`text/sub_C36A0.c`](text/sub_C36A0.c) | a routine with no tests | `0xC36A0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_C4178.c`](text/sub_C4178.c) | a routine with no tests | `0xC4178` | - | 112 | **byte-exact on the disc** |
| [`text/sub_D6948.c`](text/sub_D6948.c) | a routine with no tests | `0xD6948` | - | 100 | **byte-exact on the disc** |
| [`text/sub_17DD30.c`](text/sub_17DD30.c) | a setter with no tests | `0x17DD30` | - | 20 | **byte-exact on the disc** |
| [`text/sub_2E06C0.c`](text/sub_2E06C0.c) | a setter with no tests | `0x2E06C0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_2E1CE8.c`](text/sub_2E1CE8.c) | a setter with no tests | `0x2E1CE8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_328980.c`](text/sub_328980.c) | a routine with no tests | `0x328980` | - | 136 | **byte-exact on the disc** |
| [`text/sub_37A780.c`](text/sub_37A780.c) | a setter with no tests | `0x37A780` | - | 36 | **byte-exact on the disc** |
| [`text/sub_388600.c`](text/sub_388600.c) | a routine with no tests | `0x388600` | - | 84 | **byte-exact on the disc** |
| [`text/sub_3896B8.c`](text/sub_3896B8.c) | a setter with no tests | `0x3896B8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3C47D8.c`](text/sub_3C47D8.c) | a routine with no tests | `0x3C47D8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_42C1E8.c`](text/sub_42C1E8.c) | a setter with no tests | `0x42C1E8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_446128.c`](text/sub_446128.c) | a routine with no tests | `0x446128` | - | 92 | **byte-exact on the disc** |
| [`text/sub_448F48.c`](text/sub_448F48.c) | a setter with no tests | `0x448F48` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4563F8.c`](text/sub_4563F8.c) | a setter with no tests | `0x4563F8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_460768.c`](text/sub_460768.c) | a setter with no tests | `0x460768` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5D3258.c`](text/sub_5D3258.c) | a setter with no tests | `0x5D3258` | - | 32 | **byte-exact on the disc** |
| [`text/sub_5D3278.c`](text/sub_5D3278.c) | a setter with no tests | `0x5D3278` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5D39D8.c`](text/sub_5D39D8.c) | a setter with no tests | `0x5D39D8` | - | 32 | **byte-exact on the disc** |
| [`text/sub_61CE38.c`](text/sub_61CE38.c) | a setter with no tests | `0x61CE38` | - | 20 | **byte-exact on the disc** |
| [`text/sub_626388.c`](text/sub_626388.c) | a setter with no tests | `0x626388` | - | 36 | **byte-exact on the disc** |
| [`text/sub_649888.c`](text/sub_649888.c) | a setter with no tests | `0x649888` | - | 36 | **byte-exact on the disc** |
| [`text/sub_691628.c`](text/sub_691628.c) | a setter with no tests | `0x691628` | - | 28 | **byte-exact on the disc** |
| [`text/sub_691728.c`](text/sub_691728.c) | a routine with no tests | `0x691728` | - | 60 | **byte-exact on the disc** |
| [`text/sub_69BA08.c`](text/sub_69BA08.c) | a setter with no tests | `0x69BA08` | - | 20 | **byte-exact on the disc** |
| [`text/sub_16560.c`](text/sub_16560.c) | an accessor with no tests | `0x16560` | - | 28 | **byte-exact on the disc** |
| [`text/sub_72210.c`](text/sub_72210.c) | an accessor with no tests | `0x72210` | - | 28 | **byte-exact on the disc** |
| [`text/sub_771D0.c`](text/sub_771D0.c) | an accessor with no tests | `0x771D0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_C45D0.c`](text/sub_C45D0.c) | an accessor with no tests | `0xC45D0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_17DCF0.c`](text/sub_17DCF0.c) | an accessor with no tests | `0x17DCF0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_17DD10.c`](text/sub_17DD10.c) | an accessor with no tests | `0x17DD10` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1D7058.c`](text/sub_1D7058.c) | an accessor with no tests | `0x1D7058` | - | 28 | **byte-exact on the disc** |
| [`text/sub_2D47B0.c`](text/sub_2D47B0.c) | an accessor with no tests | `0x2D47B0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_2ED490.c`](text/sub_2ED490.c) | an accessor with no tests | `0x2ED490` | - | 28 | **byte-exact on the disc** |
| [`text/sub_361CD0.c`](text/sub_361CD0.c) | an accessor with no tests | `0x361CD0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_361CF0.c`](text/sub_361CF0.c) | an accessor with no tests | `0x361CF0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3ADCE0.c`](text/sub_3ADCE0.c) | an accessor with no tests | `0x3ADCE0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_3B1200.c`](text/sub_3B1200.c) | an accessor with no tests | `0x3B1200` | - | 28 | **byte-exact on the disc** |
| [`text/sub_46A648.c`](text/sub_46A648.c) | an accessor with no tests | `0x46A648` | - | 28 | **byte-exact on the disc** |
| [`text/sub_626338.c`](text/sub_626338.c) | an accessor with no tests | `0x626338` | - | 28 | **byte-exact on the disc** |
| [`text/sub_68D968.c`](text/sub_68D968.c) | an accessor with no tests | `0x68D968` | - | 28 | **byte-exact on the disc** |
| [`text/sub_691650.c`](text/sub_691650.c) | an accessor with no tests | `0x691650` | - | 32 | **byte-exact on the disc** |
| [`text/sub_4331F0.c`](text/sub_4331F0.c) | a routine with no tests | `0x4331F0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5A07D8.c`](text/sub_5A07D8.c) | a setter with no tests | `0x5A07D8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5A0938.c`](text/sub_5A0938.c) | a setter with no tests | `0x5A0938` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5A09D8.c`](text/sub_5A09D8.c) | a setter with no tests | `0x5A09D8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_5A0C08.c`](text/sub_5A0C08.c) | a setter with no tests | `0x5A0C08` | - | 100 | **byte-exact on the disc** |
| [`text/sub_2E69B0.c`](text/sub_2E69B0.c) | a routine with two tests | `0x2E69B0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_366E30.c`](text/sub_366E30.c) | a routine with one test | `0x366E30` | - | 68 | **byte-exact on the disc** |
| [`text/unit_16D78.c`](text/unit_16D78.c) | two functions of one source file | `0x16D78`, `0x17118` | - | 204 | **byte-exact on the disc** |
| [`text/unit_16DC8.c`](text/unit_16DC8.c) | two functions of one source file | `0x16DC8`, `0x17198` | - | 272 | **byte-exact on the disc** |
| [`text/unit_455090.c`](text/unit_455090.c) | two functions of one source file | `0x455090`, `0x455108` | - | 60 | **byte-exact on the disc** |
| [`text/unit_721B0.c`](text/unit_721B0.c) | two functions of one source file | `0x721B0`, `0x72298` | - | 196 | **byte-exact on the disc** |
| [`text/sub_372310.c`](text/sub_372310.c) | a routine with no tests | `0x372310` | - | 72 | **byte-exact on the disc** |
| [`text/sub_1E0F88.c`](text/sub_1E0F88.c) | a setter with no tests | `0x1E0F88` | - | 28 | **byte-exact on the disc** |
| [`text/sub_1E21B0.c`](text/sub_1E21B0.c) | a setter with no tests | `0x1E21B0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_23D8E0.c`](text/sub_23D8E0.c) | an accessor with no tests | `0x23D8E0` | - | 32 | **byte-exact on the disc** |
| [`text/sub_23D900.c`](text/sub_23D900.c) | an accessor with no tests | `0x23D900` | - | 28 | **byte-exact on the disc** |
| [`text/sub_23D920.c`](text/sub_23D920.c) | an accessor with no tests | `0x23D920` | - | 32 | **byte-exact on the disc** |
| [`text/sub_3C2F40.c`](text/sub_3C2F40.c) | a setter with no tests | `0x3C2F40` | - | 52 | **byte-exact on the disc** |
| [`text/sub_450CC0.c`](text/sub_450CC0.c) | a setter with no tests | `0x450CC0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_4664E8.c`](text/sub_4664E8.c) | an accessor with no tests | `0x4664E8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_466528.c`](text/sub_466528.c) | an accessor with no tests | `0x466528` | - | 24 | **byte-exact on the disc** |
| [`text/sub_494F68.c`](text/sub_494F68.c) | an accessor with no tests | `0x494F68` | - | 36 | **byte-exact on the disc** |
| [`text/sub_496040.c`](text/sub_496040.c) | a routine with no tests | `0x496040` | - | 84 | **byte-exact on the disc** |
| [`text/sub_496098.c`](text/sub_496098.c) | a routine with no tests | `0x496098` | - | 104 | **byte-exact on the disc** |
| [`text/sub_496100.c`](text/sub_496100.c) | a setter with no tests | `0x496100` | - | 40 | **byte-exact on the disc** |
| [`text/sub_4EF3A0.c`](text/sub_4EF3A0.c) | a routine with no tests | `0x4EF3A0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_662E38.c`](text/sub_662E38.c) | a setter with no tests | `0x662E38` | - | 48 | **byte-exact on the disc** |
| [`text/sub_782BA4.c`](text/sub_782BA4.c) | an accessor with no tests | `0x782BA4` | - | 28 | **byte-exact on the disc** |
| [`text/sub_24AD0.c`](text/sub_24AD0.c) | an accessor with one test | `0x24AD0` | - | 56 | **byte-exact on the disc** |
| [`text/sub_26F10.c`](text/sub_26F10.c) | an accessor with one test | `0x26F10` | - | 44 | **byte-exact on the disc** |
| [`text/sub_279F8.c`](text/sub_279F8.c) | an accessor with one test | `0x279F8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_23D940.c`](text/sub_23D940.c) | an accessor with one test | `0x23D940` | - | 48 | **byte-exact on the disc** |
| [`text/sub_275E80.c`](text/sub_275E80.c) | an accessor with one test | `0x275E80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2D1C48.c`](text/sub_2D1C48.c) | an accessor with one test | `0x2D1C48` | - | 64 | **byte-exact on the disc** |
| [`text/sub_5D1668.c`](text/sub_5D1668.c) | an accessor with two tests | `0x5D1668` | - | 72 | **byte-exact on the disc** |
| [`text/sub_5D1DE8.c`](text/sub_5D1DE8.c) | a routine with one test | `0x5D1DE8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_275EB0.c`](text/sub_275EB0.c) | an accessor with one test | `0x275EB0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_27A958.c`](text/sub_27A958.c) | a routine with one test | `0x27A958` | - | 108 | **byte-exact on the disc** |
| [`text/sub_2D2400.c`](text/sub_2D2400.c) | an accessor with one test | `0x2D2400` | - | 48 | **byte-exact on the disc** |
| [`text/sub_494F00.c`](text/sub_494F00.c) | an accessor with one test | `0x494F00` | - | 68 | **byte-exact on the disc** |
| [`text/sub_5D1CF0.c`](text/sub_5D1CF0.c) | a routine with one test | `0x5D1CF0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_605100.c`](text/sub_605100.c) | a routine with three tests | `0x605100` | - | 200 | **byte-exact on the disc** |
| [`text/sub_61B0B0.c`](text/sub_61B0B0.c) | an accessor with one test | `0x61B0B0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_668700.c`](text/sub_668700.c) | an accessor with one test | `0x668700` | - | 48 | **byte-exact on the disc** |
| [`text/sub_37460.c`](text/sub_37460.c) | an accessor with one test | `0x37460` | - | 56 | **byte-exact on the disc** |
| [`text/sub_C6F00.c`](text/sub_C6F00.c) | an accessor with one test | `0xC6F00` | - | 52 | **byte-exact on the disc** |
| [`text/sub_199C20.c`](text/sub_199C20.c) | an accessor with one test | `0x199C20` | - | 48 | **byte-exact on the disc** |
| [`text/sub_23DBB0.c`](text/sub_23DBB0.c) | an accessor with one test | `0x23DBB0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2D1C10.c`](text/sub_2D1C10.c) | an accessor with one test | `0x2D1C10` | - | 52 | **byte-exact on the disc** |
| [`text/sub_494F90.c`](text/sub_494F90.c) | an accessor with two tests | `0x494F90` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5D15E8.c`](text/sub_5D15E8.c) | an accessor with one test | `0x5D15E8` | - | 40 | **byte-exact on the disc** |
| [`text/unit_24B08.c`](text/unit_24B08.c) | two functions of one source file | `0x24B08`, `0x24B38` | - | 128 | **byte-exact on the disc** |
| [`text/sub_246648.c`](text/sub_246648.c) | a setter with no tests | `0x246648` | - | 20 | **byte-exact on the disc** |
| [`text/sub_467B00.c`](text/sub_467B00.c) | a setter with no tests | `0x467B00` | - | 20 | **byte-exact on the disc** |
| [`text/sub_61B838.c`](text/sub_61B838.c) | an accessor with no tests | `0x61B838` | - | 48 | **byte-exact on the disc** |
| [`text/sub_663A20.c`](text/sub_663A20.c) | an accessor with no tests | `0x663A20` | - | 32 | **byte-exact on the disc** |
| [`text/sub_663B00.c`](text/sub_663B00.c) | an accessor with no tests | `0x663B00` | - | 36 | **byte-exact on the disc** |
| [`text/sub_663ED0.c`](text/sub_663ED0.c) | a routine with no tests | `0x663ED0` | - | 72 | **byte-exact on the disc** |
| [`text/sub_6645F0.c`](text/sub_6645F0.c) | an accessor with one test | `0x6645F0` | - | 44 | **byte-exact on the disc** |
| [`text/sub_C6D30.c`](text/sub_C6D30.c) | a setter with one test | `0xC6D30` | - | 56 | **byte-exact on the disc** |
| [`text/sub_5C05D8.c`](text/sub_5C05D8.c) | a setter with one test | `0x5C05D8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_664620.c`](text/sub_664620.c) | an accessor with one test | `0x664620` | - | 44 | **byte-exact on the disc** |
| [`text/sub_C6D68.c`](text/sub_C6D68.c) | an accessor with one test | `0xC6D68` | - | 32 | **byte-exact on the disc** |
| [`text/sub_467B18.c`](text/sub_467B18.c) | an accessor with one test | `0x467B18` | - | 36 | **byte-exact on the disc** |
| [`text/sub_5B3EB8.c`](text/sub_5B3EB8.c) | an accessor with one test | `0x5B3EB8` | - | 36 | **byte-exact on the disc** |
| [`text/sub_662CF8.c`](text/sub_662CF8.c) | a routine with one test | `0x662CF8` | - | 120 | **byte-exact on the disc** |
| [`text/sub_664650.c`](text/sub_664650.c) | an accessor with one test | `0x664650` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2DBC88.c`](text/sub_2DBC88.c) | a routine with no tests | `0x2DBC88` | - | 156 | **byte-exact on the disc** |
| [`text/sub_620400.c`](text/sub_620400.c) | a setter with no tests | `0x620400` | - | 36 | **byte-exact on the disc** |
| [`text/sub_3A2B78.c`](text/sub_3A2B78.c) | a setter with no tests | `0x3A2B78` | - | 48 | **byte-exact on the disc** |
| [`text/sub_48BF38.c`](text/sub_48BF38.c) | a routine with no tests | `0x48BF38` | - | 80 | **byte-exact on the disc** |
| [`text/sub_5BD540.c`](text/sub_5BD540.c) | a setter with no tests | `0x5BD540` | - | 64 | **byte-exact on the disc** |
| [`text/sub_61E9E0.c`](text/sub_61E9E0.c) | a setter with no tests | `0x61E9E0` | - | 36 | **byte-exact on the disc** |
| [`text/sub_432500.c`](text/sub_432500.c) | a routine with no tests | `0x432500` | - | 264 | **byte-exact on the disc** |
| [`text/unit_102600.c`](text/unit_102600.c) | two functions of one source file | `0x102600`, `0x1026E0` | - | 156 | **byte-exact on the disc** |
| [`text/unit_1054D0.c`](text/unit_1054D0.c) | two functions of one source file | `0x1054D0`, `0x1055B0` | - | 156 | **byte-exact on the disc** |
| [`text/unit_105BC8.c`](text/unit_105BC8.c) | two functions of one source file | `0x105BC8`, `0x105F10` | - | 176 | **byte-exact on the disc** |
| [`text/unit_117800.c`](text/unit_117800.c) | two functions of one source file | `0x117800`, `0x1178E0` | - | 156 | **byte-exact on the disc** |
| [`text/unit_135108.c`](text/unit_135108.c) | two functions of one source file | `0x135108`, `0x1351E8` | - | 156 | **byte-exact on the disc** |
| [`text/unit_144C68.c`](text/unit_144C68.c) | two functions of one source file | `0x144C68`, `0x144C70` | - | 68 | **byte-exact on the disc** |
| [`text/unit_147A38.c`](text/unit_147A38.c) | two functions of one source file | `0x147A38`, `0x147B18` | - | 156 | **byte-exact on the disc** |
| [`text/unit_15D138.c`](text/unit_15D138.c) | two functions of one source file | `0x15D138`, `0x15D3F0` | - | 104 | **byte-exact on the disc** |
| [`text/unit_174A00.c`](text/unit_174A00.c) | two functions of one source file | `0x174A00`, `0x174BE0` | - | 80 | **byte-exact on the disc** |
| [`text/unit_57DC0.c`](text/unit_57DC0.c) | two functions of one source file | `0x57DC0`, `0x581B8` | - | 144 | **byte-exact on the disc** |
| [`text/unit_E5D28.c`](text/unit_E5D28.c) | two functions of one source file | `0xE5D28`, `0xE5EA8` | - | 224 | **byte-exact on the disc** |
| [`text/unit_278608.c`](text/unit_278608.c) | ten functions of one source file | `0x278608`, `0x278638`, `0x278688`, `0x2786E8`, `0x278738`, `0x278778`, `0x2787B8`, `0x2787F8`, `0x278838`, `0x27AF30` | - | 708 | **byte-exact on the disc** |
| [`text/unit_2CDBF8.c`](text/unit_2CDBF8.c) | three functions of one source file | `0x2CDBF8`, `0x2CDC00`, `0x2CDC30` | - | 104 | **byte-exact on the disc** |
| [`text/unit_3BA250.c`](text/unit_3BA250.c) | five functions of one source file | `0x3BA250`, `0x3BA350`, `0x3BA530`, `0x3BA5B8`, `0x3BA658` | - | 860 | **byte-exact on the disc** |
| [`text/sub_720A7C.c`](text/sub_720A7C.c) | a routine with no tests | `0x720A7C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_720C24.c`](text/sub_720C24.c) | a routine with no tests | `0x720C24` | - | 52 | **byte-exact on the disc** |
| [`text/sub_734ADC.c`](text/sub_734ADC.c) | a routine with no tests | `0x734ADC` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7430BC.c`](text/sub_7430BC.c) | a routine with no tests | `0x7430BC` | - | 48 | **byte-exact on the disc** |
| [`text/sub_743150.c`](text/sub_743150.c) | a routine with no tests | `0x743150` | - | 40 | **byte-exact on the disc** |
| [`text/sub_743188.c`](text/sub_743188.c) | a routine with no tests | `0x743188` | - | 40 | **byte-exact on the disc** |
| [`text/sub_745660.c`](text/sub_745660.c) | a routine with no tests | `0x745660` | - | 40 | **byte-exact on the disc** |
| [`text/sub_745688.c`](text/sub_745688.c) | a routine with no tests | `0x745688` | - | 40 | **byte-exact on the disc** |
| [`text/sub_745704.c`](text/sub_745704.c) | a routine with no tests | `0x745704` | - | 44 | **byte-exact on the disc** |
| [`text/sub_746C9C.c`](text/sub_746C9C.c) | a routine with no tests | `0x746C9C` | - | 52 | **byte-exact on the disc** |
| [`text/sub_747E14.c`](text/sub_747E14.c) | a routine with no tests | `0x747E14` | - | 48 | **byte-exact on the disc** |
| [`text/sub_769C80.c`](text/sub_769C80.c) | a routine with no tests | `0x769C80` | - | 44 | **byte-exact on the disc** |
| [`text/sub_769CAC.c`](text/sub_769CAC.c) | a routine with no tests | `0x769CAC` | - | 40 | **byte-exact on the disc** |
| [`text/sub_769FCC.c`](text/sub_769FCC.c) | a routine with no tests | `0x769FCC` | - | 40 | **byte-exact on the disc** |
| [`text/sub_76D620.c`](text/sub_76D620.c) | a routine with no tests | `0x76D620` | - | 56 | **byte-exact on the disc** |
| [`text/sub_76F208.c`](text/sub_76F208.c) | a routine with no tests | `0x76F208` | - | 48 | **byte-exact on the disc** |
| [`text/sub_76F238.c`](text/sub_76F238.c) | a routine with no tests | `0x76F238` | - | 48 | **byte-exact on the disc** |
| [`text/sub_76F268.c`](text/sub_76F268.c) | a routine with no tests | `0x76F268` | - | 40 | **byte-exact on the disc** |
| [`text/sub_76F290.c`](text/sub_76F290.c) | a routine with no tests | `0x76F290` | - | 40 | **byte-exact on the disc** |
| [`text/sub_76F2E8.c`](text/sub_76F2E8.c) | a routine with no tests | `0x76F2E8` | - | 40 | **byte-exact on the disc** |
| [`text/sub_76F5DC.c`](text/sub_76F5DC.c) | a routine with no tests | `0x76F5DC` | - | 52 | **byte-exact on the disc** |
| [`text/sub_76F610.c`](text/sub_76F610.c) | a routine with no tests | `0x76F610` | - | 52 | **byte-exact on the disc** |
| [`text/sub_7717C0.c`](text/sub_7717C0.c) | a routine with no tests | `0x7717C0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_785E9C.c`](text/sub_785E9C.c) | a routine with no tests | `0x785E9C` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7479A8.c`](text/sub_7479A8.c) | a routine with one test | `0x7479A8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_7479E8.c`](text/sub_7479E8.c) | a routine with one test | `0x7479E8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_720B0C.c`](text/sub_720B0C.c) | a wrapper | `0x720B0C` | - | 40 | **byte-exact on the disc** |
| [`text/sub_73F22C.c`](text/sub_73F22C.c) | a routine of two calls | `0x73F22C` | - | 48 | **byte-exact on the disc** |
| [`text/sub_75C110.c`](text/sub_75C110.c) | a wrapper | `0x75C110` | - | 36 | **byte-exact on the disc** |
| [`text/sub_761C40.c`](text/sub_761C40.c) | a wrapper | `0x761C40` | - | 44 | **byte-exact on the disc** |
| [`text/sub_761C6C.c`](text/sub_761C6C.c) | a wrapper | `0x761C6C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_773F78.c`](text/sub_773F78.c) | a wrapper | `0x773F78` | - | 56 | **byte-exact on the disc** |
| [`text/sub_775D3C.c`](text/sub_775D3C.c) | a wrapper | `0x775D3C` | - | 52 | **byte-exact on the disc** |
| [`text/sub_782AFC.c`](text/sub_782AFC.c) | a wrapper | `0x782AFC` | - | 44 | **byte-exact on the disc** |
| [`text/sub_798F70.c`](text/sub_798F70.c) | a wrapper | `0x798F70` | - | 56 | **byte-exact on the disc** |
| [`text/sub_799064.c`](text/sub_799064.c) | a wrapper | `0x799064` | - | 48 | **byte-exact on the disc** |
| [`text/sub_79A530.c`](text/sub_79A530.c) | a wrapper | `0x79A530` | - | 44 | **byte-exact on the disc** |
| [`text/sub_79A598.c`](text/sub_79A598.c) | a wrapper | `0x79A598` | - | 48 | **byte-exact on the disc** |
| [`text/sub_79A60C.c`](text/sub_79A60C.c) | a wrapper | `0x79A60C` | - | 44 | **byte-exact on the disc** |
| [`text/sub_79A674.c`](text/sub_79A674.c) | a wrapper | `0x79A674` | - | 48 | **byte-exact on the disc** |
| [`text/sub_79A6E0.c`](text/sub_79A6E0.c) | a wrapper | `0x79A6E0` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7A6550.c`](text/sub_7A6550.c) | a wrapper | `0x7A6550` | - | 40 | **byte-exact on the disc** |
| [`text/sub_7A6854.c`](text/sub_7A6854.c) | a wrapper | `0x7A6854` | - | 52 | **byte-exact on the disc** |
| [`text/unit_123400.c`](text/unit_123400.c) | two functions of one source file | `0x123400`, `0x123810` | - | 188 | **byte-exact on the disc** |
| [`text/unit_2EC580.c`](text/unit_2EC580.c) | two functions of one source file | `0x2EC580`, `0x2EC600` | - | 144 | **byte-exact on the disc** |
| [`text/unit_69898.c`](text/unit_69898.c) | two functions of one source file | `0x69898`, `0x698B0` | - | 24 | **byte-exact on the disc** |
| [`text/sub_26120.c`](text/sub_26120.c) | a wrapper | `0x26120` | - | 64 | **byte-exact on the disc** |
| [`text/sub_26F40.c`](text/sub_26F40.c) | an accessor | `0x26F40` | - | 32 | **byte-exact on the disc** |
| [`text/sub_279B8.c`](text/sub_279B8.c) | a wrapper | `0x279B8` | - | 64 | **byte-exact on the disc** |
| [`text/sub_36C60.c`](text/sub_36C60.c) | an accessor | `0x36C60` | - | 32 | **byte-exact on the disc** |
| [`text/sub_1F0D60.c`](text/sub_1F0D60.c) | an accessor | `0x1F0D60` | - | 20 | **byte-exact on the disc** |
| [`text/sub_246660.c`](text/sub_246660.c) | an accessor | `0x246660` | - | 16 | **byte-exact on the disc** |
| [`text/sub_2773C0.c`](text/sub_2773C0.c) | a setter | `0x2773C0` | - | 20 | **byte-exact on the disc** |
| [`text/sub_27AE08.c`](text/sub_27AE08.c) | a wrapper | `0x27AE08` | - | 48 | **byte-exact on the disc** |
| [`text/sub_2CE2F8.c`](text/sub_2CE2F8.c) | an accessor | `0x2CE2F8` | - | 44 | **byte-exact on the disc** |
| [`text/sub_2D1888.c`](text/sub_2D1888.c) | an accessor | `0x2D1888` | - | 36 | **byte-exact on the disc** |
| [`text/sub_2F9AF8.c`](text/sub_2F9AF8.c) | an accessor | `0x2F9AF8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_2F9CE8.c`](text/sub_2F9CE8.c) | a wrapper | `0x2F9CE8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_466DC8.c`](text/sub_466DC8.c) | an accessor | `0x466DC8` | - | 28 | **byte-exact on the disc** |
| [`text/sub_491E60.c`](text/sub_491E60.c) | an accessor | `0x491E60` | - | 16 | **byte-exact on the disc** |
| [`text/sub_494F48.c`](text/sub_494F48.c) | an accessor | `0x494F48` | - | 32 | **byte-exact on the disc** |
| [`text/sub_494FF8.c`](text/sub_494FF8.c) | a leaf | `0x494FF8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_495010.c`](text/sub_495010.c) | a setter | `0x495010` | - | 24 | **byte-exact on the disc** |
| [`text/sub_4BDF70.c`](text/sub_4BDF70.c) | a setter | `0x4BDF70` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4C3498.c`](text/sub_4C3498.c) | a setter | `0x4C3498` | - | 20 | **byte-exact on the disc** |
| [`text/sub_4F32E8.c`](text/sub_4F32E8.c) | a wrapper | `0x4F32E8` | - | 52 | **byte-exact on the disc** |
| [`text/sub_5AAF78.c`](text/sub_5AAF78.c) | an accessor | `0x5AAF78` | - | 48 | **byte-exact on the disc** |
| [`text/sub_5BB2B8.c`](text/sub_5BB2B8.c) | a setter | `0x5BB2B8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_5E9AF0.c`](text/sub_5E9AF0.c) | a setter | `0x5E9AF0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5FD150.c`](text/sub_5FD150.c) | an accessor | `0x5FD150` | - | 20 | **byte-exact on the disc** |
| [`text/sub_5FD298.c`](text/sub_5FD298.c) | an accessor | `0x5FD298` | - | 20 | **byte-exact on the disc** |
| [`text/sub_605028.c`](text/sub_605028.c) | an accessor | `0x605028` | - | 20 | **byte-exact on the disc** |
| [`text/sub_605050.c`](text/sub_605050.c) | an accessor | `0x605050` | - | 20 | **byte-exact on the disc** |
| [`text/sub_662C50.c`](text/sub_662C50.c) | an accessor | `0x662C50` | - | 24 | **byte-exact on the disc** |
| [`text/sub_662C68.c`](text/sub_662C68.c) | an accessor | `0x662C68` | - | 24 | **byte-exact on the disc** |
| [`text/sub_662DF8.c`](text/sub_662DF8.c) | an accessor | `0x662DF8` | - | 20 | **byte-exact on the disc** |
| [`text/sub_6645C0.c`](text/sub_6645C0.c) | a setter | `0x6645C0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_66E3A8.c`](text/sub_66E3A8.c) | a routine of 21 calls | `0x66E3A8` | - | 412 | **byte-exact on the disc** |
| [`text/sub_677818.c`](text/sub_677818.c) | a routine of seven calls | `0x677818` | - | 172 | **byte-exact on the disc** |
| [`text/sub_6928B0.c`](text/sub_6928B0.c) | an accessor | `0x6928B0` | - | 16 | **byte-exact on the disc** |
| [`text/sub_6940C8.c`](text/sub_6940C8.c) | an accessor | `0x6940C8` | - | 24 | **byte-exact on the disc** |
| [`text/sub_6E0D2C.c`](text/sub_6E0D2C.c) | an accessor | `0x6E0D2C` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6E0D48.c`](text/sub_6E0D48.c) | an accessor | `0x6E0D48` | - | 28 | **byte-exact on the disc** |
| [`text/sub_6E2884.c`](text/sub_6E2884.c) | an accessor | `0x6E2884` | - | 24 | **byte-exact on the disc** |
| [`text/unit_179880.c`](text/unit_179880.c) | two functions of one source file | `0x179880`, `0x1798C0` | - | 76 | **byte-exact on the disc** |
| [`text/unit_349238.c`](text/unit_349238.c) | two functions of one source file | `0x349238`, `0x349278` | - | 76 | **byte-exact on the disc** |
| [`text/unit_34C058.c`](text/unit_34C058.c) | two functions of one source file | `0x34C058`, `0x34C098` | - | 76 | **byte-exact on the disc** |
| [`text/unit_2747E0.c`](text/unit_2747E0.c) | two functions of one source file | `0x2747E0`, `0x274A78` | - | 680 | **byte-exact on the disc** |
| [`text/unit_334F88.c`](text/unit_334F88.c) | three functions of one source file | `0x334F88`, `0x335030`, `0x335040` | - | 200 | **byte-exact on the disc** |
| [`text/unit_35EF28.c`](text/unit_35EF28.c) | three functions of one source file | `0x35EF28`, `0x35EFD0`, `0x35EFE0` | - | 200 | **byte-exact on the disc** |
| [`text/unit_6441D0.c`](text/unit_6441D0.c) | three functions of one source file | `0x6441D0`, `0x644258`, `0x644268` | - | 168 | **byte-exact on the disc** |
| [`text/unit_5AC708.c`](text/unit_5AC708.c) | three functions of one source file | `0x5AC708`, `0x5AC7B8`, `0x5AC7C8` | - | 208 | **byte-exact on the disc** |
| [`text/sub_1B3A68.c`](text/sub_1B3A68.c) | a routine with two tests | `0x1B3A68` | - | 120 | **byte-exact on the disc** |
| [`text/sub_362058.c`](text/sub_362058.c) | a routine with one test | `0x362058` | - | 60 | **byte-exact on the disc** |
| [`text/sub_274DC8.c`](text/sub_274DC8.c) | a routine with no tests | `0x274DC8` | - | 84 | **byte-exact on the disc** |
| [`text/sub_4A6C40.c`](text/sub_4A6C40.c) | a routine with no tests | `0x4A6C40` | - | 100 | **byte-exact on the disc** |
| [`text/unit_1D0EA8.c`](text/unit_1D0EA8.c) | two functions of one source file | `0x1D0EA8`, `0x1D0FE0` | - | 328 | **byte-exact on the disc** |
| [`text/unit_1D1C60.c`](text/unit_1D1C60.c) | two functions of one source file | `0x1D1C60`, `0x1D1D70` | - | 288 | **byte-exact on the disc** |
| [`text/unit_1D1E00.c`](text/unit_1D1E00.c) | two functions of one source file | `0x1D1E00`, `0x1D1F40` | - | 336 | **byte-exact on the disc** |
| [`text/unit_1D2798.c`](text/unit_1D2798.c) | two functions of one source file | `0x1D2798`, `0x1D28C0` | - | 312 | **byte-exact on the disc** |
| [`text/unit_1D3118.c`](text/unit_1D3118.c) | two functions of one source file | `0x1D3118`, `0x1D3250` | - | 328 | **byte-exact on the disc** |
| [`text/unit_1D36F0.c`](text/unit_1D36F0.c) | two functions of one source file | `0x1D36F0`, `0x1D3820` | - | 320 | **byte-exact on the disc** |
| [`text/unit_1D6AC8.c`](text/unit_1D6AC8.c) | two functions of one source file | `0x1D6AC8`, `0x1D6C00` | - | 328 | **byte-exact on the disc** |
| [`text/unit_1D70A0.c`](text/unit_1D70A0.c) | two functions of one source file | `0x1D70A0`, `0x1D71D8` | - | 328 | **byte-exact on the disc** |
| [`text/unit_467B40.c`](text/unit_467B40.c) | two functions of one source file | `0x467B40`, `0x467C78` | - | 328 | **byte-exact on the disc** |
| [`text/unit_46F2C8.c`](text/unit_46F2C8.c) | two functions of one source file | `0x46F2C8`, `0x46F3F8` | - | 320 | **byte-exact on the disc** |
| [`text/unit_470378.c`](text/unit_470378.c) | two functions of one source file | `0x470378`, `0x4704A0` | - | 312 | **byte-exact on the disc** |
| [`text/unit_470970.c`](text/unit_470970.c) | two functions of one source file | `0x470970`, `0x470A90` | - | 304 | **byte-exact on the disc** |
| [`text/unit_471050.c`](text/unit_471050.c) | two functions of one source file | `0x471050`, `0x471188` | - | 328 | **byte-exact on the disc** |
| [`text/unit_4724A0.c`](text/unit_4724A0.c) | two functions of one source file | `0x4724A0`, `0x4725E0` | - | 336 | **byte-exact on the disc** |
| [`text/unit_473D48.c`](text/unit_473D48.c) | two functions of one source file | `0x473D48`, `0x473E70` | - | 312 | **byte-exact on the disc** |
| [`text/unit_474398.c`](text/unit_474398.c) | two functions of one source file | `0x474398`, `0x4744E8` | - | 352 | **byte-exact on the disc** |
| [`text/unit_475358.c`](text/unit_475358.c) | two functions of one source file | `0x475358`, `0x4754A0` | - | 344 | **byte-exact on the disc** |
| [`text/unit_475A30.c`](text/unit_475A30.c) | two functions of one source file | `0x475A30`, `0x475B50` | - | 304 | **byte-exact on the disc** |
| [`text/unit_475ED8.c`](text/unit_475ED8.c) | two functions of one source file | `0x475ED8`, `0x476028` | - | 352 | **byte-exact on the disc** |
| [`text/unit_476BF8.c`](text/unit_476BF8.c) | two functions of one source file | `0x476BF8`, `0x476D48` | - | 352 | **byte-exact on the disc** |
| [`text/unit_477918.c`](text/unit_477918.c) | two functions of one source file | `0x477918`, `0x477A48` | - | 320 | **byte-exact on the disc** |
| [`text/unit_478580.c`](text/unit_478580.c) | two functions of one source file | `0x478580`, `0x4786C8` | - | 344 | **byte-exact on the disc** |
| [`text/unit_47CD08.c`](text/unit_47CD08.c) | two functions of one source file | `0x47CD08`, `0x47CE30` | - | 312 | **byte-exact on the disc** |
| [`text/unit_47DD58.c`](text/unit_47DD58.c) | two functions of one source file | `0x47DD58`, `0x47DE88` | - | 320 | **byte-exact on the disc** |
| [`text/unit_47E6D8.c`](text/unit_47E6D8.c) | two functions of one source file | `0x47E6D8`, `0x47E800` | - | 312 | **byte-exact on the disc** |
| [`text/unit_47EEF8.c`](text/unit_47EEF8.c) | two functions of one source file | `0x47EEF8`, `0x47F040` | - | 344 | **byte-exact on the disc** |
| [`text/unit_481848.c`](text/unit_481848.c) | two functions of one source file | `0x481848`, `0x481980` | - | 328 | **byte-exact on the disc** |
| [`text/unit_481FF8.c`](text/unit_481FF8.c) | two functions of one source file | `0x481FF8`, `0x482138` | - | 336 | **byte-exact on the disc** |
| [`text/unit_4826E0.c`](text/unit_4826E0.c) | two functions of one source file | `0x4826E0`, `0x482830` | - | 352 | **byte-exact on the disc** |
| [`text/unit_483030.c`](text/unit_483030.c) | two functions of one source file | `0x483030`, `0x483178` | - | 344 | **byte-exact on the disc** |
| [`text/unit_487A28.c`](text/unit_487A28.c) | two functions of one source file | `0x487A28`, `0x487B58` | - | 320 | **byte-exact on the disc** |
| [`text/sub_4DF28.c`](text/sub_4DF28.c) | a routine of two calls | `0x4DF28` | - | 132 | **byte-exact on the disc** |
| [`text/sub_6AAD90.c`](text/sub_6AAD90.c) | a routine with one test | `0x6AAD90` | - | 168 | **byte-exact on the disc** |
| [`text/unit_100738.c`](text/unit_100738.c) | two functions of one source file | `0x100738`, `0x1008E8` | - | 196 | **byte-exact on the disc** |
| [`text/sub_2C4D8.c`](text/sub_2C4D8.c) | a routine with one test | `0x2C4D8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2DD60.c`](text/sub_2DD60.c) | a routine with one test | `0x2DD60` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2E150.c`](text/sub_2E150.c) | a routine with one test | `0x2E150` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2F028.c`](text/sub_2F028.c) | a routine with one test | `0x2F028` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2F408.c`](text/sub_2F408.c) | a routine with one test | `0x2F408` | - | 224 | **byte-exact on the disc** |
| [`text/sub_31EF8.c`](text/sub_31EF8.c) | a routine with one test | `0x31EF8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_34B70.c`](text/sub_34B70.c) | a routine with one test | `0x34B70` | - | 224 | **byte-exact on the disc** |
| [`text/sub_34C50.c`](text/sub_34C50.c) | a routine with one test | `0x34C50` | - | 224 | **byte-exact on the disc** |
| [`text/sub_20A830.c`](text/sub_20A830.c) | a routine with two tests | `0x20A830` | - | 200 | **byte-exact on the disc** |
| [`text/sub_20AF60.c`](text/sub_20AF60.c) | a routine with two tests | `0x20AF60` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2D17C8.c`](text/sub_2D17C8.c) | a routine with two tests | `0x2D17C8` | - | 148 | **byte-exact on the disc** |
| [`text/sub_62BD08.c`](text/sub_62BD08.c) | a routine with one test | `0x62BD08` | - | 192 | **byte-exact on the disc** |
| [`text/sub_634988.c`](text/sub_634988.c) | a routine with one test | `0x634988` | - | 224 | **byte-exact on the disc** |
| [`text/sub_6CABE8.c`](text/sub_6CABE8.c) | a routine with one test | `0x6CABE8` | - | 136 | **byte-exact on the disc** |
| [`text/unit_276D48.c`](text/unit_276D48.c) | 39 functions of one source file | `0x276D48`, `0x277130`, `0x277948`, `0x277DA0`, `0x277E28`, `0x278150`, `0x278198`, `0x278878`, `0x279118`, `0x279158`, `0x2791A8`, `0x279310`, `0x279500`, `0x279678`, `0x279700`, `0x27AFD0`, `0x27B010`, `0x27B050`, `0x27E3D0`, `0x27F9C0`, `0x27FA40`, `0x27FF50`, `0x27FFA0`, `0x280050`, `0x280098`, `0x2803C0`, `0x280408`, `0x280448`, `0x280498`, `0x2808B8`, `0x280A60`, `0x280AA0`, `0x280E30`, `0x280F18`, `0x2812F8`, `0x281340`, `0x281A58`, `0x28F258`, `0x28F2E8` | - | 3820 | **byte-exact on the disc** |
| [`text/sub_C67F0.c`](text/sub_C67F0.c) | a wrapper | `0xC67F0` | - | 76 | **byte-exact on the disc** |
| [`text/sub_5BAB40.c`](text/sub_5BAB40.c) | a wrapper | `0x5BAB40` | - | 92 | **byte-exact on the disc** |
| [`text/sub_5BACC8.c`](text/sub_5BACC8.c) | a wrapper | `0x5BACC8` | - | 60 | **byte-exact on the disc** |
| [`text/sub_5F5BE8.c`](text/sub_5F5BE8.c) | a routine of two calls | `0x5F5BE8` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5F5C48.c`](text/sub_5F5C48.c) | a routine of two calls | `0x5F5C48` | - | 92 | **byte-exact on the disc** |
| [`text/sub_747CC0.c`](text/sub_747CC0.c) | a wrapper | `0x747CC0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_833D60.c`](text/sub_833D60.c) | a wrapper | `0x833D60` | - | 56 | **byte-exact on the disc** |
| [`text/sub_833D98.c`](text/sub_833D98.c) | a wrapper | `0x833D98` | - | 60 | **byte-exact on the disc** |
| [`text/sub_833DD8.c`](text/sub_833DD8.c) | a wrapper | `0x833DD8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_7EDFA0.c`](text/sub_7EDFA0.c) | an accessor with three tests | `0x7EDFA0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_8378C0.c`](text/sub_8378C0.c) | an accessor with two tests | `0x8378C0` | - | 40 | **byte-exact on the disc** |
| [`text/sub_1C620.c`](text/sub_1C620.c) | a routine with five tests | `0x1C620` | - | 264 | **byte-exact on the disc** |
| [`text/sub_7B368.c`](text/sub_7B368.c) | an accessor with one test | `0x7B368` | - | 44 | **byte-exact on the disc** |
| [`text/sub_B71E0.c`](text/sub_B71E0.c) | a routine with two tests | `0xB71E0` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B7470.c`](text/sub_B7470.c) | a routine with two tests | `0xB7470` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B7580.c`](text/sub_B7580.c) | a routine with two tests | `0xB7580` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B7698.c`](text/sub_B7698.c) | a routine with two tests | `0xB7698` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B77A8.c`](text/sub_B77A8.c) | a routine with two tests | `0xB77A8` | - | 288 | **byte-exact on the disc** |
| [`text/sub_B78C8.c`](text/sub_B78C8.c) | a routine with two tests | `0xB78C8` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B7C48.c`](text/sub_B7C48.c) | a routine with two tests | `0xB7C48` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B7D60.c`](text/sub_B7D60.c) | a routine with two tests | `0xB7D60` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B7E70.c`](text/sub_B7E70.c) | a routine with two tests | `0xB7E70` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B7F88.c`](text/sub_B7F88.c) | a routine with two tests | `0xB7F88` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B8098.c`](text/sub_B8098.c) | a routine with two tests | `0xB8098` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B81B0.c`](text/sub_B81B0.c) | a routine with two tests | `0xB81B0` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B82C0.c`](text/sub_B82C0.c) | a routine with two tests | `0xB82C0` | - | 288 | **byte-exact on the disc** |
| [`text/sub_B83E0.c`](text/sub_B83E0.c) | a routine with two tests | `0xB83E0` | - | 288 | **byte-exact on the disc** |
| [`text/sub_B8500.c`](text/sub_B8500.c) | a routine with two tests | `0xB8500` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B8618.c`](text/sub_B8618.c) | a routine with two tests | `0xB8618` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B8728.c`](text/sub_B8728.c) | a routine with two tests | `0xB8728` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B8840.c`](text/sub_B8840.c) | a routine with two tests | `0xB8840` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B8950.c`](text/sub_B8950.c) | a routine with two tests | `0xB8950` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B8A68.c`](text/sub_B8A68.c) | a routine with two tests | `0xB8A68` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B8B78.c`](text/sub_B8B78.c) | a routine with two tests | `0xB8B78` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B8C90.c`](text/sub_B8C90.c) | a routine with two tests | `0xB8C90` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B8DA0.c`](text/sub_B8DA0.c) | a routine with two tests | `0xB8DA0` | - | 288 | **byte-exact on the disc** |
| [`text/sub_B8EC0.c`](text/sub_B8EC0.c) | a routine with two tests | `0xB8EC0` | - | 288 | **byte-exact on the disc** |
| [`text/sub_B8FE0.c`](text/sub_B8FE0.c) | a routine with two tests | `0xB8FE0` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B90F8.c`](text/sub_B90F8.c) | a routine with two tests | `0xB90F8` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B9208.c`](text/sub_B9208.c) | a routine with two tests | `0xB9208` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B9320.c`](text/sub_B9320.c) | a routine with two tests | `0xB9320` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B9430.c`](text/sub_B9430.c) | a routine with two tests | `0xB9430` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B9548.c`](text/sub_B9548.c) | a routine with two tests | `0xB9548` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B9658.c`](text/sub_B9658.c) | a routine with two tests | `0xB9658` | - | 280 | **byte-exact on the disc** |
| [`text/sub_B9770.c`](text/sub_B9770.c) | a routine with two tests | `0xB9770` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B9880.c`](text/sub_B9880.c) | a routine with two tests | `0xB9880` | - | 272 | **byte-exact on the disc** |
| [`text/sub_B9990.c`](text/sub_B9990.c) | a routine with two tests | `0xB9990` | - | 264 | **byte-exact on the disc** |
| [`text/sub_26A560.c`](text/sub_26A560.c) | an accessor with one test | `0x26A560` | - | 44 | **byte-exact on the disc** |
| [`text/sub_357470.c`](text/sub_357470.c) | an accessor with one test | `0x357470` | - | 96 | **byte-exact on the disc** |
| [`text/sub_4552D0.c`](text/sub_4552D0.c) | a routine with two tests | `0x4552D0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_493258.c`](text/sub_493258.c) | a routine with one test | `0x493258` | - | 124 | **byte-exact on the disc** |
| [`text/sub_493308.c`](text/sub_493308.c) | a routine with one test | `0x493308` | - | 124 | **byte-exact on the disc** |
| [`text/sub_5D19F8.c`](text/sub_5D19F8.c) | a routine with one test | `0x5D19F8` | - | 88 | **byte-exact on the disc** |
| [`text/unit_157208.c`](text/unit_157208.c) | two functions of one source file | `0x157208`, `0x157658` | - | 304 | **byte-exact on the disc** |
| [`text/unit_159660.c`](text/unit_159660.c) | two functions of one source file | `0x159660`, `0x1596F0` | - | 144 | **byte-exact on the disc** |
| [`text/unit_57008.c`](text/unit_57008.c) | two functions of one source file | `0x57008`, `0x57018` | - | 44 | **byte-exact on the disc** |
| [`text/unit_F6EC0.c`](text/unit_F6EC0.c) | two functions of one source file | `0xF6EC0`, `0xF6F50` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6A4C0.c`](text/sub_6A4C0.c) | a wrapper | `0x6A4C0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_80040.c`](text/sub_80040.c) | a routine of two calls | `0x80040` | - | 92 | **byte-exact on the disc** |
| [`text/sub_800A0.c`](text/sub_800A0.c) | a routine of two calls | `0x800A0` | - | 92 | **byte-exact on the disc** |
| [`text/sub_15D360.c`](text/sub_15D360.c) | a routine of five calls | `0x15D360` | - | 140 | **byte-exact on the disc** |
| [`text/sub_1E1308.c`](text/sub_1E1308.c) | a wrapper | `0x1E1308` | - | 84 | **byte-exact on the disc** |
| [`text/sub_1E1940.c`](text/sub_1E1940.c) | a wrapper | `0x1E1940` | - | 100 | **byte-exact on the disc** |
| [`text/sub_262DA8.c`](text/sub_262DA8.c) | a routine of four calls | `0x262DA8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_262E18.c`](text/sub_262E18.c) | a routine of four calls | `0x262E18` | - | 112 | **byte-exact on the disc** |
| [`text/sub_277F40.c`](text/sub_277F40.c) | a routine of three calls | `0x277F40` | - | 184 | **byte-exact on the disc** |
| [`text/sub_3D4338.c`](text/sub_3D4338.c) | a routine of two calls | `0x3D4338` | - | 100 | **byte-exact on the disc** |
| [`text/sub_42F628.c`](text/sub_42F628.c) | a routine of four calls | `0x42F628` | - | 136 | **byte-exact on the disc** |
| [`text/sub_4460A8.c`](text/sub_4460A8.c) | a routine of three calls | `0x4460A8` | - | 124 | **byte-exact on the disc** |
| [`text/sub_1DC30.c`](text/sub_1DC30.c) | a routine with one test | `0x1DC30` | - | 140 | **byte-exact on the disc** |
| [`text/sub_637E8.c`](text/sub_637E8.c) | a routine with one test | `0x637E8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_BEBB8.c`](text/sub_BEBB8.c) | a routine with three tests | `0xBEBB8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_13DE58.c`](text/sub_13DE58.c) | a routine with one test | `0x13DE58` | - | 60 | **byte-exact on the disc** |
| [`text/sub_13DE98.c`](text/sub_13DE98.c) | a routine with one test | `0x13DE98` | - | 60 | **byte-exact on the disc** |
| [`text/sub_177D48.c`](text/sub_177D48.c) | a routine with two tests | `0x177D48` | - | 176 | **byte-exact on the disc** |
| [`text/sub_1C75E0.c`](text/sub_1C75E0.c) | a routine with one test | `0x1C75E0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1D38F8.c`](text/sub_1D38F8.c) | a routine with one test | `0x1D38F8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1DD220.c`](text/sub_1DD220.c) | a routine with one test | `0x1DD220` | - | 68 | **byte-exact on the disc** |
| [`text/sub_1DEEB0.c`](text/sub_1DEEB0.c) | a routine with one test | `0x1DEEB0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_22FC40.c`](text/sub_22FC40.c) | a routine with one test | `0x22FC40` | - | 156 | **byte-exact on the disc** |
| [`text/sub_230A90.c`](text/sub_230A90.c) | a routine with one test | `0x230A90` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2DAE48.c`](text/sub_2DAE48.c) | a routine with one test | `0x2DAE48` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2E2760.c`](text/sub_2E2760.c) | a routine with one test | `0x2E2760` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2E32A0.c`](text/sub_2E32A0.c) | a routine with one test | `0x2E32A0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2E83B8.c`](text/sub_2E83B8.c) | a routine with one test | `0x2E83B8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2E9E68.c`](text/sub_2E9E68.c) | a routine with one test | `0x2E9E68` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2EEA18.c`](text/sub_2EEA18.c) | a routine with one test | `0x2EEA18` | - | 68 | **byte-exact on the disc** |
| [`text/sub_2FD398.c`](text/sub_2FD398.c) | a routine with one test | `0x2FD398` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3192E8.c`](text/sub_3192E8.c) | a routine with one test | `0x3192E8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_34DBD0.c`](text/sub_34DBD0.c) | a routine with one test | `0x34DBD0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_357690.c`](text/sub_357690.c) | a routine with one test | `0x357690` | - | 68 | **byte-exact on the disc** |
| [`text/sub_376AC0.c`](text/sub_376AC0.c) | a routine with one test | `0x376AC0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_39F9B0.c`](text/sub_39F9B0.c) | a routine with one test | `0x39F9B0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3A0220.c`](text/sub_3A0220.c) | a routine with one test | `0x3A0220` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3B19D8.c`](text/sub_3B19D8.c) | a routine with one test | `0x3B19D8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3B3590.c`](text/sub_3B3590.c) | a routine with one test | `0x3B3590` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3BAE08.c`](text/sub_3BAE08.c) | a routine with one test | `0x3BAE08` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3C2C20.c`](text/sub_3C2C20.c) | a routine with one test | `0x3C2C20` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3C30D0.c`](text/sub_3C30D0.c) | a routine with one test | `0x3C30D0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_3C5100.c`](text/sub_3C5100.c) | a routine with one test | `0x3C5100` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4338C8.c`](text/sub_4338C8.c) | a routine with one test | `0x4338C8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_434D10.c`](text/sub_434D10.c) | a routine with four tests | `0x434D10` | - | 240 | **byte-exact on the disc** |
| [`text/sub_435848.c`](text/sub_435848.c) | a routine with one test | `0x435848` | - | 68 | **byte-exact on the disc** |
| [`text/sub_43BF70.c`](text/sub_43BF70.c) | a routine with one test | `0x43BF70` | - | 68 | **byte-exact on the disc** |
| [`text/sub_4441C0.c`](text/sub_4441C0.c) | a routine with one test | `0x4441C0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_444D58.c`](text/sub_444D58.c) | a routine with one test | `0x444D58` | - | 68 | **byte-exact on the disc** |
| [`text/sub_44B5C8.c`](text/sub_44B5C8.c) | a routine with one test | `0x44B5C8` | - | 68 | **byte-exact on the disc** |
| [`text/sub_456F38.c`](text/sub_456F38.c) | a routine with one test | `0x456F38` | - | 68 | **byte-exact on the disc** |
| [`text/sub_45E9E0.c`](text/sub_45E9E0.c) | a routine with one test | `0x45E9E0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_8388D0.c`](text/sub_8388D0.c) | a routine with one test | `0x8388D0` | - | 68 | **byte-exact on the disc** |
| [`text/sub_18B08.c`](text/sub_18B08.c) | a routine with two tests | `0x18B08` | - | 184 | **byte-exact on the disc** |
| [`text/sub_25878.c`](text/sub_25878.c) | a routine with one test | `0x25878` | - | 72 | **byte-exact on the disc** |
| [`text/sub_17A540.c`](text/sub_17A540.c) | a routine with one test | `0x17A540` | - | 136 | **byte-exact on the disc** |
| [`text/sub_233C80.c`](text/sub_233C80.c) | a routine with one test | `0x233C80` | - | 140 | **byte-exact on the disc** |
| [`text/sub_238F88.c`](text/sub_238F88.c) | a routine with one test | `0x238F88` | - | 160 | **byte-exact on the disc** |
| [`text/sub_2D1D90.c`](text/sub_2D1D90.c) | a routine with one test | `0x2D1D90` | - | 116 | **byte-exact on the disc** |
| [`text/sub_2D1E08.c`](text/sub_2D1E08.c) | a routine with one test | `0x2D1E08` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2D1E80.c`](text/sub_2D1E80.c) | a routine with one test | `0x2D1E80` | - | 120 | **byte-exact on the disc** |
| [`text/sub_2D1FA8.c`](text/sub_2D1FA8.c) | a routine with one test | `0x2D1FA8` | - | 88 | **byte-exact on the disc** |
| [`text/sub_2D2000.c`](text/sub_2D2000.c) | a routine with one test | `0x2D2000` | - | 88 | **byte-exact on the disc** |
| [`text/sub_2D2058.c`](text/sub_2D2058.c) | a routine with two tests | `0x2D2058` | - | 112 | **byte-exact on the disc** |
| [`text/sub_38ACA8.c`](text/sub_38ACA8.c) | a routine with two tests | `0x38ACA8` | - | 128 | **byte-exact on the disc** |
| [`text/sub_390AE8.c`](text/sub_390AE8.c) | an accessor with three tests | `0x390AE8` | - | 72 | **byte-exact on the disc** |
| [`text/sub_42D6D0.c`](text/sub_42D6D0.c) | a setter with one test | `0x42D6D0` | - | 108 | **byte-exact on the disc** |
| [`text/sub_46A420.c`](text/sub_46A420.c) | an accessor with four tests | `0x46A420` | - | 128 | **byte-exact on the disc** |
| [`text/sub_496690.c`](text/sub_496690.c) | an accessor with one test | `0x496690` | - | 96 | **byte-exact on the disc** |
| [`text/sub_7E6EE8.c`](text/sub_7E6EE8.c) | an accessor with four tests | `0x7E6EE8` | - | 280 | **byte-exact on the disc** |
| [`text/sub_4F4220.c`](text/sub_4F4220.c) | a wrapper | `0x4F4220` | - | 68 | **byte-exact on the disc** |
| [`text/sub_663B28.c`](text/sub_663B28.c) | an accessor | `0x663B28` | - | 40 | **byte-exact on the disc** |
| [`text/sub_663B50.c`](text/sub_663B50.c) | an accessor | `0x663B50` | - | 40 | **byte-exact on the disc** |
| [`text/sub_6BF6C0.c`](text/sub_6BF6C0.c) | a routine of two calls | `0x6BF6C0` | - | 112 | **byte-exact on the disc** |
| [`text/sub_6A97F8.c`](text/sub_6A97F8.c) | a routine with one test | `0x6A97F8` | - | 204 | **byte-exact on the disc** |
| [`text/sub_6A99C0.c`](text/sub_6A99C0.c) | a routine with one test | `0x6A99C0` | - | 208 | **byte-exact on the disc** |
| [`text/unit_19C178.c`](text/unit_19C178.c) | four functions of one source file | `0x19C178`, `0x19C260`, `0x19C338`, `0x19C378` | - | 248 | **byte-exact on the disc** |
| [`text/sub_5B4390.c`](text/sub_5B4390.c) | a routine with three tests | `0x5B4390` | - | 200 | **byte-exact on the disc** |
| [`text/sub_61B3A0.c`](text/sub_61B3A0.c) | an accessor with two tests | `0x61B3A0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_651450.c`](text/sub_651450.c) | an accessor with one test | `0x651450` | - | 76 | **byte-exact on the disc** |
| [`text/sub_662598.c`](text/sub_662598.c) | an accessor with one test | `0x662598` | - | 40 | **byte-exact on the disc** |
| [`text/sub_66B958.c`](text/sub_66B958.c) | a routine with two tests | `0x66B958` | - | 224 | **byte-exact on the disc** |
| [`text/sub_7E9B0.c`](text/sub_7E9B0.c) | a routine with a loop and one test | `0x7E9B0` | - | 216 | **byte-exact on the disc** |
| [`text/sub_25EA18.c`](text/sub_25EA18.c) | a routine with a loop and one test | `0x25EA18` | - | 176 | **byte-exact on the disc** |
| [`text/sub_5BD898.c`](text/sub_5BD898.c) | a routine with a loop | `0x5BD898` | - | 152 | **byte-exact on the disc** |
| [`text/sub_5C9A00.c`](text/sub_5C9A00.c) | a routine with a loop | `0x5C9A00` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5CDD48.c`](text/sub_5CDD48.c) | a routine with a loop | `0x5CDD48` | - | 96 | **byte-exact on the disc** |
| [`text/sub_6A7F40.c`](text/sub_6A7F40.c) | a routine with a loop and two tests | `0x6A7F40` | - | 496 | **byte-exact on the disc** |
| [`text/sub_6C8730.c`](text/sub_6C8730.c) | a routine with a loop and two tests | `0x6C8730` | - | 320 | **byte-exact on the disc** |
| [`text/unit_19C4E8.c`](text/unit_19C4E8.c) | three functions of one source file | `0x19C4E8`, `0x19C5C0`, `0x19C9C8` | - | 368 | **byte-exact on the disc** |
| [`text/sub_21B58.c`](text/sub_21B58.c) | a routine with two tests | `0x21B58` | - | 112 | **byte-exact on the disc** |
| [`text/sub_21BC8.c`](text/sub_21BC8.c) | a routine with two tests | `0x21BC8` | - | 76 | **byte-exact on the disc** |
| [`text/sub_D95D0.c`](text/sub_D95D0.c) | a routine with three tests | `0xD95D0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_D9698.c`](text/sub_D9698.c) | a routine with three tests | `0xD9698` | - | 200 | **byte-exact on the disc** |
| [`text/sub_1CFB78.c`](text/sub_1CFB78.c) | a routine with two tests | `0x1CFB78` | - | 80 | **byte-exact on the disc** |
| [`text/sub_2DBE68.c`](text/sub_2DBE68.c) | a routine with two tests | `0x2DBE68` | - | 80 | **byte-exact on the disc** |
| [`text/sub_2EFB78.c`](text/sub_2EFB78.c) | a routine with two tests | `0x2EFB78` | - | 80 | **byte-exact on the disc** |
| [`text/sub_2FB6D0.c`](text/sub_2FB6D0.c) | a routine with two tests | `0x2FB6D0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_376060.c`](text/sub_376060.c) | a routine with two tests | `0x376060` | - | 80 | **byte-exact on the disc** |
| [`text/sub_440188.c`](text/sub_440188.c) | a routine with two tests | `0x440188` | - | 80 | **byte-exact on the disc** |
| [`text/sub_45B720.c`](text/sub_45B720.c) | a routine with two tests | `0x45B720` | - | 80 | **byte-exact on the disc** |
| [`text/sub_1398A8.c`](text/sub_1398A8.c) | a routine with two tests | `0x1398A8` | - | 216 | **byte-exact on the disc** |
| [`text/sub_13B0D8.c`](text/sub_13B0D8.c) | a routine with three tests | `0x13B0D8` | - | 312 | **byte-exact on the disc** |
| [`text/sub_13CDF0.c`](text/sub_13CDF0.c) | a routine with two tests | `0x13CDF0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_13CFD0.c`](text/sub_13CFD0.c) | a routine with three tests | `0x13CFD0` | - | 312 | **byte-exact on the disc** |
| [`text/sub_172910.c`](text/sub_172910.c) | a routine with two tests | `0x172910` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2337D0.c`](text/sub_2337D0.c) | a routine with two tests | `0x2337D0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_234E48.c`](text/sub_234E48.c) | a routine with four tests | `0x234E48` | - | 176 | **byte-exact on the disc** |
| [`text/sub_23AD70.c`](text/sub_23AD70.c) | a routine with three tests | `0x23AD70` | - | 200 | **byte-exact on the disc** |
| [`text/sub_23C780.c`](text/sub_23C780.c) | a routine with seven tests | `0x23C780` | - | 248 | **byte-exact on the disc** |
| [`text/sub_23CEB8.c`](text/sub_23CEB8.c) | a routine with seven tests | `0x23CEB8` | - | 240 | **byte-exact on the disc** |
| [`text/sub_384758.c`](text/sub_384758.c) | a routine with one test | `0x384758` | - | 148 | **byte-exact on the disc** |
| [`text/sub_5B1698.c`](text/sub_5B1698.c) | an accessor with two tests | `0x5B1698` | - | 104 | **byte-exact on the disc** |
| [`text/sub_5FBEB0.c`](text/sub_5FBEB0.c) | an accessor with one test | `0x5FBEB0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_5FBED0.c`](text/sub_5FBED0.c) | an accessor with one test | `0x5FBED0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_65C868.c`](text/sub_65C868.c) | an accessor with one test | `0x65C868` | - | 28 | **byte-exact on the disc** |
| [`text/sub_65CCE0.c`](text/sub_65CCE0.c) | an accessor with one test | `0x65CCE0` | - | 28 | **byte-exact on the disc** |
| [`text/sub_65E848.c`](text/sub_65E848.c) | an accessor with one test | `0x65E848` | - | 28 | **byte-exact on the disc** |
| [`text/sub_65E870.c`](text/sub_65E870.c) | an accessor with one test | `0x65E870` | - | 28 | **byte-exact on the disc** |
| [`text/sub_66BAF8.c`](text/sub_66BAF8.c) | a routine with two tests | `0x66BAF8` | - | 136 | **byte-exact on the disc** |
| [`text/sub_699D58.c`](text/sub_699D58.c) | an accessor with one test | `0x699D58` | - | 32 | **byte-exact on the disc** |
| [`text/sub_699D78.c`](text/sub_699D78.c) | an accessor with one test | `0x699D78` | - | 32 | **byte-exact on the disc** |
| [`text/sub_643BB0.c`](text/sub_643BB0.c) | an accessor with one test | `0x643BB0` | - | 64 | **byte-exact on the disc** |
| [`text/sub_661620.c`](text/sub_661620.c) | an accessor with one test | `0x661620` | - | 48 | **byte-exact on the disc** |
| [`text/sub_661650.c`](text/sub_661650.c) | an accessor with one test | `0x661650` | - | 48 | **byte-exact on the disc** |
| [`text/sub_699D98.c`](text/sub_699D98.c) | an accessor with one test | `0x699D98` | - | 48 | **byte-exact on the disc** |
| [`text/sub_699DC8.c`](text/sub_699DC8.c) | an accessor with one test | `0x699DC8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_699DF8.c`](text/sub_699DF8.c) | an accessor with one test | `0x699DF8` | - | 48 | **byte-exact on the disc** |
| [`text/sub_94430.c`](text/sub_94430.c) | a routine with one test | `0x94430` | - | 176 | **byte-exact on the disc** |
| [`text/sub_944E0.c`](text/sub_944E0.c) | a routine with one test | `0x944E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94590.c`](text/sub_94590.c) | a routine with one test | `0x94590` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94640.c`](text/sub_94640.c) | a routine with one test | `0x94640` | - | 176 | **byte-exact on the disc** |
| [`text/sub_946F0.c`](text/sub_946F0.c) | a routine with one test | `0x946F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_947A0.c`](text/sub_947A0.c) | a routine with one test | `0x947A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94850.c`](text/sub_94850.c) | a routine with one test | `0x94850` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94900.c`](text/sub_94900.c) | a routine with one test | `0x94900` | - | 176 | **byte-exact on the disc** |
| [`text/sub_949B0.c`](text/sub_949B0.c) | a routine with one test | `0x949B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94A60.c`](text/sub_94A60.c) | a routine with one test | `0x94A60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94B10.c`](text/sub_94B10.c) | a routine with one test | `0x94B10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94BC0.c`](text/sub_94BC0.c) | a routine with one test | `0x94BC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94C70.c`](text/sub_94C70.c) | a routine with one test | `0x94C70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94D20.c`](text/sub_94D20.c) | a routine with one test | `0x94D20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94DD0.c`](text/sub_94DD0.c) | a routine with one test | `0x94DD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94E80.c`](text/sub_94E80.c) | a routine with one test | `0x94E80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94F30.c`](text/sub_94F30.c) | a routine with one test | `0x94F30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_94FE0.c`](text/sub_94FE0.c) | a routine with one test | `0x94FE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_95090.c`](text/sub_95090.c) | a routine with one test | `0x95090` | - | 176 | **byte-exact on the disc** |
| [`text/sub_95140.c`](text/sub_95140.c) | a routine with one test | `0x95140` | - | 176 | **byte-exact on the disc** |
| [`text/sub_951F0.c`](text/sub_951F0.c) | a routine with one test | `0x951F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_952A0.c`](text/sub_952A0.c) | a routine with one test | `0x952A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96840.c`](text/sub_96840.c) | a routine with one test | `0x96840` | - | 176 | **byte-exact on the disc** |
| [`text/sub_968F0.c`](text/sub_968F0.c) | a routine with one test | `0x968F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_969A0.c`](text/sub_969A0.c) | a routine with one test | `0x969A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96A50.c`](text/sub_96A50.c) | a routine with one test | `0x96A50` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96B00.c`](text/sub_96B00.c) | a routine with one test | `0x96B00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96BB0.c`](text/sub_96BB0.c) | a routine with one test | `0x96BB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96C60.c`](text/sub_96C60.c) | a routine with one test | `0x96C60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96D10.c`](text/sub_96D10.c) | a routine with one test | `0x96D10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96DC0.c`](text/sub_96DC0.c) | a routine with one test | `0x96DC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96E70.c`](text/sub_96E70.c) | a routine with one test | `0x96E70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96F20.c`](text/sub_96F20.c) | a routine with one test | `0x96F20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_96FD0.c`](text/sub_96FD0.c) | a routine with one test | `0x96FD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97080.c`](text/sub_97080.c) | a routine with one test | `0x97080` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97130.c`](text/sub_97130.c) | a routine with one test | `0x97130` | - | 176 | **byte-exact on the disc** |
| [`text/sub_971E0.c`](text/sub_971E0.c) | a routine with one test | `0x971E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97290.c`](text/sub_97290.c) | a routine with one test | `0x97290` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97340.c`](text/sub_97340.c) | a routine with one test | `0x97340` | - | 176 | **byte-exact on the disc** |
| [`text/sub_973F0.c`](text/sub_973F0.c) | a routine with one test | `0x973F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_974A0.c`](text/sub_974A0.c) | a routine with one test | `0x974A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97550.c`](text/sub_97550.c) | a routine with one test | `0x97550` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97600.c`](text/sub_97600.c) | a routine with one test | `0x97600` | - | 176 | **byte-exact on the disc** |
| [`text/sub_976B0.c`](text/sub_976B0.c) | a routine with one test | `0x976B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97760.c`](text/sub_97760.c) | a routine with one test | `0x97760` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97810.c`](text/sub_97810.c) | a routine with one test | `0x97810` | - | 176 | **byte-exact on the disc** |
| [`text/sub_978C0.c`](text/sub_978C0.c) | a routine with one test | `0x978C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97970.c`](text/sub_97970.c) | a routine with one test | `0x97970` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97A20.c`](text/sub_97A20.c) | a routine with one test | `0x97A20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97AD0.c`](text/sub_97AD0.c) | a routine with one test | `0x97AD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97B80.c`](text/sub_97B80.c) | a routine with one test | `0x97B80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97C30.c`](text/sub_97C30.c) | a routine with one test | `0x97C30` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97CE0.c`](text/sub_97CE0.c) | a routine with one test | `0x97CE0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97D90.c`](text/sub_97D90.c) | a routine with one test | `0x97D90` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97E40.c`](text/sub_97E40.c) | a routine with one test | `0x97E40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97EF0.c`](text/sub_97EF0.c) | a routine with one test | `0x97EF0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_97FA0.c`](text/sub_97FA0.c) | a routine with one test | `0x97FA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98050.c`](text/sub_98050.c) | a routine with one test | `0x98050` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98100.c`](text/sub_98100.c) | a routine with one test | `0x98100` | - | 176 | **byte-exact on the disc** |
| [`text/sub_981B0.c`](text/sub_981B0.c) | a routine with one test | `0x981B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98260.c`](text/sub_98260.c) | a routine with one test | `0x98260` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98310.c`](text/sub_98310.c) | a routine with one test | `0x98310` | - | 176 | **byte-exact on the disc** |
| [`text/sub_983C0.c`](text/sub_983C0.c) | a routine with one test | `0x983C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98470.c`](text/sub_98470.c) | a routine with one test | `0x98470` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98520.c`](text/sub_98520.c) | a routine with one test | `0x98520` | - | 176 | **byte-exact on the disc** |
| [`text/sub_985D0.c`](text/sub_985D0.c) | a routine with one test | `0x985D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98680.c`](text/sub_98680.c) | a routine with one test | `0x98680` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98730.c`](text/sub_98730.c) | a routine with one test | `0x98730` | - | 176 | **byte-exact on the disc** |
| [`text/sub_987E0.c`](text/sub_987E0.c) | a routine with one test | `0x987E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98890.c`](text/sub_98890.c) | a routine with one test | `0x98890` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98940.c`](text/sub_98940.c) | a routine with one test | `0x98940` | - | 176 | **byte-exact on the disc** |
| [`text/sub_989F0.c`](text/sub_989F0.c) | a routine with one test | `0x989F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98AA0.c`](text/sub_98AA0.c) | a routine with one test | `0x98AA0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98B50.c`](text/sub_98B50.c) | a routine with one test | `0x98B50` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98C00.c`](text/sub_98C00.c) | a routine with one test | `0x98C00` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98CB0.c`](text/sub_98CB0.c) | a routine with one test | `0x98CB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98D60.c`](text/sub_98D60.c) | a routine with one test | `0x98D60` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98E10.c`](text/sub_98E10.c) | a routine with one test | `0x98E10` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98EC0.c`](text/sub_98EC0.c) | a routine with one test | `0x98EC0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_98F70.c`](text/sub_98F70.c) | a routine with one test | `0x98F70` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99020.c`](text/sub_99020.c) | a routine with one test | `0x99020` | - | 176 | **byte-exact on the disc** |
| [`text/sub_990D0.c`](text/sub_990D0.c) | a routine with one test | `0x990D0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99180.c`](text/sub_99180.c) | a routine with one test | `0x99180` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99230.c`](text/sub_99230.c) | a routine with one test | `0x99230` | - | 176 | **byte-exact on the disc** |
| [`text/sub_992E0.c`](text/sub_992E0.c) | a routine with one test | `0x992E0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99390.c`](text/sub_99390.c) | a routine with one test | `0x99390` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99440.c`](text/sub_99440.c) | a routine with one test | `0x99440` | - | 176 | **byte-exact on the disc** |
| [`text/sub_994F0.c`](text/sub_994F0.c) | a routine with one test | `0x994F0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_995A0.c`](text/sub_995A0.c) | a routine with one test | `0x995A0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99650.c`](text/sub_99650.c) | a routine with one test | `0x99650` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99700.c`](text/sub_99700.c) | a routine with one test | `0x99700` | - | 176 | **byte-exact on the disc** |
| [`text/sub_997B0.c`](text/sub_997B0.c) | a routine with one test | `0x997B0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99860.c`](text/sub_99860.c) | a routine with one test | `0x99860` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99910.c`](text/sub_99910.c) | a routine with one test | `0x99910` | - | 176 | **byte-exact on the disc** |
| [`text/sub_999C0.c`](text/sub_999C0.c) | a routine with one test | `0x999C0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99B20.c`](text/sub_99B20.c) | a routine with one test | `0x99B20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B6750.c`](text/sub_B6750.c) | a routine with one test | `0xB6750` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B6800.c`](text/sub_B6800.c) | a routine with one test | `0xB6800` | - | 176 | **byte-exact on the disc** |
| [`text/sub_B6950.c`](text/sub_B6950.c) | a routine with one test | `0xB6950` | - | 176 | **byte-exact on the disc** |
| [`text/sub_C4528.c`](text/sub_C4528.c) | a setter with one test | `0xC4528` | - | 96 | **byte-exact on the disc** |
| [`text/sub_DA578.c`](text/sub_DA578.c) | a routine with two tests | `0xDA578` | - | 216 | **byte-exact on the disc** |
| [`text/sub_FC5B8.c`](text/sub_FC5B8.c) | a routine with two tests | `0xFC5B8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_13AEF8.c`](text/sub_13AEF8.c) | a routine with two tests | `0x13AEF8` | - | 296 | **byte-exact on the disc** |
| [`text/sub_145AB8.c`](text/sub_145AB8.c) | a routine with one test | `0x145AB8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_19BCA8.c`](text/sub_19BCA8.c) | a routine with two tests | `0x19BCA8` | - | 192 | **byte-exact on the disc** |
| [`text/sub_1F5B90.c`](text/sub_1F5B90.c) | a routine with one test | `0x1F5B90` | - | 136 | **byte-exact on the disc** |
| [`text/sub_21F9C0.c`](text/sub_21F9C0.c) | a routine with 13 tests | `0x21F9C0` | - | 392 | **byte-exact on the disc** |
| [`text/sub_225660.c`](text/sub_225660.c) | a routine with 15 tests | `0x225660` | - | 440 | **byte-exact on the disc** |
| [`text/sub_235720.c`](text/sub_235720.c) | a routine with three tests | `0x235720` | - | 192 | **byte-exact on the disc** |
| [`text/sub_466738.c`](text/sub_466738.c) | a routine with one test | `0x466738` | - | 96 | **byte-exact on the disc** |
| [`text/sub_3D2668.c`](text/sub_3D2668.c) | a routine with four tests | `0x3D2668` | - | 200 | **byte-exact on the disc** |
| [`text/sub_436C40.c`](text/sub_436C40.c) | a routine with one test | `0x436C40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_5C0280.c`](text/sub_5C0280.c) | a routine with two tests | `0x5C0280` | - | 168 | **byte-exact on the disc** |
| [`text/sub_5D3228.c`](text/sub_5D3228.c) | a setter with one test | `0x5D3228` | - | 48 | **byte-exact on the disc** |
| [`text/sub_7EBEF8.c`](text/sub_7EBEF8.c) | a setter with one test | `0x7EBEF8` | - | 56 | **byte-exact on the disc** |
| [`text/sub_81C748.c`](text/sub_81C748.c) | a routine with two tests | `0x81C748` | - | 208 | **byte-exact on the disc** |
| [`text/sub_125D18.c`](text/sub_125D18.c) | a routine with two tests | `0x125D18` | - | 176 | **byte-exact on the disc** |
| [`text/sub_23B818.c`](text/sub_23B818.c) | a routine with five tests | `0x23B818` | - | 200 | **byte-exact on the disc** |
| [`text/sub_1E3248.c`](text/sub_1E3248.c) | a routine with two tests | `0x1E3248` | - | 168 | **byte-exact on the disc** |
| [`text/sub_66DFA8.c`](text/sub_66DFA8.c) | a routine with three tests | `0x66DFA8` | - | 288 | **byte-exact on the disc** |
| [`text/sub_D9250.c`](text/sub_D9250.c) | a routine with one test | `0xD9250` | - | 184 | **byte-exact on the disc** |
| [`text/sub_DE860.c`](text/sub_DE860.c) | a routine with one test | `0xDE860` | - | 184 | **byte-exact on the disc** |
| [`text/sub_E0EC0.c`](text/sub_E0EC0.c) | a routine with one test | `0xE0EC0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_E2C60.c`](text/sub_E2C60.c) | a routine with one test | `0xE2C60` | - | 184 | **byte-exact on the disc** |
| [`text/sub_FB3C8.c`](text/sub_FB3C8.c) | a routine with one test | `0xFB3C8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_1185D0.c`](text/sub_1185D0.c) | a routine with one test | `0x1185D0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_119D20.c`](text/sub_119D20.c) | a routine with one test | `0x119D20` | - | 184 | **byte-exact on the disc** |
| [`text/sub_133F68.c`](text/sub_133F68.c) | a routine with one test | `0x133F68` | - | 184 | **byte-exact on the disc** |
| [`text/sub_147DB8.c`](text/sub_147DB8.c) | a routine with one test | `0x147DB8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_14B3B0.c`](text/sub_14B3B0.c) | a routine with one test | `0x14B3B0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_15B140.c`](text/sub_15B140.c) | a routine with one test | `0x15B140` | - | 184 | **byte-exact on the disc** |
| [`text/sub_164F28.c`](text/sub_164F28.c) | a routine with one test | `0x164F28` | - | 184 | **byte-exact on the disc** |
| [`text/sub_1664D0.c`](text/sub_1664D0.c) | a routine with one test | `0x1664D0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_166910.c`](text/sub_166910.c) | a routine with one test | `0x166910` | - | 184 | **byte-exact on the disc** |
| [`text/sub_16B970.c`](text/sub_16B970.c) | a routine with one test | `0x16B970` | - | 184 | **byte-exact on the disc** |
| [`text/sub_16FBC8.c`](text/sub_16FBC8.c) | a routine with one test | `0x16FBC8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2BC90.c`](text/sub_2BC90.c) | a routine with one test | `0x2BC90` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2BD48.c`](text/sub_2BD48.c) | a routine with one test | `0x2BD48` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2BEA8.c`](text/sub_2BEA8.c) | a routine with one test | `0x2BEA8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2C008.c`](text/sub_2C008.c) | a routine with one test | `0x2C008` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2C158.c`](text/sub_2C158.c) | a routine with one test | `0x2C158` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2C2B8.c`](text/sub_2C2B8.c) | a routine with one test | `0x2C2B8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2C5B8.c`](text/sub_2C5B8.c) | a routine with one test | `0x2C5B8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2C7C0.c`](text/sub_2C7C0.c) | a routine with one test | `0x2C7C0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2C920.c`](text/sub_2C920.c) | a routine with one test | `0x2C920` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2CA80.c`](text/sub_2CA80.c) | a routine with one test | `0x2CA80` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2CBE0.c`](text/sub_2CBE0.c) | a routine with one test | `0x2CBE0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2CD40.c`](text/sub_2CD40.c) | a routine with one test | `0x2CD40` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CE90.c`](text/sub_2CE90.c) | a routine with one test | `0x2CE90` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CFE0.c`](text/sub_2CFE0.c) | a routine with one test | `0x2CFE0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2DE40.c`](text/sub_2DE40.c) | a routine with one test | `0x2DE40` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2DEF0.c`](text/sub_2DEF0.c) | a routine with one test | `0x2DEF0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2E348.c`](text/sub_2E348.c) | a routine with one test | `0x2E348` | - | 256 | **byte-exact on the disc** |
| [`text/sub_66558.c`](text/sub_66558.c) | a routine with one test | `0x66558` | - | 188 | **byte-exact on the disc** |
| [`text/sub_99BD0.c`](text/sub_99BD0.c) | a routine with one test | `0x99BD0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_99C80.c`](text/sub_99C80.c) | a routine with one test | `0x99C80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_C25E0.c`](text/sub_C25E0.c) | a routine with two tests | `0xC25E0` | - | 172 | **byte-exact on the disc** |
| [`text/sub_EFC00.c`](text/sub_EFC00.c) | a routine with four tests | `0xEFC00` | - | 280 | **byte-exact on the disc** |
| [`text/sub_103DF0.c`](text/sub_103DF0.c) | a routine with one test | `0x103DF0` | - | 208 | **byte-exact on the disc** |
| [`text/sub_161258.c`](text/sub_161258.c) | a routine with one test | `0x161258` | - | 208 | **byte-exact on the disc** |
| [`text/sub_172590.c`](text/sub_172590.c) | a routine with two tests | `0x172590` | - | 192 | **byte-exact on the disc** |
| [`text/sub_1F4D18.c`](text/sub_1F4D18.c) | a routine with one test | `0x1F4D18` | - | 144 | **byte-exact on the disc** |
| [`text/sub_1F4DA8.c`](text/sub_1F4DA8.c) | a routine with one test | `0x1F4DA8` | - | 144 | **byte-exact on the disc** |
| [`text/sub_1F7C60.c`](text/sub_1F7C60.c) | a routine with one test | `0x1F7C60` | - | 112 | **byte-exact on the disc** |
| [`text/sub_2338B0.c`](text/sub_2338B0.c) | a routine with two tests | `0x2338B0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_238860.c`](text/sub_238860.c) | a routine with one test | `0x238860` | - | 128 | **byte-exact on the disc** |
| [`text/sub_25E938.c`](text/sub_25E938.c) | a routine with a loop and two tests | `0x25E938` | - | 224 | **byte-exact on the disc** |
| [`text/sub_277EB0.c`](text/sub_277EB0.c) | a routine with one test | `0x277EB0` | - | 144 | **byte-exact on the disc** |
| [`text/sub_2A49B8.c`](text/sub_2A49B8.c) | a routine with one test | `0x2A49B8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A4CB8.c`](text/sub_2A4CB8.c) | a routine with three tests | `0x2A4CB8` | - | 272 | **byte-exact on the disc** |
| [`text/sub_2A4DC8.c`](text/sub_2A4DC8.c) | a routine with two tests | `0x2A4DC8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A4F80.c`](text/sub_2A4F80.c) | a routine with one test | `0x2A4F80` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2A5030.c`](text/sub_2A5030.c) | a routine with one test | `0x2A5030` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A50D8.c`](text/sub_2A50D8.c) | a routine with one test | `0x2A50D8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A5180.c`](text/sub_2A5180.c) | a routine with one test | `0x2A5180` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A5228.c`](text/sub_2A5228.c) | a routine with one test | `0x2A5228` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A52D0.c`](text/sub_2A52D0.c) | a routine with one test | `0x2A52D0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A5378.c`](text/sub_2A5378.c) | a routine with one test | `0x2A5378` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A5728.c`](text/sub_2A5728.c) | a routine with one test | `0x2A5728` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2A57D0.c`](text/sub_2A57D0.c) | a routine with two tests | `0x2A57D0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A58B0.c`](text/sub_2A58B0.c) | a routine with two tests | `0x2A58B0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A5990.c`](text/sub_2A5990.c) | a routine with two tests | `0x2A5990` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A5A70.c`](text/sub_2A5A70.c) | a routine with two tests | `0x2A5A70` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A5B50.c`](text/sub_2A5B50.c) | a routine with two tests | `0x2A5B50` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A5C30.c`](text/sub_2A5C30.c) | a routine with two tests | `0x2A5C30` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A5D28.c`](text/sub_2A5D28.c) | a routine with two tests | `0x2A5D28` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A5E20.c`](text/sub_2A5E20.c) | a routine with two tests | `0x2A5E20` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A61B8.c`](text/sub_2A61B8.c) | a routine with one test | `0x2A61B8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2A6AA8.c`](text/sub_2A6AA8.c) | a routine with two tests | `0x2A6AA8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A6D98.c`](text/sub_2A6D98.c) | a routine with two tests | `0x2A6D98` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A6E90.c`](text/sub_2A6E90.c) | a routine with two tests | `0x2A6E90` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2A6FB8.c`](text/sub_2A6FB8.c) | a routine with two tests | `0x2A6FB8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A7098.c`](text/sub_2A7098.c) | a routine with two tests | `0x2A7098` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A7190.c`](text/sub_2A7190.c) | a routine with two tests | `0x2A7190` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2A72B8.c`](text/sub_2A72B8.c) | a routine with two tests | `0x2A72B8` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2A73E0.c`](text/sub_2A73E0.c) | a routine with two tests | `0x2A73E0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A7838.c`](text/sub_2A7838.c) | a routine with two tests | `0x2A7838` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A7930.c`](text/sub_2A7930.c) | a routine with two tests | `0x2A7930` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2A82C0.c`](text/sub_2A82C0.c) | a routine with two tests | `0x2A82C0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A83A0.c`](text/sub_2A83A0.c) | a routine with three tests | `0x2A83A0` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2A8708.c`](text/sub_2A8708.c) | a routine with three tests | `0x2A8708` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2A8848.c`](text/sub_2A8848.c) | a routine with two tests | `0x2A8848` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2A8970.c`](text/sub_2A8970.c) | a routine with three tests | `0x2A8970` | - | 384 | **byte-exact on the disc** |
| [`text/sub_2A8AF0.c`](text/sub_2A8AF0.c) | a routine with two tests | `0x2A8AF0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2A95F8.c`](text/sub_2A95F8.c) | a routine with two tests | `0x2A95F8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A9828.c`](text/sub_2A9828.c) | a routine with three tests | `0x2A9828` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2A9AB8.c`](text/sub_2A9AB8.c) | a routine with two tests | `0x2A9AB8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2A9B98.c`](text/sub_2A9B98.c) | a routine with three tests | `0x2A9B98` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2A9E20.c`](text/sub_2A9E20.c) | a routine with three tests | `0x2A9E20` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2AA0A8.c`](text/sub_2AA0A8.c) | a routine with three tests | `0x2AA0A8` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2AA418.c`](text/sub_2AA418.c) | a routine with two tests | `0x2AA418` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AA4F8.c`](text/sub_2AA4F8.c) | a routine with three tests | `0x2AA4F8` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2AABF8.c`](text/sub_2AABF8.c) | a routine with two tests | `0x2AABF8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AACF0.c`](text/sub_2AACF0.c) | a routine with two tests | `0x2AACF0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AADD0.c`](text/sub_2AADD0.c) | a routine with two tests | `0x2AADD0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AAEB0.c`](text/sub_2AAEB0.c) | a routine with two tests | `0x2AAEB0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AAF90.c`](text/sub_2AAF90.c) | a routine with two tests | `0x2AAF90` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AB438.c`](text/sub_2AB438.c) | a routine with two tests | `0x2AB438` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AB518.c`](text/sub_2AB518.c) | a routine with three tests | `0x2AB518` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2AB7F0.c`](text/sub_2AB7F0.c) | a routine with three tests | `0x2AB7F0` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2AC1C8.c`](text/sub_2AC1C8.c) | a routine with two tests | `0x2AC1C8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AC2A8.c`](text/sub_2AC2A8.c) | a routine with two tests | `0x2AC2A8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AC520.c`](text/sub_2AC520.c) | a routine with two tests | `0x2AC520` | - | 256 | **byte-exact on the disc** |
| [`text/sub_2AC990.c`](text/sub_2AC990.c) | a routine with two tests | `0x2AC990` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2ACA88.c`](text/sub_2ACA88.c) | a routine with two tests | `0x2ACA88` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2ACB80.c`](text/sub_2ACB80.c) | a routine with two tests | `0x2ACB80` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2ACC60.c`](text/sub_2ACC60.c) | a routine with two tests | `0x2ACC60` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2ACE20.c`](text/sub_2ACE20.c) | a routine with two tests | `0x2ACE20` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AD230.c`](text/sub_2AD230.c) | a routine with two tests | `0x2AD230` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2AD358.c`](text/sub_2AD358.c) | a routine with two tests | `0x2AD358` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2ADA28.c`](text/sub_2ADA28.c) | a routine with two tests | `0x2ADA28` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2ADB08.c`](text/sub_2ADB08.c) | a routine with three tests | `0x2ADB08` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2AE018.c`](text/sub_2AE018.c) | a routine with two tests | `0x2AE018` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AE110.c`](text/sub_2AE110.c) | a routine with two tests | `0x2AE110` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AE600.c`](text/sub_2AE600.c) | a routine with two tests | `0x2AE600` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AE788.c`](text/sub_2AE788.c) | a routine with one test | `0x2AE788` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2AE840.c`](text/sub_2AE840.c) | a routine with two tests | `0x2AE840` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AE938.c`](text/sub_2AE938.c) | a routine with two tests | `0x2AE938` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AEA18.c`](text/sub_2AEA18.c) | a routine with two tests | `0x2AEA18` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AEB10.c`](text/sub_2AEB10.c) | a routine with two tests | `0x2AEB10` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AED80.c`](text/sub_2AED80.c) | a routine with two tests | `0x2AED80` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AEE78.c`](text/sub_2AEE78.c) | a routine with two tests | `0x2AEE78` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AEF58.c`](text/sub_2AEF58.c) | a routine with two tests | `0x2AEF58` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2AF3D8.c`](text/sub_2AF3D8.c) | a routine with two tests | `0x2AF3D8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AF4B8.c`](text/sub_2AF4B8.c) | a routine with two tests | `0x2AF4B8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2AF650.c`](text/sub_2AF650.c) | a routine with two tests | `0x2AF650` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B04F8.c`](text/sub_2B04F8.c) | a routine with two tests | `0x2B04F8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B05F0.c`](text/sub_2B05F0.c) | a routine with two tests | `0x2B05F0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B06D0.c`](text/sub_2B06D0.c) | a routine with three tests | `0x2B06D0` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2B0808.c`](text/sub_2B0808.c) | a routine with two tests | `0x2B0808` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B0FA0.c`](text/sub_2B0FA0.c) | a routine with two tests | `0x2B0FA0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B1198.c`](text/sub_2B1198.c) | a routine with three tests | `0x2B1198` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2B12D0.c`](text/sub_2B12D0.c) | a routine with two tests | `0x2B12D0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B13B0.c`](text/sub_2B13B0.c) | a routine with two tests | `0x2B13B0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2B14D8.c`](text/sub_2B14D8.c) | a routine with two tests | `0x2B14D8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B15B8.c`](text/sub_2B15B8.c) | a routine with two tests | `0x2B15B8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B1698.c`](text/sub_2B1698.c) | a routine with two tests | `0x2B1698` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B1778.c`](text/sub_2B1778.c) | a routine with three tests | `0x2B1778` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2B1A18.c`](text/sub_2B1A18.c) | a routine with two tests | `0x2B1A18` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B1B10.c`](text/sub_2B1B10.c) | a routine with three tests | `0x2B1B10` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2B1F28.c`](text/sub_2B1F28.c) | a routine with three tests | `0x2B1F28` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2B2060.c`](text/sub_2B2060.c) | a routine with two tests | `0x2B2060` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B2258.c`](text/sub_2B2258.c) | a routine with three tests | `0x2B2258` | - | 312 | **byte-exact on the disc** |
| [`text/sub_2B2688.c`](text/sub_2B2688.c) | a routine with one test | `0x2B2688` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2B2740.c`](text/sub_2B2740.c) | a routine with one test | `0x2B2740` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2B2E20.c`](text/sub_2B2E20.c) | a routine with one test | `0x2B2E20` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2B2ED0.c`](text/sub_2B2ED0.c) | a routine with two tests | `0x2B2ED0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B3220.c`](text/sub_2B3220.c) | a routine with two tests | `0x2B3220` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B39F0.c`](text/sub_2B39F0.c) | a routine with two tests | `0x2B39F0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B3C38.c`](text/sub_2B3C38.c) | a routine with two tests | `0x2B3C38` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2B3D60.c`](text/sub_2B3D60.c) | a routine with two tests | `0x2B3D60` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2B4A38.c`](text/sub_2B4A38.c) | a routine with one test | `0x2B4A38` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2B4EB0.c`](text/sub_2B4EB0.c) | a routine with two tests | `0x2B4EB0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B5150.c`](text/sub_2B5150.c) | a routine with one test | `0x2B5150` | - | 184 | **byte-exact on the disc** |
| [`text/sub_2B52B0.c`](text/sub_2B52B0.c) | a routine with two tests | `0x2B52B0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B53A8.c`](text/sub_2B53A8.c) | a routine with two tests | `0x2B53A8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B54A0.c`](text/sub_2B54A0.c) | a routine with two tests | `0x2B54A0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B5598.c`](text/sub_2B5598.c) | a routine with three tests | `0x2B5598` | - | 360 | **byte-exact on the disc** |
| [`text/sub_2B5700.c`](text/sub_2B5700.c) | a routine with two tests | `0x2B5700` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B57F8.c`](text/sub_2B57F8.c) | a routine with three tests | `0x2B57F8` | - | 336 | **byte-exact on the disc** |
| [`text/sub_2B5948.c`](text/sub_2B5948.c) | a routine with three tests | `0x2B5948` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2B5A88.c`](text/sub_2B5A88.c) | a routine with two tests | `0x2B5A88` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B5B80.c`](text/sub_2B5B80.c) | a routine with two tests | `0x2B5B80` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B5C78.c`](text/sub_2B5C78.c) | a routine with two tests | `0x2B5C78` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B5D70.c`](text/sub_2B5D70.c) | a routine with two tests | `0x2B5D70` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B5E68.c`](text/sub_2B5E68.c) | a routine with three tests | `0x2B5E68` | - | 336 | **byte-exact on the disc** |
| [`text/sub_2B5FB8.c`](text/sub_2B5FB8.c) | a routine with two tests | `0x2B5FB8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B6098.c`](text/sub_2B6098.c) | a routine with two tests | `0x2B6098` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B64B8.c`](text/sub_2B64B8.c) | a routine with two tests | `0x2B64B8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B6D10.c`](text/sub_2B6D10.c) | a routine with two tests | `0x2B6D10` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B7100.c`](text/sub_2B7100.c) | a routine with three tests | `0x2B7100` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2B74A0.c`](text/sub_2B74A0.c) | a routine with two tests | `0x2B74A0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B7878.c`](text/sub_2B7878.c) | a routine with two tests | `0x2B7878` | - | 368 | **byte-exact on the disc** |
| [`text/sub_2B79E8.c`](text/sub_2B79E8.c) | a routine with two tests | `0x2B79E8` | - | 368 | **byte-exact on the disc** |
| [`text/sub_2B7B58.c`](text/sub_2B7B58.c) | a routine with two tests | `0x2B7B58` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2B7C80.c`](text/sub_2B7C80.c) | a routine with two tests | `0x2B7C80` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B7D60.c`](text/sub_2B7D60.c) | a routine with two tests | `0x2B7D60` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B80A8.c`](text/sub_2B80A8.c) | a routine with two tests | `0x2B80A8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B81A0.c`](text/sub_2B81A0.c) | a routine with two tests | `0x2B81A0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B8280.c`](text/sub_2B8280.c) | a routine with two tests | `0x2B8280` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B8490.c`](text/sub_2B8490.c) | a routine with two tests | `0x2B8490` | - | 448 | **byte-exact on the disc** |
| [`text/sub_2B8EA8.c`](text/sub_2B8EA8.c) | a routine with two tests | `0x2B8EA8` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2B8FD0.c`](text/sub_2B8FD0.c) | a routine with two tests | `0x2B8FD0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B9310.c`](text/sub_2B9310.c) | a routine with two tests | `0x2B9310` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B93F0.c`](text/sub_2B93F0.c) | a routine with two tests | `0x2B93F0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2B97A0.c`](text/sub_2B97A0.c) | a routine with two tests | `0x2B97A0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2B9A20.c`](text/sub_2B9A20.c) | a routine with three tests | `0x2B9A20` | - | 392 | **byte-exact on the disc** |
| [`text/sub_2BA318.c`](text/sub_2BA318.c) | a routine with two tests | `0x2BA318` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BAFE8.c`](text/sub_2BAFE8.c) | a routine with two tests | `0x2BAFE8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BC048.c`](text/sub_2BC048.c) | a routine with two tests | `0x2BC048` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BC128.c`](text/sub_2BC128.c) | a routine with two tests | `0x2BC128` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BC590.c`](text/sub_2BC590.c) | a routine with one test | `0x2BC590` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2BCDA0.c`](text/sub_2BCDA0.c) | a routine with one test | `0x2BCDA0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2BD598.c`](text/sub_2BD598.c) | a routine with two tests | `0x2BD598` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BD690.c`](text/sub_2BD690.c) | a routine with two tests | `0x2BD690` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BD770.c`](text/sub_2BD770.c) | a routine with two tests | `0x2BD770` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BD850.c`](text/sub_2BD850.c) | a routine with two tests | `0x2BD850` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BD948.c`](text/sub_2BD948.c) | a routine with two tests | `0x2BD948` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BDA40.c`](text/sub_2BDA40.c) | a routine with two tests | `0x2BDA40` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BDC50.c`](text/sub_2BDC50.c) | a routine with two tests | `0x2BDC50` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BDD48.c`](text/sub_2BDD48.c) | a routine with two tests | `0x2BDD48` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2BDE70.c`](text/sub_2BDE70.c) | a routine with two tests | `0x2BDE70` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2BDF98.c`](text/sub_2BDF98.c) | a routine with two tests | `0x2BDF98` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BE090.c`](text/sub_2BE090.c) | a routine with two tests | `0x2BE090` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BE188.c`](text/sub_2BE188.c) | a routine with two tests | `0x2BE188` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BE280.c`](text/sub_2BE280.c) | a routine with two tests | `0x2BE280` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2BE4D8.c`](text/sub_2BE4D8.c) | a routine with two tests | `0x2BE4D8` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2BE730.c`](text/sub_2BE730.c) | a routine with two tests | `0x2BE730` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BE810.c`](text/sub_2BE810.c) | a routine with two tests | `0x2BE810` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BE908.c`](text/sub_2BE908.c) | a routine with two tests | `0x2BE908` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BEA00.c`](text/sub_2BEA00.c) | a routine with two tests | `0x2BEA00` | - | 400 | **byte-exact on the disc** |
| [`text/sub_2BECE0.c`](text/sub_2BECE0.c) | a routine with three tests | `0x2BECE0` | - | 320 | **byte-exact on the disc** |
| [`text/sub_2BEE20.c`](text/sub_2BEE20.c) | a routine with two tests | `0x2BEE20` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BEF00.c`](text/sub_2BEF00.c) | a routine with three tests | `0x2BEF00` | - | 360 | **byte-exact on the disc** |
| [`text/sub_2BF068.c`](text/sub_2BF068.c) | a routine with three tests | `0x2BF068` | - | 392 | **byte-exact on the disc** |
| [`text/sub_2BF1F0.c`](text/sub_2BF1F0.c) | a routine with three tests | `0x2BF1F0` | - | 392 | **byte-exact on the disc** |
| [`text/sub_2BF5C0.c`](text/sub_2BF5C0.c) | a routine with two tests | `0x2BF5C0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BF6B8.c`](text/sub_2BF6B8.c) | a routine with two tests | `0x2BF6B8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BF7B0.c`](text/sub_2BF7B0.c) | a routine with two tests | `0x2BF7B0` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BF8A8.c`](text/sub_2BF8A8.c) | a routine with two tests | `0x2BF8A8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2BF9A0.c`](text/sub_2BF9A0.c) | a routine with two tests | `0x2BF9A0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BFB98.c`](text/sub_2BFB98.c) | a routine with two tests | `0x2BFB98` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2BFC78.c`](text/sub_2BFC78.c) | a routine with two tests | `0x2BFC78` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C0398.c`](text/sub_2C0398.c) | a routine with two tests | `0x2C0398` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C0490.c`](text/sub_2C0490.c) | a routine with two tests | `0x2C0490` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C0570.c`](text/sub_2C0570.c) | a routine with two tests | `0x2C0570` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C0B10.c`](text/sub_2C0B10.c) | a routine with two tests | `0x2C0B10` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C0D68.c`](text/sub_2C0D68.c) | a routine with two tests | `0x2C0D68` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C0E90.c`](text/sub_2C0E90.c) | a routine with two tests | `0x2C0E90` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C0F88.c`](text/sub_2C0F88.c) | a routine with two tests | `0x2C0F88` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C1068.c`](text/sub_2C1068.c) | a routine with two tests | `0x2C1068` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C1148.c`](text/sub_2C1148.c) | a routine with two tests | `0x2C1148` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C1228.c`](text/sub_2C1228.c) | a routine with two tests | `0x2C1228` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C1308.c`](text/sub_2C1308.c) | a routine with two tests | `0x2C1308` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C13E8.c`](text/sub_2C13E8.c) | a routine with two tests | `0x2C13E8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C1CA0.c`](text/sub_2C1CA0.c) | a routine with two tests | `0x2C1CA0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C1DC8.c`](text/sub_2C1DC8.c) | a routine with two tests | `0x2C1DC8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C1EC0.c`](text/sub_2C1EC0.c) | a routine with two tests | `0x2C1EC0` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C1FE8.c`](text/sub_2C1FE8.c) | a routine with two tests | `0x2C1FE8` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C2400.c`](text/sub_2C2400.c) | a routine with two tests | `0x2C2400` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C24E0.c`](text/sub_2C24E0.c) | a routine with two tests | `0x2C24E0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C2D28.c`](text/sub_2C2D28.c) | a routine with two tests | `0x2C2D28` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C2E50.c`](text/sub_2C2E50.c) | a routine with two tests | `0x2C2E50` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C3A88.c`](text/sub_2C3A88.c) | a routine with two tests | `0x2C3A88` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C3B68.c`](text/sub_2C3B68.c) | a routine with two tests | `0x2C3B68` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C3C60.c`](text/sub_2C3C60.c) | a routine with two tests | `0x2C3C60` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C3D88.c`](text/sub_2C3D88.c) | a routine with two tests | `0x2C3D88` | - | 296 | **byte-exact on the disc** |
| [`text/sub_2C3EB0.c`](text/sub_2C3EB0.c) | a routine with two tests | `0x2C3EB0` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C3F90.c`](text/sub_2C3F90.c) | a routine with two tests | `0x2C3F90` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C4070.c`](text/sub_2C4070.c) | a routine with two tests | `0x2C4070` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C4230.c`](text/sub_2C4230.c) | a routine with two tests | `0x2C4230` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C6478.c`](text/sub_2C6478.c) | a routine with two tests | `0x2C6478` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C6A90.c`](text/sub_2C6A90.c) | a routine with two tests | `0x2C6A90` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C7240.c`](text/sub_2C7240.c) | a routine with two tests | `0x2C7240` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C7338.c`](text/sub_2C7338.c) | a routine with two tests | `0x2C7338` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C7430.c`](text/sub_2C7430.c) | a routine with two tests | `0x2C7430` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C7528.c`](text/sub_2C7528.c) | a routine with two tests | `0x2C7528` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C8390.c`](text/sub_2C8390.c) | a routine with two tests | `0x2C8390` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2C8888.c`](text/sub_2C8888.c) | a routine with one test | `0x2C8888` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2C8950.c`](text/sub_2C8950.c) | a routine with one test | `0x2C8950` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2C8B18.c`](text/sub_2C8B18.c) | a routine with one test | `0x2C8B18` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2C9E18.c`](text/sub_2C9E18.c) | a routine with two tests | `0x2C9E18` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C9EF8.c`](text/sub_2C9EF8.c) | a routine with two tests | `0x2C9EF8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2C9FD8.c`](text/sub_2C9FD8.c) | a routine with two tests | `0x2C9FD8` | - | 224 | **byte-exact on the disc** |
| [`text/sub_2CA2F8.c`](text/sub_2CA2F8.c) | a routine with one test | `0x2CA2F8` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2CA3C0.c`](text/sub_2CA3C0.c) | a routine with one test | `0x2CA3C0` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2CAE08.c`](text/sub_2CAE08.c) | a routine with one test | `0x2CAE08` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2CB358.c`](text/sub_2CB358.c) | a routine with one test | `0x2CB358` | - | 200 | **byte-exact on the disc** |
| [`text/sub_2CB420.c`](text/sub_2CB420.c) | a routine with one test | `0x2CB420` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2CB4D0.c`](text/sub_2CB4D0.c) | a routine with one test | `0x2CB4D0` | - | 168 | **byte-exact on the disc** |
| [`text/sub_2CB608.c`](text/sub_2CB608.c) | a routine with one test | `0x2CB608` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2CB6B8.c`](text/sub_2CB6B8.c) | a routine with one test | `0x2CB6B8` | - | 176 | **byte-exact on the disc** |
| [`text/sub_2CB768.c`](text/sub_2CB768.c) | a routine with two tests | `0x2CB768` | - | 360 | **byte-exact on the disc** |
| [`text/sub_2CB8D0.c`](text/sub_2CB8D0.c) | a routine with two tests | `0x2CB8D0` | - | 360 | **byte-exact on the disc** |
| [`text/sub_2CC4E8.c`](text/sub_2CC4E8.c) | a routine with two tests | `0x2CC4E8` | - | 248 | **byte-exact on the disc** |
| [`text/sub_2CC5E0.c`](text/sub_2CC5E0.c) | a routine with two tests | `0x2CC5E0` | - | 280 | **byte-exact on the disc** |
| [`text/sub_2CCA20.c`](text/sub_2CCA20.c) | a routine with two tests | `0x2CCA20` | - | 280 | **byte-exact on the disc** |
| [`text/sub_2FE020.c`](text/sub_2FE020.c) | a routine with three tests | `0x2FE020` | - | 200 | **byte-exact on the disc** |
| [`text/sub_39C1F8.c`](text/sub_39C1F8.c) | a routine with one test | `0x39C1F8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39C2B0.c`](text/sub_39C2B0.c) | a routine with one test | `0x39C2B0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39C410.c`](text/sub_39C410.c) | a routine with one test | `0x39C410` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39C570.c`](text/sub_39C570.c) | a routine with one test | `0x39C570` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39C6C0.c`](text/sub_39C6C0.c) | a routine with one test | `0x39C6C0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39C820.c`](text/sub_39C820.c) | a routine with one test | `0x39C820` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39C980.c`](text/sub_39C980.c) | a routine with one test | `0x39C980` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39CB88.c`](text/sub_39CB88.c) | a routine with one test | `0x39CB88` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39CCE8.c`](text/sub_39CCE8.c) | a routine with one test | `0x39CCE8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39CE48.c`](text/sub_39CE48.c) | a routine with one test | `0x39CE48` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39CFA8.c`](text/sub_39CFA8.c) | a routine with one test | `0x39CFA8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_39D108.c`](text/sub_39D108.c) | a routine with one test | `0x39D108` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D258.c`](text/sub_39D258.c) | a routine with one test | `0x39D258` | - | 168 | **byte-exact on the disc** |
| [`text/sub_39D3A8.c`](text/sub_39D3A8.c) | a routine with one test | `0x39D3A8` | - | 168 | **byte-exact on the disc** |
| [`text/sub_3A2658.c`](text/sub_3A2658.c) | a routine with one test | `0x3A2658` | - | 176 | **byte-exact on the disc** |
| [`text/sub_501AC0.c`](text/sub_501AC0.c) | an accessor with one test | `0x501AC0` | - | 96 | **byte-exact on the disc** |
| [`text/sub_5FBDC8.c`](text/sub_5FBDC8.c) | an accessor with one test | `0x5FBDC8` | - | 152 | **byte-exact on the disc** |
| [`text/sub_634A68.c`](text/sub_634A68.c) | a routine with one test | `0x634A68` | - | 176 | **byte-exact on the disc** |
| [`text/sub_634BA8.c`](text/sub_634BA8.c) | a routine with one test | `0x634BA8` | - | 184 | **byte-exact on the disc** |
| [`text/sub_634DB0.c`](text/sub_634DB0.c) | a routine with one test | `0x634DB0` | - | 176 | **byte-exact on the disc** |
| [`text/sub_634E60.c`](text/sub_634E60.c) | a routine with one test | `0x634E60` | - | 168 | **byte-exact on the disc** |
| [`text/sub_635948.c`](text/sub_635948.c) | a routine with one test | `0x635948` | - | 184 | **byte-exact on the disc** |
| [`text/sub_695208.c`](text/sub_695208.c) | a routine with one test | `0x695208` | - | 208 | **byte-exact on the disc** |
| [`text/sub_5D500.c`](text/sub_5D500.c) | a routine with one test | `0x5D500` | - | 152 | **byte-exact on the disc** |
| [`text/sub_140E30.c`](text/sub_140E30.c) | a routine with two tests | `0x140E30` | - | 208 | **byte-exact on the disc** |
| [`text/sub_179320.c`](text/sub_179320.c) | a routine with three tests | `0x179320` | - | 224 | **byte-exact on the disc** |
| [`text/sub_1D03D0.c`](text/sub_1D03D0.c) | an accessor with a loop and one test | `0x1D03D0` | - | 80 | **byte-exact on the disc** |
| [`text/sub_384450.c`](text/sub_384450.c) | a routine with two tests | `0x384450` | - | 240 | **byte-exact on the disc** |
| [`text/sub_4A63F0.c`](text/sub_4A63F0.c) | a setter with one test | `0x4A63F0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_5ACDE0.c`](text/sub_5ACDE0.c) | an accessor with one test | `0x5ACDE0` | - | 104 | **byte-exact on the disc** |
| [`text/sub_6CC5C0.c`](text/sub_6CC5C0.c) | an accessor with five tests | `0x6CC5C0` | - | 160 | **byte-exact on the disc** |
| [`text/sub_8291F8.c`](text/sub_8291F8.c) | an accessor with three tests | `0x8291F8` | - | 96 | **byte-exact on the disc** |
| [`text/unit_100760.c`](text/unit_100760.c) | three functions of one source file | `0x100760`, `0x100988`, `0x100A40` | - | 504 | **byte-exact on the disc** |
| [`text/unit_100C30.c`](text/unit_100C30.c) | four functions of one source file | `0x100C30`, `0x100CB0`, `0x100FB0`, `0x101068` | - | 648 | **byte-exact on the disc** |
| [`text/unit_101AC0.c`](text/unit_101AC0.c) | three functions of one source file | `0x101AC0`, `0x101B78`, `0x101C30` | - | 496 | **byte-exact on the disc** |
| [`text/unit_102628.c`](text/unit_102628.c) | three functions of one source file | `0x102628`, `0x102758`, `0x102810` | - | 504 | **byte-exact on the disc** |
| [`text/unit_102908.c`](text/unit_102908.c) | three functions of one source file | `0x102908`, `0x102978`, `0x102A30` | - | 444 | **byte-exact on the disc** |
| [`text/unit_102D48.c`](text/unit_102D48.c) | three functions of one source file | `0x102D48`, `0x102F98`, `0x103050` | - | 504 | **byte-exact on the disc** |
| [`text/unit_104D68.c`](text/unit_104D68.c) | four functions of one source file | `0x104D68`, `0x104DE8`, `0x105338`, `0x1053F0` | - | 648 | **byte-exact on the disc** |
| [`text/unit_1054F8.c`](text/unit_1054F8.c) | three functions of one source file | `0x1054F8`, `0x105628`, `0x1056E0` | - | 504 | **byte-exact on the disc** |
| [`text/unit_1057E0.c`](text/unit_1057E0.c) | three functions of one source file | `0x1057E0`, `0x105850`, `0x105908` | - | 444 | **byte-exact on the disc** |
| [`text/unit_106D38.c`](text/unit_106D38.c) | three functions of one source file | `0x106D38`, `0x107648`, `0x107700` | - | 468 | **byte-exact on the disc** |
| [`text/unit_108B90.c`](text/unit_108B90.c) | three functions of one source file | `0x108B90`, `0x1090F0`, `0x1091A8` | - | 496 | **byte-exact on the disc** |
| [`text/unit_116950.c`](text/unit_116950.c) | three functions of one source file | `0x116950`, `0x116E48`, `0x116F00` | - | 496 | **byte-exact on the disc** |
| [`text/unit_117100.c`](text/unit_117100.c) | four functions of one source file | `0x117100`, `0x117180`, `0x117668`, `0x117720` | - | 648 | **byte-exact on the disc** |
| [`text/unit_117828.c`](text/unit_117828.c) | three functions of one source file | `0x117828`, `0x117958`, `0x117A10` | - | 504 | **byte-exact on the disc** |
| [`text/unit_117B10.c`](text/unit_117B10.c) | two functions of one source file | `0x117B10`, `0x117BB0` | - | 196 | **byte-exact on the disc** |
| [`text/unit_1190F0.c`](text/unit_1190F0.c) | three functions of one source file | `0x1190F0`, `0x119B48`, `0x119C00` | - | 496 | **byte-exact on the disc** |
| [`text/unit_11AE70.c`](text/unit_11AE70.c) | three functions of one source file | `0x11AE70`, `0x11B7A8`, `0x11B878` | - | 468 | **byte-exact on the disc** |
| [`text/unit_133838.c`](text/unit_133838.c) | three functions of one source file | `0x133838`, `0x133D40`, `0x133DF8` | - | 496 | **byte-exact on the disc** |
| [`text/unit_135130.c`](text/unit_135130.c) | three functions of one source file | `0x135130`, `0x135260`, `0x135318` | - | 504 | **byte-exact on the disc** |
| [`text/unit_135D00.c`](text/unit_135D00.c) | three functions of one source file | `0x135D00`, `0x136360`, `0x136418` | - | 496 | **byte-exact on the disc** |
| [`text/unit_136F90.c`](text/unit_136F90.c) | three functions of one source file | `0x136F90`, `0x137048`, `0x137100` | - | 496 | **byte-exact on the disc** |
| [`text/unit_138A38.c`](text/unit_138A38.c) | four functions of one source file | `0x138A38`, `0x138AB8`, `0x138BA0`, `0x138C58` | - | 680 | **byte-exact on the disc** |
| [`text/unit_1393D8.c`](text/unit_1393D8.c) | two functions of one source file | `0x1393D8`, `0x139490` | - | 368 | **byte-exact on the disc** |
| [`text/unit_139548.c`](text/unit_139548.c) | two functions of one source file | `0x139548`, `0x139768` | - | 500 | **byte-exact on the disc** |
| [`text/unit_13BE48.c`](text/unit_13BE48.c) | four functions of one source file | `0x13BE48`, `0x13BEC8`, `0x13BFB0`, `0x13C068` | - | 680 | **byte-exact on the disc** |
| [`text/unit_141A20.c`](text/unit_141A20.c) | four functions of one source file | `0x141A20`, `0x141F18`, `0x141FD0`, `0x142088` | - | 704 | **byte-exact on the disc** |
| [`text/unit_1422A0.c`](text/unit_1422A0.c) | four functions of one source file | `0x1422A0`, `0x142320`, `0x142880`, `0x142938` | - | 648 | **byte-exact on the disc** |
| [`text/unit_147A60.c`](text/unit_147A60.c) | three functions of one source file | `0x147A60`, `0x147B90`, `0x147C48` | - | 504 | **byte-exact on the disc** |
| [`text/unit_148C68.c`](text/unit_148C68.c) | three functions of one source file | `0x148C68`, `0x1496C0`, `0x149778` | - | 496 | **byte-exact on the disc** |
| [`text/unit_1535F8.c`](text/unit_1535F8.c) | three functions of one source file | `0x1535F8`, `0x153B00`, `0x153BB8` | - | 496 | **byte-exact on the disc** |
| [`text/unit_154470.c`](text/unit_154470.c) | two functions of one source file | `0x154470`, `0x154528` | - | 220 | **byte-exact on the disc** |
| [`text/unit_157BB0.c`](text/unit_157BB0.c) | three functions of one source file | `0x157BB0`, `0x158040`, `0x1580F8` | - | 496 | **byte-exact on the disc** |
| [`text/unit_158270.c`](text/unit_158270.c) | three functions of one source file | `0x158270`, `0x159280`, `0x159338` | - | 496 | **byte-exact on the disc** |
| [`text/unit_15B510.c`](text/unit_15B510.c) | three functions of one source file | `0x15B510`, `0x15BAD8`, `0x15BB90` | - | 496 | **byte-exact on the disc** |
| [`text/unit_15F9C0.c`](text/unit_15F9C0.c) | three functions of one source file | `0x15F9C0`, `0x160050`, `0x160108` | - | 496 | **byte-exact on the disc** |
| [`text/unit_1614B0.c`](text/unit_1614B0.c) | four functions of one source file | `0x1614B0`, `0x161520`, `0x1615D8`, `0x161690` | - | 684 | **byte-exact on the disc** |
| [`text/unit_162098.c`](text/unit_162098.c) | four functions of one source file | `0x162098`, `0x162590`, `0x162648`, `0x162700` | - | 704 | **byte-exact on the disc** |
| [`text/unit_1628F0.c`](text/unit_1628F0.c) | four functions of one source file | `0x1628F0`, `0x162970`, `0x162E58`, `0x162F10` | - | 648 | **byte-exact on the disc** |
| [`text/unit_167660.c`](text/unit_167660.c) | three functions of one source file | `0x167660`, `0x1680A0`, `0x168158` | - | 496 | **byte-exact on the disc** |
| [`text/unit_DCA60.c`](text/unit_DCA60.c) | two functions of one source file | `0xDCA60`, `0xDCB18` | - | 220 | **byte-exact on the disc** |
| [`text/unit_DD730.c`](text/unit_DD730.c) | two functions of one source file | `0xDD730`, `0xDD7F8` | - | 236 | **byte-exact on the disc** |
| [`text/unit_F2EB8.c`](text/unit_F2EB8.c) | three functions of one source file | `0xF2EB8`, `0xF2F38`, `0xF2FF0` | - | 388 | **byte-exact on the disc** |
| [`text/unit_F50A0.c`](text/unit_F50A0.c) | three functions of one source file | `0xF50A0`, `0xF5250`, `0xF5308` | - | 496 | **byte-exact on the disc** |
| [`text/unit_F88B8.c`](text/unit_F88B8.c) | three functions of one source file | `0xF88B8`, `0xF8970`, `0xF8A28` | - | 496 | **byte-exact on the disc** |
| [`text/unit_F9050.c`](text/unit_F9050.c) | three functions of one source file | `0xF9050`, `0xF98E8`, `0xF99A0` | - | 468 | **byte-exact on the disc** |
| [`text/unit_48D748.cpp`](text/unit_48D748.cpp) | static SPU job registration and its two callers (C++) | `0x48D748`, `0x48D800`, `0x48D810` | - | 216 | **byte-exact on the disc** |
| [`text/unit_4BE000.cpp`](text/unit_4BE000.cpp) | static SPU job registration and its two callers (C++) | `0x4BE000`, `0x4BE0B8`, `0x4BE0C8` | - | 216 | **byte-exact on the disc** |
| [`text/unit_557A20.cpp`](text/unit_557A20.cpp) | static SPU job registration and its two callers (C++) | `0x557A20`, `0x557AD8`, `0x557AE8` | - | 216 | **byte-exact on the disc** |
| [`text/unit_5BDAE0.cpp`](text/unit_5BDAE0.cpp) | static SPU job registration and its two callers (C++) | `0x5BDAE0`, `0x5BDB98`, `0x5BDBA8` | - | 216 | **byte-exact on the disc** |
| [`text/unit_5C98F0.cpp`](text/unit_5C98F0.cpp) | static SPU job registration and its two callers (C++) | `0x5C98F0`, `0x5C99A8`, `0x5C99B8` | - | 216 | **byte-exact on the disc** |
| [`text/unit_5CDC70.cpp`](text/unit_5CDC70.cpp) | static SPU job registration and its two callers (C++) | `0x5CDC70`, `0x5CDD28`, `0x5CDD38` | - | 216 | **byte-exact on the disc** |
| [`text/unit_5CB898.cpp`](text/unit_5CB898.cpp) | static SPU registration and its two callers (C++) | `0x5CB898`, `0x5CB950`, `0x5CB960` | - | 216 | **byte-exact on the disc** |
| [`text/unit_595308.cpp`](text/unit_595308.cpp) | static SPU registration and its two callers (C++) | `0x595308`, `0x5953D8`, `0x5953E8` | - | 240 | **byte-exact on the disc** |
| [`text/unit_6076B8.cpp`](text/unit_6076B8.cpp) | static SPU registration and its two callers (C++) | `0x6076B8`, `0x607788`, `0x607798` | - | 240 | **byte-exact on the disc** |
| [`text/unit_608AB8.cpp`](text/unit_608AB8.cpp) | static SPU registration and its two callers (C++) | `0x608AB8`, `0x608B88`, `0x608B98` | - | 240 | **byte-exact on the disc** |
| [`text/unit_5BC838.cpp`](text/unit_5BC838.cpp) | static SPU registration and its two callers (C++) | `0x5BC838`, `0x5BC8F8`, `0x5BC908` | - | 224 | **byte-exact on the disc** |
| [`text/unit_5CFC58.cpp`](text/unit_5CFC58.cpp) | static SPU registration and its two callers (C++) | `0x5CFC58`, `0x5CFD38`, `0x5CFD48` | - | 256 | **byte-exact on the disc** |
| [`text/unit_5C1E80.cpp`](text/unit_5C1E80.cpp) | static SPU registration and its two callers (C++) | `0x5C1E80`, `0x5C1F88`, `0x5C1F98` | - | 296 | **byte-exact on the disc** |
| [`text/unit_5EF558.cpp`](text/unit_5EF558.cpp) | static SPU registration and its two callers (C++) | `0x5EF558`, `0x5EF640`, `0x5EF650` | - | 264 | **byte-exact on the disc** |
| [`text/unit_5FB1E8.cpp`](text/unit_5FB1E8.cpp) | static SPU registration and its two callers (C++) | `0x5FB1E8`, `0x5FB2D0`, `0x5FB2E0` | - | 264 | **byte-exact on the disc** |
| [`text/unit_51F6F0.cpp`](text/unit_51F6F0.cpp) | two SPU registrations and their callers (C++) | `0x51F6F0`, `0x51F808`, `0x51F818` | - | 312 | **byte-exact on the disc** |
| [`text/sub_5AAEA0.c`](text/sub_5AAEA0.c) | the parameter block of a raw SPU image | `0x5AAEA0` | - | 100 | **byte-exact on the disc** |
| [`text/sub_5AB198.c`](text/sub_5AB198.c) | set up a raw SPU instance | `0x5AB198` | - | 224 | **byte-exact on the disc** |
| [`text/sub_6D4D8.c`](text/sub_6D4D8.c) | follow-camera yaw rate | `0x6D4D8` | - | 112 | **byte-exact on the disc** |
| [`text/sub_6D548.c`](text/sub_6D548.c) | follow-camera pitch target | `0x6D548` | - | 200 | **byte-exact on the disc** |
| [`text/sub_6670C8.cpp`](text/sub_6670C8.cpp) | Run a string as the Lua chunk named execute | `0x6670C8` | - | 236 | **byte-exact on the disc** |
| [`text/sub_667290.c`](text/sub_667290.c) | Read the execute input once | `0x667290` | - | 144 | **byte-exact on the disc** |
| [`text/sub_6685F0.c`](text/sub_6685F0.c) | Transfer values between two Lua stacks | `0x6685F0` | - | 120 | **byte-exact on the disc** |
| [`text/sub_668750.c`](text/sub_668750.c) | Push a number onto the Lua stack | `0x668750` | `0x691254` | 32 | **byte-exact on both** |
| [`text/sub_668770.c`](text/sub_668770.c) | Push a boolean onto the Lua stack | `0x668770` | - | 48 | **byte-exact on the disc** |
| [`text/sub_6687A0.c`](text/sub_6687A0.c) | Push light userdata onto the Lua stack | `0x6687A0` | `0x691528` | 32 | **byte-exact on both** |
| [`text/sub_6687E8.c`](text/sub_6687E8.c) | Push the upvalues of a Lua C closure | `0x6687E8` | - | 232 | **byte-exact on the disc** |
| [`text/sub_6688D0.c`](text/sub_6688D0.c) | Check Lua stack capacity | `0x6688D0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_668988.c`](text/sub_668988.c) | Copy a Lua value to the top of the stack | `0x668988` | - | 112 | **byte-exact on the disc** |
| [`text/sub_668D58.c`](text/sub_668D58.c) | Load a Lua chunk through a reader | `0x668D58` | - | 160 | **byte-exact on the disc** |
| [`text/sub_669090.c`](text/sub_669090.c) | Call a Lua function with arguments already on the stack | `0x669090` | - | 64 | **byte-exact on the disc** |
| [`text/sub_6690D0.c`](text/sub_6690D0.c) | Push a new Lua table | `0x6690D0` | - | 140 | **byte-exact on the disc** |
| [`text/sub_6691D8.c`](text/sub_6691D8.c) | Format a string on the Lua stack | `0x6691D8` | - | 140 | **byte-exact on the disc** |
| [`text/sub_6696C8.c`](text/sub_6696C8.c) | Prepare a protected call | `0x6696C8` | - | 288 | **byte-exact on the disc** |
| [`text/sub_66C3B0.c`](text/sub_66C3B0.c) | Push the source location of a Lua frame | `0x66C3B0` | - | 184 | **byte-exact on the disc** |
| [`text/sub_66DE20.c`](text/sub_66DE20.c) | Report the state of a coroutine | `0x66DE20` | - | 320 | **byte-exact on the disc** |
| [`text/sub_66E7C8.c`](text/sub_66E7C8.c) | Check the Lua assertion argument | `0x66E7C8` | - | 176 | **byte-exact on the disc** |
| [`text/unit_671CA8.c`](text/unit_671CA8.c) | Lua protected execution and error handling | `0x671CA8`, `0x671D38`, `0x671DA8`, `0x671F10` | - | 1156 | **byte-exact on the disc** |
| [`text/sub_48E598.c`](text/sub_48E598.c) | store a vector at a byte stride | `0x48E598` | - | 48 | **byte-exact on the disc** |
| [`text/sub_48E878.c`](text/sub_48E878.c) | store a vector at a byte stride | `0x48E878` | - | 56 | **byte-exact on the disc** |
| [`text/sub_4A8038.c`](text/sub_4A8038.c) | clear an aligned vector array and set a flag | `0x4A8038` | - | 84 | **byte-exact on the disc** |
| [`text/sub_6928D0.c`](text/sub_6928D0.c) | find the first matching index | `0x6928D0` | - | 88 | **byte-exact on the disc** |
| [`text/sub_81E8D8.c`](text/sub_81E8D8.c) | length of a prefix excluding a set | `0x81E8D8` | `0x84A000` | 128 | **byte-exact on both** |
| [`text/sub_81F0A0.c`](text/sub_81F0A0.c) | first character from a set | `0x81F0A0` | `0x84A7C8` | 120 | **byte-exact on both** |
| [`text/sub_828498.c`](text/sub_828498.c) | write sixteen hexadecimal digits | `0x828498` | `0x853998` | 72 | **byte-exact on both** |
| [`text/sub_828840.c`](text/sub_828840.c) | length of a prefix in a set | `0x828840` | `0x853D40` | 128 | **byte-exact on both** |
| [`text/sub_82E4B0.c`](text/sub_82E4B0.c) | signed quotient and remainder | `0x82E4B0` | `0x8599B0` | 32 | **byte-exact on both** |
| [`text/sub_830650.c`](text/sub_830650.c) | signed quotient and remainder | `0x830650` | `0x85BB50` | 32 | **byte-exact on both** |
| [`text/sub_CC460.c`](text/sub_CC460.c) | find the first matching index | `0xCC460` | - | 96 | **byte-exact on the disc** |

**9,472 byte-exact bodies on the disc, the target; 780 of them matched in
the package too.**  Since 2026-12-08 the target is the disc's build
(`BCUS98127` v02.00).  The first 100 bodies are matched at their address
in each of the two builds, the package's (`NPUA80965` v01.00) included,
with the same source and the same flags (see
[docs/TARGET.md](../docs/TARGET.md)); so are 191 of the other leaves,
402 of the bodies written from source forms or by the lifter, 47 of
the twins, nine packed-word setters, a four-word packer, three comparisons and four further packed-word functions.  For 15 further functions, the corresponding global is verified through its TOC entry in each build. The other 8,021 are claimed on the
disc only: the column *Package* says `-`.
The aliases of the first 34 keep the package address they were coined
on; [`config/package-to-disc.tsv`](../config/package-to-disc.tsv) gives
every alias its disc address.

**The leaves** (2026-12-08) are the first bodies measured on the disc:
the **leaf** functions, with no frame and no call, so no link step - an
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

**The other leaves** (2026-12-08): the other **357** leaves of those
shapes are promoted - every one of the 423 is now a file - with the same
ten forms and the same header.  They add nothing to what the leaves
teach; they are the count.  **191** of them are placed in the package by the pairing of the
two builds and match there with the same source.  The other **166** are
claimed on the **disc only**: 163 have bytes that begin from 7 to 118
bounded functions in each build (a `return 0` begins 116 on the disc and
118 in the package), and the pairing places none of those copies; three
are unique on the disc and not placed either.  Each of their headers says so,
and gives the disc's proof alone.  The same negative controls fail on
them: a constant moved by one, an offset by four, `int` for `unsigned
int`.

**The first TOC reads, and the sibling's bodies** (2026-12-08): **131**
more, all on the disc only, of two kinds.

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

**`-frename-registers`** (2026-12-08): **108** wrappers, on the disc
only, whose prologue keeps the link register in `r3`, `r4`, `r5` or `r7`
instead of `r0`.  The cause is a flag of their file,
`-frename-registers`: the register-renaming pass moves the prologue's
copy to the first register the arguments leave free, so the register
says how many arguments the wrapper hands on - none, one, two or four -
and the source is written with them.  The same sources without the flag,
or with one argument more, fail on all 108; the compiler is the
unpatched one.  How the flag was found and shown to be a property of the
file is in [docs/COMPILER.md](../docs/COMPILER.md#the-link-register).

**Source forms and the lifter** (2026-12-08): **874** of the functions
`tools/todo.py` calls ready - their calls go to functions of the
catalogue, and they read no global - all byte-exact on the disc, **402**
of them in the package too, of two kinds.  None of them calls a function
of its own file: such a call is a `bl` with no `nop` after it, which
the compiler writes only to a function defined in the same file, and
each file here holds one function.

* **291 from 21 source forms.**  The ready leaves were grouped by their
  instruction words, the immediates masked, and the 21 largest groups
  were each written once, as a form whose offsets and constants are read
  from each member's own words.  Every member of the 21 came out:
  setters (133), fields changed in place (22), accessors (39), lookups
  that return an entry's pointer when its tag matches (81), and tests
  that return 1 or 0 (16).
* **583 from a lifter.**  For the straight-line functions - no branch,
  calls allowed - a tool, now
  [`tools/lift_bodies.py`](../tools/lift_bodies.py), reads the
  instructions as values (an
  argument, a constant, a field at an offset, a call's result) and writes
  them as C, in up to a few hundred variants each: the order of the
  stores, which values are named, the return, the number of each call's
  arguments, the flag.  The variants are compiled in batches and compared
  with the disc, a call by its target; what the screen keeps is written
  as a draft and goes through the gate like any other.  180 leaves came
  out, and 403 functions with one to five calls.

What these bodies teach is the compiler's freedom, and where the source
has to give it a form:

* **The scheduler moves stores.**  Two independent stores do not keep
  their source order: a parameter's store goes ahead of a constant's,
  and of a run of stores the last one written often comes first.  The
  sources write them in an order that gives the retail one, which need
  not be the authors' - each header says so.
* **A field changed in place needs a member access.**  `*(unsigned int
  *)(p + 0x100) += 1` computes the address first (`addi`, `clrldi`) and
  reads at offset 0; the retail reads and writes at `0x100` directly,
  which only a member access gives.  Those files reach the field through
  a structure whose padding is the offset, not a known layout.
* **`-frename-registers` is common.**  491 of the 874 need it, 123 of
  them leaves - their values sit in the registers the renaming pass
  gives them - and 368 with calls.  The same sources without the flag
  fail on all 491.
* **The gate tells them apart.**  The same sources with their first
  offset moved by four fail on all 665 that write one, and with their
  first callee placed four bytes away on all 403 that call one.

In the package, 451 are placed by the pairing of the two builds with all
their callees, and 402 match there with the same source.  48 differ
there, none of them paired by bytes of its own - 28 by repeated bytes
taken in address order, 16 by their order, 4 by a call - and one,
`sub_690028`, matches but is not claimed: its callee is claimed on the
disc only.  9 are placed without one of their callees, and 414 are not
placed.  The 402 have their `body-gate` row in
[`config/package-to-disc.tsv`](../config/package-to-disc.tsv), and their
82 callees not placed before a `call-site` row.

Two leads were set aside, not promoted:

* **Eleven functions match at `-O1` only**: six leaves and five with
  calls, in pairs and runs of neighbours (four from `0x747C1C` to
  `0x747CA4`).  The leaves keep an order of their stores that the
  scheduler of `-O2` does not.  Files at `-O1` are known - the order of
  the epilogue gives a file's level - but here the level is the
  only form the lifter found, and it has to be shown a property of each
  file before they are claimed.
* **A leaf whose last label is aligned** (`.p2align 3`, 16 of the
  ready ones, of the shape `return field == value`) links to a section
  padded to eight bytes, four past the extent: the gate compares the
  candidate's whole section, and fails on its size.  In the retail file
  another function must follow it.

**The twins** (2026-12-08) are the **440** functions `tools/todo.py`
calls twins: their bytes are those of a body accepted
before, and they make no call and read no global, so nothing in them
ties the bytes to an address.  Each file holds the code of its twin with
only the function's name changed, and goes through the gate at its own
address.  All 440 are byte-exact on the disc.

* **433 are empty**: one instruction, the return.  With the 30 accepted
  before, 463 of the accepted bodies are that instruction alone.
  The bytes do not say which function of the sources each one is - a
  method with nothing to do, an empty destructor, a hook - and a
  function that takes arguments and ignores them gives the same bytes:
  the files write `void (void)`.
* **Seven are short leaves**, the twins of bodies accepted before:
  three setters of a constant, three accessors of a signed field, and a
  function that returns a constant.

439 of them end four bytes before the next function, which begins on a
multiple of eight: the word between is a `nop` of padding, which the
source does not produce, and the extents end at the return.  The gate
tells them apart all the same: the same sources placed four bytes
further, on the padding, fail on all 440, and the seven leaves with
their constant or their offset changed fail on all seven.

In the package, 53 are placed by the pairing of the two builds - 46 by
their order, 4 by a call, 3 by repeated bytes in address order - and
**47** match there with the same source: 43 empty functions and four
leaves.  For an empty function a match says only that the function the
pairing places there is empty too; the pairing is what makes it the
counterpart, and those headers say so.  The six others are placed - four
by their order, two by a call - where the package holds other code, not
a return: a match there is not claimed.  387 are not placed.  The 47
have their `body-gate` row in
[`config/package-to-disc.tsv`](../config/package-to-disc.tsv).

**The lifter reads the TOC** (2026-12-08): **339** functions, all on the
disc only, of two kinds.  The lifter was taught the TOC: a
`lwz` from `r2` reads the address of a global, which the source names
(`g_` and its disc address, declared `extern char g_...[]`), and an `lfs`
from `r2` reads a float constant, which the source writes as a literal.
It took the 14,431 functions `tools/todo.py` calls toc and the 645 it
calls ready since the tools know the stubs, wrote 2,300 of them -
straight-line code - as C, and a batch compile screened the variants
against the disc: 427 match.  Of those, 60 reach an address outside the
writable data segment and are left for later, as they were for the
first TOC reads; 26
read entries that are not consecutive, and the gate lays a file's
entries from one slot; two have a twin the package table places, and a
claim there needs the package's TOC base and slot, which are not
measured.  The 339 left are byte-exact on the disc, 12,804 bytes.

* **229 read the TOC.**  203 read the address of a global - 101 globals,
  all in the writable data segment - and 26 a float constant; 228 read
  one entry, one reads two.  The base is the module descriptor's for each
  function: 112 at `0x8AFE5C`, 73 at `0x89FF20`, 44 at `0x88FF38`.  111
  make calls too.  The header has the `TOC`, `Slot` and `Global` lines
  of the first TOC reads, and the gate compares the code and the
  entries.
* **110 call through stubs.**  `tools/todo.py` called them unbounded
  until the tools knew the stub groups between the functions and the
  import stubs of the system libraries; now they are ready.  Each calls
  a stub, seven of them an import stub, and the link step writes the TOC
  restore after the call, as the disc has it.

217 of them - 112 that read the TOC, 105 of the others - carry
`-frename-registers`: each source was screened with and without the flag,
and without it the same source fails.  The gate tells them apart: the
slot moved by one entry fails on all 229 that read the TOC; every entry's
content changed - a global's address by four bytes, a float by one unit
in the last place - fails on all 229; and the 110 others, with one
callee or one field offset moved by four bytes, fail on all 110.

In the package, 104 are placed by the pairing of the two builds; none is
claimed there, since the package's TOC bases and slots are not measured
and the package is not run for these sources.  Their headers say so.

**Calls with fewer arguments** (2026-12-08): **55** functions, all on the
disc only, 3,412 bytes.  A register written just before a call can be a
temporary - a copy of an argument, a value stored on the way - and not an
argument the callee takes; the lifter counted it, and the variants of
those functions either did not match or did not compile.  It now tries
one and two arguments less too, after the others.  The 55 make calls -
41 one call, eight two, six three - and 14 of them read the TOC too, the
address of one of ten globals of the writable data segment.  51 carry
`-frename-registers`, and the same source without it fails.  The gate
matched all 55, and their controls fail on every file: the slot moved by
one entry and every entry's content changed for the 14 that read the
TOC, one callee or one field offset moved by four bytes for the 41
others.  The pairing of the two builds places none of them in the
package.

The lifter also finds functions whose call has no patch point after it,
or ends the function as a jump: a callee of their own file, which the
compiler knew bound locally.  Their code is reproduced with the callee
declared `__attribute__((visibility("hidden")))`, but that declaration
stands for the routine's definition in the file, so the chain sets them
aside (see [docs/STATE.md](../docs/STATE.md), what is left).

**C++: a class, claimed by symbol** (2026-12-08): **3** functions, on
the disc only, 140 bytes, in one file - the first C++ source.  Half of
the functions the lifter misses store a vtable pointer: they are C++
constructors and destructors, and one definition compiles to several
functions there.  A `.cpp` file therefore claims its functions by
symbol: a `Symbol` line names each function's mangled symbol, followed
by its `Address`, `Extent` and, when the package is claimed, `Package`;
the other fields - the callees, the globals, the TOC, the flags - are
the file's, given once.  The file is compiled with `-ffunction-sections`,
and the gate links it once, each claimed function's section at its
address and the file's other code after the last of them, then compares
each function with the disc's bytes.

The class is the one whose vtable is at 0x841830: an override of its
base's method, and the destructor of the complete object and the
deleting one.  The base's destructor is inline, and its store of the
base's vtable pointer is what both destructors write; the base's vtable
is a global at its disc address.  The file's flags are measured:
`-fno-strict-aliasing` keeps the override's store ahead of the reload
of the link register, as on the disc, and the comparison fails without
it (with that flag added, 2,400 of the 2,404 C bodies still match, and 35
more of the functions the lifter misses do; see
[docs/STATE.md](../docs/STATE.md)); `-frename-registers` keeps the deleting destructor's link register
out of `r0`.  `-fno-rtti` is the vtables' own (their type-information
words are zero); `-fno-exceptions` changes no byte of the three and
keeps the exception runtime out of the link.  The compiler also emits
the destructor of the base object, the same code under another symbol;
the disc keeps one copy, and only the complete object's is claimed.

**The strict aliasing rule off** (2026-12-08): **65** functions, all on
the disc only, 4,800 bytes, lifted to C.  The lifter tries the two `-O2`
flag sets again with `-fno-strict-aliasing`, for the functions none of
whose variants matches without it (see
[docs/COMPILER.md](../docs/COMPILER.md), aliasing): with the rule off,
the compiler keeps the loads and stores in the order the source gives
them, and the epilogue's reload of the link register stays after the
last store.  59 of the 65 make calls - 49 one, nine two, one three - and
six are leaves; 20 read the TOC, seven of them the address of a global.
62 carry `-frename-registers` too.  The gate matched all 65, and the
controls fail on every file: the same source without
`-fno-strict-aliasing` (0 of 65), without `-frename-registers` for the
62 that carry it (0 of 62), the slot moved by one entry and every
entry's content changed for the 20 that read the TOC, one callee or one
field offset moved by four bytes for the 45 others.  The pairing of the
two builds places none of them in the package.

**The destructors of 699 classes** (2026-12-08): **1,355** functions,
all on the disc only, 50,240 bytes, in 699 C++ files - one per class,
named after the address of its vtable - and one header,
[`text/classes.h`](text/classes.h), which declares once the 185 classes
the files share.  A vtable of the disc begins with two zero words, the
offset to the top and the type information that `-fno-rtti` leaves
empty, and its first two slots hold the descriptors of the class's two
destructors: the destructor of the complete object, and the deleting
one, which does the same and frees the object.  The chain,
[`tools/class_bodies.py`](../tools/class_bodies.py), reads them there
([docs/GATES.md](../docs/GATES.md)), and what they store says where the
class sits.

* **The stores give the depth.**  A destructor stores its class's vtable
  pointer, then each base's destructor, inline, stores its own; the
  compiler drops every store the next one overwrites, and the root's is
  left.  How deep the inlining goes shows in the registers: 38 classes
  derive from their root directly, 346 through one class of their own
  whose store is dropped, and three are roots themselves, whose own
  store is the one left.  312 store two pointers, their base's and the
  root's, through the object pointer and a zero-extended copy of it:
  they derive from one of 77 middle classes, which derives from the root
  through one class whose store is dropped (260 of the 312) or two (52).
* **The gate chooses the form.**  Each class is drafted in every form its
  stores allow, and for each of the 699 exactly one form matches; the
  header of each file says how the others fail.
* **Key functions keep the order of the TOC.**  A base whose vtable comes
  from another file is declared with a key function, its first virtual
  function that is not inline: 14 of the 15 roots and the 77 middle
  classes are, and the gate places their vtables at their disc
  addresses.  Declared without one, a base's vtable is emitted by every
  file that needs it, its TOC entry comes first, and the file's entries
  no longer follow the disc's.  The root at `0x841820` has no virtual
  function but its destructors, so no key function: the files emit its
  vtable and its destructors, and claim neither.
* **The deleting destructors call one routine**, at `0x5A6678`, which
  the files name `operator delete`: 681 through a stub that restores
  `r2` after the call, 18 from that routine's own TOC group.  Two
  classes whose deleting destructor calls another routine are set
  aside.

656 files claim both destructors and 43 one: the other one - 28
deleting destructors, 15 of the complete object - is followed by code
the catalogue gives no start of its own, and the tool reads a
destructor only when the catalogue bounds it within 24 instructions.
Every file has `-frename-registers`: without it the 671 deleting
destructors fail at the copy of the link register, and the 684 others,
which make no call, are the same.  The gate tells them apart: the slot
moved by one entry fails on all 1,355 functions, the vtable an entry
holds moved by four bytes on all 1,355, and `operator delete` placed
four bytes away on all 671 deleting destructors.  The pairing of the
two builds places none of them in the package.

What the chain does not write: 118 classes whose vtable pointer other
destructors store - bases, whose own destructors need the file of their
key function; 23 whose two TOC entries do not follow each other; 28 of
forms the tool does not draft; the two above; and 59 the gate matches
in no form - 49 below a middle class, nine below a root, and one that
calls its base's destructor.

**Branches** (2026-12-09): **270** functions, all on the disc only,
17,324 bytes, lifted to C by
[`tools/ppu_branch.py`](../tools/ppu_branch.py), which reads functions
with conditional branches.  It cuts the function into basic blocks,
lifts each path from the entry to a return with the lifter of the
straight-line code, keeps the function only when every block does the
same on every path through it, and writes the paths back as structured
C.  The variants it tries are the sense of each `if` and the order of
its sides, a `return` inside a side or one after the `if`, a variable
for a value the paths return after they meet, the width and signedness
of each compare, a structure for an object whose fields the code
reaches through one pointer or its fields reached by offset, and the
number of each call's arguments; the screen keeps what matches.

* **The tests.**  257 have one test, twelve two and one three; 14 join
  two tests with `&&` or `||`, which the compiler writes as two
  branches to one block.  146 have an `else`.
* **What they do.**  123 are leaves and 147 make calls - 81 one call,
  36 two, 22 three, eight four to seven; 60 read the TOC, 50 of them the
  address of one of 39 globals of the writable data segment and twelve
  a float constant.  138 return a value.  69 reach their objects
  through structures, whose fields the code gives: a structure keeps a
  field addressed from its base, where a pointer and an offset make the
  compiler compute the field's address once.
* **The flags.**  174 carry `-frename-registers`, 15 that and
  `-fno-strict-aliasing`, 81 neither.
* **The padding.**  The extent of 37 ends with a `nop` the assembler
  adds: at `-O2` the compiler aligns on eight bytes a label only a
  branch reaches, the section takes that alignment, and its size is
  rounded to it.  The disc has the `nop` before the next function in
  each case (see [docs/COMPILER.md](../docs/COMPILER.md), the alignment
  of labels).

The gate matched 270 of the 271 drafts; the other differs in the order
of two TOC entries, which the screen does not compare.  The controls
fail on every file: the relation of the first test reversed (0 of 270),
the slot moved by one entry and every entry's content changed for the 60
that read the TOC, one callee or one field offset moved by four bytes
for 206 of the 210 others, and the same source without
`-frename-registers` (0 of 189) or without `-fno-strict-aliasing` (0 of
15).  Some of the files convert a pointer to an integer, or back,
without a cast, as the compiler warns: the types are the lifter's
inference, and a pointer and a 32-bit integer give the same bytes.  The
pairing of the two builds places none of them in the package.

**A block after the return, and loops** (2026-12-09): **292** functions,
all on the disc only, 26,032 bytes, lifted by
[`tools/ppu_branch.py`](../tools/ppu_branch.py).

* **A block after the return.**  272 of them jump back: the compiler
  puts the rare side of a test after the return, and jumps from it back
  to where the paths meet.  The jumps make no cycle, and the side is an
  `if` like any other.  240 have one shape: they test their two
  arguments against 1 and `0xFFFF`, and call `sub_10D10` with the
  address of one global - the shape of the function GCC writes for the
  static objects of a file, whose arguments say whether to construct
  them and at which priority.  That function's name, and what
  `sub_10D10` does, stay hypotheses.  241 have one test, 24 two and
  seven three to five; 29 have an `else`.  258 make calls; 253 read the
  TOC, 251 of them the address of a global and two a float constant.
  27 return a value.
* **Loops.**  20 have one loop each: twelve count down the count
  register and are written as `for`, four as `while` - the test before
  the first round is the loop's own, or starts the round - and four as
  `do` ... `while`.  A loop's variables are the values a round hands to
  the next; a variable is written without the value it starts from
  when neither a round nor the code after the loop reads that value,
  and a local nothing reads is left out, as the compiler leaves it out.
  Ten have tests besides the loop's, three make calls, six read the TOC
  and eleven return a value.
* **The flags.**  282 carry `-frename-registers`, one that and
  `-fno-strict-aliasing`, nine neither.
* **The padding.**  The extent of 255 of the 272, and of ten of the 20,
  ends with a `nop` the assembler adds: at `-O2` the compiler aligns on
  eight bytes the label after a return and the head of a loop, the
  section takes that alignment, and its size is rounded to it.  The
  disc has the `nop` in each case (see
  [docs/COMPILER.md](../docs/COMPILER.md), the alignment of labels).

The gate matched the 272 drafts of the first kind, and 21 of the 22
loops: the other differs in which of two registers holds the count and
which the offset.  One of the 21 is not written: a line of its code does
not fold within 79 columns.  The controls fail on every file: the
relation of the first test, or of the loop's test, reversed (0 of 272,
0 of 22), the slot moved by one entry and every entry's content changed
for those that read the TOC (0 of 253, 0 of 8), one callee or one field
offset moved by four bytes for the others (0 of 19, 0 of 14), and the
same source without `-frename-registers` (0 of 269, 0 of 14) or without
`-fno-strict-aliasing` (0 of 1).  The pairing of the two builds places
none of them in the package.

The first nine wrappers came from one recipe: the compiler of the right
family, the optimisation level of the file, the link rule and
`-falign-functions=4`.  **Twenty-three** more followed, and measured the
two rules the recipe had only guessed at:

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

* one function, and nothing else - or, in a C++ file, the functions of
  one class that the file claims by symbol, each at its address;
* the behaviour of the retail function, including its bugs;
* the types and the names the evidence supports, with the alias marked as
  an alias;
* no assembly, no inline assembly, no fixed-register bindings, no raw
  instruction words.

The layout follows the executable's own structure: the area a function
belongs to becomes a directory, and the file is named after the function.
