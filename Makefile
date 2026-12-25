# info
VER:= $(shell cat .version)

# output
HYOR:= hyor
HYOR_VERSIONED:= hyor$(VER)

# install path
PREFIX ?= /usr/local

BINDIR:= $(PREFIX)/bin

# tools
INSTALL:= install
RM:= rm
LN:= ln

CC:= clang
CC_FLAGS:= \
	-std=c11 -pedantic \
	-Wall -Wextra \
	-ffunction-sections -fdata-sections \
	-MMD -MP \
	-Iinclude

LD:= $(CC)
LD_FLAGS:= \
	-Wl,--gc-sections \
	-Wl,--strip-all

# input files
CFILES:= $(shell find src -type f -name "*.c")
OFILES:= $(CFILES:.c=.o)
DFILES:= $(OFILES:.o=.d)


.PHONY: all build install uninstall clean


all: build


build: $(HYOR)

$(HYOR): $(OFILES)
	$(LD) $(LD_FLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CC_FLAGS) -c $< -o $@


install: $(HYOR)
	$(INSTALL) -Dm755 $(HYOR) $(DESTDIR)$(BINDIR)/$(HYOR)
	‎$(LN) -sf $(HYOR) $(DESTDIR)$(BINDIR)/$(HYOR_VERSIONED)

uninstall:
	$(RM) -f $(DESTDIR)$(BINDIR)/$(HYOR)


clean:
	$(RM) -f $(OFILES) $(DFILES) $(HYOR)


-include $(DFILES)