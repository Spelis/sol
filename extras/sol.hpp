#pragma once

// This header requires the main sol.h to function.

// I won't be maintaining this actively, if something's broken contact me or fix
// it yourself

// Also this is untested
// Idgaf cause I don't use C++

#include <cstddef>
#include <exception>
#include <stdexcept>
#include <string>
#include <utility>

namespace sol {

namespace c {
extern "C" {
#include "sol.h"
}
} // namespace c

typedef c::sol_fmt_options sol_fmt_options;

enum class Type {
		Null = c::SOL_NULL,
		Bool = c::SOL_BOOL,
		Integer = c::SOL_INTEGER,
		Float = c::SOL_FLOAT,
		String = c::SOL_STRING,
		Character = c::SOL_CHARACTER,
		Array = c::SOL_ARRAY,
		Object = c::SOL_OBJECT
};

class Error : public std::exception {
	private:
		c::sol_error_type error_type;
		std::string message;

	public:
		explicit Error(c::sol_error error)
		    : error_type(error.type), message(error.message ? error.message : "Unknown SOL error") {
				c::sol_free_error(error);
		}

		Error(c::sol_error_type type, std::string message)
		    : error_type(type), message(std::move(message)) {
		}

		const char *what() const noexcept override {
				return message.c_str();
		}

		c::sol_error_type ctype() const noexcept {
				return error_type;
		}
};

class Array;
class Object;

class Value {
	private:
		c::sol_value *value;
		bool owned;

		explicit Value(c::sol_value *v, bool owned) : value(v), owned(owned) {
		}

		friend class Array;
		friend class Object;

	public:
		explicit Value(c::sol_value *v) : value(v), owned(true) {
		}

		~Value() {
				if (owned && value)
						c::sol_free(value);
		}

		Value(const Value &) = delete;
		Value &operator=(const Value &) = delete;

		Value(Value &&other) noexcept : value(other.value), owned(other.owned) {
				other.value = nullptr;
				other.owned = false;
		}

		Value &operator=(Value &&other) noexcept {
				if (this == &other)
						return *this;

				if (owned && value)
						c::sol_free(value);

				value = other.value;
				owned = other.owned;

				other.value = nullptr;
				other.owned = false;

				return *this;
		}

		template <typename T> T get() const;

		Type type() const {
				if (!value)
						throw std::runtime_error("Invalid SOL value");

				return static_cast<Type>(c::sol_value_type(value));
		}

		bool is(Type t) const {
				return value && c::sol_value_type(value) == static_cast<c::sol_type>(t);
		}

		explicit operator bool() const noexcept {
				return value != nullptr;
		}

		c::sol_value *raw() const noexcept {
				return value;
		}
};

class Array {
	private:
		c::sol_array *array;

	public:
		explicit Array(c::sol_array *v) : array(v) {
		}

		size_t size() const {
				return c::sol_array_size(array);
		}

		Value at(size_t index) const {
				c::sol_value *v = c::sol_array_get(array, index);

				if (!v)
						throw std::out_of_range("SOL array index out of range");

				return Value(v, false);
		}

		Value operator[](size_t index) const {
				return at(index);
		}
};

class Object {
	private:
		c::sol_object *object;

	public:
		explicit Object(c::sol_object *v) : object(v) {
		}

		size_t size() const {
				return c::sol_object_size(object);
		}

		Value get(const char *key) const {
				c::sol_value *v = c::sol_object_get(object, key);

				if (!v) {
						throw Error(c::SOL_ERR_OBJ_NOKEY, std::string("SOL object key not found: ") + key);
				}

				return Value(v, false);
		}

		Value operator[](const char *key) const {
				return get(key);
		}

		Value at(size_t index) const {
				c::sol_entry *entry = c::sol_object_geti(object, index);

				if (!entry)
						throw std::out_of_range("SOL object index out of range");

				return Value(const_cast<c::sol_value *>(c::sol_entry_value(entry)), false);
		}

		std::string key(size_t index) const {
				c::sol_entry *entry = c::sol_object_geti(object, index);

				if (!entry)
						throw std::out_of_range("SOL object index out of range");

				return c::sol_entry_key(entry);
		}
};

// Parsing

inline Value parse(const char *src) {
		c::sol_value *value = nullptr;
		c::sol_error error{};

		if (!c::sol_parse(src, &value, &error)) {
				if (value)
						c::sol_free(value);

				throw Error(error);
		}

		return Value(value);
}

inline Value parse(const std::string &source) {
		return parse(source.c_str());
}

inline std::string stringify(const Value &value, const sol_fmt_options *fmt) {
		return c::sol_stringify(value.raw(), fmt);
}

// Value getters

template <> inline std::nullptr_t Value::get<std::nullptr_t>() const {
		if (!is(Type::Null))
				throw Error(c::SOL_ERR_WRONG_TYPE, "Expected null");

		return nullptr;
}

template <> inline void *Value::get<void *>() const {
		return get<std::nullptr_t>() == nullptr ? nullptr : nullptr;
}

template <> inline bool Value::get<bool>() const {
		c::sol_error error{};

		bool v = c::sol_value_get_bool(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return v;
}

template <> inline long long Value::get<long long>() const {
		c::sol_error error{};

		long long v = c::sol_value_get_int(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return v;
}

template <> inline double Value::get<double>() const {
		c::sol_error error{};

		double v = c::sol_value_get_float(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return v;
}

template <> inline std::string Value::get<std::string>() const {
		c::sol_error error{};

		c::sol_string v = c::sol_value_get_str(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return std::string(v.data ? v.data : "", v.length);
}

template <> inline char Value::get<char>() const {
		c::sol_error error{};

		char v = c::sol_value_get_char(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return v;
}

template <> inline Array Value::get<Array>() const {
		c::sol_error error{};

		c::sol_array *v = c::sol_value_get_arr(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return Array(v);
}

template <> inline Object Value::get<Object>() const {
		c::sol_error error{};

		c::sol_object *v = c::sol_value_get_obj(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return Object(v);
}

} // namespace sol
