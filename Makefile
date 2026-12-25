# Fail a recipe if any command in a pipeline fails (cc1 errors must not be
# hidden by the assembler at the end of the C pipeline).
SHELL       := /bin/bash
.SHELLFLAGS := -eo pipefail -c

BASENAME  := slus_010.41
TARGET    := iso/SLUS_010.41
BUILD     := build
ELF       := $(BUILD)/$(BASENAME).elf
EXE       := $(BUILD)/SLUS_010.41
LD_SCRIPT := linker_scripts/$(BASENAME).ld

CROSS     := mips-linux-gnu-
AS        := $(CROSS)as
LD        := $(CROSS)ld
OBJCOPY   := $(CROSS)objcopy
PYTHON    := .venv/bin/python3

# ---- C toolchain (run `bash tools/setup_tools.sh` once to download) ----
CC_VERSION ?= 2.8.1
CC_DIR     := tools/gcc-$(CC_VERSION)-psx
CPP        := $(CC_DIR)/cpp
CC1        := $(CC_DIR)/cc1
MASPSX     := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79 --expand-div
# gcc 2.8.1 aligns jump tables to 8 (.align 3); the original's tables are
# only word-aligned, so cap rodata alignment at 4.
FIXALIGN   := sed 's/^\t\.align\t3$$/\t.align\t2/'

CPPFLAGS  := -undef -lang-c -nostdinc -Iinclude -Isrc -D_LANGUAGE_C -DUSE_INCLUDE_ASM
CFLAGS    := -quiet -O2 -G0 -mips1 -mcpu=3000 -mgas -msoft-float -fgnu-linker -funsigned-char

# Source files the original build compiled without optimisation
# (frame-pointer prologues, every variable kept on the stack).
O0_SRCS   := src/game/unk_80043F90.c
$(O0_SRCS:%.c=$(BUILD)/%.o): CFLAGS := -quiet -O0 -G0 -mips1 -mcpu=3000 -mgas -msoft-float -fgnu-linker -funsigned-char

# Most game-logic objects were assembled without divide-by-zero checks
# (no break 7 after div); unk_800191D4 and the sound objects have them.
NODIV_SRCS := src/game/main.c src/game/main_entry.c src/game/unk_8002B070.c \
              src/game/unk_8002FE30.c src/game/unk_8003CB78.c src/game/unk_8003DD74.c \
              src/game/unk_8003FD00.c src/game/unk_80040928.c
