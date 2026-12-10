# Find all sources, relative to SRC_DIR
C_SOURCES   := $(shell find $(SRC_DIR) -name '*.c'   -printf "%P\n")
ASM_SOURCES := $(shell find $(SRC_DIR) -name '*.asm' -printf "%P\n")

C_OBJS   := $(patsubst %.c,   $(BUILD_DIR)/%.o,     $(C_SOURCES))
ASM_OBJS := $(patsubst %.asm, $(BUILD_DIR)/%.asm.o, $(ASM_SOURCES))

FONT := assets/fonts/spleen-8x16.psf
FONT_OBJ := $(BUILD_DIR)/font.o


$(ISO_DIR)/boot/$(PROJECT_NAME): $(C_OBJS) $(ASM_OBJS) $(FONT_OBJ) | create
	$(LD) $(LDFLAGS) -o $@ $^ -lgcc


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/cpu/isr_gen.c | create
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.asm.o: $(SRC_DIR)/%.asm $(SRC_DIR)/cpu/isr_gen.inc | create
	@mkdir -p $(dir $@)
	$(ASM)  $(ASMFLAGS) -o $@ $<

$(SRC_DIR)/cpu/isr_gen.inc: $(TOOLS_DIR)/gen_isr.py
	python3 $< asm > $@

$(SRC_DIR)/cpu/isr_gen.c: $(TOOLS_DIR)/gen_isr.py
	python3 $< c > $@

$(FONT_OBJ): $(FONT) | create
	@mkdir -p $(dir $@)
	objcopy \
	--rename-section .data=.rodata \
	--redefine-sym _binary_assets_fonts_spleen_8x16_psf_start=font_start \
	--redefine-sym _binary_assets_fonts_spleen_8x16_psf_end=font_end \
	--redefine-sym _binary_assets_fonts_spleen_8x16_psf_size=font_size \
	-I binary -O elf64-x86-64 -B i386:x86-64 \
	$< $@