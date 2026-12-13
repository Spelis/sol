#include "sol.h"

/**
 * @brief a SOL list
 */
struct sol_array {
		sol_value *items; ///< The list items
		size_t count;     ///< The number of items
		size_t capacity;  ///< Allocated capacity
};

/**
 * @brief a SOL hashmap entry
 */
typedef struct {
		long long hash; ///< Hash (see sol_hash)
		size_t index;   ///< Index in the sol_object->items array
} sol_hash_entry;

/**
 * @brief a SOL object
 */
struct sol_object {
		sol_entry *items; ///< The object entries
		size_t count;     ///< The number of entries
		size_t capacity;  ///< Allocated capacity

		sol_hash_entry *table; ///< Hash table for quick lookup
		size_t table_capacity; ///< Capacity of the hash table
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
