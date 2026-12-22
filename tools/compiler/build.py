#!/usr/bin/env python3
"""Rebuild the target's compilers from their published sources.

The retail executable was compiled with Sony's PPC GCC 4.1.1 of the SDK
1.9.0 generation ("CELL 4.1.2.7, RTTI"); the sources of that toolchain are
published, and docs/COMPILER.md says how the branch was identified.  A part
of the executable was compiled with the previous generation's GCC 4.0.2
(docs/COMPILER.md, the second compiler), which `--compiler 4.0.2` builds
after the first.  This script is the recipe, so that anyone can rebuild the same compiler:

1. fetch the pinned commit of the published sources (with Unix line
   endings: the build scripts are shell scripts);
2. check that a few files that decide the code the compiler writes are
   the ones the project's results were obtained with;
3. build the Debian jessie image of tools/compiler/Dockerfile;
4. run tools/compiler/build-ppu.sh in it, which installs the toolchain in
   the output directory;
5. check that the compiler reports the expected version.

    python tools/compiler/build.py [--source work/compiler/src]
        [--out work/compiler/cell] [--image rac6-ppu-toolchain]
        [--patch tools/compiler/patches/ps3-lr-reg-1.9.0.diff --out work/compiler/cell-lr]
    python tools/compiler/build.py --compiler 4.0.2 [--base work/compiler/cell]
        [--source work/compiler/src-402] [--out work/compiler/cell-402]

The output directory is what tools/verify_bodies.py takes as --cell, with
--docker naming the same image; the second compiler's is its --cell-402.  The sources and the toolchain stay out of
the repository: only this recipe is published.

Exit status: 0 when the compiler was built and reports the expected
version, 1 when a step failed, 2 on a usage error.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))

# The published sources, at the commit the project's results were obtained
# with.  A branch moves; a commit does not.
PINNED = {
    "repository": "https://github.com/sagemono/ps3gcc.git",
    "branch": "toolchain-src-1.9.0-GCC411",
    "commit": "7af61e973f7dc709331270c7ea5e6adefdd8f32a",
}

# The files that decide the version stamp and the code the compiler and the
# assembler write, with Unix line endings.  A different hash is a different
# compiler, or a checkout that converted the line endings.
SOURCE_HASHES = {
    "gcc/gcc/version.c":
        "336f1902a8d30f578c16f4c69b0b9326e699407ab1f6cbbdfd93c94eaa97a8af",
    "gcc/gcc/config/rs6000/rs6000.c":
        "60ed022d8a41f9e731b9aae83d08a09f58ef930ef0b10663b3e6ca3d5b588257",
    "gcc/gcc/config/rs6000/rs6000.md":
        "7704380242ecd6593e45509da00e6d795b16c5cb4b5fbfc74f0186b7aeb169fb",
    "gcc/gcc/config/rs6000/rs6000.h":
        "06aa340227b4e54fad6003f2c6ea38eacdb31974a10d470191f9880a50103164",
    "binutils/gas/config/tc-ppc.c":
        "32915795c16fe2381e286d7085ed5af545f88e9a5a1a9d75da21dc130aa413d7",
    "binutils/ld/emulparams/elf64ppc.sh":
        "de50d922d1624f780f3aaae6590d66803b8b8c50c88e101c022f31c1d86ae552",
}

# What the rebuilt compiler says about itself.
STAMP = "4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $)"

# The second compiler's: the same, for GCC 4.0.2 of the SDK 1.8.0.  Its
# assembler and linker are the first one's, file for file, and are taken
# from the toolchain already built (--base).
PINNED_402 = {
    "repository": PINNED["repository"],
    "branch": "toolchain-src-1.8.0",
    "commit": "69e74b5866948d53c4c806aa64ef6f59cbffa1e9",
}
SOURCE_HASHES_402 = {
    "gcc/gcc/version.c":
        "c74fda58c74c8035948a7bbc79cbab69052d5e554a4e90dedea8e8356f09e2f5",
    "gcc/gcc/config/rs6000/rs6000.c":
        "916401828b0a91e447415a50e77d5812ac1ea8b33c88c7c04b8495d6e45a9d1b",
    "gcc/gcc/config/rs6000/rs6000.md":
        "8f833be32eaaf939fd9c4d1d0a31d002368f62cd26906cfb925cf73335dea08f",
    "gcc/gcc/config/rs6000/rs6000.h":
        "b0bbc93c4564361d31c15e51a81c979a6560e725f2c25bd58479821d7ec83536",
    "binutils/gas/config/tc-ppc.c": SOURCE_HASHES["binutils/gas/config/tc-ppc.c"],
    "binutils/ld/emulparams/elf64ppc.sh": SOURCE_HASHES["binutils/ld/emulparams/elf64ppc.sh"],
}
STAMP_402 = "4.0.2 (CELL 4.1.28, $Rev: 1757 $)"
FIRST, SECOND = "4.1.1", "4.0.2"

DEFAULT_SOURCE = os.path.join("work", "compiler", "src")
DEFAULT_OUT = os.path.join("work", "compiler", "cell")
DEFAULT_IMAGE = "rac6-ppu-toolchain"

# Where the build script expects things in the container.
SOURCE_IN_IMAGE = "/src"
CELL_IN_IMAGE = "/usr/local/cell"
SCRIPT_IN_IMAGE = "/build-ppu.sh"
PATCHES_IN_IMAGE = "/patches"
BASE_IN_IMAGE = "/base"
COMPILER_IN_IMAGE = CELL_IN_IMAGE + "/host-linux/ppu/bin/ppu-lv2-gcc"


def fetch_commands(source: str, pinned: dict | None = None) -> list[list[str]]:
    """The git commands that put the pinned commit in `source`: the first
    compiler's, or the one of `pinned`.

    core.autocrlf is turned off for the clone: a checkout with carriage
    returns cannot run the shell scripts, and its hashes do not match.
    """
    pinned = pinned or PINNED
    git = ["git", "-C", source]
    return [
        ["git", "init", "--quiet", source],
        git + ["config", "core.autocrlf", "false"],
        git + ["remote", "add", "origin", pinned["repository"]],
        git + ["fetch", "--quiet", "--depth", "1", "origin", pinned["commit"]],
        git + ["checkout", "--quiet", "--detach", "FETCH_HEAD"],
    ]


def check_sources(source: str, hashes: dict | None = None) -> list[str]:
    """The problems with the sources in `source`; empty when they are the
    pinned ones."""
    problems = []
    for name, expected in (hashes or SOURCE_HASHES).items():
        path = os.path.join(source, *name.split("/"))
        try:
            with open(path, "rb") as handle:
                data = handle.read()
        except OSError:
            problems.append("%s: missing" % name)
            continue
        if b"\r\n" in data:
            problems.append("%s: carriage returns - clone with core.autocrlf=false" % name)
            continue
        actual = hashlib.sha256(data).hexdigest()
        if actual != expected:
            problems.append("%s: sha256 %s, expected %s" % (name, actual, expected))
    return problems


def docker_build_command(image: str) -> list[str]:
    return ["docker", "build", "-t", image, HERE]


def docker_run_command(image: str, source: str, out: str, patches: list[str] = (),
                       base: str | None = None) -> list[str]:
    """Run the build script with the sources read-only and the output
    directory as the toolchain's root; `base` is the toolchain that gives
    the second compiler its assembler and its linker.  Each patch is mounted under
    /patches, numbered so that the script applies them in order."""
    mounts = []
    for index, patch in enumerate(patches):
        mounts += ["-v", "%s:%s/%02d-%s:ro" % (os.path.abspath(patch), PATCHES_IN_IMAGE, index,
                                             os.path.basename(patch))]
    if base:
        mounts += ["-v", "%s:%s:ro" % (os.path.abspath(base), BASE_IN_IMAGE)]
    return ["docker", "run", "--rm",
            "-v", "%s:%s:ro" % (os.path.abspath(source), SOURCE_IN_IMAGE),
            "-v", "%s:%s" % (os.path.abspath(out), CELL_IN_IMAGE),
            "-v", "%s:%s:ro" % (os.path.join(HERE, "build-ppu.sh"), SCRIPT_IN_IMAGE)] + mounts + [
            image, "sh", SCRIPT_IN_IMAGE]


def version_command(image: str, out: str) -> list[str]:
    return ["docker", "run", "--rm",
            "-v", "%s:%s:ro" % (os.path.abspath(out), CELL_IN_IMAGE),
            image, COMPILER_IN_IMAGE, "--version"]


def stamp_ok(version_output: str, stamp: str = STAMP) -> bool:
    """True when the first line of `--version` names the expected compiler."""
    lines = version_output.strip().splitlines()
    return bool(lines) and lines[0].strip() == "ppu-lv2-gcc (GCC) " + stamp


def run(command: list[str], log=None) -> int:
    print("+ " + " ".join(command), flush=True)
    return subprocess.call(command, stdout=log, stderr=subprocess.STDOUT if log else None)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Rebuild the target's PPU compilers from their published sources.")
    parser.add_argument("--compiler", choices=(FIRST, SECOND), default=FIRST,
                        help="the compiler to build (default: %(default)s)")
    parser.add_argument("--source", help="where the sources are fetched (default: "
                        + DEFAULT_SOURCE.replace(os.sep, "/")
                        + ", -402 for the second, relative to the repository)")
    parser.add_argument("--out", help="where the toolchain is installed (default: "
                        + DEFAULT_OUT.replace(os.sep, "/") + ", -402 for the second)")
    parser.add_argument("--base", default=DEFAULT_OUT,
                        help="the first compiler's toolchain, whose assembler and linker the "
                             "second one takes (default: %(default)s)")
    parser.add_argument("--image", default=DEFAULT_IMAGE,
                        help="the build image's name (default: %(default)s)")
    parser.add_argument("--log", help="write the build's output to this file")
    parser.add_argument("--check-only", action="store_true",
                        help="only check the sources already in --source")
    parser.add_argument("--patch", action="append", default=[],
                        help="a patch (.diff, paths from the gcc directory) applied to the copy "
                             "of the sources before the build; repeatable.  Give another --out: "
                             "a patched compiler is another compiler")
    args = parser.parse_args(argv)
    for patch in args.patch:
        if not patch.endswith(".diff") or not os.path.isfile(patch):
            print("error: not a .diff file: %s" % patch, file=sys.stderr)
            return 2
        with open(patch, "rb") as handle:
            print("patch: %s, sha256 %s" % (os.path.basename(patch), hashlib.sha256(handle.read()).hexdigest()))

    second = args.compiler == SECOND
    pinned, hashes, stamp = ((PINNED_402, SOURCE_HASHES_402, STAMP_402) if second
                             else (PINNED, SOURCE_HASHES, STAMP))
    end = "-402" if second else ""
    # os.path.join keeps an absolute path as it is
    source = os.path.join(REPO, args.source or DEFAULT_SOURCE + end)
    out = os.path.join(REPO, args.out or DEFAULT_OUT + end)
    base = os.path.join(REPO, args.base) if second else None
    if base and not args.check_only and not os.path.isdir(os.path.join(base, "host-linux", "ppu", "bin")):
        print("error: no toolchain in %s: build GCC %s first, or give --base" % (args.base, FIRST),
              file=sys.stderr)
        return 2

    if not os.path.isdir(os.path.join(source, ".git")):
        if args.check_only:
            print("error: no sources in %s" % source, file=sys.stderr)
            return 2
        if os.path.exists(source) and os.listdir(source):
            print("error: %s exists and is not a clone" % source, file=sys.stderr)
            return 2
        os.makedirs(source, exist_ok=True)
        for command in fetch_commands(source, pinned):
            if run(command) != 0:
                print("error: the sources could not be fetched", file=sys.stderr)
                return 1

    problems = check_sources(source, hashes)
    for problem in problems:
        print("source: " + problem)
    if problems:
        print("error: the sources are not the pinned ones", file=sys.stderr)
        return 1
    print("sources: the %d pinned files match" % len(hashes))
    if args.check_only:
        return 0

    os.makedirs(out, exist_ok=True)
    if run(docker_build_command(args.image)) != 0:
        print("error: the build image could not be built", file=sys.stderr)
        return 1
    log = open(args.log, "w", encoding="utf-8") if args.log else None
    try:
        status = run(docker_run_command(args.image, source, out, args.patch, base), log)
    finally:
        if log:
            log.close()
    if status != 0:
        print("error: the toolchain build failed%s"
              % (" - see " + args.log if args.log else ""), file=sys.stderr)
        return 1

    result = subprocess.run(version_command(args.image, out), capture_output=True, text=True)
    print(result.stdout.strip())
    if result.returncode != 0 or not stamp_ok(result.stdout, stamp):
        print("error: the compiler does not report %s" % stamp, file=sys.stderr)
        return 1

    try:
        shown = os.path.relpath(out, REPO)
    except ValueError:              # another drive
        shown = out
    print("the compiler is built; run the body gate with:")
    print("    python tools/verify_bodies.py --cell%s %s --docker %s"
          % (" <the first compiler's root> --cell-402" if second else "",
             shown.replace(os.sep, "/"), args.image))
    return 0


if __name__ == "__main__":
    sys.exit(main())
