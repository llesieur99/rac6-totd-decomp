#!/bin/sh
# Build Sony's Cell OS Lv-2 PPU toolchain (SDK 1.9.0, the "CELL 4.1.2.7"
# generation, GCC 4.1.1) in the image of tools/compiler/Dockerfile.
# tools/compiler/build.py runs it with the published sources mounted
# read-only at /src and the output directory at /usr/local/cell.
#
# The SDK's own build script does a separate-directory build, which the
# old binutils cannot do (it looks for ./libiberty in the build tree).
# The sources are copied into the container and built in place instead.
set -e

SRC=/work/src
BUILD=/work/build
PREFIX=/usr/local/cell/host-linux/ppu
SYSROOT=/usr/local/cell/target/ppu

mkdir -p "$BUILD"

# The old binutils' Texinfo files are not readable by today's makeinfo, and
# the manuals are not needed to compile code: a makeinfo that does nothing
# is enough.
mkdir -p /tmp/fakebin
cat > /tmp/fakebin/makeinfo <<'EOF'
#!/bin/sh
case "$1" in
    --version) echo "GNU Makeinfo 5.0" ;;
esac
exit 0
EOF
chmod +x /tmp/fakebin/makeinfo
export PATH=/tmp/fakebin:$PATH
export MAKEINFO=makeinfo

