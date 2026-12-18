export module locc.types;

export import klib.core;

export import std;

export namespace locc {
enum struct ExitCode : std::int8_t {
	Success = 0,
	InvalidArgument = 10,
};

/// \brief Type of line count.
enum class MetricType : std::int8_t {
	Files,
	Lines,
	Code,
	Comments,
	Empty,
	COUNT_,
};
auto const metric_type_name_map = klib::EnumNameMap<MetricType>{
	{MetricType::Files, "Files"},
	{MetricType::Lines, "Lines"},
	{MetricType::Code, "Code"},
	{MetricType::Comments, "Comments"},
	{MetricType::Empty, "Empty"},
};

/// \brief Set of line counts by MetricType.
struct Metrics {
	[[nodiscard]] constexpr auto& at(this auto&& self, MetricType const metric_type) {
		return self.counts.at(static_cast<std::size_t>(metric_type));
	}

	constexpr auto& operator[](this auto&& self, MetricType const metric_type) { return self.at(metric_type); }

	constexpr auto operator+=(Metrics const& rhs) -> Metrics& {
		for (auto [a, b] : std::views::zip(counts, rhs.counts)) {
			a += b;
		}
		return *this;
	}

	[[nodiscard]] friend constexpr auto operator+(Metrics const& a, Metrics const& b) {
		auto ret = a;
		ret += b;
		return ret;
	}

	std::array<std::int64_t, static_cast<std::size_t>(MetricType::COUNT_)> counts{};
};

/// \brief Consolidated Metrics for a category.
struct Record {
	std::string category{};
	Metrics metrics{};
};

/// \brief Tag representing the Category column.
struct CategoryColumn {};
/// \brief Set of columns as a type.
using ColumnType = std::variant<CategoryColumn, MetricType>;

/// \brief List of filename and extension matches.
struct FileMatch {
	/// \brief Comparison is case-sensitive.
	std::vector<std::string> filenames{};
	/// \brief Comparison is case-insensitive.
	std::vector<std::string> extensions{};
};

/// \brief Grammar for line and/or block comments.
struct Comments {
	struct Block {
		std::string open{};
		std::string close{};
	};

	std::string line{};
	Block block{};
};

/// \brief Map of category names to FileMatches,
/// sharing an optional Comments grammar.
struct Ruleset {
	std::optional<Comments> comments{};
	std::flat_map<std::string, FileMatch> categories{};
};

/// \brief View of category name and associated Comments grammar.
struct ParseCategory {
	std::string_view name{};
	klib::Ptr<Comments const> comments{};
};
} // namespace locc
