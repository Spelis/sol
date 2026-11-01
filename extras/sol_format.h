#ifndef SOL_FORMAT_H
#define SOL_FORMAT_H

// a very simple formatter for SOL
// it's destructive, won't keep comments
// won't keep original int/float formats.

#include "sol.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  const char *key_value_separator;
  const char *separator;

  const char *indent;
  const char *newline;

  bool quote_keys;
  bool trailing_separator;
} sol_fmt_options;

typedef struct {
  char *data;
  size_t length;
  size_t capacity;

  unsigned int indent;

  const sol_fmt_options *options;

  bool failed;
} sol_fmt_writer;

extern const sol_fmt_options SOL_FORMAT_JSON;
extern const sol_fmt_options SOL_FORMAT_MINI;
extern const sol_fmt_options SOL_FORMAT_DEFAULT;

char *sol_format(sol_value *, const sol_fmt_options *);

#ifdef __cplusplus
}
#endif

#ifdef SOL_FORMAT_IMPL

const sol_fmt_options SOL_FORMAT_JSON = {
    .key_value_separator = ": ",
    .separator = ",",
    .indent = "\t",
    .newline = "\n",
    .quote_keys = true,
    .trailing_separator = false,
};

const sol_fmt_options SOL_FORMAT_MINI = {
    .key_value_separator = " ",
    .separator = " ",
    .indent = "",
    .newline = "",
    .quote_keys = false,
    .trailing_separator = false,
};

const sol_fmt_options SOL_FORMAT_DEFAULT = {
    .key_value_separator = " = ",
    .separator = ", ",
    .indent = "\t",
    .newline = "\n",
    .quote_keys = false,
    .trailing_separator = true,
};

static bool writer_reserve(sol_fmt_writer *w, size_t additional) {
  if (w->failed)
    return false;

  /* +1 for the null terminator */
  if (additional > SIZE_MAX - w->length - 1) {
    w->failed = true;
    return false;
  }

  size_t required = w->length + additional + 1;

  if (required <= w->capacity)
    return true;

  size_t capacity = w->capacity ? w->capacity : 256;

  while (capacity < required) {
    if (capacity > SIZE_MAX / 2) {
      capacity = required;
      break;
    }

    capacity *= 2;
  }

  char *tmp = realloc(w->data, capacity);
  if (!tmp) {
    w->failed = true;
    return false;
  }

  w->data = tmp;
  w->capacity = capacity;

  return true;
}

static void write_char(sol_fmt_writer *w, char c) {
  if (!writer_reserve(w, 1))
    return;

  w->data[w->length++] = c;
  w->data[w->length] = '\0';
}

static void write_text_n(sol_fmt_writer *w, const char *s, size_t length) {
  if (!writer_reserve(w, length))
    return;

  memcpy(w->data + w->length, s, length);
  w->length += length;
  w->data[w->length] = '\0';
}

static void write_text(sol_fmt_writer *w, const char *s) {
  if (s)
    write_text_n(w, s, strlen(s));
}

static void write_escaped(sol_fmt_writer *w, const char *data, size_t length,
                          char quote) {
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
}

static void write_indent(sol_fmt_writer *w) {
  for (unsigned int i = 0; i < w->indent && !w->failed; i++)
    write_text(w, w->options->indent);
}

static void write_value(sol_fmt_writer *w, const sol_value *value);

static void write_array(sol_fmt_writer *w, sol_array *array) {
  size_t size = sol_array_size(array);

  write_char(w, '[');

  if (size && *w->options->newline)
    write_text(w, w->options->newline);

  w->indent++;

  for (size_t i = 0; i < size && !w->failed; i++) {
    write_indent(w);
    write_value(w, sol_array_get(array, i));

    if (i + 1 < size || w->options->trailing_separator)
      write_text(w, w->options->separator);

    if (i + 1 < size)
      write_text(w, w->options->newline);
  }

  w->indent--;

  if (size && *w->options->newline) {
    write_text(w, w->options->newline);
    write_indent(w);
  }

  write_char(w, ']');
}

static void write_object(sol_fmt_writer *w, sol_object *object) {
  size_t size = sol_object_size(object);

  write_char(w, '{');

  if (size && *w->options->newline)
    write_text(w, w->options->newline);

  w->indent++;

  for (size_t i = 0; i < size && !w->failed; i++) {
    const sol_entry *entry = sol_object_geti(object, i);

    write_indent(w);

    const char *key = sol_entry_key(entry);

    if (w->options->quote_keys) {
      write_char(w, '"');
      write_escaped(w, key, strlen(key), '"');
      write_char(w, '"');
    } else {
      write_text(w, key);
    }

    write_text(w, w->options->key_value_separator);

    write_value(w, sol_entry_value(entry));

    if (i + 1 < size || w->options->trailing_separator)
      write_text(w, w->options->separator);

    if (i + 1 < size)
      write_text(w, w->options->newline);
  }

  w->indent--;

  if (size && *w->options->newline) {
    write_text(w, w->options->newline);
    write_indent(w);
  }

  write_char(w, '}');
}

static void write_value(sol_fmt_writer *w, const sol_value *value) {
  if (w->failed)
    return;

  char *s = NULL;

  switch (sol_value_type(value)) {
  case SOL_NULL:
    write_text(w, "null");
    break;
  case SOL_BOOL:
    write_text(w, sol_get_value(bool, value) ? "true" : "false");
    break;
  case SOL_INTEGER:
    s = sol_format_text("%lld", sol_get_value(int, value));
    write_text(w, s);
    free(s);
    break;
  case SOL_FLOAT:
    s = sol_format_text("%f", sol_get_value(float, value));
    write_text(w, s);
    if (!strchr(s, '.') && !strchr(s, 'e') && !strchr(s, 'E'))
      write_text(w, ".0");
    free(s);
    break;
  case SOL_STRING:
    sol_string str = sol_get_value(char *, value);
    write_char(w, '"');
    write_escaped(w, str.data, str.length, '"');
    write_char(w, '"');
    break;
  case SOL_CHARACTER:
    char c = sol_get_value(char, value);
    write_escaped(w, &c, 1, '\'');
    break;
  case SOL_ARRAY:
    write_array(w, sol_get_value(sol_array *, value));
    break;
  case SOL_OBJECT:
    write_object(w, sol_get_value(sol_object *, value));
    break;
  }
}

char *sol_format(sol_value *val, const sol_fmt_options *opts) {
  if (!val)
    return NULL;

  sol_fmt_writer w = {
      .data = NULL,
      .length = 0,
      .capacity = 0,
      .indent = 0,
      .options = opts ? opts : &SOL_FORMAT_JSON,
      .failed = false,
  };

  write_value(&w, val);

  if (w.failed) {
    free(w.data);
    return NULL;
  }

  if (!w.data) {
    w.data = calloc(1, 1);
    if (!w.data)
      return NULL;
  }

  return w.data;
}

#endif /* SOL_FORMAT_IMPL */
#endif /* SOL_FORMAT_H */
