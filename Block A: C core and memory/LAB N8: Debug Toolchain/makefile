CC      = gcc
SRCS    = B1.c B2.c B3.c B4.c B5.c B6.c B7.c B8.c B9.c
BUILD   ?= debug

CFLAGS   = -Wall -Wextra
LDFLAGS  =

ifeq ($(BUILD), debug)
    CFLAGS  += -O0 -g
else ifeq ($(BUILD), sanitize)
    CFLAGS  += -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined
    LDFLAGS += -fsanitize=address,undefined
else ifeq ($(BUILD), valgrind)
    CFLAGS  += -O0 -g
else ifeq ($(BUILD), release)
    CFLAGS  += -O2
else
    $(error Unknown BUILD type: $(BUILD). Use debug, sanitize, valgrind, or release)
endif

TARGETS = $(SRCS:.c=_$(BUILD))

all: $(TARGETS)

%_$(BUILD): src/%.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

clean:
	rm -f *_debug *_sanitize *_valgrind *_release
