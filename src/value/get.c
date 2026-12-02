#include "types.h"
#include "error.h"

sol_type sol_value_type(const sol_value *v) {
		return v->type;
}

sol_null sol_value_get_null(const sol_value *v, sol_error *e) {
		(void)v;
		(void)e;
		return NULL;
}

sol_bool sol_value_get_bool(const sol_value *v, sol_error *e) {
		if (v->type == SOL_BOOL)
				return v->v.boolean;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return false;
}

sol_int sol_value_get_int(const sol_value *v, sol_error *e) {
		if (v->type == SOL_INTEGER)
				return v->v.integer;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return 0;
}

sol_float sol_value_get_float(const sol_value *v, sol_error *e) {
		if (v->type == SOL_FLOAT)
				return v->v.floating;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return 0;
}

sol_string sol_value_get_str(const sol_value *v, sol_error *e) {
		if (v->type == SOL_STRING)
				return v->v.string;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return (sol_string){NULL, 0};
}

sol_char sol_value_get_char(const sol_value *v, sol_error *e) {
		if (v->type == SOL_CHARACTER)
				return v->v.character;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return 0;
}

sol_array *sol_value_get_arr(const sol_value *v, sol_error *e) {
		if (v->type == SOL_ARRAY)
				return v->v.array;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return NULL;
}

sol_object *sol_value_get_obj(const sol_value *v, sol_error *e) {
		if (v->type == SOL_OBJECT)
				return v->v.object;
		else
				sol_set_error(e, SOL_ERR_WRONG_TYPE,
				              sol_format_text("Tried to get value with wrong type."));
		return NULL;
}

const char *sol_entry_key(const sol_entry *entry) {
		return entry->key;
}

const sol_value *sol_entry_value(const sol_entry *entry) {
		return &entry->value;
}
