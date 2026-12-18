export module locc.util;

export import locc.types;

export namespace locc::util {
namespace fs = std::filesystem;

struct JsonError {
	std::string message{};
};
using RulesetsLoadResult = std::expected<std::vector<Ruleset>, JsonError>;

[[nodiscard]] auto default_exclude_substrings() -> std::span<std::string_view const>;

[[nodiscard]] auto default_rulesets_json() -> std::string_view;
[[nodiscard]] auto default_rulesets() -> std::vector<Ruleset>;
[[nodiscard]] auto load_rulesets_from_string(std::string_view json_text) -> RulesetsLoadResult;
[[nodiscard]] auto load_rulesets_from_file(fs::path const& json_path) -> RulesetsLoadResult;

[[nodiscard]] auto split_csv(std::string_view values) -> std::vector<std::string_view>;

[[nodiscard]] constexpr auto is_whitespace(char const c) -> bool { return c == ' ' || c == '\t' || c == '\r'; }
[[nodiscard]] constexpr auto trim_whitespace_front(std::string_view text) -> std::string_view {
	while (!text.empty() && is_whitespace(text.front())) {
		text.remove_prefix(1);
	}
	return text;
}
void to_lower(std::string& out);

void sort_by_metric(std::span<Record> records, MetricType metric_type);
void sort_by_category(std::span<Record> records);
void sort_by(std::span<Record> records, ColumnType column_type);
[[nodiscard]] auto compute_totals(std::span<Record const> records) -> Metrics;

constexpr auto columns_v = std::array{
	MetricType::Files,
	MetricType::Lines,
	MetricType::Code,
	MetricType::Comments,
	MetricType::Empty,
};
[[nodiscard]] auto to_table(std::span<Record const> records,
							std::span<MetricType const> columns = columns_v,
							bool append_totals = true) -> std::string;
} // namespace locc::util