$(NODIV_SRCS:%.c=$(BUILD)/%.o): MASPSX := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79
# The field overlay has no divide-by-zero checks either.
$(BUILD)/src/ov_%.o: MASPSX := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79
# ...except the battle object from func_800AA9DC to func_800B3D8C: every
# divide in it has the checks (the battle code around it has none).
$(BUILD)/src/ov_battle/battle_800AA9DC.o: MASPSX := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79 --expand-div
# The PsyQ library objects in the main EXE were compiled with the SN Systems
# gcc 2.7.2 (plain signed char) writing for ASPSX (-mmips-as: no split
# %hi/%lo, so struct bases stay in registers), and assembled with ASPSX, whose
# delay-slot filling tools/aspsx_delay_slots.py reproduces. gcc-2.7.2-lib is
# made by tools/patch_lib_cc1.py. -mhard-float only shows in gcc's loop pass:
# more registers to count, so more constants move out of loops.
LIB_CFLAGS := -quiet -O2 -G0 -mips1 -mcpu=3000 -msoft-float -fgnu-linker -fsigned-char
$(BUILD)/src/lib/%.o: CC1 := tools/gcc-2.7.2-lib/cc1
$(BUILD)/src/lib/%.o: CFLAGS := $(LIB_CFLAGS:-msoft-float=-mhard-float) -mmips-as
# The double-precision helpers were built with soft float
LIB_SOFT := libmath/sqrt libmath/adddf3 libsn/_fixusdf
$(LIB_SOFT:%=$(BUILD)/src/lib/%.o): CFLAGS := $(LIB_CFLAGS) -mmips-as
# These fit the later build, writing for GNU as (split addresses)
LIB_CDK_GAS := libmath/gedf2
$(LIB_CDK_GAS:%=$(BUILD)/src/lib/%.o): CC1 := tools/gcc-2.7.2-cdk/cc1
$(LIB_CDK_GAS:%=$(BUILD)/src/lib/%.o): CFLAGS := $(LIB_CFLAGS) -mgas
# ...and this one the plain gcc 2.7.2
$(BUILD)/src/lib/libmath/fixdfsi.o: CC1 := tools/gcc-2.7.2-psx/cc1
$(BUILD)/src/lib/libmath/fixdfsi.o: CFLAGS := $(LIB_CFLAGS) -mgas
$(BUILD)/src/lib/%.o: FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py
# The square root loads its double constants from .rdata.
$(BUILD)/src/lib/libmath/sqrt.o: FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py | $(PYTHON) tools/aspsx_li_d.py
# libcd/bios: its jump table is only word-aligned here (the object starts at 4 mod 8).
$(BUILD)/src/lib/libcd/bios.o: FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py | sed 's/^\t\.align\t3$$/\t.align\t2/'
# ASPSX pads each object's sections to 16 bytes (the nops after the last
# function), so let GNU as pad these objects too.
$(BUILD)/src/lib/%.o: ASFLAGS := -EL -I. -Iinclude -march=r3000 -mtune=r3000 -O1 -G0
# ...except these, which end without padding (assembled separately:
# libsn and most of libgte are hand-written asm).
LIB_NOPAD := 2mbyte libgte/fog_02 libgte/msc00 libgte/smp_05 \
             libgte/smp_06 libetc/vmode unk_800285D8 unk_8004B230 libsn/lseek \
             libsn/fsinit libsn/snread libsn/snwrite libsn/_fixusdf \
             libpad/padentry libcd/bios libspu/s_m_util unk_80029AA4
