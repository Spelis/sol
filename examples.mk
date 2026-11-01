EXAMPLE_DIR := build/examples
EXAMPLES := $(patsubst examples/%.c,$(EXAMPLE_DIR)/%,$(wildcard examples/*.c))

$(EXAMPLE_DIR)/%: examples/%.c dist/libsol.a | $(EXAMPLE_DIR)
	$(CC) $(CFLAGS) $< dist/libsol.a $(LDFLAGS) $(LDLIBS) -o $@

$(EXAMPLE_DIR):
	mkdir -p $@

.PHONY: examples
examples: $(EXAMPLES)
