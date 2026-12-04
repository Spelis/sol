#include "sol.h"
#include "value/value.h"
#include <errno.h>
#include "parser.h"
#include "lexer/lexer.h"
#include <stdlib.h>

bool sol_parse(const char *source, sol_value **out, sol_error *error) {
		if (out)
				*out = NULL;

		if (error)
				*error = (sol_error){0};

		if (!source || !out) {
				sol_set_error(error, SOL_ERR_INVALID_ARGUMENT,
				              sol_format_text("Invalid parser arguments."));
				return false;
		}

		sol_parser parser = {0};
		sol_lexer_init(&parser.lexer, source);

		if (!sol_parser_advance(&parser, error))
				return false;

		sol_value *value = calloc(1, sizeof(*value));

		if (!value) {
				sol_set_error(error, SOL_ERR_OOM, sol_format_text("Out of memory."));
				return false;
		}

		if (!sol_parse_value(&parser, value, error)) {
				sol_free(value);
				return false;
		}

		if (parser.current.type != SOL_TOK_EOF) {
				sol_set_error(error, SOL_ERR_UNEXPECTED,
				              sol_format_text("Unexpected token type (%s) at %zu:%zu : %.*s",
				                              sol_tok2str(parser.current.type), parser.current.line,
				                              parser.current.column, (int)parser.current.length,
				                              parser.current.start));

				sol_free(value);
				return false;
		}

		*out = value;
		return true;
}

bool sol_parse_value(sol_parser *p, sol_value *out, sol_error *error) {
		switch (p->current.type) {
		case SOL_TOK_NULL:
		case SOL_TOK_TRUE:
		case SOL_TOK_FALSE:
		case SOL_TOK_CHARACTER:
				return sol_parse_primitive(p, out, error);

		case SOL_TOK_INTEGER:
		case SOL_TOK_FLOAT:
				return sol_parse_number(p, out, error);

		case SOL_TOK_STRING: {
				sol_string string;

				if (!sol_decode_string(p->current, &string, error))
						return false;

				*out = (sol_value){
				    .type = SOL_STRING,
				    .v.string = string,
				};

				sol_parser_advance(p, error);
				return true;
		}

		case SOL_TOK_LBRACE:
				return sol_parse_object(p, out, error);

		case SOL_TOK_LBRACKET:
				return sol_parse_array(p, out, error);

		default:
				sol_set_error(
				    error, SOL_ERR_UNEXPECTED,
				    sol_format_text("Unexpected token type (%s) at %zu:%zu : %.*s (Expected null, "
						                "boolean, number, string, character, '[' or '{')",
						                sol_tok2str(p->current.type), p->current.line, p->current.column,
						                (int)p->current.length, p->current.start));
				return false;
		}
}

bool sol_parse_number(sol_parser *p, sol_value *out, sol_error *error) {
		sol_token tok = p->current;
		char *text = sol_token_copy(tok);

		if (!text)
				return false;

		// Remove digit separators.
		char *src = text;
		char *dst = text;

		while (*src) {
				if (*src != '_')
						*dst++ = *src;
				src++;
		}

		*dst = '\0';

		char *number = text;
		char *end;
		errno = 0;

		// Skip optional sign when checking for base prefixes.
		if (*number == '+' || *number == '-')
				number++;

		if (tok.type == SOL_TOK_INTEGER) {
				int base = 10;

				if (number[0] == '0') {
						switch (number[1]) {
						case 'x':
						case 'X':
								base = 16;
								break;
						case 'b':
						case 'B':
								base = 2;
								break;
						case 'o':
						case 'O':
								base = 8;
								break;
						default:
								base = 10;
								break;
						}
				}

				long long value;
				if (base != 10) {
						value = strtoll(number + 2, &end, base);

						if (text[0] == '-')
								value = -value;
				} else {
						value = strtoll(text, &end, 10);
				}

				if (errno == ERANGE || end == text || *end != '\0') {
						sol_set_error(
						    error, SOL_ERR_INVALID_NUMBER,
						    sol_format_text("Invalid number at %zu:%zu: %s", tok.line, tok.column, text));

						free(text);
						return false;
				}

				*out = (sol_value){
				    .type = SOL_INTEGER,
				    .v.integer = value,
				};
		} else {
				double value = strtod(text, &end);

				if (errno == ERANGE || end == text || *end != '\0') {
						sol_set_error(
						    error, SOL_ERR_INVALID_NUMBER,
						    sol_format_text("Invalid number at %zu:%zu: %s", tok.line, tok.column, text));

						free(text);
						return false;
				}

				*out = (sol_value){
				    .type = SOL_FLOAT,
				    .v.floating = value,
				};
		}

		free(text);
		sol_parser_advance(p, error);
		return true;
}

bool sol_parse_primitive(sol_parser *p, sol_value *out, sol_error *error) {
		switch (p->current.type) {
		case SOL_TOK_NULL:
				*out = (sol_value){.type = SOL_NULL};
				break;

		case SOL_TOK_TRUE:
		case SOL_TOK_FALSE:
				*out = (sol_value){
				    .type = SOL_BOOL,
				    .v.boolean = p->current.type == SOL_TOK_TRUE,
				};
				break;

		case SOL_TOK_CHARACTER:
				*out = (sol_value){
				    .type = SOL_CHARACTER,
				    .v.character = p->current.character,
				};
				break;

		default:
				return false;
		}

		sol_parser_advance(p, error);
		return true;
}

bool sol_decode_string(sol_token token, sol_string *out, sol_error *error) {
		if (token.length < 2)
				return false;

		char *data = malloc(token.length);

		if (!data)
				return false;

		size_t length = 0;

		for (size_t i = 1; i < token.length - 1; i++) {
				char c = token.start[i];

				if (c == '\\') {
						if (++i >= token.length - 1) {
								free(data);
								sol_set_error(error, SOL_ERR_INVALID_STRING, "Incomplete escape sequence.");
								return false;
						}

						if (!sol_escape(token.start[i], &c)) {
								free(data);
								sol_set_error(error, SOL_ERR_INVALID_STRING,
								              sol_format_text("Invalid escape sequence '\\%c' at %zu:%zu",
								                              token.start[i], token.line, token.column + i));
								return false;
						}
				}

				data[length++] = c;
		}

		data[length] = '\0';
		out->data = data;
		out->length = length;

		return true;
}
