export module locc.categorizer;

export import locc.types;
export import klib.core;

export namespace locc {
namespace fs = std::filesystem;

/// \brief Stores Rulesets unpacked as maps of filenames/extensions to ParseCategories.
class Categorizer {
  public:
	/// \param rulesets List of Rulesets.
	explicit Categorizer(std::vector<Ruleset> rulesets);

	/// \returns List of lowercase exclude substrings.
	[[nodiscard]] auto get_exclude_substrings() const -> std::span<std::string const> { return m_exclude_substrings; }
	/// \param exclude_substring Substring to add - will be lowercased.
	void add_exclude_substring(std::string exclude_substring);
	void clear_exclude_substrings() { m_exclude_substrings.clear(); }

	/// \returns true if lowercase path.generic_string() contains any exclude substring.
	[[nodiscard]] auto is_excluded(fs::path const& path) const -> bool;
	/// \returns ParseCategory if associated with filename/extension and not excluded.
	[[nodiscard]] auto get_parse_category(fs::path const& path) const -> std::optional<ParseCategory>;

  private:
	struct Category {
		[[nodiscard]] auto to_parse_category() const -> ParseCategory {
			return ParseCategory{.name = name, .comments = comments};
		}

		std::string name{};
		klib::Ptr<Comments const> comments{};
	};

	struct Hash : std::hash<std::string> {
		using is_transparent = void;
	};
	using CategoryMap = std::unordered_map<std::string, ParseCategory, Hash, std::equal_to<>>;

	void add_categories(std::flat_map<std::string, FileMatch> categories, Comments const* comments);

	std::vector<std::string> m_exclude_substrings{};
	std::vector<std::unique_ptr<Comments>> m_comments{};
	std::vector<std::unique_ptr<Category>> m_categories{};
	CategoryMap m_by_filename{};
	CategoryMap m_by_extension{};
};
} // namespace locc
