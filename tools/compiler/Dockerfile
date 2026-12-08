# The host that builds the SDK 1.9.0 generation's PPU toolchain
# (GCC 4.1.1, "CELL 4.1.2.7").  Debian jessie's GCC 4.9 is old enough to
# build GCC 4.1.1 and recent enough to be downloadable, from the Debian
# snapshot archive that setup.sh pins.  The same image runs the compiler
# afterwards: tools/verify_bodies.py --docker names it.
FROM debian:jessie

ENV DEBIAN_FRONTEND=noninteractive

COPY setup.sh /setup.sh
RUN sh /setup.sh

RUN mkdir -p /work/build /usr/local/cell
WORKDIR /work
