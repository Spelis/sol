-- SOL FFI binding
-- Requires LuaJIT (or a FFI library) and libsol.

-- Yes i AI generated this new Lua library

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
    sol_error_type type;
    char *message;
    char *span;
    size_t pos;
    size_t len;
    size_t line;
} sol_error;

typedef struct {
    const char *key_value_separator;
    const char *separator;
    const char *indent;
    const char *newline;
    bool quote_keys;
    bool trailing_separator;
} sol_fmt_options;

// Formatting
extern const sol_fmt_options SOL_FORMAT_JSON;
extern const sol_fmt_options SOL_FORMAT_MINI;
extern const sol_fmt_options SOL_FORMAT_DEFAULT;

char *sol_stringify(sol_value *, const sol_fmt_options *);

// Parsing and errors
bool sol_parse(const char *, sol_value **, sol_error *);
void sol_free(sol_value *);
void sol_free_error(sol_error *);
char *sol_error_to_string(const sol_error);

// Arrays
size_t sol_array_size(const sol_array *);
sol_value *sol_array_get(const sol_array *, size_t);
bool sol_array_append(sol_array *, const sol_value *);
bool sol_array_set(sol_array *, size_t, const sol_value *);
bool sol_array_del(sol_array *, size_t);

// Objects
size_t sol_object_size(const sol_object *);
sol_value *sol_object_get(const sol_object *, const char *);
sol_entry *sol_object_geti(const sol_object *, size_t);
bool sol_object_set(sol_object *, const char *, sol_value *);
bool sol_object_del(sol_object *, const char *);
bool sol_object_deli(sol_object *, size_t);
bool sol_object_haskey(sol_object *, const char *);

// Entries
const char *sol_entry_key(const sol_entry *);
const sol_value *sol_entry_value(const sol_entry *);

// Values
sol_type sol_value_type(const sol_value *);

void *sol_value_get_null(const sol_value *, sol_error *);
bool sol_value_get_bool(const sol_value *, sol_error *);
long long sol_value_get_int(const sol_value *, sol_error *);
double sol_value_get_float(const sol_value *, sol_error *);
sol_string sol_value_get_str(const sol_value *, sol_error *);
char sol_value_get_char(const sol_value *, sol_error *);
sol_array *sol_value_get_arr(const sol_value *, sol_error *);
sol_object *sol_value_get_obj(const sol_value *, sol_error *);

// Constructors
sol_value *sol_value_new_null(void);
sol_value *sol_value_new_int(long long);
sol_value *sol_value_new_float(double);
sol_value *sol_value_new_str(const char *);
sol_value *sol_value_new_char(char);
sol_value *sol_value_new_bool(bool);
sol_value *sol_value_new_arr(const char *, ...);
sol_value *sol_value_new_obj(const char *, ...);

// Standard library
void free(void *);
]])

M._ffi = ffi.load(_G.sol_lib or "sol")

local C = M._ffi

-- ============================================================
-- Constants
-- ============================================================

M.Type = {
	Null = "null",
	Bool = "bool",
	Integer = "integer",
	Float = "float",
	String = "string",
	Character = "character",
	Array = "array",
	Object = "object",
}

local type_names = {
	[0] = "null",
	[1] = "bool",
	[2] = "integer",
	[3] = "float",
	[4] = "string",
	[5] = "character",
	[6] = "array",
	[7] = "object",
}

