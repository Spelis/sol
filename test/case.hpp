#include "sol.hpp"

#include <cstdio>
#include <functional>
#include <string>

class Tests {
	private:
		size_t failures = 0;
		size_t passed = 0;

	public:
		void test(const std::string &name, const std::function<void()> &fn) {
				try {
						fn();
						passed++;
				} catch (const std::exception &e) {
						failures++;

						std::printf("FAIL: %s\n", name.c_str());
						std::printf("%s\n", e.what());
				}
		}

		template <typename F> void value(const std::string &source, F fn) {
				test(source, [&] {
						auto v = sol::parse(source);
						fn(v);
				});
		}

		void error(const std::string &source, sol::c::sol_error_type expected) {
				test(source, [&] {
						try {
								sol::parse(source);
						} catch (const sol::Error &e) {
								if (e.ctype() != expected)
										throw std::runtime_error("Expected a different error type:\n" + e.tostring());

								return;
						}

						throw std::runtime_error("Expected SOL error, but parsing succeeded");
				});
		}

		void summary() const {
				std::printf("\n%zu passed, %zu failed\n", passed, failures);
		}

		bool success() const {
				return failures == 0;
		}
};
