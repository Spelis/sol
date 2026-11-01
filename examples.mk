EXAMPLE_DIR := build/examples

C_EXAMPLES := $(patsubst examples/%.c,$(EXAMPLE_DIR)/%,$(wildcard examples/*.c))
CPP_EXAMPLES := $(patsubst examples/%.cpp,$(EXAMPLE_DIR)/%,$(wildcard examples/*.cpp))

EXAMPLES := $(C_EXAMPLES) $(CPP_EXAMPLES)

$(EXAMPLE_DIR)/%: examples/%.c build/libsol.a | $(EXAMPLE_DIR)
	$(CC) $(CFLAGS) $< build/libsol.a $(LDFLAGS) $(LDLIBS) -o $@

$(EXAMPLE_DIR)/%: examples/%.cpp build/libsol.a | $(EXAMPLE_DIR)
	$(CXX) $(CXXFLAGS) $< build/libsol.a $(LDFLAGS) $(LDLIBS) -o $@

$(EXAMPLE_DIR):
	mkdir -p $@

.PHONY: examples
examples: $(EXAMPLES)
