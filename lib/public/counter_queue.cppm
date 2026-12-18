export module locc.counter_queue;

export import locc.types;

export import klib.task;

import locc.line_counter;

export namespace locc {
namespace fs = std::filesystem;

/// \brief Async task wrapper for LineCounter.
class CounterTask : public klib::task::Task {
  public:
	explicit CounterTask(ParseCategory const& parse_category, fs::path path, fs::path root = {});

	void execute() final { metrics = m_counter.count_lines(m_path, m_root); }

	std::string_view category_name;

	Metrics metrics{};

  protected:
	fs::path m_path;
	fs::path m_root;
	LineCounter m_counter;
};

/// \brief Async queue of CounterTasks.
class CounterQueue {
  public:
	/// \param threads Number of threads to use.
	explicit CounterQueue(klib::task::ThreadCount threads = klib::task::get_max_threads());

	/// \returns Number of CounterTasks being tracked.
	[[nodiscard]] auto get_task_count() const -> std::size_t { return m_counter_tasks.size(); }
	/// \brief Enqueue a CounterTask.
	void enqueue(ParseCategory const& parse_category, fs::path path, fs::path root = {});

	/// \brief Join all CounterTasks.
	/// \returns Consolidated list of Records.
	[[nodiscard]] auto join() -> std::vector<Record>;

  private:
	klib::task::Queue m_queue;

	std::vector<std::unique_ptr<CounterTask>> m_counter_tasks{};
};
} // namespace locc
