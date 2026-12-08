#!/bin/bash
set -e
CROSS_TOOL="/usr/local/arm/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-"

make V=1 ARCH=arm CROSS_COMPILE=${CROSS_TOOL}

echo"======================================="
echo"U-boot 编译完成!"
echo"======================================="