-include local.mk

ASSEMBLER_FLAGS = -t nes -D INPUT_PLAYERS=2 -D EVENT_COUNT=16
LINKER_FLAGS = -C unrom.cfg
OUTPUT = test.nes

NESLIB_URL = https://raw.githubusercontent.com/spencerjbeckwith/neslib/main/src
NESLIB_MODULES := input event prand
NESLIB_FILES := $(foreach m,$(NESLIB_MODULES),lib/neslib/$(m).inc lib/neslib/$(m).s)

ASM_FILES := $(shell find src -name '*.s')
O_FILES := $(ASM_FILES:src/%.s=build/%.o)
NESLIB_O_FILES := $(NESLIB_MODULES:%=build/neslib/%.o)

default: $(OUTPUT)

lib/neslib/%.inc:
	curl -fsSL --create-dirs -o $@ $(NESLIB_URL)/$*/$*.inc

lib/neslib/%.s:
	curl -fsSL --create-dirs -o $@ $(NESLIB_URL)/$*/$*.s

build/neslib/%.o: lib/neslib/%.s lib/neslib/%.inc
	@mkdir -p $(dir $@)
	ca65 $(ASSEMBLER_FLAGS) -o $@ $<

build/%.o: src/%.s $(NESLIB_FILES)
	@mkdir -p $(dir $@)
	ca65 $(ASSEMBLER_FLAGS) -I lib/neslib -o $@ $<

$(OUTPUT): $(O_FILES) unrom.cfg $(NESLIB_O_FILES)
	ld65 $(LINKER_FLAGS) $(O_FILES) $(NESLIB_O_FILES) -o $@
	@echo "built $(OUTPUT)"

.PHONY: clean default
clean:
	rm -rf build
	rm -rf lib
	rm -f $(OUTPUT)
	@echo "cleaned"

.SECONDARY: $(NESLIB_FILES)