$(LIB_NOPAD:%=$(BUILD)/src/lib/%.o): ASFLAGS := -EL -I. -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0
# The PsyQ libpress object at the start of the field overlay was compiled
# with gcc 2.7.2 (unfilled jr delay slots), not the game's 2.8.1.
$(BUILD)/src/ov_field/libpress.o: CC1 := tools/gcc-2.7.2-lib/cc1
$(BUILD)/src/ov_field/libpress.o: CFLAGS := $(LIB_CFLAGS:-msoft-float=-mhard-float) -mmips-as
$(BUILD)/src/ov_field/libpress.o: FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py | sed -e '$$a\\t.rdata\n\t.align\t2\n\t.word\t0'
# The double-precision maths library at the start of the result overlay is
# another PsyQ library, one object per function: gcc 2.7.2 with ASPSX
# delay-slot filling for some, the SN Systems cygnus-2.7.2 (unfilled jr
# delay slots) for the rest.
RESULT_MATH := libmath libmath_div libmath_neg
RESULT_MATH_CDK := libmath_sub libmath_cmp libmath_negd
$(RESULT_MATH:%=$(BUILD)/src/ov_result/%.o): CC1 := tools/gcc-2.7.2-psx/cc1
$(RESULT_MATH:%=$(BUILD)/src/ov_result/%.o): FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py
$(RESULT_MATH_CDK:%=$(BUILD)/src/ov_result/%.o): CC1 := tools/gcc-2.7.2-cdk/cc1
# Jump tables here are 8-aligned relative to an object start at 4 mod 8,
# so gcc's own .align 3 is kept.
MENU_OBJS := menu_801D3174 menu_801EAABC menu_801EEC00
$(BUILD)/src/ov_result/result_801EA000.o: FIXALIGN := cat
$(BUILD)/src/game/unk_80040928.o: FIXALIGN := cat
$(MENU_OBJS:%=$(BUILD)/src/ov_menu/%.o): FIXALIGN := cat
# Here every jump table but the second (func_80031AC0) keeps the .align 3.
$(BUILD)/src/game/unk_8002FE30.o: FIXALIGN := awk '/^\t\.align\t3$$/ && ++n == 2 {print "\t.align\t2"; next} 1'
# The menu starts with three objects compiled like the PsyQ library.
MENU_LIB := $(patsubst %,$(BUILD)/src/ov_menu/%.o,lib_801D2804 lib_801D2DB4 lib_801D2EE4)
$(MENU_LIB): CC1 := tools/gcc-2.7.2-lib/cc1
$(MENU_LIB): CFLAGS := $(LIB_CFLAGS:-msoft-float=-mhard-float) -mmips-as
$(MENU_LIB): FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py
$(MENU_LIB): ASFLAGS := -EL -I. -Iinclude -march=r3000 -mtune=r3000 -O1 -G0
# its .rodata (one string) was padded to 16 bytes too
$(BUILD)/src/ov_menu/lib_801D2804.o: FIXALIGN := $(PYTHON) tools/aspsx_delay_slots.py | sed -e '$$a\\t.rdata\n\t.space\t12'
# maspsx misses one mult hazard nop here (mflo, unrelated load, mult).
$(BUILD)/src/ov_eff_46black/46black_801C5E04.o: FIXALIGN := $(PYTHON) tools/aspsx_mflo_nop.py
# maspsx drops the load-delay nop before a %lo(sym)(reg) access (func_800ADE24).
$(BUILD)/src/ov_field/field_800A39B4.o: FIXALIGN := $(PYTHON) tools/aspsx_lo_nop.py
# lib/unk_80029AA4 sits among the PsyQ libs but is game code built with the
# game's gcc 2.8.1 (lui/%lo pairs share the base register, no ASPSX fill,
# no divide-by-zero checks).
$(BUILD)/src/lib/unk_80029AA4.o: CC1 := tools/gcc-2.8.1-psx/cc1
$(BUILD)/src/lib/unk_8004B230.o: CC1 := tools/gcc-2.8.1-psx/cc1
$(BUILD)/src/lib/unk_80029AA4.o: CFLAGS := -quiet -O2 -G0 -mips1 -mcpu=3000 -mgas -msoft-float -fgnu-linker -funsigned-char
$(BUILD)/src/lib/unk_8004B230.o: CFLAGS := -quiet -O2 -G0 -mips1 -mcpu=3000 -mgas -msoft-float -fgnu-linker -funsigned-char
# (the .rodata of unk_80029AA4 starts at 4 mod 8, so both of its jump tables
# have one word of padding in front)
$(BUILD)/src/lib/unk_80029AA4.o: FIXALIGN := sed 's/^\t\.align\t3$$/\t.align\t2\n\t.word\t0/'
$(BUILD)/src/lib/unk_8004B230.o: FIXALIGN := sed 's/^\t\.align\t3$$/\t.align\t2/'
$(BUILD)/src/lib/unk_80029AA4.o: MASPSX := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79
$(BUILD)/src/lib/unk_8004B230.o: MASPSX := $(PYTHON) tools/maspsx/maspsx.py --aspsx-version=2.79
# libsn/_fixusdf (__fixunsdfsi) is C, but its object was assembled without
# ASPSX delay-slot filling (the jr slot stays a nop).
$(BUILD)/src/lib/libsn/_fixusdf.o: FIXALIGN := sed 's/^\t\.align\t3$$/\t.align\t2/'
# PCread and PCwrite likewise, and by the plain gcc 2.7.2
LIB_SN := libsn/read libsn/creat
$(LIB_SN:%=$(BUILD)/src/lib/%.o): CC1 := tools/gcc-2.7.2-psx/cc1
$(LIB_SN:%=$(BUILD)/src/lib/%.o): CFLAGS := $(LIB_CFLAGS) -mgas
$(LIB_SN:%=$(BUILD)/src/lib/%.o): FIXALIGN := sed 's/^\t\.align\t3$$/\t.align\t2/'

