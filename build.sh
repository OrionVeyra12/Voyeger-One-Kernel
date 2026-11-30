#!/bin/bash

unset CPATH C_INCLUDE_PATH CPLUS_INCLUDE_PATH OBJC_INCLUDE_PATH PKG_CONFIG_PATH
export PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin"

export ARCH=arm64
export SUBARCH=arm64
export KBUILD_BUILD_USER="Zyrax"
export KBUILD_BUILD_HOST="Termux-Ubuntu"

# Sesuaikan nama file kedua dengan hasil langkah 1
DEFCONFIG="vendor/xiaomi/miatoll_defconfig"

rm -rf out
mkdir -p out

make O=out ARCH=arm64 HOSTCC=gcc HOSTCXX=g++ $DEFCONFIG

make -j$(nproc --all) O=out \
    ARCH=arm64 \
    HOSTCC=gcc \
    HOSTCXX=g++ \
    CC=clang-12 \
    CLANG_TRIPLE=aarch64-linux-gnu- \
    CROSS_COMPILE=aarch64-linux-gnu- \
    CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
    AR=llvm-ar-12 \
    NM=llvm-nm-12 \
    OBJCOPY=llvm-objcopy-12 \
    OBJDUMP=llvm-objdump-12 \
    STRIP=llvm-strip-12 \
    LD=ld.lld-12
