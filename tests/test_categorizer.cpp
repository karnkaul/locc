import locc.categorizer;
import locc.util;

#include "klib/unit_test/unit_test.hpp"

namespace locc::test {
namespace {
[[nodiscard]] constexpr auto
is(std::optional<ParseCategory> const& category, std::string_view const name, bool const has_comments) {
	if (!category) {
		return false;
	}
	if (category->name != name) {
		return false;
	}
	return has_comments == (category->comments != nullptr);
}

TEST_CASE(categorizer_categories) {
	auto const categorizer = Categorizer{util::default_rulesets()};

	auto category = categorizer.get_parse_category("foo.cpp");
	EXPECT(is(category, "C++ source", true));

	category = categorizer.get_parse_category("foo.cppm");
	EXPECT(is(category, "C++ module", true));

	category = categorizer.get_parse_category("foo.hpp");
	EXPECT(is(category, "C++ header", true));

	category = categorizer.get_parse_category("foo.h");
	EXPECT(is(category, "C/C++ header", true));

	category = categorizer.get_parse_category("foo.c");
	EXPECT(is(category, "C source", true));

	category = categorizer.get_parse_category("foo.rs");
	EXPECT(is(category, "Rust", true));

	category = categorizer.get_parse_category("foo.js");
	EXPECT(is(category, "JavaScript", true));

	category = categorizer.get_parse_category("foo.ts");
	EXPECT(is(category, "TypeScript", true));

	category = categorizer.get_parse_category("foo.py");
	EXPECT(is(category, "Python", true));

	category = categorizer.get_parse_category("CMakeLists.txt");
	EXPECT(is(category, "CMake", true));

	category = categorizer.get_parse_category("foo.cmake");
	EXPECT(is(category, "CMake", true));

	category = categorizer.get_parse_category("Dockerfile");
	EXPECT(is(category, "Docker", true));

	category = categorizer.get_parse_category("foo.conf");
	EXPECT(is(category, "Config", true));

	category = categorizer.get_parse_category("foo.service");
	EXPECT(is(category, "Config", true));

	category = categorizer.get_parse_category("foo.php");
	EXPECT(is(category, "PHP", true));

	category = categorizer.get_parse_category("foo.lua");
	EXPECT(is(category, "Lua", true));

	category = categorizer.get_parse_category("foo.json");
	EXPECT(is(category, "JSON", false));

	category = categorizer.get_parse_category("foo.jsonc");
	EXPECT(is(category, "JSONC", true));
}

TEST_CASE(categorizer_excludes) {
	auto const categorizer = Categorizer{util::default_rulesets()};

	auto category = categorizer.get_parse_category(".cache");
	EXPECT(!category.has_value());

	category = categorizer.get_parse_category(".config/foo.sh");
	EXPECT(!category.has_value());

	category = categorizer.get_parse_category("ext/src/curl/curl.h");
	EXPECT(!category.has_value());

	category = categorizer.get_parse_category("out/compile_commands.json");
	EXPECT(!category.has_value());
}
} // namespace
} // namespace locc::test
