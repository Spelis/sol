#pragma once

#include <stddef.h>
#ifndef SOL_C_HEADER
#define SOL_C_HEADER "sol.h"
#endif

// This header requires the main sol.h to function.
// This is really an "extras" header, but felt why not put it here.

// I won't be maintaining this actively, if something's broken contact me or fix
// it yourself

// Also this is mostly untested
// Idgaf cause I don't use C++

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include <string>
#include <utility>
#include <memory>

namespace sol {

namespace c {
#include SOL_C_HEADER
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
		std::string span;
		size_t pos;
		size_t len;
		size_t line;

	public:
		explicit Error(c::sol_error error)
		    : error_type(error.type), message(error.message ? error.message : "Unknown SOL error"),
		      span(error.span ? error.span : ""), pos(error.pos), len(error.len), line(error.line) {
				c::sol_free_error(&error);
		}

		Error(c::sol_error_type type, std::string message)
		    : error_type(type), message(std::move(message)), pos(0), len(0) {
		}

		const char *what() const noexcept override {
				return message.c_str();
		}

		c::sol_error_type ctype() const noexcept {
				return error_type;
		}

		const std::string &msg() const noexcept {
				return message;
		}

		const std::string &source() const noexcept {
				return span;
		}

		size_t position() const noexcept {
				return pos;
		}

		size_t length() const noexcept {
				return len;
		}

		c::sol_error cerror() const noexcept {
				return {error_type,
				        const_cast<char *>(message.c_str()),
				        const_cast<char *>(span.c_str()),
				        pos,
				        len,
				        line};
		}

		std::string tostring() const {
				auto error = cerror();

				char *result = c::sol_error_to_string(error);

				if (!result)
						return what();

				std::string output(result);
				free(result);

				return output;
		}
};

class Array;
class Object;

class Value {
	private:
		std::shared_ptr<c::sol_value> owner;
		c::sol_value *value;

		explicit Value(std::shared_ptr<c::sol_value> owner, c::sol_value *v)
		    : owner(std::move(owner)), value(v) {
		}

		friend class Array;
		friend class Object;
		friend class Entry;

	public:
		explicit Value(c::sol_value *v) : owner(v, c::sol_free), value(v) {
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

		c::sol_value *raw() const noexcept {
				return value;
		}

		operator double() const;
		operator long long() const;
		operator bool() const;
		operator std::string() const;
		operator char() const;
		operator Array() const;
		operator Object() const;
};

class Entry {
	private:
		std::shared_ptr<c::sol_value> owner;
		c::sol_entry *entry;

	public:
		Entry(std::shared_ptr<c::sol_value> owner, c::sol_entry *e)
		    : owner(std::move(owner)), entry(e) {
		}

		std::string key() const {
				return c::sol_entry_key(entry);
		}

		Value value() const {
				return Value(owner, const_cast<c::sol_value *>(c::sol_entry_value(entry)));
		}
};

class Array {
	private:
		std::shared_ptr<c::sol_value> owner;
		c::sol_array *array;

	public:
		Array(std::shared_ptr<c::sol_value> owner, c::sol_array *v)
		    : owner(std::move(owner)), array(v) {
		}

		size_t size() const {
				return c::sol_array_size(array);
		}

		Value at(size_t index) const {
				c::sol_value *v = c::sol_array_get(array, index);

				if (!v)
						throw std::out_of_range("SOL array index out of range");

				return Value(owner, v);
		}

		Value operator[](size_t index) const {
				return at(index);
		}
};

class Object {
	private:
		std::shared_ptr<c::sol_value> owner;
		c::sol_object *object;

	public:
		Object(std::shared_ptr<c::sol_value> owner, c::sol_object *v)
		    : owner(std::move(owner)), object(v) {
		}

		size_t size() const {
				return c::sol_object_size(object);
		}

		Value get(const std::string &key) const {
				c::sol_value *v = c::sol_object_get(object, key.c_str());

				if (!v)
						throw Error(c::SOL_ERR_OBJ_NOKEY, "SOL object key not found: " + key);

				return Value(owner, v);
		}

		Entry geti(size_t idx) const {
				c::sol_entry *v = c::sol_object_geti(object, idx);

				if (!v)
						throw std::out_of_range("SOL object index out of range");

				return Entry(owner, v);
		}

		Value operator[](const std::string &key) const {
				return get(key);
		}

		Entry operator[](size_t idx) const {
				return geti(idx);
		}

		Value at(size_t index) const {
				c::sol_entry *entry = c::sol_object_geti(object, index);

				if (!entry)
						throw std::out_of_range("SOL object index out of range");

				return Value(owner, const_cast<c::sol_value *>(c::sol_entry_value(entry)));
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
		char *result = c::sol_stringify(value.raw(), fmt);

		if (!result)
				return {};

		std::string str(result);
		free(result);

		return str;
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

		return Array(owner, v);
}

template <> inline Object Value::get<Object>() const {
		c::sol_error error{};

		c::sol_object *v = c::sol_value_get_obj(value, &error);

		if (error.type != c::SOL_ERR_NONE)
				throw Error(error);

		return Object(owner, v);
}

inline Value::operator double() const {
		return get<double>();
}

inline Value::operator long long() const {
		return get<long long>();
}

inline Value::operator bool() const {
		return get<bool>();
}

inline Value::operator std::string() const {
		return get<std::string>();
}

inline Value::operator char() const {
		return get<char>();
}

inline Value::operator Array() const {
		return get<Array>();
}

inline Value::operator Object() const {
		return get<Object>();
}

} // namespace sol
