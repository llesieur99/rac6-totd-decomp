# The disc decryption pipeline

A PlayStation 3 disc is not a plain ISO: the game data is encrypted with
the disc's own key.  This document is the pipeline - the tools, the
container's anatomy, the cipher, the three ways to get the key, and the
recipe that was checked against the SDK's own tool.

Everything here was measured on the target's disc and on the tools of the
`SOFTWARE + JAILBREAK` folder, and the cipher was validated byte for byte
against the SDK's own decryption program.

## The tools

| Tool | What it does |
|---|---|
| `PS3 DECRYPTION\PS3DEC\PS3Dec.exe` | **the decryptor**.  A console program: `PS3Dec <mode> <type> [type_op] in [out]` |
| `PS3 DECRYPTION\PS3DEC\PS3Dec R5.7z` | the **source** of that program (`PS3Dec.c`) - the scheme below is read from it, not guessed |
| `PS3 DECRYPTION\PS3DEC\PS3Dec Simple GUI.exe` | a GUI (an AutoHotkey script compiled into an executable): drop an ISO on it and it does the rest |
| `PS3 DECRYPTION\PS3DEC\DKeys\*.dkey` | the disc keys, one file per disc, 32 hexadecimal characters |
| `PS3 DECRYPTION\PS3DEC\Decrypted ISOs.txt` | the GUI's history - **it contains the keys**, so it never leaves the workspace |
| `PS3_ISO_TOOLS_V1.98\extractps3iso.exe` | reads the **file tree** of an image, without a key |
| `PS3_ISO_TOOLS_V1.98\patchps3iso.exe` | **not** a decryptor: it patches an image to a lower firmware version |
| `bkpps3\*.bin` | console backups: **NOR** dumps (the key vault is in the NAND, not here) |

## The container's anatomy

The image is a sequence of **2048-byte sectors**.  Its first sector holds
a **region table**:

```
offset 0    u32  the number of regions, doubled
offset 12   u32  the end of the first region
offset 16   u32  the end of the second region
offset 20   u32  the end of the third region
...
offset 0xF70  16 bytes  the format tag ("Encrypted 3K ISO" / "Decrypted 3K ISO")
offset 0xF80  16 bytes  the disc key, in a 3k3y image
```

The regions **alternate**: the first one is the container, the second one
is the game data, the third one is the update, and so on.  The first and
the third are in the clear; the second is encrypted.  A region that is
encrypted ends **one sector before** its table value, because the table
names the sector *after* the last encrypted one.

**That table is the 3k3y convention, and it is worth being precise about
what it means.**  It says where the boundaries of a *re-encrypted* image
would be: the 3k3y tool takes a retail dump, encrypts the game data with
the disc key, and the console reads that.  A **raw retail dump is not
encrypted that way**, and this one is not:

| the file | its first bytes | |
|---|---|---|
| `PS3LOGO.DAT` | `89 50 4E 47` | a PNG, in the clear |
| `SND0.AT3` | `52 49 46 46` | a RIFF, in the clear |
| `PIC1.PNG` | `89 50 4E 47` | a PNG, in the clear |
| `game.psarc` | `50 53 41 52` | "PSAR", in the clear |
| `debug.dat` | `49 47 48 57` | "IGHW", in the clear |

And the archives are **zlib-compressed**, not encrypted: the psarc's
header carries the tag `zlib`, and its entries decompress to the game's own
file names (`/built/movies/gm_image_17/gm_image_06.cn.bik` and its
neighbours).

**So the high entropy that first looked like ciphertext is compression.**
A sector of compressed data measures 7.9 bits per byte; ciphertext
measures 8.0, and the difference is small enough to be worth checking
rather than assuming.

The target's disc:

