CC      = gcc
TARGET  = app
SRCS    = main.c utils.c
OBJS    = $(SRCS:.c=.o)

# Default configuration if none is specified
BUILD   ?= debug

# Base flags shared across all builds
CFLAGS   = -Wall -Wextra
LDFLAGS  =

# Configuration-specific flags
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

# Build Rules
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean

clean:
	rm -f $(OBJS) $(TARGET)
