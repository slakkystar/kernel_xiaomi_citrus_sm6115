# SPDX-License-Identifier: GPL-2.0-only

srctree := $(abspath $(CURDIR)/../../../)

O ?= $(CURDIR)
OUTPUT ?= $(abspath $(O))/

HOSTCC ?= gcc
HOSTAR ?= ar
RM ?= rm

LIB_SRC   := $(srctree)/tools/lib
SUBCMD_SRC := $(srctree)/tools/lib/subcmd

CFLAGS := -g -O2 -Wall -D_GNU_SOURCE \
	  -I$(srctree)/tools/include \
	  -idirafter $(srctree)/tools/lib \
	  $(shell pkg-config --cflags libbpf 2>/dev/null)

LDFLAGS := $(shell pkg-config --libs libbpf 2>/dev/null || echo -lbpf) -lelf -lz

BINARY := $(OUTPUT)resolve_btfids
OBJS := $(OUTPUT)main.o $(OUTPUT)rbtree.o $(OUTPUT)zalloc.o \
	$(OUTPUT)string.o $(OUTPUT)ctype.o $(OUTPUT)str_error_r.o
SUBCMDOBJ := $(OUTPUT)libsubcmd.a

all: $(BINARY)

$(OUTPUT):
	mkdir -p $@

$(OUTPUT)%.o: %.c | $(OUTPUT)
	$(HOSTCC) $(CFLAGS) -c $< -o $@

$(OUTPUT)%.o: $(LIB_SRC)/%.c | $(OUTPUT)
	$(HOSTCC) $(CFLAGS) -c $< -o $@

$(SUBCMDOBJ): FORCE | $(OUTPUT)
	$(MAKE) -C $(SUBCMD_SRC) OUTPUT=$(OUTPUT) CC=$(HOSTCC) AR=$(HOSTAR) \
		WERROR=0 EXTRA_CFLAGS="$(CFLAGS)"

$(BINARY): $(OBJS) $(SUBCMDOBJ)
	$(HOSTCC) $(OBJS) $(SUBCMDOBJ) $(LDFLAGS) -o $@

clean:
	$(RM) -f $(OBJS) $(SUBCMDOBJ) $(BINARY)

FORCE:

.PHONY: all clean FORCE
