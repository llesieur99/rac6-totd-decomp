# The compiler's recipe

The retail executable was compiled with Sony's PPC GCC 4.1.1 of the SDK
1.9.0 generation, `CELL 4.1.2.7, RTTI` ([docs/COMPILER.md](../../docs/COMPILER.md)
says how that was established). The sources of that toolchain are
published, so the compiler is rebuilt rather than shipped: this directory
is the recipe, and nothing it produces is committed.

```sh
python tools/compiler/build.py
python tools/verify_bodies.py --cell work/compiler/cell --docker rac6-ppu-toolchain
```

It needs `git` and Docker, about two gigabytes of disk and ten minutes.

One range of the executable was compiled with the older GCC 4.0.2
([the second compiler](../../docs/COMPILER.md#the-second-compiler)); the
same recipe rebuilds it, after the first:

```sh
python tools/compiler/build.py --compiler 4.0.2
python tools/verify_bodies.py --cell work/compiler/cell \
    --cell-402 work/compiler/cell-402 --docker rac6-ppu-toolchain
```

## What it does

| Step | What | Why |
|---|---|---|
| 1 | fetch commit `7af61e97` of `sagemono/ps3gcc` (branch `toolchain-src-1.9.0-GCC411`) into `work/compiler/src` | a branch moves; a commit does not |
| 2 | turn `core.autocrlf` off before the checkout | a checkout with carriage returns cannot run the build's shell scripts |
| 3 | check the SHA-256 of six files: the version stamp, the PowerPC back end (`rs6000.c`, `.md`, `.h`), the assembler (`tc-ppc.c`) and the linker's emulation (`elf64ppc.sh`) | the files that decide the code; a different hash is a different compiler |
| 4 | build the image of [`Dockerfile`](Dockerfile): Debian jessie, with packages from the Debian snapshot archive of 2021-03-26 ([`setup.sh`](setup.sh)) | GCC 4.1.1 needs a host compiler of its time |
| 5 | run [`build-ppu.sh`](build-ppu.sh) in it: binutils, then the compiler (`all-gcc`), installed by hand in `work/compiler/cell` | the target's C library is the SDK's, and is not part of the toolchain sources |
| 6 | check that `ppu-lv2-gcc --version` says `4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $)` | the stamp is the compiler's own |

`--source`, `--out` and `--image` change the three places;
`--check-only` checks sources already fetched; `--log` keeps the build's
output in a file.

## What it builds, and what it does not

* The **compiler** (`ppu-lv2-gcc`, `cc1`, `cc1plus`) and **binutils**
  (`ppu-lv2-as`, `ppu-lv2-ld`, ...). That is what the body gate needs:
  each source is compiled to an object and linked alone at its retail
  address.
* Not the SDK's **C library** or its **C++ library**: they are Sony's
  prebuilt archives, not part of the published toolchain sources. A
  handful of stand-in headers (`sys/types.h`, `limits.h`,
  `sys/synchronization.h`) let the compiler's own build go through; they
  declare types only, and no compiled body depends on them.
* The published sources carry revision `1835`; the retail objects were
  compiled with `1826` and `1830`, five revisions earlier. Every accepted
  body was compiled with `1835`, so that distance has not shown up in the
  bytes so far.

With `--compiler 4.0.2`, the sources are those of the branch
`toolchain-src-1.8.0` (commit `69e74b58`), checked by their own hashes,
and the stamp to find is `4.0.2 (CELL 4.1.28, $Rev: 1757 $)`.  Only the
compiler is built: the sources of the assembler and of the linker are the
same files in both branches, so the binutils are those of the first build
(`--base`).  Nothing is patched.

The compiled toolchain is a Linux program. On another system the gate
runs it in the same image, with `--docker`.
