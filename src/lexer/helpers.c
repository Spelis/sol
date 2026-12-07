#include "lexer.h"
#include <ctype.h>
#include <stddef.h>
#include <string.h>

void sol_lexer_init(sol_lexer *l, const char *source) {
		*l = (sol_lexer){
		    .source = source,
		    .offset = 0,
		    .len = strlen(source),
		    .line = 1,
		    .column = 1,
		};
}

bool sol_is_ident_start(char c) {
		return isalpha((unsigned char)c) || c == '_';
}

bool sol_is_ident_continue(char c) {
		return isalnum((unsigned char)c) || c == '_';
}

char sol_lexer_peek(sol_lexer *l) {
		return l->source[l->offset];
}

char sol_lexer_advance(sol_lexer *l) {
		char c = l->source[l->offset++];

		if (c == '\n') {
				l->line++;
				l->column = 1;
		} else {
				l->column++;
		}

		return c;
}

bool sol_lexer_match(sol_lexer *l, char expected) {
		if (sol_lexer_peek(l) != expected)
				return false;

		sol_lexer_advance(l);
		return true;
}

void sol_lexer_skip(sol_lexer *l) {
		while (isspace((unsigned char)sol_lexer_peek(l)))
				sol_lexer_advance(l);
}

ptrdiff_t sol_lexer_escape(sol_lexer *l, char *out) {
		if (!sol_lexer_match(l, '\\'))
				return 0;

		const char *src = l->source + l->offset;
		ptrdiff_t len = sol_escape(&src, out);

		if (len < 0)
				return len;

		while ((l->source + l->offset) < src)
				sol_lexer_advance(l);

		return len + 1; /* Include the backslash. */
}

sol_token sol_lexer_token(sol_lexer *l, sol_token_type type, size_t start, size_t line,
                          size_t column) {
		return (sol_token){
		    .type = type,
		    .start = l->source + start,
		    .length = l->offset - start,
		    .line = line,
		    .column = column,
		};
}

static int sol_hex_value(char c) {
		if (c >= '0' && c <= '9')
				return c - '0';
		if (c >= 'a' && c <= 'f')
				return c - 'a' + 10;
		if (c >= 'A' && c <= 'F')
				return c - 'A' + 10;

		return -1;
}

ptrdiff_t sol_escape(const char **src, char *out) {
		const char *start = *src;
		const char *p = start;
		unsigned int value = 0;
		int digit;

		switch (*p++) {
		case '0':
				*out = '\0';
				break;
		case 'a':
				*out = '\a';
				break;
		case 'b':
				*out = '\b';
				break;
		case 'f':
				*out = '\f';
				break;
		case 'n':
				*out = '\n';
				break;
		case 'r':
				*out = '\r';
				break;
		case 't':
				*out = '\t';
				break;
		case 'v':
				*out = '\v';
				break;
		case '\\':
				*out = '\\';
				break;
		case '\'':
				*out = '\'';
				break;
		case '"':
				*out = '"';
				break;

		case 'x':
				digit = sol_hex_value(*p);
				if (digit < 0)
						return -(p - start + 1);

				do {
						value = (value << 4) | (unsigned int)digit;
						digit = sol_hex_value(*++p);
				} while (digit >= 0);

				if (value > 255)
						return -(p - start);

				*out = (char)value;
				break;

		default:
				if (p[-1] < '0' || p[-1] > '7')
						return -(p - start);

				value = p[-1] - '0';

				for (int i = 1; i < 3 && *p >= '0' && *p <= '7'; i++, p++)
						value = (value << 3) | (*p - '0');

				if (value > 255)
						return -(p - start);

				*out = (char)value;
				break;
		}

		*src = p;
		return p - start;
}
