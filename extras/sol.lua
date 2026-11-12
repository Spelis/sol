---@version JIT
-- requires LuaJIT

if not jit or not jit.version then
	error("SOL requires LuaJIT. Standard Lua is not supported.\n")
end

local ffi = require("ffi")

local M = {}

ffi.cdef([[
typedef enum {
		SOL_NULL,
		SOL_BOOL,
		SOL_INTEGER,
		SOL_FLOAT,
		SOL_STRING,
		SOL_CHARACTER,
		SOL_ARRAY,
		SOL_OBJECT
} sol_type;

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

typedef struct sol_value sol_value;
typedef struct sol_entry sol_entry;
typedef struct sol_array sol_array;
typedef struct sol_object sol_object;

typedef struct {
		char *data;
		size_t length;
} sol_string;

typedef struct {
		int type;
		char *message;
} sol_error;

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

char *sol_stringify(sol_value *, const sol_fmt_options *);

bool sol_parse(const char *, sol_value **out, sol_error *error);
void sol_free(sol_value *);
void sol_print_error(const sol_error);
void sol_free_error(sol_error);
char *sol_format_text(const char *fmt, ...);

size_t sol_array_size(const sol_array *);
sol_value *sol_array_get(const sol_array *, size_t);
bool sol_array_append(sol_array *array, const sol_value *value);
bool sol_array_set(sol_array *array, size_t idx, const sol_value *value);
bool sol_array_del(sol_array *array, size_t idx);

size_t sol_object_size(const sol_object *);
sol_value *sol_object_get(const sol_object *, const char *);
sol_entry *sol_object_geti(const sol_object *, size_t);
bool sol_object_set(sol_object *object, const char *key, sol_value *value);
bool sol_object_del(sol_object *object, const char *key);
bool sol_object_deli(sol_object *object, size_t index);

const char *sol_entry_key(const sol_entry *);
const sol_value *sol_entry_value(const sol_entry *);

sol_type sol_value_type(const sol_value *);

void       *sol_value_get_null(const sol_value *, sol_error *);
bool        sol_value_get_bool(const sol_value *, sol_error *);
long long   sol_value_get_int(const sol_value *, sol_error *);
double      sol_value_get_float(const sol_value *, sol_error *);
sol_string  sol_value_get_str(const sol_value *, sol_error *);
char        sol_value_get_char(const sol_value *, sol_error *);
sol_array  *sol_value_get_arr(const sol_value *, sol_error *);
sol_object *sol_value_get_obj(const sol_value *, sol_error *);

sol_value *sol_value_new_null();
sol_value *sol_value_new_int(long long value);
sol_value *sol_value_new_float(double value);
sol_value *sol_value_new_str(const char *value);
sol_value *sol_value_new_char(char value);
sol_value *sol_value_new_bool(bool value);
sol_value *sol_value_new_arr(const char *, ...);
sol_value *sol_value_new_obj(const char *, ...);

void sol_value_set_null(sol_value *);
void sol_value_set_int(sol_value *, long long value);
void sol_value_set_float(sol_value *, double value);
bool sol_value_set_str(sol_value *, const char *value);
void sol_value_set_char(sol_value *, char value);
void sol_value_set_bool(sol_value *, bool value);
void sol_value_set_arr(sol_value *, sol_array *value);
void sol_value_set_obj(sol_value *, sol_object *value);
]])

M._ffi = ffi.load(_G.sol_lib or "sol")

---@class SolFormatOptions
---@field key_value_separator string|nil
---@field separator string|nil
---@field indent string|nil
---@field newline string|nil
---@field quote_keys boolean|nil
---@field trailing_separator boolean|nil

---@class SolError
---@field type string
---@field message string

---@class sol.null

---@class csol.fmt_options
---@class csol.value*

---@class csol.error
---@field type string
---@field message string

---@alias SolValue
---| number
---| boolean
---| string
---| table
---| sol.null

---@alias SolResult SolValue|nil

local value_type = {
	[0] = "null",
	[1] = "bool",
	[2] = "integer",
	[3] = "float",
	[4] = "string",
	[5] = "character",
	[6] = "array",
	[7] = "object",
}