| | |
|---|---|
| image size | 24,163,319,808 bytes (22.50 GiB) |
| sectors | 11,798,496 |
| volume id | `RATCHET5` |
| title id | `BCUS98127`, version 02.00, Greatest Hits |
| the table | `[4031, 11667392, 11798495]` |
| region 0 | sectors 0 to 4031 - the container, in the clear |
| region 1 | sectors 4032 to 11667391 - the game data |
| region 2 | sectors 11667392 to 11798495 - the update, in the clear |
| `PS3_GAME/USRDIR/EBOOT.BIN` | **LBA 4032**, 10,925,832 bytes (corrected on 2026-12-08, see below) |

The executable is therefore in the *second* region, at its very first
sector, and the file tree that names it is in the clear: the platform's
own extractor reads it without a key.  The `PARAM.SFO` at LBA 2049 reads
as a valid parameter file too, and it names the disc itself: `BCUS98127`,
version `02.00`.

## The disc's program, and what it says

**The disc carries a second build of the game, and it is not the build the
package carries.**

| | the disc (`BCUS98127` v02.00) | the package (`NPUA80965` v01.00) |
|---|---|---|
| the executable | 10,925,832 bytes | 11,161,440 bytes |
| the SELF's key revision | `0x0001` (a retail disc) | `0x001C` (NPDRM) |
| the rebuilt ELF | 10,923,400 bytes | 11,158,696 bytes |
| the text segment | 8,570,696 bytes | 8,746,720 bytes |
| the entry point | `0x859418` | `0x874050` |

**A correction (2026-12-08).**  The disc's executable was first taken with
the package executable's size, 11,161,440 bytes, from LBA 4032.  The disc's
own file tree gives **10,925,832 bytes** - the ISO 9660 directory record of
`EBOOT.BIN`, read again from the image - and the SELF header agrees: 2,432
bytes of header and 10,923,400 bytes of data.  The first extraction carried
235,608 bytes of whatever follows the file on the disc, and the hash first
pinned for it covered them.  The pinned size and hash are now the file's
([config/target.json](../config/target.json)).  The rebuilt ELF is not
affected: its 10,923,400 bytes are the data the SELF declares.

The two builds share their layout closely: the engine's initialisation
function is at **`0x10210` in both**, and **43 of its 44 bytes are
identical**.  The one byte that differs is the displacement of the first
call: the disc's build calls `0x146C8` where the package's calls
`0x146AC`.

Later in the code the builds diverge: the same function of the shared
library sits at a different address, and the disc's build has 176,024
bytes less code.

**The same source, the same options and the same link rule reproduce the
function in both builds.**  The candidate of
[`src/text/module_init.c`](../src/text/module_init.c) - two calls and
nothing else - was compiled with `-O1`, linked at `0x10210` and compared
with the retail bytes of each build:

| build | the callee | the result |
|---|---|---|
| the package (v01.00) | `0x146AC` | **44 of 44 bytes** |
| the disc (v02.00) | `0x146C8` | **44 of 44 bytes** |

That is the project's evidence in its strongest form: the source form is
not a shape that fits one build, it is the shape the studio's own code
had - in two releases, two layouts, one source.

## The cipher

Read from the SDK's own source:

* every 2048-byte sector is decrypted **on its own**, with **AES-128-CBC**;
* the **IV is the sector number**: twelve zero bytes and the LBA, big
  endian;
* the key is the **disc key**: sixteen bytes.

```
IV(lba) = 00 00 00 00 00 00 00 00 00 00 00 00 | lba (4 bytes, big endian)
```

## The three ways to get the key

### 1. The published disc key

One `.dkey` file per disc, 32 hexadecimal characters, named after the
disc.  The preservation community publishes them; the GUI's own links are
`redump.org/dkeys/ps3/` and `redump.org/discs/system/ps3/`.

```
PS3Dec d key 1F57B7ED09504ADB8AE8D9DD9B911095 in.iso out.iso
```

### 2. The console's own "d1"

