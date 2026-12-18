export module locc.agent;

export import locc.types;
export import locc.build_version;

export import klib.task;

import locc.categorizer;
import locc.counter_queue;

import klib.log;

export namespace locc {
namespace fs = std::filesystem;

/// \brief Executor.
class Agent {
  public:
	/// \param threads Number of threads to use.
	explicit Agent(klib::task::ThreadCount threads = klib::task::get_max_threads());

	/// \returns List of lowercase exclude substrings.
	[[nodiscard]] auto get_exclude_substrings() const -> std::span<std::string const> {
		return m_categorizer.get_exclude_substrings();
	}

	/// \param exclude_substring Substring to add - will be lowercased.
	void add_exclude_substring(std::string exclude_substring) {
		m_categorizer.add_exclude_substring(std::move(exclude_substring));
	}

	void clear_exclude_substrings() { m_categorizer.clear_exclude_substrings(); }

	/// \param json_path Path to json containing Rulesets to use.
	auto load_rulesets(fs::path const& json_path) -> bool;

	/// \param path Path to file or directory.
	auto execute(fs::path path) -> ExitCode;

	ColumnType sort_by{MetricType::Lines};
	int max_depth{10};

  private:
	void enqueue_file(fs::path path, fs::path root);
	void enqueue_directory(fs::path const& path, int depth = 0);

	void print_table(ColumnType sort_by);

	klib::log::Typed<Agent> m_log{};

	Categorizer m_categorizer;
	CounterQueue m_counter_queue;

	std::chrono::steady_clock::time_point m_start{};
	fs::path m_root{};
};
} // namespace locc
