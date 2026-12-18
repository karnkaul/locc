module locc.line_counter;

import locc.util;

namespace locc {
namespace {
[[nodiscard]] auto to_relative(fs::path const& path, fs::path const& root) -> fs::path {
	if (root.empty()) {
		return path;
	}
	return fs::relative(path, root);
}
} // namespace

auto LineCounter::count_lines(fs::path const& path, fs::path const& root) -> Metrics {
	auto file = std::ifstream{path};
	if (!file) {
		return {};
	}

	auto const ret = count_lines(file);
	m_log.debug("Counted {}", to_relative(path, root).generic_string());
	return ret;
}

auto LineCounter::count_lines(std::istream& in) -> Metrics {
	reset_state();

	++m_metrics[MetricType::Files];
	for (auto line = std::string{}; std::getline(in, line);) {
		m_line = util::trim_whitespace_front(line);
		count_line();
	}

	return m_metrics;
}

void LineCounter::reset_state() {
	m_metrics = {};
	m_line = {};
	m_in_block_comment = false;
}

void LineCounter::count_line() {
	++m_metrics[MetricType::Lines];

	if (m_line.empty()) {
		++m_metrics[MetricType::Empty];
		return;
	}

	if (!has_comments()) {
		++m_metrics[MetricType::Code];
		return;
	}

	count_code();
}

void LineCounter::count_code() {
	if (!m_in_block_comment && starts_with_line_comment()) {
		++m_metrics[MetricType::Comments];
		return;
	}

	if (!has_block_comment()) {
		++m_metrics[MetricType::Code];
		return;
	}

	if (consume_entire_line()) {
		return;
	}

	iterate_line();
}

auto LineCounter::starts_with_line_comment() const -> bool {
	klib_assert_debug(has_comments());
	return !m_comments->line.empty() && m_line.starts_with(m_comments->line);
}

auto LineCounter::has_block_comment() const -> bool {
	klib_assert_debug(has_comments());
	return !m_comments->block.open.empty();
}

auto LineCounter::consume_entire_line() -> bool {
	if (!m_in_block_comment) {
		auto const i_open = m_line.find(m_comments->block.open);

		if (i_open == std::string_view::npos) {
			++m_metrics[MetricType::Code];
			return true;
		}

		if (i_open == 0) {
			m_line.remove_prefix(m_comments->block.open.size());

			if (ends_with_block_close()) {
				++m_metrics[MetricType::Comments];
				return true;
			}

			m_in_block_comment = true;
		}

		return false;
	}

	if (ends_with_block_close()) {
		m_in_block_comment = false;
		++m_metrics[MetricType::Comments];
		return true;
	}

	return false;
}

auto LineCounter::ends_with_block_close() const -> bool {
	klib_assert_debug(has_comments());
	auto const i_start = m_line.find(m_comments->block.close);
	if (i_start == std::string_view::npos) {
		return false;
	}
	return i_start + m_comments->block.close.size() == m_line.size();
}

void LineCounter::iterate_line() {
	auto has_code = false;
	while (!m_line.empty()) {
		if (m_in_block_comment) {
			strip_to_close();
			continue;
		}

		m_line = util::trim_whitespace_front(m_line);
		if (m_line.empty()) {
			break;
		}

		if (block_opened()) {
			continue;
		}

		// -- not in a block comment --

		if (starts_with_line_comment()) {
			m_line = {};
			continue;
		}

		has_code = true;
		m_line.remove_prefix(1);
	}

	if (has_code) {
		++m_metrics[MetricType::Code];
	} else {
		++m_metrics[MetricType::Comments];
	}
}

void LineCounter::strip_to_close() {
	auto const i_close = m_line.find(m_comments->block.close);
	if (i_close == std::string_view::npos) {
		m_line = {};
		return;
	}

	m_in_block_comment = false;
	m_line.remove_prefix(i_close + m_comments->block.close.size());
}

auto LineCounter::block_opened() -> bool {
	if (!m_line.starts_with(m_comments->block.open)) {
		return false;
	}

	m_in_block_comment = true;
	m_line.remove_prefix(m_comments->block.open.size());
	return true;
}
} // namespace locc
