CC := cc
AR := ar

CFLAGS := -Isrc -Wall -Wextra -Wpedantic
ifeq ($(DEBUG), 1)
	CFLAGS += -g -O0
endif
ifeq ($(DEBUG), 2)
	CFLAGS += -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
endif

all: 

include lib.mk
include examples.mk

clean:
	rm -rf build

.PHONY: all clean