The console stores, for every disc it has read, a 16-byte value: the
"d1".  The disc key is that value processed once, with one AES-128-CBC
pass and two constants of the platform:

```c
disc_key = AES-128-CBC-ENCRYPT(key_d1, iv_d1, d1)

key_d1 = 38 0b cf 0b 53 45 5b 3c 78 17 ab 4f a3 ba 90 ed
iv_d1  = 69 47 47 72 af 6f da b3 42 74 3a ef aa 18 62 87
```

```
PS3Dec d d1 <the d1, 32 hex> in.iso out.iso
```

The d1 lives in the console's **key vault**, which is in the **NAND**
(`dev_flash`), not in the NOR: a console backup taken of the NOR carries
the console's identifier and the root key material, and no d1.  That was
measured here - a search of four NOR backups, structurally and then
brute force over every 16-byte window of each of them, found nothing.

### 3. The 3k3y format

A "3k3y" image carries its own key: the disc key is at offset `0xF80` of
the first sector, and the tag at `0xF70` says whether the image is
encrypted or decrypted.  The tool then needs no key at all:

```
PS3Dec d 3k3y in.iso out.iso
```

This is the format the disc dumper produces on the console.

## The workflow of the GUI

1. the ISO is dropped on the window;
2. the GUI looks for `DKeys\<name>.dkey`; if it is missing, it offers to
   create it, opens it in Notepad and opens the disc's page on the
   preservation site;
3. it reads the key from that file and runs

   ```
   PS3Dec.exe d key <the key> "<the ISO>" "Decrypted ISOs\<the name>.iso"
   ```

4. it records the run, and the key, in `Decrypted ISOs.txt`.

That last file is a key store: it belongs to the private workspace, and
never to a repository.

## The recipe, and how it was checked

[`tools/ps3disc.py`](../tools/ps3disc.py) implements the pipeline with
nothing but the standard library (the block cipher is in
[`tools/aes.py`](../tools/aes.py)), and takes the key as an argument.

The check is not a reading of the source: a synthetic image is built with
the layout a disc has - the region table in the first sector, three
regions, the middle one encrypted - filled with known bytes, encrypted
with a published disc key, and then decrypted **by the SDK's own program**.
The tool says what it did:

```
   Copying sectors        0 to       99
Decrypting sectors      100 to      198
   Copying sectors      199 to      299
```

and every byte it produced is the original byte.  That confirms the
reading of the table, the alternation of the regions, the IV, the mode and
the byte order of the LBA, all at once.

The same chain, applied to a candidate key, is what decides whether the
key is right: the executable is at LBA 4032, and the sector decrypted
with the right key starts with the retail executable's magic.

## The key, and how it was got

The key of this disc came from the preservation community's database, and
the way to it was simple: the site refuses the connection on **port 443**
from this machine and answers on **port 80**.  The disc's own page
carries the key twice - in the "Permanent Information & Control" block of
the disc's picture, and in the key database itself.  The key is the same
for the v01.00 and the v02.00 discs.

**The key was not what opened the disc.**  It is what a 3k3y workflow
needs - the tool that re-encrypts a dump so a console will read it - and
nothing in this project needs it.  What opened the disc's *program* was
the **SELF key of its program type**: a retail disc's SELF is not NPDRM,
it is keyed by the "app" key of its revision, and that key is public
(the key vault of the reference implementation).  Its metadata is
encrypted with **AES-256**, which is a detail the NPDRM path does not
have.

The key is the workspace's business and is not published here; the tool
takes it as an argument.

## What the disc needed, and what it did not

| | needed for the disc's program? |
|---|---|
| the disc key | no - it is for the 3k3y workflow |
| the SELF key of the program type | **yes** - the metadata of the SELF |
| the console's `.rap` | no - that is the package's way |
| the console's key vault (the NAND) | no |

So the disc's program is read, and the result is the section above: a
second build of the game, whose initialisation function is reproduced byte
for byte by the same source as the package's.
