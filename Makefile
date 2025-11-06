# Compiler and flags
CC := gcc
CFLAGS := -fno-builtin -nostdlib -static -Os

# Output name
TARGET := custom_print

# Build directory
BUILDDIR := build

# Source directories to search
SRC_DIRS := . include

# Find all .c source files in these directories
SRC := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))

# Object files (flattened into one build directory)
OBJ := $(patsubst %.c,$(BUILDDIR)/%.o,$(notdir $(SRC)))

# Default rule
all: $(TARGET)

run: clean $(TARGET)
	@echo "\n------------ Running ------------\n"
	@./$(BUILDDIR)/$(TARGET)

# Link step
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(BUILDDIR)/$(TARGET)

# Ensure build directory exists
$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

# Pattern rule: explicitly define dependency between each .o and its matching .c
# This ensures recompilation happens when a .c file changes.
define COMPILE_template
$(BUILDDIR)/$(notdir $(1:.c=.o)): $(1) | $(BUILDDIR)
# 	@echo "Compiling $(1) -> $$@"
	$$(CC) $$(CFLAGS) -c $(1) -o $$@
endef

# Expand a compile rule for every source file
$(foreach src,$(SRC),$(eval $(call COMPILE_template,$(src))))

# Clean rule
clean:
	@rm -rf $(BUILDDIR)