ASFLAGS   := -EL -I. -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0
# main was a separate object built with -G8. ASPSX only used $gp for variables
# the object itself owned (gProgramState), so drop the .extern sizes gcc writes for
# the others. The last line pads its strings to a word, as ASPSX did.
$(BUILD)/src/game/main_entry.o: CFLAGS := -quiet -O2 -G8 -mips1 -mcpu=3000 -mgas -msoft-float -fgnu-linker -funsigned-char
$(BUILD)/src/game/main_entry.o: FIXALIGN := sed -e '$$a\\t.rdata\n\t.align\t2' -e '/^\t\.extern\t/d'
$(BUILD)/src/game/main_entry.o: ASFLAGS := -EL -I. -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G8
LDFLAGS   := -EL -nostdlib --no-check-sections -T undefined_funcs.txt -T linker_scripts/undefined_funcs_auto.txt \
             -T linker_scripts/undefined_syms_auto.txt -T $(LD_SCRIPT) -Map $(BUILD)/$(BASENAME).map

# Only the asm that the linker script actually uses (not asm/nonmatchings,
# which is pulled into C files through INCLUDE_ASM).
S_FILES   := $(shell find asm -name '*.s' -not -path 'asm/nonmatchings/*' -not -path 'asm/ov_*' 2>/dev/null)
C_FILES   := $(shell find src -name '*.c' -not -path 'src/ov_*' 2>/dev/null)
BIN_FILES := $(shell find assets -name '*.bin' 2>/dev/null)
O_FILES   := $(S_FILES:%.s=$(BUILD)/%.o) $(C_FILES:%.c=$(BUILD)/%.o) $(BIN_FILES:%.bin=$(BUILD)/%.o)

.DEFAULT_GOAL := all

# ---- Overlays (disc files loaded at runtime; see docs/overlays.md) ----
# Each one is split from iso/files/NNNN.bin (tools/extract_files.py), linked on
# its own against the main EXE's symbols, and compared with the disc file.
OVERLAYS      := ov_field ov_battle ov_menu ov_enct ov_result ov_name ov_shop ov_party \
                 ov_monmenu ov_party2 ov_playinit ov_miyatest
ov_battle_FILE := 0005
ov_field_FILE := 0003
ov_menu_FILE  := 0039
ov_enct_FILE  := 0007
ov_result_FILE := 0008
ov_name_FILE  := 0037
ov_shop_FILE  := 0225
ov_party_FILE := 2053
ov_monmenu_FILE := 2054
ov_party2_FILE := 2057
ov_playinit_FILE := 2056
ov_miyatest_FILE := 0004

# Overlays kept out of the repo (e.g. developer-only files the retail game never loads):
# list them in an untracked local.mk as `OVERLAYS += ov_x` and `ov_x_FILE := NNNN`.
# Battle effect programs: effects/ov_eff_*.yaml, listed in effects/effects.mk
# (both generated by tools/mkeffects.py).
include effects/effects.mk
OVERLAYS += $(EFFECTS)

-include local.mk

# splat takes C functions that return a pointer for undefined, and would give them
# a fixed address. $(call OWN_NAMES,symbols,undefined): the names in the first file
# are all defined in C, take them out of the second.
define OWN_NAMES
awk 'NR==FNR { own[$$1]; next } !($$1 in own)' $(1) $(2) > $(2).tmp && mv $(2).tmp $(2)
endef

