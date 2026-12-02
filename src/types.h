#include "sol.h"

struct sol_array {
		sol_value *items;
		size_t count;
		size_t capacity;
};

typedef struct {
		long long hash;
		size_t index;
} sol_hash_entry;

struct sol_object {
		sol_entry *items;
		size_t count;
		size_t capacity;

		sol_hash_entry *table;
		size_t table_capacity;
};

struct sol_value {
		sol_type type;

		union {
				sol_bool boolean;
				sol_int integer;
				sol_float floating;
				sol_string string;
				sol_char character;
				sol_array *array;
				sol_object *object;
		} v;
};

struct sol_entry {
		char *key;
		sol_value value;
};
