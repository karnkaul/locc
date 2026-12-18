module locc.categorizer;

import locc.util;

namespace locc {
namespace {
[[nodiscard]] constexpr auto is_valid(FileMatch const& file_match) {
	return !file_match.filenames.empty() || !file_match.extensions.empty();
}

[[nodiscard]] constexpr auto is_valid(Comments const& comments) {
	auto const has_line_comment = !comments.line.empty();
	auto const has_block_comment = !comments.block.open.empty() && !comments.block.close.empty();
	return has_line_comment || has_block_comment;
}

[[nodiscard]] auto to_unique_ptr(std::optional<Comments> comments) -> std::unique_ptr<Comments> {
	if (!comments || !is_valid(*comments)) {
		return {};
	}
	return std::make_unique<Comments>(std::move(*comments));
}
} // namespace

Categorizer::Categorizer(std::vector<Ruleset> rulesets) {
	for (auto& in : rulesets) {
		if (in.categories.empty()) {
			continue;
		}

		auto comments = to_unique_ptr(std::move(in.comments));
		add_categories(std::move(in.categories), comments.get());
		if (comments) {
			m_comments.push_back(std::move(comments));
		}
	}

	for (auto const exclude_substring : util::default_exclude_substrings()) {
		m_exclude_substrings.emplace_back(exclude_substring);
	}
}

void Categorizer::add_exclude_substring(std::string exclude_substring) {
	if (exclude_substring.empty()) {
		return;
	}

	util::to_lower(exclude_substring);
	m_exclude_substrings.push_back(std::move(exclude_substring));
}

auto Categorizer::is_excluded(fs::path const& path) const -> bool {
	if (m_exclude_substrings.empty()) {
		return false;
	}

	auto lower = path.generic_string();
	util::to_lower(lower);

	return std::ranges::any_of(m_exclude_substrings, [&lower](std::string_view const substring) {
		return lower.contains(substring);
	});
}

auto Categorizer::get_parse_category(fs::path const& path) const -> std::optional<ParseCategory> {
	if (path.empty() || is_excluded(path)) {
		return {};
	}

	auto const filename = path.filename().generic_string();
	if (auto const it = m_by_filename.find(filename); it != m_by_filename.end()) {
		return it->second;
	}

	auto extension = path.extension().generic_string();
	util::to_lower(extension);
	if (auto const it = m_by_extension.find(extension); it != m_by_extension.end()) {
		return it->second;
	}

	return {};
}

// NOLINTNEXTLINE(performance-unnecessary-value-param)
void Categorizer::add_categories(std::flat_map<std::string, FileMatch> categories, Comments const* comments) {
	for (auto [name, file_match] : categories) {
		if (name.empty() || !is_valid(file_match)) {
			continue;
		}

		auto const& category = m_categories.emplace_back(std::make_unique<Category>(Category{
			.name = name,
			.comments = comments,
		}));
		auto const parse_category = category->to_parse_category();

		for (auto& filename : file_match.filenames) {
			m_by_filename.insert_or_assign(std::move(filename), parse_category);
		}

		for (auto& extension : file_match.extensions) {
			util::to_lower(extension);
			m_by_extension.insert_or_assign(std::move(extension), parse_category);
		}
	}
}
} // namespace locc
