#include "error.h"
#include "sol.h"
#include "value/value.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sol_print_error(const sol_error e) {
		char *str = sol_error_to_string(e);
		if (!str)
				return;
		fprintf(stderr, "%s\n", str);
		free(str);
}

char *sol_error_to_string(const sol_error e) {
		int width = snprintf(NULL, 0, "%zu", e.line);

		size_t len = 0;

		len += snprintf(NULL, 0, "\x1b[1;31merror:\x1b[0m %s\n", sol_etype2str(e.type));

		if (e.message && *e.message)
				len += snprintf(NULL, 0, "  %s\n", e.message);

		if (e.span && *e.span) {
				len += snprintf(NULL, 0, "\n  %*zu | %s\n  %*s   ", width, e.line, e.span, width, "");

				len += e.pos;
				len += 9; /* ANSI escape sequence */
				len += e.len ? e.len : 1;
				len += 4; /* ANSI reset (no newline) */
		} else {
				len--; /* Remove trailing newline */
		}

		char *str = malloc(len + 1);
		if (!str)
				return NULL;

		size_t pos = 0;

		pos +=
		    snprintf(str + pos, len + 1 - pos, "\x1b[1;31merror:\x1b[0m %s\n", sol_etype2str(e.type));

		if (e.message && *e.message)
				pos += snprintf(str + pos, len + 1 - pos, "  %s\n", e.message);

		if (e.span && *e.span) {
				pos += snprintf(str + pos, len + 1 - pos, "\n  %*zu | %s\n  %*s   ", width, e.line, e.span,
				                width, "");

				memset(str + pos, ' ', e.pos);
				pos += e.pos;

				pos += snprintf(str + pos, len + 1 - pos, "\x1b[1;31m");

				memset(str + pos, '^', e.len ? e.len : 1);
				pos += e.len ? e.len : 1;

				pos += snprintf(str + pos, len + 1 - pos, "\x1b[0m");
		} else if (pos > 0) {
				str[--pos] = '\0';
		}

		return str;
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
