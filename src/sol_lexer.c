#include "sol_internal.h"
#include <ctype.h>
#include <string.h>

static bool is_digit_base(char c, unsigned int base) {
  if (c >= '0' && c <= '9')
    return (unsigned int)(c - '0') < base;

  if (c >= 'a' && c <= 'f')
    return (unsigned int)(c - 'a' + 10) < base;

  if (c >= 'A' && c <= 'F')
    return (unsigned int)(c - 'A' + 10) < base;

  return false;
}

static bool sol_lexer_digits(sol_lexer *l, unsigned int base) {
  bool digit = false;

  while (is_digit_base(sol_lexer_peek(l), base) || sol_lexer_peek(l) == '_') {
    if (sol_lexer_peek(l) == '_') {
      if (!digit)
        return false;

      sol_lexer_advance(l);

      if (!is_digit_base(sol_lexer_peek(l), base))
        return false;
    } else {
      digit = true;
      sol_lexer_advance(l);
    }
  }

  return digit;
}

static sol_token sol_lexer_number_error(sol_lexer *l, size_t start, size_t line,
                                        size_t column, sol_error *error) {
  sol_token token = sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);

  sol_set_error(error, SOL_ERR_INVALID_NUMBER,
                sol_format_text("Invalid number at %zu:%zu: %.*s", line, column,
                                (int)token.length, token.start));

  return token;
}

sol_token sol_lexer_number(sol_lexer *l, size_t start, size_t line,
                           size_t column, sol_error *error) {
  bool floating = false;

  if (sol_lexer_peek(l) == '+' || sol_lexer_peek(l) == '-')
    sol_lexer_advance(l);

  if (sol_lexer_peek(l) == '0') {
    sol_lexer_advance(l);

    unsigned int base = 0;

    switch (sol_lexer_peek(l)) {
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
    }

    if (base) {
      sol_lexer_advance(l);

      if (!sol_lexer_digits(l, base))
        return sol_lexer_number_error(l, start, line, column, error);

      return sol_lexer_token(l, SOL_TOK_INTEGER, start, line, column);
    }
  } else if (sol_lexer_peek(l) != '.') {
    if (!sol_lexer_digits(l, 10))
      return sol_lexer_number_error(l, start, line, column, error);
  }

  if (sol_lexer_peek(l) == '.') {
    floating = true;
    sol_lexer_advance(l);

    if (isdigit((unsigned char)sol_lexer_peek(l))) {
      if (!sol_lexer_digits(l, 10))
        return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
    }
  }

  if (sol_lexer_peek(l) == 'e' || sol_lexer_peek(l) == 'E') {
    floating = true;
    sol_lexer_advance(l);

    if (sol_lexer_peek(l) == '+' || sol_lexer_peek(l) == '-')
      sol_lexer_advance(l);

    if (!sol_lexer_digits(l, 10))
      return sol_lexer_number_error(l, start, line, column, error);
  }

  return sol_lexer_token(l, floating ? SOL_TOK_FLOAT : SOL_TOK_INTEGER, start,
                         line, column);
}

static bool sol_lexer_starts_number(sol_lexer *l) {
  size_t i = l->offset;
  const char *s = l->source;

  if (s[i] == '+' || s[i] == '-')
    i++;

  return isdigit((unsigned char)s[i]) ||
         (s[i] == '.' && isdigit((unsigned char)s[i + 1]));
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

  switch (c) {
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
      if (!sol_lexer_escape(l, &value)) {
        sol_set_error(error, SOL_ERR_INVALID_ESCAPE,
                      sol_format_text("Invalid character escape at %zu:%zu",
                                      line, column));

        return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
      }
    } else {
      value = sol_lexer_peek(l);

      if (!value || value == '\n' || (unsigned char)value > 127) {
        sol_set_error(error, SOL_ERR_INVALID_CHARACTER,
                      sol_format_text("Invalid character literal at %zu:%zu",
                                      line, column));

        return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
      }

      sol_lexer_advance(l);
    }

    sol_token tok = sol_lexer_token(l, SOL_TOK_CHARACTER, start, line, column);
    tok.character = value;

    return tok;
  }
  case '"': {
    sol_lexer_advance(l);

    while (sol_lexer_peek(l) != '"') {
      c = sol_lexer_peek(l);

      if (!c || c == '\n') {
        sol_set_error(
            error, SOL_ERR_UNTERMINATED_STRING,
            sol_format_text("Unterminated string at %zu:%zu", line, column));

        return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
      }

      if (c == '\\') {
        char escaped;

        if (!sol_lexer_escape(l, &escaped)) {
          sol_set_error(error, SOL_ERR_INVALID_ESCAPE,
                        sol_format_text("Invalid escape sequence at %zu:%zu",
                                        l->line, l->column));

          return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
        }

        continue;
      }

      if ((unsigned char)c > 127) {
        sol_set_error(error, SOL_ERR_INVALID_CHARACTER,
                      sol_format_text("Invalid character at %zu:%zu", l->line,
                                      l->column));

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

    return tok;
  }

  sol_set_error(
      error, SOL_ERR_INVALID_TOKEN,
      sol_format_text("Unexpected character '%c' at %zu:%zu", c, line, column));

  sol_lexer_advance(l);

  return sol_lexer_token(l, SOL_TOK_ERROR, start, line, column);
}
