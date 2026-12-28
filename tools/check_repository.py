"""Repository guard: no game data, no console keys, no build output.

The check is structural, not a substitute for reading a diff, but it catches
the mistakes that happen most often: a committed package, an extracted
executable, a licence file, a disassembly listing, a build artefact or a
path of one machine.
"""

from __future__ import annotations

import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Files and directories that must never be tracked.
FORBIDDEN_NAMES = {
    "baserom", "pkg", "eboot", "analysis", "gate", "build", ".venv", "venv",
    "__pycache__", "rap", "klic",
}

FORBIDDEN_SUFFIXES = (
    ".pkg", ".rap", ".klic", ".iso", ".elf", ".bin", ".self", ".sprx", ".prx",
    ".edat", ".sdat", ".o", ".a", ".map", ".dmp", ".core", ".asm", ".lst",
    ".dis", ".gzf", ".gpr", ".png", ".jpg", ".wav", ".at3", ".m4a", ".ogg",
    ".objdump",
)

# The console key material and the NPDRM key vault never belong here.
KEY_PATTERNS = (
    re.compile(r"NP_KLIC_KEY\s*="),
    re.compile(r"NP_KLIC_FREE\s*="),
    re.compile(r"RAP_KEY\s*="),
    re.compile(r"rap_to_rif"),
    re.compile(r"NP_RIF_KEY\s*="),
    re.compile(r"SDAT_KEY\s*="),
    re.compile(r"EDAT_KEY"),
    re.compile(r"[0-9A-Fa-f]{64}\s*,\s*\"[0-9A-Fa-f]{64}\""),
)

# A path of one machine - a drive letter, a home directory - says whose
# machine the work was done on, and works on no other.  The repository's
# paths are relative to it; the private files are given on the command
# line or by the environment.
PERSONAL_PATH = re.compile(
    r"(?<![\w%$])[A-Za-z]:[\\/][\w.$-]"         # C:\... or C:/...
    r"|(?<![\w.])/(?:Users|home)/[\w.-]+"       # /Users/<name>, /home/<name>
)

# What an assertion of the game prints is the source file it is in, as the
# game's build named it: a string literal of the body, whose bytes the gate
# compares.  It names the studio's build tree, not a machine of this work.
# That one root is allowed, in the string literals of the bodies only.
GAME_SOURCE = re.compile(r'"x:/rcf/code/[\w./+-]+"')
BODIES = "src/text/"


def personal_path(line: str, rel: str) -> re.Match | None:
    """The personal path of a line of the file `rel`, or None."""
    if rel.startswith(BODIES):
        line = GAME_SOURCE.sub('""', line)
    return PERSONAL_PATH.search(line)


# The public text describes the code, the measurements, the method and the
# tools, never the history of the work (AGENTS.md): no batch of the work is
# named or counted.  "a lot" and "lots of" are quantities, not batches.
WORK_HISTORY = re.compile(r"\bwaves?\b|(?<![Aa] )\blots?\b(?! of\b)", re.IGNORECASE)
HISTORY_EXEMPT = {"tools/check_repository.py", "tests/test_check_repository.py"}

# Text files that may legitimately contain the words above (documentation).
KEY_EXEMPT = {
    "docs/SELF-FORMAT.md",
    "docs/STATE.md",
    "docs/ROADMAP.md",
    "tools/check_repository.py",
}

TEXT_SUFFIXES = (".py", ".md", ".json", ".yml", ".yaml", ".txt", ".cfg", ".toml", ".c", ".cpp", ".h", "")

