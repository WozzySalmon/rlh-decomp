# The float test for a real PS2 (README.md). Needs the ps2dev toolchain:
# PS2DEV (default /root/tools/ps2dev/ps2dev) with PS2SDK under it.
PS2DEV ?= /root/tools/ps2dev/ps2dev
PS2SDK ?= $(PS2DEV)/ps2sdk
export PATH := $(PS2DEV)/bin:$(PS2DEV)/ee/bin:$(PATH)

EE_BIN = rlhfpu.elf
EE_OBJS = main.o kernel.o
EE_LIBS = -ldebug -lkernel

all: $(EE_BIN)

# The kernel is pure: no library calls slipped in for loops or copies.
kernel.o: kernel.c
	$(EE_CC) -D_EE -G0 -O1 -fno-builtin -fno-tree-loop-distribute-patterns -Wall -c $< -o $@

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