M.format = {
	json = M._ffi.SOL_FORMAT_JSON,
	mini = M._ffi.SOL_FORMAT_MINI,
	default = M._ffi.SOL_FORMAT_DEFAULT,
}

local valuef = {
	null = {
		getter = M._ffi.sol_value_get_null,
		constructor = M._ffi.sol_value_new_null,
	},
	bool = {
		getter = M._ffi.sol_value_get_bool,
		constructor = M._ffi.sol_value_new_bool,
	},
	integer = {
		getter = M._ffi.sol_value_get_int,
		constructor = M._ffi.sol_value_new_int,
	},
	float = {
		getter = M._ffi.sol_value_get_float,
		constructor = M._ffi.sol_value_new_float,
	},
	string = {
		getter = M._ffi.sol_value_get_str,
		constructor = M._ffi.sol_value_new_str,
	},
	character = {
		getter = M._ffi.sol_value_get_char,
		constructor = M._ffi.sol_value_new_char,
	},
	array = {
		getter = M._ffi.sol_value_get_arr,
		constructor = M._ffi.sol_value_new_arr,
	},
	object = {
		getter = M._ffi.sol_value_get_obj,
		constructor = M._ffi.sol_value_new_obj,
	},
}

M.error_type = {
	[0] = "none",
	[1] = "unexpected",
	[2] = "obj_nokey",
	[3] = "oom",
	[4] = "invalid_argument",
	[5] = "invalid_number",
	[6] = "invalid_string",
	[7] = "invalid_token",
	[8] = "invalid_escape",
	[9] = "invalid_character",
	[10] = "unterminated_string",
	[11] = "wrong_type",
}

---@param err csol.error
---@return SolError
local function return_err(err)
	return {
		type = M.error_type[tonumber(err.type)] or "unknown",
		message = err.message ~= ffi.NULL and ffi.string(err.message) or "Unknown error",
	}
end

local to_lua_value

--- @param opts SolFormatOptions
function M.FormatOptions(opts)
	return ffi.new("sol_fmt_options", {
		opts.key_value_separator or " = ",
		opts.separator or ", ",
		opts.indent or "\t",
		opts.newline or "\n",
		opts.quote_keys or false,
		opts.trailing_separator == true,
	})
end

---@param arr csol.value*
---@return table|nil value
---@return SolError|nil err
local function array_to_table(arr)
	local ret = {}
	local size = tonumber(M._ffi.sol_array_size(arr))

	for i = 0, size - 1 do
		local val, err = to_lua_value(M._ffi.sol_array_get(arr, i))

		if err then
			return nil, err
		end

		ret[i + 1] = val
	end

	return ret
end

---@param obj csol.value*
---@return table|nil value
---@return SolError|nil err
local function object_to_table(obj)
	local ret = {}
	local size = tonumber(M._ffi.sol_object_size(obj))

	for i = 0, size - 1 do
		local entry = M._ffi.sol_object_geti(obj, i)
		local key = ffi.string(M._ffi.sol_entry_key(entry))
		local val, err = to_lua_value(M._ffi.sol_entry_value(entry))

		if err then
			return nil, err
		end

		ret[key] = val
	end

	return ret
end

M.null = setmetatable({}, {
	__tostring = function()
		return "null"
	end,
})

---@param val csol.value*
---@return SolValue|nil value
---@return SolError|nil err
to_lua_value = function(val)
	local err = ffi.new("sol_error[1]")
	local kind = value_type[tonumber(M._ffi.sol_value_type(val))]

	if not kind then
		return nil, {
			type = "unknown",
			message = "Unknown SOL value type",
		}
	end

	local ret = valuef[kind].getter(val, err)

	if err[0].type ~= 0 then
		return nil, return_err(err[0])
	end

	if kind == "null" then
		return M.null
	elseif kind == "integer" then
		return tonumber(ret)
	elseif kind == "string" then
		return ffi.string(ret.data, tonumber(ret.length))
	elseif kind == "character" then
		return string.char(tonumber(ret))
	elseif kind == "array" then
		return array_to_table(ret)
	elseif kind == "object" then
		return object_to_table(ret)
	end

	return ret
