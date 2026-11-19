#ifndef SOL_H
#define SOL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef enum {
		SOL_NULL,
		SOL_BOOL,
		SOL_INTEGER,
		SOL_FLOAT,
		SOL_STRING,
		SOL_CHARACTER,
		SOL_ARRAY,
		SOL_OBJECT,
} sol_type;

// Opaque type declarations
typedef struct sol_array sol_array;
typedef struct sol_object sol_object;
typedef struct sol_entry sol_entry;
typedef struct sol_value sol_value;

// Simple length based string
typedef struct {
		char *data;
		size_t length;
} sol_string;

typedef enum {
		SOL_ERR_NONE,
		SOL_ERR_UNEXPECTED,
		SOL_ERR_OBJ_NOKEY,
		SOL_ERR_OOM,
		SOL_ERR_INVALID_ARGUMENT,
		SOL_ERR_INVALID_NUMBER,
		SOL_ERR_INVALID_STRING,
		SOL_ERR_INVALID_TOKEN,
		SOL_ERR_INVALID_ESCAPE,
		SOL_ERR_INVALID_CHARACTER,
		SOL_ERR_UNTERMINATED_STRING,
		SOL_ERR_WRONG_TYPE
} sol_error_type;

typedef struct {
		sol_error_type type;
		char *message;
} sol_error;

// Formatter
// =========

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

// Standard format settings
extern const sol_fmt_options SOL_FORMAT_JSON;
extern const sol_fmt_options SOL_FORMAT_MINI;
extern const sol_fmt_options SOL_FORMAT_DEFAULT;

// GENERAL
// =======

// Parse a string into a SOL value
bool sol_parse(const char *, sol_value **out, sol_error *error);
// Turn a sol_value* into a char * (string)
char *sol_stringify(sol_value *, const sol_fmt_options *);
// Free a sol value
void sol_free(sol_value *);
// Print out an error
void sol_print_error(const sol_error);
// Free an error
void sol_free_error(sol_error);
// Create a heap-allocated string with a vsnprintf formatting.
char *sol_format_text(const char *fmt, ...);
// See how many bytes a sol_value* has allocated
size_t sol_value_memory_usage(const sol_value *);

// ARRAYS
// ======

// Get an array's length
size_t sol_array_size(const sol_array *);
// Get a value from an array
sol_value *sol_array_get(const sol_array *, size_t);
// Append a value to an array.
bool sol_array_append(sol_array *array, const sol_value *value);
// Set a value to an array at an index.
bool sol_array_set(sol_array *array, size_t idx, const sol_value *value);
// Delete a value at an index.
bool sol_array_del(sol_array *array, size_t idx);

// OBJECTS
// =======

// Get an object's value count
size_t sol_object_size(const sol_object *);
// Get a value from an object with a key
sol_value *sol_object_get(const sol_object *, const char *);
// Get a value from an object with an index
sol_entry *sol_object_geti(const sol_object *, size_t);
// Set the value at a key.
bool sol_object_set(sol_object *object, const char *key, sol_value *value);
// Delete an entry at a key.
bool sol_object_del(sol_object *object, const char *key);
// Delete an entry at an index.
bool sol_object_deli(sol_object *object, size_t index);
// Check if an object has a key.
bool sol_object_haskey(sol_object *object, const char *key);

// OBJECT KEYS
// ===========

// Get an entry's key
const char *sol_entry_key(const sol_entry *);
// Get an entry's value
const sol_value *sol_entry_value(const sol_entry *);

// VALUE GETTERS
// =============

// get a value's type
sol_type sol_value_type(const sol_value *);

void *sol_value_get_null(const sol_value *, sol_error *);
bool sol_value_get_bool(const sol_value *, sol_error *);     // get a boolean
long long sol_value_get_int(const sol_value *, sol_error *); // get an integer
double sol_value_get_float(const sol_value *,
                           sol_error *);                      // get a floating point number
sol_string sol_value_get_str(const sol_value *, sol_error *); // get a string
char sol_value_get_char(const sol_value *, sol_error *);      // get a character
sol_array *sol_value_get_arr(const sol_value *, sol_error *); // get an array
sol_object *sol_value_get_obj(const sol_value *,
                              sol_error *); // get an object
