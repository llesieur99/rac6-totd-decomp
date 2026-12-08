# Patches to the compiler

A patch here is **not** part of the compiler the accepted bodies are
proved with, and none is used today: the registers the link register
patch reproduces come from a flag of the file, `-frename-registers`,
with the unpatched compiler (see the last column). That compiler is the published sources, unpatched
([../README.md](../README.md)). A patch builds *another* compiler, in
another directory, and it is used only where a measurement shows what it
changes:

```sh
python tools/compiler/build.py --patch tools/compiler/patches/ps3-lr-reg-1.9.0.diff \
    --out work/compiler/cell-lr
```

The paths in a patch start from the `gcc` directory of the sources. The
recipe applies the patch to its own copy of the sources in the container,
so the fetched sources stay as they were pinned.

| Patch | What it changes | Provenance | Measured here |
|---|---|---|---|
| [`ps3-lr-reg-1.9.0.diff`](ps3-lr-reg-1.9.0.diff) | adds `-mps3-lr-reg=N` and `-mps3-lr-restore-reg=N`: the register the prologue keeps the link register in, and the one the epilogue reloads it into. Both default to `r0`, which is the unpatched compiler's behaviour | copied unchanged from the sibling project [`rac8-act-decomp`](https://github.com/llesieur99/rac8-act-decomp), `patches/ps3-lr-reg-1.9.0.diff`, commit `8d50063`; SHA-256 `5bb1d98d62eca770a1983c77b868c667cbffa9058eb7d0c6fcd7b8aac2648be0` | [docs/COMPILER.md](../../../docs/COMPILER.md#the-link-register-patch) |

The patch touches `gcc/config/rs6000/rs6000.c` and `rs6000.opt`. Both are
upstream GCC files under the GPL, so the patch is under the GPL too, and
its prose header keeps their notice. It touches no file that Sony added,
and quotes no SDK header, library or sample. Its header mentions
`patches/ps3-lr-reg.patch`: that is the sibling project's version for its
own compiler, which is not copied here.
