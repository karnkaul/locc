module locc.counter_queue;

import locc.util;

namespace locc {
namespace {
auto build_records(std::span<std::unique_ptr<CounterTask> const> counter_tasks) -> std::vector<Record> {
	auto ret = std::vector<Record>{};

	auto map = std::unordered_map<std::string_view, Metrics>{};
	for (auto const& task : counter_tasks) {
		map[task->category_name] += task->metrics;
	}

	ret.reserve(map.size());
	for (auto& [name, metrics] : map) {
		ret.push_back(Record{.category = std::string{name}, .metrics = metrics});
	}

	return ret;
}
} // namespace

CounterTask::CounterTask(ParseCategory const& parse_category, fs::path path, fs::path root)
	: category_name(parse_category.name),
	  m_path(std::move(path)),
	  m_root(std::move(root)),
	  m_counter(parse_category.comments) {}

CounterQueue::CounterQueue(klib::task::ThreadCount const threads)
	: m_queue(klib::task::QueueCreateInfo{.thread_count = threads}) {}

void CounterQueue::enqueue(ParseCategory const& parse_category, fs::path path, fs::path root) {
	auto counter_task = std::make_unique<CounterTask>(parse_category, std::move(path), std::move(root));
	m_queue.enqueue(*counter_task);
	m_counter_tasks.push_back(std::move(counter_task));
}

auto CounterQueue::join() -> std::vector<Record> {
	if (m_counter_tasks.empty()) {
		return {};
	}

	m_queue.drain_and_wait();
	auto ret = build_records(m_counter_tasks);
	m_counter_tasks.clear();

	return ret;
}
} // namespace locc
