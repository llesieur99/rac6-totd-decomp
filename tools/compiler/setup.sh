#!/bin/sh
# Prepare the jessie container for the Cell OS Lv-2 toolchain build.
set -e
printf 'deb http://snapshot.debian.org/archive/debian/20210326T030000Z jessie main\ndeb http://snapshot.debian.org/archive/debian-security/20210326T030000Z jessie/updates main\n' > /etc/apt/sources.list
echo 'Acquire::Check-Valid-Until "false";' > /etc/apt/apt.conf.d/99no-check-valid-until
echo 'Acquire::AllowInsecureRepositories "true";' > /etc/apt/apt.conf.d/99allow-insecure
apt-get -o Acquire::Retries=3 update
apt-get -y --allow-unauthenticated install \
    bison build-essential csh flex git gperf libelf-dev libgmp-dev \
    libncurses5-dev libssl-dev libtool-bin patch pkg-config tcsh texinfo \
    wget zlib1g-dev python2.7
apt-get -y clean autoclean autoremove
rm -rf /var/lib/apt/lists/*
