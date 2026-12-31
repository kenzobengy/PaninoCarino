#!/bin/bash
# versione Wii (dentro devkitpro/devkitppc)
set -e; cd "$(dirname "$0")/.."; P=$DEVKITPPC/bin/powerpc-eabi; [ -x $P-gcc ] || P=$DEVKITPRO/devkitPPC/bin/powerpc-eabi; O=$DEVKITPRO/libogc; PL=$DEVKITPRO/portlibs/ppc; B=${B:-out/wii}; mkdir -p $B
F="-O2 -ffast-math -mrvl -mcpu=750 -meabi -mhard-float -DGEKKO -DHW_RVL -DWII -I$O/include -I$PL/include -ffunction-sections -fdata-sections -Wall -Wno-misleading-indentation -Wno-unused $X"
$P-gcc $F -c src/core.c -o $B/core.o; $P-gcc $F -c wii/gfx_gx.c -o $B/gfx_gx.o; $P-gcc $F -c wii/main_wii.c -o $B/main_wii.o
$P-gcc -mrvl -mcpu=750 -meabi -mhard-float -Wl,--gc-sections $B/core.o $B/gfx_gx.o $B/main_wii.o -L$O/lib/wii -L$PL/lib -lfat -lwiiuse -lbte -lasnd -logc -lm -o $B/boot.elf; $DEVKITPRO/tools/bin/elf2dol $B/boot.elf $B/boot.dol; ls -la $B/boot.dol
