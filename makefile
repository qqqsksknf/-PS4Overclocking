TC  := $(OO_PS4_TOOLCHAIN)
SDK := $(GOLDHEN_SDK)
CRT := $(shell find $(SDK) -name "crtprx.o" | head -n 1)
CFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -Wall -Wextra -O2 -nostdinc -isystem $(TC)/include -Iinclude
LDFLAGS := -m elf_x86_64 -pie --script $(TC)/link.x -e _init --eh-frame-hdr -L$(TC)/lib
LIBS := -lkernel -lSceLibcInternal -lScePad -lSceUserService -lSceSysUtil
OBJS := src/main.o src/kmsr.o src/kring0.o

PS4Overclocking.prx: $(OBJS); ld.lld $(LDFLAGS) $(CRT) $(OBJS) $(LIBS) -o plugin.elf && $(TC)/bin/linux/create-fself -in=plugin.elf -out=plugin.oelf --lib=$@ --paid 0x3800000000000011
src/kring0.o: CFLAGS += -ffreestanding -fno-builtin -fno-stack-protector -mno-red-zone -fno-jump-tables
%.o: %.c include/plugin.h include/kmsr.h; clang $(CFLAGS) -c $< -o $@
clean:; rm -f $(OBJS) plugin.elf plugin.oelf PS4Overclocking.prx
