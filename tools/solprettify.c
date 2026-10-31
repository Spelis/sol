#include "sol.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_file(FILE *fp) {
  size_t len = 0, cap = 256;
  char *buf = malloc(cap);
  if (!buf)
    return NULL;

  int c;
  while ((c = fgetc(fp)) != EOF) {
    if (len + 1 >= cap) {
      cap *= 2;
      char *tmp = realloc(buf, cap);
      if (!tmp) {
        free(buf);
        return NULL;
      }
      buf = tmp;
    }

    buf[len++] = c;
  }

  buf[len] = '\0';
  return buf;
}

typedef struct {
  FILE *file;
  bool failed;
} sol_writer;

static void write_char(sol_writer *w, char c) {
  if (!w->failed && fputc((unsigned char)c, w->file) == EOF)
    w->failed = true;
}

static void write_text(sol_writer *w, const char *s) {
  if (!w->failed && fputs(s, w->file) == EOF)
    w->failed = true;
}

static void write_indent(sol_writer *w, unsigned int indent) {
  for (unsigned int i = 0; i < indent && !w->failed; i++)
    write_char(w, '\t');
}

static void write_escaped(sol_writer *w, const char *data, size_t length,
                          char quote, bool close_quote) {
  write_char(w, quote);

  for (size_t i = 0; i < length && !w->failed; i++) {
    unsigned char c = (unsigned char)data[i];

    switch (c) {
    case '\0':
      write_text(w, "\\0");
      break;
    case '\a':
      write_text(w, "\\a");
      break;
    case '\b':
      write_text(w, "\\b");
      break;
    case '\f':
      write_text(w, "\\f");
      break;
    case '\n':
      write_text(w, "\\n");
      break;
    case '\r':
      write_text(w, "\\r");
      break;
    case '\t':
      write_text(w, "\\t");
      break;
    case '\v':
      write_text(w, "\\v");
      break;
    case '\\':
      write_text(w, "\\\\");
      break;

    default:
      if (c == (unsigned char)quote) {
        write_char(w, '\\');
        write_char(w, (char)c);
      } else {
        write_char(w, (char)c);
      }
      break;
    }
  }

  if (close_quote)
    write_char(w, quote);
}

static bool is_identifier(const char *s) {
  if (!s || !*s)
    return false;

  if (!isalpha((unsigned char)*s) && *s != '_')
    return false;

  for (s++; *s; s++) {
    if (!isalnum((unsigned char)*s) && *s != '_')
      return false;
  }

  return true;
}

static void write_float(sol_writer *w, double value) {
  char buffer[64];

  int length = snprintf(buffer, sizeof(buffer), "%.17g", value);

  if (length < 0 || (size_t)length >= sizeof(buffer)) {
    w->failed = true;
    return;
  }

  write_text(w, buffer);

  /*
   * Preserve the floating-point type.
   * Without this, 1.0 would serialize as 1.
   */
  if (!strchr(buffer, '.') && !strchr(buffer, 'e') && !strchr(buffer, 'E'))
    write_text(w, ".0");
}

static void write_value(sol_writer *w, const sol_value *value,
                        unsigned int indent);

static void write_array(sol_writer *w, sol_array *array, unsigned int indent) {
  write_text(w, "[\n");

  for (size_t i = 0; i < sol_array_size(array) && !w->failed; i++) {
    write_indent(w, indent + 1);
    write_value(w, sol_array_get(array, i), indent + 1);
    write_text(w, ",\n");
  }

  write_indent(w, indent);
  write_char(w, ']');
}

static void write_object(sol_writer *w, sol_object *object,
                         unsigned int indent) {
  write_text(w, "{\n");

  for (size_t i = 0; i < sol_object_size(object) && !w->failed; i++) {
    const sol_entry *entry = sol_object_geti(object, i);

    write_indent(w, indent + 1);

    if (is_identifier(entry->key))
      write_text(w, entry->key);
    else
      write_escaped(w, entry->key, strlen(entry->key), '"', true);

    write_text(w, " = ");
    write_value(w, &entry->value, indent + 1);
    write_text(w, ",\n");
  }

  write_indent(w, indent);
  write_char(w, '}');
}

static void write_value(sol_writer *w, const sol_value *value,
                        unsigned int indent) {
  if (w->failed)
    return;

  switch (value->type) {
  case SOL_VALUE_NULL:
    write_text(w, "null");
    break;

  case SOL_VALUE_BOOL:
    write_text(w, value->boolean ? "true" : "false");
    break;

  case SOL_VALUE_INTEGER: {
    char buffer[32];
    int length =
        snprintf(buffer, sizeof(buffer), "%lld", (long long)value->integer);

    if (length < 0 || (size_t)length >= sizeof(buffer)) {
      w->failed = true;
      break;
    }

    write_text(w, buffer);
    break;
  }

  case SOL_VALUE_FLOAT:
    write_float(w, value->floating);
    break;

  case SOL_VALUE_STRING:
    write_escaped(w, value->string.data, value->string.length, '"', true);
    break;

  case SOL_VALUE_CHARACTER:
    write_escaped(w, &value->character, 1, '\'', false);
    break;

  case SOL_VALUE_ARRAY:
    write_array(w, value->array, indent);
    break;

  case SOL_VALUE_OBJECT:
    write_object(w, value->object, indent);
    break;
  }
}

bool sol_format(FILE *file, const sol_value *value) {
  if (!file || !value)
    return false;

  sol_writer writer = {
      .file = file,
      .failed = false,
  };

  write_value(&writer, value, 0);
  write_char(&writer, '\n');

  return !writer.failed && !ferror(file);
}

int main(void) {
  char *src = read_file(stdin);
  if (!src)
    return 1;

  sol_value *value = sol_parse(src);
  free(src);

  if (!value)
    return 1;

  bool success = sol_format(stdout, value);
  sol_free(value);

  return !success;
}
