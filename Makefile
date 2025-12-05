CC := gcc
CFLAGS := -Wall -Wextra -O2 -Iinclude
DEPFLAGS := -MMD -MP
LDFLAGS :=
LDLIBS :=

OUTDIR := out
SRCDIR := src
BINDIR := $(OUTDIR)/bin
OBJDIR := $(OUTDIR)/obj

TARGET := $(BINDIR)/simple-mnemonic

SRCS := $(shell find $(SRCDIR) -type f -name '*.c')
OBJS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))

.PHONY: all clean run test

all: $(TARGET)

test:
	@echo $(SRCS);
	@echo $(OBJS);

run: all
	@./$(TARGET)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $^ -o $@
	
clean:
	rm -rf $(OUTDIR)

-include $(OBJS:.o=.d)