# The public text may name an instruction - the measurements are built on
# them - but it may not carry a *listing* of the retail code.  A listing
# is two or more lines that look like a disassembly: an address, then a
# mnemonic.
PPU_MNEMONICS = (
    "add", "addi", "addic", "addis", "andi", "andis", "b", "bc", "bclr",
    "bctrl", "beq", "beqcr", "beqlr", "bge", "bgelr", "bgt", "bl", "ble",
    "blt", "bne", "bnelr", "br", "clrlwi", "clrldi", "cmp", "cmpi", "cmpdi",
    "cmpwi", "cntlzw", "extsb", "extsh", "extsw", "fadd", "fadds", "fdiv",
    "fdivs", "fmadd", "fmr", "fmsub", "fmul", "fmuls", "fneg", "fnabs",
    "fsub", "fsubs", "fsqrt", "lfs", "lfd", "lbz", "lbzu", "ld", "ldu",
    "lha", "lhau", "lhz", "lhzu", "lmw", "lwarx", "lwsync", "lwz", "lwzu",
    "mflr", "mfmsr", "mfctr", "mfcr", "mfspr", "mr", "mtcrf", "mtctr",
    "mtlr", "mtmsr", "mtspr", "mulhw", "mulhwu", "mulli", "nand", "neg",
    "nor", "or", "orc", "rldicl", "rldicr", "rlwinm", "ror", "sc",
    "sld", "sldw", "slw", "srw", "srad", "sradi", "srawi", "stb", "stbu",
    "std", "stdu", "stfd", "stfs", "sth", "sthbrx", "stmw", "stw", "stwu",
    "subf", "subfc", "subfic", "sync", "trap", "tw", "xor", "xori",
)

# An address, then a mnemonic: the shape of a disassembly line.
LISTING = re.compile(
    r"^\s*0x[0-9A-Fa-f]{4,8}\s*[:\s]\s*(" + "|".join(PPU_MNEMONICS) + r")\b",
    re.IGNORECASE,
)


def tracked_files() -> list[str]:
    """Return the repository's tracked files.

    The tracked set is the right thing to look at: the local workspace
    holds the game-derived material on purpose, and the guard must not
    punish a contributor for keeping it there.
    """
    try:
        result = subprocess.run(["git", "-C", ROOT, "ls-files"], check=True,
                                capture_output=True, text=True)
        pending = subprocess.run(
            ["git", "-C", ROOT, "ls-files", "--others", "--exclude-standard"],
            check=False, capture_output=True, text=True)
    except (OSError, subprocess.CalledProcessError):
        result = None
        pending = None
    if result is not None and result.stdout.strip():
        files = [line.strip() for line in result.stdout.splitlines() if line.strip()]
        if pending is not None and pending.stdout.strip():
            # Files that are not ignored yet: they would be committed.
            files += [line.strip() for line in pending.stdout.splitlines() if line.strip()]
        return sorted(set(files))
    out = []
    for base, dirs, files in os.walk(ROOT):
        dirs[:] = [d for d in dirs if d not in (".git", "__pycache__", ".venv", "venv")]
        for name in files:
            path = os.path.join(base, name)
            out.append(os.path.relpath(path, ROOT).replace("\\", "/"))
    return sorted(out)


def check() -> list[str]:
    problems = []
    for rel in tracked_files():
        parts = rel.split("/")
        if any(part in FORBIDDEN_NAMES for part in parts[:-1]):
            problems.append(f"game-derived directory in the tree: {rel}")
        if rel.lower().endswith(FORBIDDEN_SUFFIXES):
            problems.append(f"forbidden file type: {rel}")
        if not rel.endswith(TEXT_SUFFIXES):
            continue
        try:
            with open(os.path.join(ROOT, rel), "r", encoding="utf-8", errors="replace") as handle:
                text = handle.read()
        except OSError:
            continue
        for number, line in enumerate(text.splitlines(), 1):
            hit = personal_path(line, rel)
            if hit and rel != "tools/check_repository.py":
                problems.append(f"personal path in {rel}:{number}: {line.strip()[:80]!r}")
                break
        if rel not in HISTORY_EXEMPT:
            for number, line in enumerate(text.splitlines(), 1):
                if WORK_HISTORY.search(line):
                    problems.append(f"history of the work in {rel}:{number}: "
                                    f"{line.strip()[:80]!r}")
        if rel in KEY_EXEMPT:
            continue
        for pattern in KEY_PATTERNS:
            if pattern.search(text):
                problems.append(f"console key material in {rel} (pattern {pattern.pattern})")
                break
        # A listing of the retail code is game data.  One instruction
        # named in prose is a measurement; two or more lines that look
        # like a disassembly are a listing.
        listing = [line for line in text.splitlines() if LISTING.match(line)]
        if len(listing) >= 2:
            problems.append(
                f"instruction listing of the retail code in {rel} "
                f"({len(listing)} lines, first at {listing[0].strip()[:60]!r})")
    return problems


def main() -> int:
    problems = check()
    if problems:
        print("repository guard: FAILED")
        for problem in problems:
            print(f"  {problem}")
        return 1
    print("repository guard: clean")
    return 0


if __name__ == "__main__":
    sys.exit(main())