local error_names = {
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

local error_values = {}

for value, name in pairs(error_names) do
	error_values[name] = value
end

M.error_type = error_names

M.format = {
	json = C.SOL_FORMAT_JSON,
	mini = C.SOL_FORMAT_MINI,
	default = C.SOL_FORMAT_DEFAULT,
}

-- ============================================================
-- Errors
-- ============================================================

local Error = {}
Error.__index = Error

function Error:what()
	return self.message
end

function Error:__tostring()
	local str = C.sol_error_to_string(self._c_error[0])

	if str == nil then
		return "Failed to format SOL error"
	end

	local result = ffi.string(str)
	ffi.C.free(str)

	return result
end

local function make_error(kind, message, details)
	kind = error_names[kind] or kind

	local c_error = ffi.new("sol_error[1]")
	local strings = {}

	local function copy_string(str)
		if str == nil then
			return nil
		end

		local copy = ffi.new("char[?]", #str + 1, str)
		strings[#strings + 1] = copy
		return copy
	end

	local e = c_error[0]

	e.type = error_values[kind] or error_values.unexpected
	e.message = copy_string(message or "Unknown SOL error")

	if details then
		e.span = copy_string(details.span)
		e.pos = details.pos or 0
		e.len = details.len or 0
		e.line = details.line or 0
	else
		e.span = nil
		e.pos = 0
		e.len = 0
		e.line = 0
	end

	return setmetatable({
		type = kind,
		message = message or "Unknown SOL error",
		span = details and details.span,
		pos = details and details.pos or 0,
		len = details and details.len or 0,
		line = details and details.line or 0,

		_c_error = c_error,
		_c_strings = strings,
	}, Error)
end

local function error_from_c(err)
	local e = err[0]

	local result = make_error(tonumber(e.type), e.message ~= nil and ffi.string(e.message) or "Unknown SOL error", {
		span = e.span ~= nil and ffi.string(e.span) or nil,
		pos = tonumber(e.pos),
		len = tonumber(e.len),
		line = tonumber(e.line),
	})

	C.sol_free_error(err)

	return result
end

local function raise(err, level)
	error(err, (level or 1) + 1)
end

M.Error = Error

-- ============================================================
-- Null sentinel
-- ============================================================

M.null = setmetatable({}, {
	__tostring = function()
		return "sol.null"
	end,
})

-- ============================================================
-- Value ownership
-- ============================================================

local Value = {}
Value.__index = Value

local Array = {}
local Object = {}
local Entry = {}

Array.__index = Array
Object.__index = Object
Entry.__index = Entry

-- An owner is a GC-managed root sol_value.
-- Child values retain this same owner.
--
-- This mirrors the shared_ptr ownership model in sol.hpp.

local function new_owner(ptr)
	if ptr == nil then
		return nil
	end

	return ffi.gc(ptr, C.sol_free)
end

local function new_value(ptr, owner)
	if ptr == nil then
		return nil
	end

	owner = owner or new_owner(ptr)

	return setmetatable({
		_ptr = ptr,
		_owner = owner,
	}, Value)
end

local function new_array(owner, ptr)
	return setmetatable({
		_owner = owner,
		_ptr = ptr,
	}, Array)
end

local function new_object(owner, ptr)
	return setmetatable({
		_owner = owner,
		_ptr = ptr,
	}, Object)
end

local function new_entry(owner, ptr)
	return setmetatable({
		_owner = owner,
		_ptr = ptr,
	}, Entry)
end

-- ============================================================
-- Value
-- ============================================================

function Value:raw()
	return self._ptr
end

function Value:type()
	local kind = tonumber(C.sol_value_type(self._ptr))
	return type_names[kind] or "unknown"
end

function Value:is(kind)
	if type(kind) == "number" then
		return tonumber(C.sol_value_type(self._ptr)) == kind
	end

	return self:type() == kind
end

function Value:get(expected)
	local kind = self:type()

	if expected then
		-- Allow a few convenient aliases.
		local aliases = {
			int = "integer",
			str = "string",
			char = "character",
			arr = "array",
			obj = "object",
		}

		expected = aliases[expected] or expected

		if kind ~= expected then
			raise(make_error("wrong_type", "Expected " .. expected .. ", got " .. kind), 2)
		end
	end

	local err = ffi.new("sol_error[1]")
	local result

	if kind == "null" then
		result = C.sol_value_get_null(self._ptr, err)
		result = M.null
	elseif kind == "bool" then
		result = C.sol_value_get_bool(self._ptr, err)
	elseif kind == "integer" then
		result = tonumber(C.sol_value_get_int(self._ptr, err))
	elseif kind == "float" then
		result = tonumber(C.sol_value_get_float(self._ptr, err))
	elseif kind == "string" then
		local str = C.sol_value_get_str(self._ptr, err)

		if err[0].type == 0 then
			result = ffi.string(str.data, tonumber(str.length))
		end
	elseif kind == "character" then
		result = string.char(C.sol_value_get_char(self._ptr, err))
	elseif kind == "array" then
		local ptr = C.sol_value_get_arr(self._ptr, err)

		if err[0].type == 0 then
			result = new_array(self._owner, ptr)
		end
	elseif kind == "object" then
		local ptr = C.sol_value_get_obj(self._ptr, err)

		if err[0].type == 0 then
			result = new_object(self._owner, ptr)
		end
	else
		raise(make_error("unexpected", "Unknown SOL value type"), 2)
	end

	if err[0].type ~= 0 then
		raise(error_from_c(err), 2)
	end

	return result
end

-- Explicit recursive conversion into native Lua values.
-- Unlike get(), this converts arrays and objects into tables.

function Value:to_lua()
	local kind = self:type()

	if kind == "array" then
		return self:get():to_table()
	elseif kind == "object" then
		return self:get():to_table()
	end

	return self:get()
end

function Value:__tostring()
	local result, err = M.stringify(self)

	if not result then
		return tostring(err)
	end

	return result
end

function Value:__eq(other)
	return getmetatable(other) == Value and self._ptr == other._ptr
end

-- ============================================================
-- Array
-- ============================================================

function Array:size()
	return tonumber(C.sol_array_size(self._ptr))
end

function Array:at(index)
	if type(index) ~= "number" or index % 1 ~= 0 or index < 1 or index > self:size() then
		raise(make_error("invalid_argument", "SOL array index out of range: " .. tostring(index)), 2)
	end

	local ptr = C.sol_array_get(self._ptr, index - 1)

	if ptr == nil then
		raise(make_error("unexpected", "Failed to retrieve SOL array element"), 2)
	end

	return new_value(ptr, self._owner)
end

function Array:get(index)
	return self:at(index)
end

function Array:append(value)
	local ptr, err = from_lua_value(value)

	if err then
		return nil, err
	end

	local success = C.sol_array_append(self._ptr, ptr)
	C.sol_free(ptr)

	if not success then
		return nil, make_error("oom", "Failed to append array element")
	end

	return true
end

function Array:set(index, value)
	if type(index) ~= "number" or index % 1 ~= 0 or index < 1 or index > self:size() then
		return nil, make_error("invalid_argument", "SOL array index out of range")
	end

	local ptr, err = from_lua_value(value)

	if err then
		return nil, err
	end

	local success = C.sol_array_set(self._ptr, index - 1, ptr)
	C.sol_free(ptr)

	if not success then
		return nil, make_error("oom", "Failed to set array element")
	end

	return true
end

function Array:delete(index)
	if type(index) ~= "number" or index % 1 ~= 0 or index < 1 or index > self:size() then
		return false
	end

	return C.sol_array_del(self._ptr, index - 1)
end

function Array:to_table()
	local result = {}

	for i = 1, self:size() do
		result[i] = self:at(i):to_lua()
	end

	return result
end

function Array:__len()
	return self:size()
end

function Array:__index(index)
	local method = Array[index]

	if method then
		return method
	end

	if type(index) == "number" then
		return self:at(index)
	end

	return nil
end

-- ============================================================
-- Object
-- ============================================================

function Object:size()
	return tonumber(C.sol_object_size(self._ptr))
end

function Object:has(key)
	return C.sol_object_haskey(self._ptr, key)
end

function Object:get(key)
	if type(key) ~= "string" then
		raise(make_error("invalid_argument", "SOL object keys must be strings"), 2)
	end

	local ptr = C.sol_object_get(self._ptr, key)

	if ptr == nil then
		raise(make_error("obj_nokey", "SOL object key not found: " .. key), 2)
	end

	return new_value(ptr, self._owner)
end

function Object:entry(index)
	if type(index) ~= "number" or index % 1 ~= 0 or index < 1 or index > self:size() then
		raise(make_error("invalid_argument", "SOL object index out of range"), 2)
	end

	local ptr = C.sol_object_geti(self._ptr, index - 1)

	if ptr == nil then
		raise(make_error("unexpected", "Failed to retrieve SOL object entry"), 2)
	end

	return new_entry(self._owner, ptr)
end

function Object:at(index)
	return self:entry(index):value()
end

function Object:key(index)
	return self:entry(index):key()
end

function Object:set(key, value)
	if type(key) ~= "string" then
		return nil, make_error("invalid_argument", "SOL object keys must be strings")
	end

	local ptr, err = from_lua_value(value)

	if err then
		return nil, err
	end

	local success = C.sol_object_set(self._ptr, key, ptr)
	C.sol_free(ptr)

	if not success then
		return nil, make_error("oom", "Failed to set object member: " .. key)
	end

	return true
end

function Object:delete(key)
	return C.sol_object_del(self._ptr, key)
end

function Object:delete_at(index)
	if type(index) ~= "number" or index % 1 ~= 0 or index < 1 or index > self:size() then
		return false
	end

	return C.sol_object_deli(self._ptr, index - 1)
end

function Object:to_table()
	local result = {}

	for i = 1, self:size() do
		local entry = self:entry(i)
		result[entry:key()] = entry:value():to_lua()
	end

	return result
end

function Object:__index(key)
	local method = Object[key]

	if method then
		return method
	end

	if type(key) == "string" then
		return self:get(key)
	end

	return nil
end

function Object:__newindex(key, value)
	local success, err = self:set(key, value)

	if not success then
		raise(err, 2)
	end
end

-- ============================================================
-- Entry
-- ============================================================

function Entry:key()
	return ffi.string(C.sol_entry_key(self._ptr))
end

function Entry:value()
	local ptr = C.sol_entry_value(self._ptr)

	return new_value(ffi.cast("sol_value *", ptr), self._owner)
end

function Entry:__tostring()
	return self:key()
end

-- ============================================================
-- Lua -> SOL conversion
-- ============================================================

local function is_array_table(tbl)
	local count = 0
	local max = 0

	for key in pairs(tbl) do
		if type(key) ~= "number" or key % 1 ~= 0 or key < 1 then
			return false
		end

		count = count + 1

		if key > max then
			max = key
		end
	end

	return count == max
end

local function build_array(tbl)
	local arr = C.sol_value_new_arr("")

	if arr == nil then
		return nil, make_error("oom", "Failed to allocate array")
	end

	local arr_ptr = C.sol_value_get_arr(arr, nil)

	for i = 1, #tbl do
		local child, err = from_lua_value(tbl[i])

		if err then
			C.sol_free(arr)
			return nil, err
		end

		local success = C.sol_array_append(arr_ptr, child)
		C.sol_free(child)

		if not success then
			C.sol_free(arr)

			return nil, make_error("oom", "Failed to append array element")
		end
	end

	return arr
end

local function build_object(tbl)
	local obj = C.sol_value_new_obj("")

	if obj == nil then
		return nil, make_error("oom", "Failed to allocate object")
	end

	local obj_ptr = C.sol_value_get_obj(obj, nil)

	for key, value in pairs(tbl) do
		if type(key) ~= "string" then
			C.sol_free(obj)

			return nil, make_error("invalid_argument", "SOL object keys must be strings")
		end

		local child, err = from_lua_value(value)

		if err then
			C.sol_free(obj)
			return nil, err
		end

		local success = C.sol_object_set(obj_ptr, key, child)
		C.sol_free(child)

		if not success then
			C.sol_free(obj)

			return nil, make_error("oom", "Failed to set object member: " .. key)
		end
	end

	return obj
end

from_lua_value = function(value)
	local kind = type(value)

	if value == M.null or kind == "nil" then
		return C.sol_value_new_null()
	elseif kind == "boolean" then
		return C.sol_value_new_bool(value)
	elseif kind == "number" then
		if value ~= value or value == math.huge or value == -math.huge then
			return C.sol_value_new_float(value)
		end

		if value % 1 == 0 then
			if math.abs(value) > 9007199254740991 then
				return nil, make_error("invalid_argument", "Integer exceeds Lua's exact integer precision")
			end

			return C.sol_value_new_int(value)
		end

		return C.sol_value_new_float(value)
	elseif kind == "string" then
		return C.sol_value_new_str(value)
	elseif kind == "table" then
		if is_array_table(value) then
			return build_array(value)
		end

		return build_object(value)
	end

	return nil, make_error("invalid_argument", "Unsupported Lua value type: " .. kind)
end

-- Explicit constructors for ambiguous/empty tables.

function M.array(tbl)
	if type(tbl) ~= "table" or not is_array_table(tbl) then
		return nil, make_error("invalid_argument", "Expected a consecutive array table")
	end

	local ptr, err = build_array(tbl)

	if not ptr then
		return nil, err
	end

	return new_value(ptr)
end

function M.object(tbl)
	if type(tbl) ~= "table" then
		return nil, make_error("invalid_argument", "Expected a table")
	end

	local ptr, err = build_object(tbl)

	if not ptr then
		return nil, err
	end

	return new_value(ptr)
end

-- ============================================================
-- Parsing
-- ============================================================

function M.parse(source)
	if type(source) ~= "string" then
		return nil, make_error("invalid_argument", "SOL source must be a string")
	end

	local out = ffi.new("sol_value *[1]")
	local err = ffi.new("sol_error[1]")

	if not C.sol_parse(source, out, err) then
		return nil, error_from_c(err)
	end

	if out[0] == nil then
		return nil, make_error("unexpected", "SOL parser succeeded without returning a value")
	end

	return new_value(out[0])
end

-- Throwing variant, closer to the C++ parse() API.

function M.parse_or_error(source)
	local value, err = M.parse(source)

	if not value then
		raise(err, 2)
	end

	return value
end

-- ============================================================
-- Formatting
-- ============================================================

local function make_format_options(opts)
	if opts == nil then
		return C.SOL_FORMAT_DEFAULT
	end

	if type(opts) == "cdata" then
		return opts
	end

	if type(opts) ~= "table" then
		return nil, make_error("invalid_argument", "Invalid SOL formatting options")
	end

	local fmt = ffi.new("sol_fmt_options[1]")
	fmt[0] = C.SOL_FORMAT_DEFAULT

	-- Keep Lua strings alive for the duration of stringify().
	local strings = {}

	for _, key in ipairs({
		"key_value_separator",
		"separator",
		"indent",
		"newline",
	}) do
		if opts[key] ~= nil then
			if type(opts[key]) ~= "string" then
				return nil, make_error("invalid_argument", "Formatting option " .. key .. " must be a string")
			end

			strings[#strings + 1] = opts[key]
			fmt[0][key] = opts[key]
		end
	end

	for _, key in ipairs({
		"quote_keys",
		"trailing_separator",
	}) do
		if opts[key] ~= nil then
			if type(opts[key]) ~= "boolean" then
				return nil, make_error("invalid_argument", "Formatting option " .. key .. " must be a boolean")
			end

			fmt[0][key] = opts[key]
		end
	end

	return fmt, nil, strings
end

-- ============================================================
-- Stringification
-- ============================================================

function M.stringify(value, opts)
	local ptr
	local temporary = false

	if getmetatable(value) == Value then
		ptr = value._ptr
	else
		local err

		ptr, err = from_lua_value(value)

		if not ptr then
			return nil, err
		end

		temporary = true
	end

	local fmt, fmt_err, keepalive = make_format_options(opts)

	if not fmt then
		if temporary then
			C.sol_free(ptr)
		end

		return nil, fmt_err
	end

	local result = C.sol_stringify(ptr, fmt)

	if temporary then
		C.sol_free(ptr)
	end

	if result == nil then
		return nil, make_error("oom", "Failed to stringify SOL value")
	end

	local str = ffi.string(result)

	-- sol_stringify returns an allocated string.
	-- The C++ binding uses free() for the same allocation.
	ffi.C.free(result)

	return str
end

-- ============================================================
-- Exports
-- ============================================================

M.Value = Value
M.Array = Array
M.Object = Object
M.Entry = Entry

return M