// ^ Must actually be that type otherwise it will fail.
// You are expected to use sol_value_type() to validate the type.

// VALUE CREATORS
// ==============
sol_value *sol_value_new_null(void); // just creates a NULL value
sol_value *sol_value_new_int(long long value);
sol_value *sol_value_new_float(double value);
sol_value *sol_value_new_str(const char *value);
sol_value *sol_value_new_char(char value);
sol_value *sol_value_new_bool(bool value);
sol_value *sol_value_new_arr(const char *, ...); // supply values
sol_value *sol_value_new_obj(const char *,
                             ...); // odd: char *, even: sol_value *

// VALUE SETTERS
// =============
void sol_value_set_null(sol_value *);
void sol_value_set_int(sol_value *, long long value);
void sol_value_set_float(sol_value *, double value);
bool sol_value_set_str(sol_value *, const char *value);
void sol_value_set_char(sol_value *, char value);
void sol_value_set_bool(sol_value *, bool value);
void sol_value_set_arr(sol_value *, sol_array *value);
void sol_value_set_obj(sol_value *, sol_object *value);

#define sol_value_is(v, t) (v && sol_value_type(v) == (t))

#if __STDC_VERSION__ >= 201112L

// prettier value getter
#define sol_get_value_expr(expr, value, error)                                                     \
		_Generic((expr),                                                                               \
		    int: sol_value_get_int,                                                                    \
		    long: sol_value_get_int,                                                                   \
		    long long: sol_value_get_int,                                                              \
                                                                                                   \
		    double: sol_value_get_float,                                                               \
		    float: sol_value_get_float,                                                                \
                                                                                                   \
		    char *: sol_value_get_str,                                                                 \
		    const char *: sol_value_get_str,                                                           \
		    sol_string: sol_value_get_str,                                                             \
		    char: sol_value_get_char,                                                                  \
                                                                                                   \
		    bool: sol_value_get_bool,                                                                  \
                                                                                                   \
		    sol_array *: sol_value_get_arr,                                                            \
		    sol_object *: sol_value_get_obj)(value, error)

#define sol_get_value(type, value, error) sol_get_value_expr((type){0}, value, error)

#define sol_new_value(type, ...)                                                                   \
		_Generic(((type){0}),                                                                          \
		    int: sol_value_new_int,                                                                    \
		    long: sol_value_new_int,                                                                   \
		    long long: sol_value_new_int,                                                              \
                                                                                                   \
		    double: sol_value_new_float,                                                               \
		    float: sol_value_new_float,                                                                \
                                                                                                   \
		    char *: sol_value_new_str,                                                                 \
		    const char *: sol_value_new_str,                                                           \
		    sol_string: sol_value_new_str,                                                             \
		    char: sol_value_new_char,                                                                  \
                                                                                                   \
		    bool: sol_value_new_bool,                                                                  \
                                                                                                   \
		    sol_array *: sol_value_new_arr,                                                            \
		    sol_object *: sol_value_new_obj)(__VA_ARGS__)

#define sol_set_value(type, value, ...)                                                            \
		_Generic(((type){0}),                                                                          \
		    void *: sol_value_set_null,                                                                \
		    int: sol_value_set_int,                                                                    \
		    long: sol_value_set_int,                                                                   \
		    long long: sol_value_set_int,                                                              \
                                                                                                   \
		    double: sol_value_set_float,                                                               \
		    float: sol_value_set_float,                                                                \
                                                                                                   \
		    char *: sol_value_set_str,                                                                 \
		    const char *: sol_value_set_str,                                                           \
		    sol_string: sol_value_set_str,                                                             \
		    char: sol_value_set_char,                                                                  \
                                                                                                   \
		    bool: sol_value_set_bool,                                                                  \
                                                                                                   \
		    sol_array *: sol_value_set_arr,                                                            \
		    sol_object *: sol_value_set_obj)(value, __VA_ARGS__)

#endif

#ifdef __cplusplus
}
#endif

#endif /* end of include guard: SOL_H */
