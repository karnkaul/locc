import locc.line_counter;
import locc.util;

#include "klib/unit_test/unit_test.hpp"

namespace locc::test {
namespace {
[[nodiscard]] auto to_stream(char const* text) { return std::istringstream{text}; }

TEST_CASE(line_counter_empty) {
	auto counter = LineCounter{nullptr};
	auto str = to_stream("");
	auto metrics = counter.count_lines(str);
	EXPECT(metrics[MetricType::Files] == 1);
	EXPECT(metrics[MetricType::Lines] == 0);
	EXPECT(metrics[MetricType::Code] == 0);
	EXPECT(metrics[MetricType::Empty] == 0);

	str = to_stream("\n");
	metrics = counter.count_lines(str);
	EXPECT(metrics[MetricType::Files] == 1);
	EXPECT(metrics[MetricType::Lines] == 1);
	EXPECT(metrics[MetricType::Code] == 0);
	EXPECT(metrics[MetricType::Empty] == 1);
}

TEST_CASE(line_counter_cpp) {
	static constexpr auto code_v = std::string_view{R"(
/* full-line block comment */
int main() {
	//
	/* hello */ int x{}; /* there */
	int a;				 /* comment */
}
)"};

	auto const comments = Comments{
		.line = "//",
		.block =
			{
				.open = "/*",
				.close = "*/",
			},
	};

	auto counter = LineCounter{&comments};
	auto str = to_stream(code_v.data());
	auto metrics = counter.count_lines(str);
	EXPECT(metrics[MetricType::Lines] == 7);
	EXPECT(metrics[MetricType::Code] == 4);
	EXPECT(metrics[MetricType::Comments] == 2);
	EXPECT(metrics[MetricType::Empty] == 1);
}
} // namespace
} // namespace locc::test
