module locc.agent;

import locc.util;

namespace locc {
Agent::Agent(klib::task::ThreadCount const threads)
	: m_categorizer(util::default_rulesets()),
	  m_counter_queue(threads) {
	m_log.info("locc {} (threads: {})", build_version_v, std::to_underlying(threads));
}

auto Agent::load_rulesets(fs::path const& json_path) -> bool {
	if (json_path.empty()) {
		std::println(std::cerr, "Invalid Rulesets JSON path (empty)");
		return false;
	}

	auto result = util::load_rulesets_from_file(json_path);
	if (!result) {
		std::println(
			std::cerr, "Failed to load Rulesets from: '{}'\n{}", json_path.generic_string(), result.error().message);
		return false;
	}

	m_categorizer = Categorizer{std::move(*result)};
	std::println("Rulesets loaded from: '{}'", json_path.generic_string());
	return true;
}

auto Agent::execute(fs::path path, ColumnType const sort_by) -> ExitCode {
	if (path.empty()) {
		path = fs::current_path();
	}

	m_start = std::chrono::steady_clock::now();
	auto err = std::error_code{};
	if (fs::is_regular_file(path, err)) {
		enqueue_file(path, {});
	} else if (fs::is_directory(path, err)) {
		enqueue_directory(path);
	} else {
		std::println(std::cerr, "Invalid path: '{}'", path.generic_string());
		return ExitCode::InvalidArgument;
	}

	print_table(sort_by);
	return ExitCode::Success;
}

void Agent::print_table(ColumnType const sort_by) {
	auto const counter_count = m_counter_queue.get_task_count();
	auto records = m_counter_queue.join();
	if (records.empty()) {
		std::println("No categorized files found");
		return;
	}

	auto const dt = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_start);
	m_log.info("Counted {} files in {}", counter_count, dt);

	util::sort_by(records, sort_by);

	auto const table = util::to_table(records);
	std::println("{}", table);
}

void Agent::enqueue_file(fs::path path, fs::path root) {
	if (fs::is_symlink(path)) {
		return;
	}

	auto const parse_category = m_categorizer.get_parse_category(path);
	if (!parse_category) {
		return;
	}

	m_counter_queue.enqueue(*parse_category, std::move(path), std::move(root));
}

void Agent::enqueue_directory(fs::path const& path) {
	auto err = std::error_code{};
	for (auto const& it : fs::recursive_directory_iterator{path}) {
		if (!it.is_regular_file(err)) {
			continue;
		}

		enqueue_file(it.path(), path);
	}
}
} // namespace locc
