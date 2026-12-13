#include "lexer.h"
#include "error.h"
#include "sol.h"
#include "value/value.h"
#include <stdbool.h>
#include <ctype.h>
#include <stddef.h>
#include <string.h>

static void sol_lexer_set_error(sol_lexer *l, sol_error *error, sol_error_type type, char *message,
                                size_t start, size_t len) {
		sol_source_span span = sol_span(l->source, l->len, start, len);

		sol_set_error(error, (sol_error){
		                         .type = type,
		                         .message = message,
		                         .span = span.source,
		                         .pos = span.pos,
		                         .len = span.len,
		                         .line = l->line,
		                     });
}

sol_token sol_lexer_next(sol_lexer *l, sol_error *error) {
		sol_lexer_skip(l);

		size_t start = l->offset;
		size_t line = l->line;
		size_t column = l->column;

		char c = sol_lexer_peek(l);

		if (!c)
				return sol_lexer_token(l, SOL_TOK_EOF, start, line, column);

		if (sol_lexer_starts_number(l))
				return sol_lexer_number(l, start, line, column, error);

		if ((c == '+' || c == '-') && !strncmp(l->source + start + 1, "infinite", 8) &&
		    !isalnum((unsigned char)l->source[start + 9]) && l->source[start + 9] != '_') {

				l->offset += 8;
				sol_lexer_advance(l);

				return sol_lexer_token(l, c == '-' ? SOL_TOK_NEG_INFINITY : SOL_TOK_POS_INFINITY, start,
				                       line, column);
		}

		switch (c) {
		case '/':
				c = sol_lexer_advance(l);

				if (c == '/') {
						while (sol_lexer_peek(l) && sol_lexer_peek(l) != '\n')
								sol_lexer_advance(l);

						sol_token tok = sol_lexer_token(l, SOL_TOK_COMMENT, start, line, column);
						tok.repr.comment_type = SOL_COMMENT_LINE;
						return tok;
				} else if (c == '*') {
						while (sol_lexer_peek(l)) {
								c = sol_lexer_advance(l);

								if (c == '*' && sol_lexer_match(l, '/')) {
										sol_token tok = sol_lexer_token(l, SOL_TOK_COMMENT, start, line, column);
										tok.repr.comment_type = SOL_COMMENT_BLOCK;
										return tok;
								}
						}

						sol_lexer_set_error(l, error, SOL_ERR_UNEXPECTED, "Unterminated block comment", start,
						                    l->offset - start);

						return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
				} else {
						sol_lexer_set_error(l, error, SOL_ERR_UNEXPECTED,
						                    sol_format_text("Unexpected char '%c', expected / or *", c), start,
						                    2);

						return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
				}
		case '#':
				while (sol_lexer_peek(l) && sol_lexer_peek(l) != '\n')
						sol_lexer_advance(l);

				sol_token tok = sol_lexer_token(l, SOL_TOK_COMMENT, start, line, column);
				tok.repr.comment_type = SOL_COMMENT_LINE_HASH;
				return tok;
		case '{':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_LBRACE, start, line, column);
		case '}':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_RBRACE, start, line, column);
		case '[':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_LBRACKET, start, line, column);
		case ']':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_RBRACKET, start, line, column);
		case '=':
		case ':':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_EQUAL, start, line, column);
		case ',':
				sol_lexer_advance(l);
				return sol_lexer_token(l, SOL_TOK_COMMA, start, line, column);
		case '\'': {
				sol_lexer_advance(l);

				char value;

				if (sol_lexer_peek(l) == '\\') {
						ptrdiff_t esc = sol_lexer_escape(l, &value);

						if (esc <= 0) {
								sol_lexer_set_error(l, error, SOL_ERR_INVALID_ESCAPE,
								                    sol_format_text("Invalid character escape."), l->offset - 1,
								                    (size_t)-esc + 1);

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}
				} else {
						value = sol_lexer_peek(l);

						if (!value || value == '\n' || (unsigned char)value > 127) {
								sol_lexer_set_error(l, error, SOL_ERR_INVALID_CHARACTER,
								                    sol_format_text("Invalid character literal."), start,
								                    l->offset - start + 1);

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						sol_lexer_advance(l);
				}

				sol_token tok = sol_lexer_token(l, SOL_TOK_CHARACTER, start, line, column);
				tok.repr.character = value;

				return tok;
		}
		case '"': {
				sol_lexer_advance(l);

				while (sol_lexer_peek(l) != '"') {
						c = sol_lexer_peek(l);

						if (!c || c == '\n') {
								sol_lexer_set_error(l, error, SOL_ERR_UNTERMINATED_STRING,
								                    sol_format_text("Unterminated string."), start,
								                    l->offset - start);

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						if (c == '\\') {
								char escaped;

								ptrdiff_t esc = sol_lexer_escape(l, &escaped);

								if (esc <= 0) {
										sol_lexer_set_error(l, error, SOL_ERR_INVALID_ESCAPE,
										                    sol_format_text("Invalid escape sequence."), l->offset - 1,
										                    (size_t)-esc + 1);

										return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
								}

								continue;
						}

						if ((unsigned char)c > 127) {
								sol_lexer_set_error(l, error, SOL_ERR_INVALID_CHARACTER,
								                    sol_format_text("Invalid character."), l->offset, 1);

								return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
						}

						sol_lexer_advance(l);
				}

				sol_lexer_advance(l);

				return sol_lexer_token(l, SOL_TOK_STRING, start, line, column);
		}
		}

		if (sol_is_ident_start(c)) {
				sol_lexer_advance(l);

				while (sol_is_ident_continue(sol_lexer_peek(l)))
						sol_lexer_advance(l);

				sol_token tok = sol_lexer_token(l, SOL_TOK_IDENT, start, line, column);

				if (tok.length == 4 && !strncmp(tok.start, "true", 4))
						tok.type = SOL_TOK_TRUE;
				else if (tok.length == 5 && !strncmp(tok.start, "false", 5))
						tok.type = SOL_TOK_FALSE;
				else if (tok.length == 4 && !strncmp(tok.start, "null", 4))
						tok.type = SOL_TOK_NULL;
				else if (tok.length == 8 && !strncmp(tok.start, "infinite", 8))
						tok.type = SOL_TOK_POS_INFINITY;
				else if (tok.length == 3 && !strncmp(tok.start, "NaN", 3))
						tok.type = SOL_TOK_NAN;

				return tok;
		}

		sol_lexer_set_error(l, error, SOL_ERR_INVALID_TOKEN,
		                    sol_format_text("Unexpected character '%c'.", c), start, 1);

		sol_lexer_advance(l);

		return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
}
