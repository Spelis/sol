CC := cc
AR := ar

CFLAGS := -Isrc -Wall -Wextra -Wpedantic

all: 

include lib.mk
include formatter.mk
include examples.mk

clean:
	rm -rf build

.PHONY: all clean
