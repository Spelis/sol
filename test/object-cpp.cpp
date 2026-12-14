#include <sol.hpp>
#include <iostream>

int main(void) {
		try {
				sol::Object root = sol::parse(
				    "{string = \"Hello, World\", int = 123, float = 12.34, bool = true, nil = null, "
				    "list [\"Hi\", 234, 34.98], object {member = \"Hi I'm a member!\"}}");

				std::string rs = root["string"];
				if (rs.compare("Hello, World") != 0)
						return 1;

				long long ri = root["int"];
				if (ri != 123)
						return 1;

				double rd = root["float"];
				if (rd != 12.34)
						return 1;

				bool rb = root["bool"];
				if (!rb)
						return 1;

				sol::Array ra = root["list"];
				if (ra.size() != 3)
						return 1;
				if (!ra[0].is(sol::Type::String))
						return 1;
				if (!ra[1].is(sol::Type::Integer))
						return 1;
				if (!ra[2].is(sol::Type::Float))
						return 1;

				sol::Object ro = root["object"];
				sol::Entry oe = ro[0];

				if (oe.key().compare("member") != 0)
						return 1;

				if (oe.value().get<std::string>() != "Hi I'm a member!")
						return 1;

				return 0;
		} catch (sol::Error e) {
				std::cerr << e.tostring() << std::endl;
				return 1;
		}
}
