# Perlu BlocksDS. Membuat ulang data: cd tools && DS=1 python3 build.py
NAME := Tilawah
GAME_TITLE := Tilawah
GAME_SUBTITLE := Al-Qur'an dan terjemahan
GAME_AUTHOR := deavega
GAME_ICON := icon.gif
SOURCES_C := $(addprefix src/,main.c app.c gambar.c pulang.c) $(wildcard src/helix/*.c)
SOURCES_S := src/helix/asmpoly.s src/pulang7.s src/pulang9.s
SOURCEDIRS := docs
NITROFSDIR := data
DEFINES := -DARM $(EXTRA)
CFLAGS := -Wno-misleading-indentation -Wno-format-truncation -Wno-unused-function
include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
$(BUILDDIR)/src/helix/%.c.o: CFLAGS := $(subst -mthumb,-marm,$(CFLAGS)) -w
$(BUILDDIR)/src/gambar.c.o: CFLAGS := $(subst -mthumb,-marm,$(CFLAGS)) -O3
$(BUILDDIR)/src/helix/%.s.o: ASFLAGS := $(subst -mthumb,-marm,$(ASFLAGS))
