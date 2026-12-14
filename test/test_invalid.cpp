#include "case.hpp"
#include <sol.hpp>

int main() {
		Tests tests;

		tests.error("[World]", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("[]]", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("0x", sol::c::SOL_ERR_INVALID_NUMBER);
		tests.error("1__00_0___000", sol::c::SOL_ERR_INVALID_NUMBER);
		tests.error("0b102", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("\"Hello\\q\"", sol::c::SOL_ERR_INVALID_ESCAPE);
		tests.error("\"Hello", sol::c::SOL_ERR_UNTERMINATED_STRING);
		tests.error("'!'", sol::c::SOL_ERR_INVALID_CHARACTER);
		tests.error("'ab'", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("[1, 2, 3", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("{= 123}", sol::c::SOL_ERR_OBJ_NOKEY);
		tests.error("238773128739131231273619823", sol::c::SOL_ERR_INVALID_NUMBER);
		tests.error("", sol::c::SOL_ERR_UNEXPECTED);
		tests.error("-infinitefoo", sol::c::SOL_ERR_INVALID_TOKEN);

		tests.summary();

		return tests.success() ? 0 : 1;
}
