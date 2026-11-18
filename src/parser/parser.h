#include "types.h"
#include "lexer/lexer.h"
#include <stdbool.h>

typedef struct {
		sol_lexer lexer;
		sol_token current;
} sol_parser;

bool sol_parser_advance(sol_parser *p, sol_error *);
char *sol_token_copy(sol_token tok);
bool sol_parser_match(sol_parser *p, sol_token_type type, sol_error *);
bool sol_parser_expect(sol_parser *p, sol_token_type type, sol_error *);

bool sol_parse_value(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_number(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_primitive(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_array(sol_parser *p, sol_value *out, sol_error *error);
bool sol_parse_object(sol_parser *p, sol_value *out, sol_error *error);

bool sol_decode_string(sol_token token, sol_string *out, sol_error *error);
