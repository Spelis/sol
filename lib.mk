LIB_TARGET := build/libsol.a
SOLIB_TARGET := build/libsol.so

LIB_SRC := $(shell find src -name "*.c")
LIB_OBJ := $(patsubst src/%.c, build/obj/%.o, $(LIB_SRC))
LIB_DEP := $(LIB_OBJ:.o=.d)

.PHONY: all libsol clean

$(LIB_TARGET): $(LIB_OBJ)
	@mkdir -p $(dir $@)
	$(AR) rcs $@ $^

$(SOLIB_TARGET): $(LIB_OBJ)
	@mkdir -p $(dir $@)
	$(CC) -shared -o $@ $^

build/obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -fPIC -MMD -MP -c $< -o $@

libsol: $(LIB_TARGET) $(SOLIB_TARGET)
	cp src/sol.h build/

-include $(LIB_DEP)
