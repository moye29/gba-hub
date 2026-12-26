#!/bin/sh
set -eu
d=${BLOCKSDS:-/opt/blocksds/core}
bin=${WONDERFUL_TOOLCHAIN:-/opt/wonderful}/toolchain/gcc-arm-none-eabi/bin
export BLOCKSDS="$d"
echo 'ba46dcffb67cf9f4b1b3f09048d2432a63d1c809a5c04da0927b4c2d8ad63eb6  hall/loader.bin' | sha256sum -c -
"$bin/arm-none-eabi-gcc" -mthumb -mcpu=arm946e-s+nofp -Os -ffunction-sections -fdata-sections "-specs=$d/sys/crts/ds_arm9.specs" "-I$d/libs/libnds/include" "-L$d/libs/libnds/lib" hall/hall.c hall/embed.s -Wl,--start-group -lnds9 -lc -lgcc -Wl,--end-group -o hall/hall.elf
"$d/tools/ndstool/ndstool" -c hall/hall.nds -9 hall/hall.elf -7 "$d/sys/arm7/main_core/arm7_maxmod.elf"