# splat writes .align 3 on jump tables that happen to sit on an 8-byte boundary.
# They only need word alignment, and since the battle overlay was split into
# three objects (the third one's rodata starts at 0x800A38AC) the stricter
# alignment would add padding.
ov_battle_POSTSPLIT = sed -i 's/^\.align 3$$/.align 2/' asm/ov_battle/nonmatchings/*/*.s && \
	$(call OWN_NAMES,symbol_addrs_ov_battle.txt,linker_scripts/ov_battle_undefined_funcs_auto.txt)

define OVERLAY_RULES
$(1)_S   := $$(shell find asm/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
$(1)_C   := $$(shell find src/$(1) -name '*.c' 2>/dev/null)
$(1)_O   := $$($(1)_S:%.s=$(BUILD)/%.o) $$($(1)_C:%.c=$(BUILD)/%.o)
$(1)_LDFLAGS := -EL -nostdlib --no-check-sections -T undefined_funcs.txt \
                -T linker_scripts/$(1)_undefined_funcs_auto.txt \
                -T linker_scripts/$(1)_undefined_syms_auto.txt \
                -T linker_scripts/$(1).ld -Map $(BUILD)/$(1).map

$(BUILD)/$(1).elf: $$($(1)_O) linker_scripts/$(1).ld
	$$(LD) $$($(1)_LDFLAGS) -o $$@

$(BUILD)/files/$$($(1)_FILE).bin: $(BUILD)/$(1).elf
	@mkdir -p $$(dir $$@)
	$$(OBJCOPY) -O binary --gap-fill 0x00 $$< $$@

check-$(1): $(BUILD)/files/$$($(1)_FILE).bin
	@sha1sum $$< iso/files/$$($(1)_FILE).bin
	@cmp $$< iso/files/$$($(1)_FILE).bin && echo "OK: $$< matches" || (echo "MISMATCH: $(1)"; exit 1)

split-$(1):
	$$(PYTHON) -m splat split $$(or $$($(1)_YAML),$(1).yaml)
	$$($(1)_POSTSPLIT)
endef
$(foreach ov,$(OVERLAYS),$(eval $(call OVERLAY_RULES,$(ov))))
# The battle sources share headers next to them (written when the file was split)
$(ov_battle_C:%.c=$(BUILD)/%.o): $(wildcard src/ov_battle/*.h)

.PHONY: all verify split check clean progress $(OVERLAYS:%=check-%) $(OVERLAYS:%=split-%)
.DELETE_ON_ERROR:

# Overlays are checked too once they have been extracted into iso/files/.
all: check $(foreach ov,$(OVERLAYS),$(if $(wildcard iso/files/$($(ov)_FILE).bin),check-$(ov)))

# The full check: like `all`, but an overlay that was not extracted is an error.
verify:
	@$(PYTHON) tools/check_inputs.py $(BASENAME).yaml $(foreach ov,$(OVERLAYS),$(or $($(ov)_YAML),$(ov).yaml))
	@$(MAKE) --no-print-directory check $(OVERLAYS:%=check-%)
	@echo "VERIFIED: the EXE and all $(words $(OVERLAYS)) overlays match"

split:
	$(PYTHON) -m splat split $(BASENAME).yaml
	$(call OWN_NAMES,symbol_addrs_blob.txt,linker_scripts/undefined_funcs_auto.txt)

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# C: preprocess -> PS1 gcc cc1 -> maspsx (ASPSX emulation) -> GNU as
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) $< | $(CC1) $(CFLAGS) | $(FIXALIGN) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

# No per-file dependency tracking: rebuild every C object when a header changes
$(C_FILES:%.c=$(BUILD)/%.o): $(wildcard include/*.h)
$(filter $(BUILD)/src/lib/%,$(C_FILES:%.c=$(BUILD)/%.o)): $(wildcard src/lib/*/*.h)

$(BUILD)/%.o: %.bin
	@mkdir -p $(dir $@)
	$(LD) -EL -r -b binary -o $@ $<

$(ELF): $(O_FILES) $(LD_SCRIPT)
	$(LD) $(LDFLAGS) -o $@

$(EXE): $(ELF)
	$(OBJCOPY) -O binary --gap-fill 0x00 $< $@

check: $(EXE)
	@sha1sum $(EXE) $(TARGET)
	@cmp $(EXE) $(TARGET) && echo "OK: $(EXE) matches" || (echo "MISMATCH"; exit 1)

clean:
	rm -rf $(BUILD)

# Refresh progress/files.csv and add this commit to progress/history.csv
progress: check
	$(PYTHON) tools/progress.py --files-csv progress/files.csv --funcs-csv progress/functions.csv --history progress/history.csv
