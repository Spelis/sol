#include "sol_internal.h"
#include <stdlib.h>
#include <string.h>

void sol_parser_advance(sol_parser *p) {
  p->current = sol_lexer_next(&p->lexer);
}

char *sol_token_copy(sol_token tok) {
  char *str = malloc(tok.length + 1);

  if (!str)
    return NULL;

  memcpy(str, tok.start, tok.length);
  str[tok.length] = '\0';

  return str;
}

bool sol_parser_match(sol_parser *p, sol_token_type type) {
  if (p->current.type != type)
    return false;

  sol_parser_advance(p);
  return true;
}

bool sol_parser_expect(sol_parser *p, sol_token_type type) {
  if (p->current.type != type)
    return false;

  sol_parser_advance(p);
  return true;
}
