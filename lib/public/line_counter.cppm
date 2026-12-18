export module locc.line_counter;

export import locc.types;

import klib.log;

export namespace locc {
namespace fs = std::filesystem;

/// \brief Counts lines in a file, given an optional Comments grammar.
class LineCounter {
  public:
	/// \param comments Optional Comments grammar.
	explicit LineCounter(klib::Ptr<Comments const> comments) : m_comments(comments) {}

	/// \returns Counted lines classified into Metrics.
	[[nodiscard]] auto count_lines(fs::path const& path, fs::path const& root = {}) -> Metrics;

	/// \returns Counted lines classified into Metrics.
	[[nodiscard]] auto count_lines(std::istream& in) -> Metrics;

  private:
	void reset_state();
	void count_line();
	void count_code();

	[[nodiscard]] auto has_comments() const -> bool { return m_comments != nullptr; }

	[[nodiscard]] auto starts_with_line_comment() const -> bool;
	[[nodiscard]] auto has_block_comment() const -> bool;

	[[nodiscard]] auto consume_entire_line() -> bool;
	[[nodiscard]] auto ends_with_block_close() const -> bool;

	void iterate_line();
	[[nodiscard]] auto block_opened() -> bool;
	void strip_to_close();

	klib::log::Typed<LineCounter> m_log{};

	klib::Ptr<Comments const> m_comments{};

	Metrics m_metrics{};

	std::string_view m_line{};
	bool m_in_block_comment{};
};
} // namespace locc
