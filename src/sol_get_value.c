#include "sol_internal.h"

void *sol_value_get_null(const sol_value *, sol_error *) { return NULL; }

bool sol_value_get_bool(const sol_value *v, sol_error *e) {
  if (v->type == SOL_BOOL)
    return v->boolean;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return false;
}
long long sol_value_get_int(const sol_value *v, sol_error *e) {
  if (v->type == SOL_INTEGER)
    return v->integer;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return 0;
}
double sol_value_get_float(const sol_value *v, sol_error *e) {
  if (v->type == SOL_FLOAT)
    return v->floating;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return 0;
}
sol_string sol_value_get_str(const sol_value *v, sol_error *e) {
  if (v->type == SOL_STRING)
    return v->string;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return (sol_string){NULL, 0};
}
char sol_value_get_char(const sol_value *v, sol_error *e) {
  if (v->type == SOL_CHARACTER)
    return v->character;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return 0;
}
sol_array *sol_value_get_arr(const sol_value *v, sol_error *e) {
  if (v->type == SOL_ARRAY)
    return v->array;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return NULL;
}
sol_object *sol_value_get_obj(const sol_value *v, sol_error *e) {
  if (v->type == SOL_OBJECT)
    return v->object;
  else
    sol_set_error(e, SOL_ERR_WRONG_TYPE,
                  sol_format_text("Tried to get value with wrong type."));
  return NULL;
}
