#include "error.h"
#include "sol.h"
#include "value/value.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sol_print_error(const sol_error e) {
		fprintf(stderr, "\x1b[1;31merror:\x1b[0m %s\n", sol_etype2str(e.type));

		if (e.message)
				fprintf(stderr, "  %s\n", e.message);

		if (!e.span)
				return;

		fprintf(stderr, "\n");

		// Source line
		int width = snprintf(NULL, 0, "%zu", e.line);
		fprintf(stderr, "  %*zu | %s\n", width, e.line, e.span);
		fprintf(stderr, "  %*s   ", width, "");

		// Underline
		for (size_t i = 0; i < e.pos; i++)
				fputc(' ', stderr);

		fprintf(stderr, "\x1b[1;31m");

		for (size_t i = 0; i < (e.len ? e.len : 1); i++)
				fputc('^', stderr);

		fprintf(stderr, "\x1b[0m\n");
}

void sol_free_error(sol_error *error) {
		if (!error)
				return;

		free(error->message);
		free(error->span);

		*error = (sol_error){0};
}

void sol_set_error(sol_error *error, sol_error new) {
		if (!error || error->message) {
				free(new.message);
				free(new.span);
				return;
		}

		*error = new;
}

sol_source_span sol_span(const char *source, size_t source_len, size_t start, size_t len) {
		sol_source_span span = {0};

		if (!source)
				return span;

		if (start > source_len)
				start = source_len;

		size_t line_start = start;
		size_t line_end = start;

		while (line_start > 0 && source[line_start - 1] != '\n' && source[line_start - 1] != '\r')
				line_start--;

		while (line_end < source_len && source[line_end] != '\n' && source[line_end] != '\r')
				line_end++;

		size_t line_len = line_end - line_start;

		span.source = malloc(line_len + 1);

		if (!span.source)
				return span;

		memcpy(span.source, source + line_start, line_len);
		span.source[line_len] = '\0';

		span.pos = start - line_start;
		span.len = len ? len : 1;

		if (span.pos < line_len && span.len > line_len - span.pos)
				span.len = line_len - span.pos;

		return span;
}
