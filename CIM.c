# Makefile for C1M2: builds for HOST (native) and MSP432 (cross)
# Usage:
#   make build PLATFORM=HOST
#   make build PLATFORM=MSP432

# Include source lists and include paths
include sources.mk

# Default platform if not set
PLATFORM ?= HOST

# Toolchain selection & flags based on platform
ifeq ($(PLATFORM),HOST)
    CC      := gcc
    CPPFLAGS := -DHOST
    CFLAGS  := -Wall -Werror -g -O0 -std=c99
    LDFLAGS := 
    INCLUDES := $(INCLUDES_HOST)
    SOURCES := $(SOURCES_HOST)
else
    # assume MSP432
    CC      := arm-none-eabi-gcc
    CPPFLAGS := -DMSP432
    # Architecture flags for Cortex-M4
    ARCH_FLAGS := -mcpu=cortex-m4 -mthumb -march=armv7e-m -mfloat-abi=hard -mfpu=fpv4-sp-d16 --specs=nosys.specs
    CFLAGS  := -Wall -Werror -g -O0 -std=c99 $(ARCH_FLAGS)
    LDFLAGS := -T msp432p401r.lds $(ARCH_FLAGS)
    INCLUDES := $(INCLUDES_MSP432)
    SOURCES := $(SOURCES_MSP432)
endif

# Ensure explicit files (no wildcard)
# SOURCES variable should be defined in sources.mk (platform-dependent)
# Example: SOURCES := main.c memory.c system.c

# Derive objects from sources:
OBJECTS := $(patsubst %.c,%.o,$(SOURCES))
DEPS    := $(patsubst %.o,%.d,$(OBJECTS))

# Output files
OUT     := c1m2.out
MAP     := c1m2.map
SIZE    := c1m2.size

# Phony targets
.PHONY: all build compile-all clean distclean help asm preproc size report

# Default target
all: build

# Build: compile and link
build: $(OUT) report
	@echo "Build complete for PLATFORM=$(PLATFORM)."

# Link step
$(OUT): $(OBJECTS)
	@echo "LINKING -> $@"
	$(CC) $(LDFLAGS) $(OBJECTS) -Wl,-Map=$(MAP) -o $(OUT)
	@if command -v $(CC) >/dev/null 2>&1; then \
	    echo "Generating assembly dump from executable..."; \
	    objdump -d $(OUT) > $(OUT:.out=.asm) 2>/dev/null || true; \
	fi

# compile-all: compile object files but do not link
compile-all: $(OBJECTS)
	@echo "All objects compiled."

# Generic rule: compile .c -> .o and create dependency file (.d)
# -MMD -MP creates .d dependency files automatically
%.o: %.c
	@echo "CC $< -> $@"
	$(CC) $(CPPFLAGS) $(INCLUDES) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

# Preprocessed output: .i
%.i: %.c
	@echo "PREPROCESS $< -> $@"
	$(CC) $(CPPFLAGS) $(INCLUDES) -E $< -o $@

# Assembly output: .asm from .c
%.asm: %.c
	@echo "ASM (from C) $< -> $@"
	$(CC) $(CPPFLAGS) $(INCLUDES) $(CFLAGS) -S $< -o $@

# Generate assembly from final executable (disassembly)
%.exe.asm: $(OUT)
	@echo "DISASSEMBLE $< -> $@"
	objdump -d $< > $@ || true

# Map / report (size)
report: size
	@echo "Report generated: $(MAP), $(SIZE)"

size: $(OUT)
	@if command -v size >/dev/null 2>&1; then \
	  size $(OUT) > $(SIZE) || true; \
	else \
	  echo "size tool not found"; \
	fi

# Clean built files
clean:
	@echo "CLEANING build artifacts..."
	-rm -f $(OBJECTS) $(DEPS) $(OUT) $(MAP) $(SIZE) *.asm *.i

# Distclean remove anything else (if needed)
distclean: clean
	@echo "DISTCLEAN (no extra files)"

# Include dependency files if they exist
-include $(DEPS)

# Help/usage
help:
	@echo "Makefile for C1M2"
	@echo "  make build PLATFORM=HOST     -> build native executable ./c1m2.out"
	@echo "  make build PLATFORM=MSP432   -> cross-compile (no native run)"
	@echo "  make compile-all PLATFORM=...-> compile objects (no link)"
	@echo "  make clean                   -> remove build artifacts"
	@echo "  make %.i PLATFORM=...        -> generate preprocessed .i for each .c"
	@echo "  make %.asm PLATFORM=...      -> generate assembly (.asm) from .c"
	@echo "  make size PLATFORM=...       -> produce size report"
