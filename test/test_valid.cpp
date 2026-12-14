#include "case.hpp"
#include <sol.hpp>

#include <cmath>

int main() {
		Tests tests;

		tests.value("[]", [](const sol::Value &v) {
				auto arr = v.get<sol::Array>();
				if (arr.size() != 0)
						throw std::runtime_error("Expected empty array");
		});

		tests.value("{}", [](const sol::Value &v) {
				auto obj = v.get<sol::Object>();
				if (obj.size() != 0)
						throw std::runtime_error("Expected empty object");
		});

		tests.value("\"Hello, World!\"", [](const sol::Value &v) {
				if (v.get<std::string>() != "Hello, World!")
						throw std::runtime_error("Unexpected string");
		});

		tests.value("12345", [](const sol::Value &v) {
				if (v.get<long long>() != 12345)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("1_000_000", [](const sol::Value &v) {
				if (v.get<long long>() != 1000000)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("-12345", [](const sol::Value &v) {
				if (v.get<long long>() != -12345)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("3.14159", [](const sol::Value &v) {
				double n = v.get<double>();
				if (!(n > 3.14158 && n < 3.14160))
						throw std::runtime_error("Unexpected float");
		});

		tests.value(".123454321", [](const sol::Value &v) {
				double n = v.get<double>();
				if (!(n > 0.12345 && n < 0.12346))
						throw std::runtime_error("Unexpected float");
		});

		tests.value("1.", [](const sol::Value &v) {
				if (v.get<double>() != 1.0)
						throw std::runtime_error("Unexpected float");
		});

		tests.value("-.123454321", [](const sol::Value &v) {
				double n = v.get<double>();
				if (!(n < -0.12345 && n > -0.12346))
						throw std::runtime_error("Unexpected float");
		});

		tests.value("1.25e-10", [](const sol::Value &v) {
				double n = v.get<double>();
				if (!(n > 1.24e-10 && n < 1.26e-10))
						throw std::runtime_error("Unexpected float");
		});

		tests.value("0xFF", [](const sol::Value &v) {
				if (v.get<long long>() != 255)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("0b101010", [](const sol::Value &v) {
				if (v.get<long long>() != 42)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("0o755", [](const sol::Value &v) {
				if (v.get<long long>() != 493)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("-0xFF", [](const sol::Value &v) {
				if (v.get<long long>() != -255)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("-0b101010", [](const sol::Value &v) {
				if (v.get<long long>() != -42)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("-0o755", [](const sol::Value &v) {
				if (v.get<long long>() != -493)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("true", [](const sol::Value &v) {
				if (!v.get<bool>())
						throw std::runtime_error("Expected true");
		});

		tests.value("null", [](const sol::Value &v) {
				if (!v.is(sol::Type::Null))
						throw std::runtime_error("Expected null");
		});

		tests.value("'!", [](const sol::Value &v) {
				if (v.get<char>() != '!')
						throw std::runtime_error("Unexpected character");
		});

		tests.value("'\\n", [](const sol::Value &v) {
				if (v.get<char>() != '\n')
						throw std::runtime_error("Unexpected character");
		});

		tests.value("0", [](const sol::Value &v) {
				if (v.get<long long>() != 0)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("-0", [](const sol::Value &v) {
				if (v.get<long long>() != 0)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("+123", [](const sol::Value &v) {
				if (v.get<long long>() != 123)
						throw std::runtime_error("Unexpected integer");
		});

		tests.value("NaN", [](const sol::Value &v) {
				if (!std::isnan(v.get<double>()))
						throw std::runtime_error("Expected NaN");
		});

		tests.value("infinite", [](const sol::Value &v) {
				if (v.get<double>() != INFINITY)
						throw std::runtime_error("Expected positive infinity");
		});

		tests.value("-infinite", [](const sol::Value &v) {
				if (v.get<double>() != -INFINITY)
						throw std::runtime_error("Expected negative infinity");
		});

		tests.value("+infinite", [](const sol::Value &v) {
				if (v.get<double>() != INFINITY)
						throw std::runtime_error("Expected positive infinity");
		});

		tests.value("{infinitefoo 0}", [](const sol::Value &v) {
				auto obj = v.get<sol::Object>();
				if (obj["infinitefoo"].get<long long>() != 0)
						throw std::runtime_error("Unexpected object value");
		});

		tests.summary();

		return tests.success() ? 0 : 1;
}
