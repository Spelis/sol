#include "lexer.h"
#include <ctype.h>

void sol_lexer_init(sol_lexer *l, const char *source) {
		*l = (sol_lexer){
		    .source = source,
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
		for (;;) {
				char c = sol_lexer_peek(l);

				if (isspace((unsigned char)c)) {
						sol_lexer_advance(l);
						continue;
				}

				if (c == '/' && l->source[l->offset + 1] == '/') {
						while (sol_lexer_peek(l) && sol_lexer_peek(l) != '\n')
								sol_lexer_advance(l);

						continue;
				}

				break;
		}
}

bool sol_lexer_escape(sol_lexer *l, char *out) {
		if (!sol_lexer_match(l, '\\'))
				return false;

		char c = sol_lexer_peek(l);

		if (!c)
				return false;

		sol_lexer_advance(l);

		return sol_escape(c, out);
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

bool sol_escape(char c, char *out) {
		switch (c) {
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
		default:
				return false;
		}

		return true;
}
