#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>

char *sol_format_text(const char *fmt, ...) {
		va_list args;
		va_start(args, fmt);

		va_list copy;
		va_copy(copy, args);
		int length = vsnprintf(NULL, 0, fmt, copy);
		va_end(copy);

		if (length < 0) {
				va_end(args);
				return NULL;
		}

		char *buffer = malloc((size_t)length + 1);

		if (!buffer) {
				va_end(args);
				return NULL;
		}

		vsnprintf(buffer, (size_t)length + 1, fmt, args);
		va_end(args);

		return buffer;
}