end

---@param source string
---@return SolValue|nil value
---@return SolError|nil err
function M.parse(source)
	local out = ffi.new("sol_value *[1]")
	local err = ffi.new("sol_error[1]")

	if not M._ffi.sol_parse(source, out, err) then
		local parse_err = return_err(err[0])
		M._ffi.sol_free_error(err[0])
		return nil, parse_err
	end

	local ret, conv_err = to_lua_value(out[0])
	M._ffi.sol_free(out[0])

	if conv_err then
		return nil, conv_err
	end

	return ret
end

---@param val SolValue
---@return csol.value*|nil value
---@return SolError|nil err
local function from_lua_value(val)
	local kind = type(val)

	if val == M.null then
		return M._ffi.sol_value_new_null()
	elseif kind == "nil" then
		return M._ffi.sol_value_new_null()
	elseif kind == "boolean" then
		return M._ffi.sol_value_new_bool(val)
	elseif kind == "number" then
		if val % 1 == 0 then
			return M._ffi.sol_value_new_int(val)
		end

		return M._ffi.sol_value_new_float(val)
	elseif kind == "string" then
		return M._ffi.sol_value_new_str(val)
	elseif kind == "table" then
		local count = 0
		local is_array = true

		for k in pairs(val) do
			if type(k) ~= "number" or k % 1 ~= 0 or k < 1 then
				is_array = false
				break
			end

			count = count + 1
		end

		-- Ensure consecutive indices.
		if is_array then
			for i = 1, count do
				if val[i] == nil then
					is_array = false
					break
				end
			end
		end

		if is_array then
			local arr = M._ffi.sol_value_new_arr("")
			if arr == nil then
				return nil, {
					type = "oom",
					message = "Failed to allocate array",
				}
			end

			local arr_ptr = M._ffi.sol_value_get_arr(arr, nil)

			for i = 1, count do
				local child, err = from_lua_value(val[i])

				if err then
					M._ffi.sol_free(arr)
					return nil, err
				end

				local success = M._ffi.sol_array_append(arr_ptr, child)
				M._ffi.sol_free(child)

				if not success then
					M._ffi.sol_free(arr)
					return nil, {
						type = "oom",
						message = "Failed to append array element",
					}
				end
			end

			return arr
		else
			local obj = M._ffi.sol_value_new_obj("")
			if obj == nil then
				return nil, {
					type = "oom",
					message = "Failed to allocate object",
				}
			end

			local obj_ptr = M._ffi.sol_value_get_obj(obj, nil)

			for k, v in pairs(val) do
				if type(k) ~= "string" then
					M._ffi.sol_free(obj)
					return nil, {
						type = "invalid_argument",
						message = "Object keys must be strings",
					}
				end

				local child, err = from_lua_value(v)

				if err then
					M._ffi.sol_free(obj)
					return nil, err
				end

				local success = M._ffi.sol_object_set(obj_ptr, k, child)
				M._ffi.sol_free(child)

				if not success then
					M._ffi.sol_free(obj)
					return nil, {
						type = "oom",
						message = "Failed to set object member: " .. k,
					}
				end
			end

			return obj
		end
	end

	return nil, {
		type = "invalid_argument",
		message = "Unsupported Lua value type: " .. kind,
	}
end

--- @param val SolValue
--- @param opts csol.fmt_options|SolFormatOptions|nil
--- @return string|nil, SolError|nil value
function M.stringify(val, opts)
	local sval, err = from_lua_value(val)

	if err then
		return nil, err
	end

	if opts == nil then
		opts = M._ffi.SOL_FORMAT_DEFAULT
	end

	local ret = M._ffi.sol_stringify(sval, opts)

	M._ffi.sol_free(sval)

	if ret == nil then
		return nil, {
			type = "oom",
			message = "Failed to stringify SOL value",
		}
	end

	return ffi.string(ret)
end

return M
