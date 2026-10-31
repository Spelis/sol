build/solprettify: tools/solprettify.c build/libsol.a
	$(CC) $(CFLAGS) $< build/libsol.a -o $@

build/solminify: tools/solminify.c build/libsol.a
	$(CC) $(CFLAGS) $< build/libsol.a -o $@

solfmt: build/solprettify build/solminify