if [ ! -d "$SRC" ] || [ ! -f "$SRC/gcc/configure" ]; then
    echo "copying the sources"
    mkdir -p "$SRC"
    cp -a /src/. "$SRC"/
    # The patches given to tools/compiler/build.py with --patch, applied
    # to the copy, in the order of their names; the sources stay as they
    # were fetched.
    for p in /patches/*.diff; do
        [ -f "$p" ] || continue
        echo "applying $p"
        patch -p1 -N -d "$SRC/gcc" < "$p"
    done
fi

# The driver looks for the target's standard headers in the first prefix
# that has an "include" directory; the target library's directory can
# shadow the compiler's own headers, so both get the same ones.
mkdir -p "$SRC/gcc/ppu-lv2/include" "$SRC/gcc/ppu-lv2/libsupcxx/include" 2>/dev/null || true
cp -a "$SRC/gcc/gcc/include/." "$SRC/gcc/ppu-lv2/include/" 2>/dev/null || true
cp -a "$SRC/gcc/gcc/include/." "$SRC/gcc/ppu-lv2/libsupcxx/include/" 2>/dev/null || true

cd "$SRC/binutils"
if [ ! -f Makefile ]; then
    echo "=== binutils ==="
    ./configure --target=ppu-lv2 --prefix="$PREFIX" --with-sysroot="$SYSROOT" \
        --disable-nls --disable-werror
fi
make MAKEINFO=true -j"$(nproc)" || make MAKEINFO=true
make MAKEINFO=true install

cd "$SRC/gcc"
# The SDK's thread support for LV2 (gcc/config/rs6000/gthr-lv2.c) needs the
# SDK's own C library headers, which are not here.  The file only provides
# the target's -mthreads support; compiling a translation unit does not
# need it, so it is taken out of the target's library build.
if grep -q "gthr-lv2.c" "$SRC/gcc/gcc/config/rs6000/t-lv2" 2>/dev/null; then
    echo "removing the SDK's gthr-lv2.c from the target library build"
    sed -i 's| *\$(srcdir)/config/rs6000/gthr-lv2\.c||' "$SRC/gcc/gcc/config/rs6000/t-lv2"
fi
# The compiler's own headers (stddef.h, float.h, ...) are what a target
# build needs; the SDK's own headers are not here, and are not needed to
# compile an object file.  The build creates the include directory late,
# so it is put in place before the build starts.
mkdir -p "$PREFIX/include" "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include"
cp -a "$SRC/gcc/gcc/ginclude/." "$PREFIX/include/" 2>/dev/null || true
cp -a "$SRC/gcc/gcc/ginclude/." "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include/" 2>/dev/null || true

# The SDK's own <stddef.h> includes the target's <sys/types.h>, which comes
# with the SDK's C library.  The compiler's own build only needs the few
# types below, so they are provided here.
mkdir -p "$PREFIX/include/sys" "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include/sys"
for dir in "$PREFIX/include/sys" "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include/sys"; do
    cat > "$dir/types.h" <<'EOF'
#ifndef _SYS_TYPES_H
#define _SYS_TYPES_H
typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
typedef long int off_t;
typedef long int ssize_t;
typedef int pid_t;
typedef unsigned int mode_t;
typedef unsigned int dev_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
#endif
EOF
done

# The target's <limits.h> also comes with the SDK's C library.
for dir in "$PREFIX/include" "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include"; do
    cat > "$dir/limits.h" <<'EOF'
#ifndef _LIMITS_H
#define _LIMITS_H
#define CHAR_BIT 8
#define SCHAR_MIN (-128)
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#define CHAR_MIN SCHAR_MIN
#define CHAR_MAX SCHAR_MAX
#define SHRT_MIN (-32768)
#define SHRT_MAX 32767
#define USHRT_MAX 65535
#define INT_MIN (-2147483647 - 1)
#define INT_MAX 2147483647
#define UINT_MAX 4294967295U
#define LONG_MIN (-9223372036854775807L - 1)
#define LONG_MAX 9223372036854775807L
#define ULONG_MAX 18446744073709551615UL
#define LONG_LONG_MIN (-9223372036854775807LL - 1)
#define LONG_LONG_MAX 9223372036854775807LL
#define ULONG_LONG_MAX 18446744073709551615ULL
#endif
EOF
done

# The SDK's thread support (gcc/gthr-lv2.h) includes the target's
# <sys/synchronization.h>, which comes with the SDK's C library.  The two
# types below are all the compiler's own build needs; the *code* of the
# library is the SDK's, which is what the matching wants.
for dir in "$PREFIX/include/sys" "$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc/include/sys"; do
    cat > "$dir/synchronization.h" <<'EOF'
#ifndef _SYS_SYNCHRONIZATION_H
#define _SYS_SYNCHRONIZATION_H
typedef struct { unsigned int __opaque[8]; } sys_lwmutex_t;
typedef struct { int __opaque; } sys_lwmutex_attribute_t;
typedef struct { unsigned int __opaque[8]; } sys_sem_t;
typedef struct { int __opaque; } sys_sem_attribute_t;
typedef struct { unsigned int __opaque[4]; } sys_rwlock_t;
typedef struct { int __opaque; } sys_rwlock_attribute_t;
#endif
EOF
done
if [ ! -f Makefile ]; then
    echo "=== gcc ==="
    ./configure --target=ppu-lv2 --prefix="$PREFIX" --with-sysroot="$SYSROOT" \
        --disable-shared --enable-languages="c,c++" --disable-libssp --disable-libgomp
fi
make MAKEINFO=true -j"$(nproc)" all-gcc || echo "(the target's library support could not be built: the SDK's C library headers are absent)"
make MAKEINFO=true install-gcc || make MAKEINFO=true install || true

# The install step needs the target's library build, which the SDK's C
# library headers make impossible here.  The compiler itself is built, so
# it is installed by hand, in the layout the driver expects.
HOSTDIR="$SRC/gcc/host-x86_64-unknown-linux-gnu/gcc"
LIBDIR="$PREFIX/lib/gcc/ppu-lv2/4.1.1"
mkdir -p "$PREFIX/bin" "$LIBDIR/include"
cp -a "$HOSTDIR/xgcc" "$PREFIX/bin/ppu-lv2-gcc"
for prog in cc1 cc1plus; do
    [ -f "$HOSTDIR/$prog" ] && cp -a "$HOSTDIR/$prog" "$LIBDIR/$prog"
done
cp -a "$SRC/gcc/gcc/ginclude/." "$LIBDIR/include/" 2>/dev/null || true
"$PREFIX/bin/ppu-lv2-gcc" --version || true

# libgcc is only needed to link, and it wants the SDK's target headers.
# A failure here is not fatal for the compiler itself.
make MAKEINFO=true -j"$(nproc)" all || echo "(libgcc not built: linking is not available)"
make MAKEINFO=true install || echo "(libgcc not installed)"

echo "=== the compiler ==="
"$PREFIX/bin/ppu-lv2-gcc" --version
