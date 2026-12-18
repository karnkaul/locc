module locc.util;

import djson;

namespace locc {
namespace util {
namespace {
using namespace std::string_view_literals;

constexpr auto default_rulesets_json_v = std::string_view{R"({
  "rulesets": [
    {
      "comments": {
        "line": "//",
        "block": {
          "open": "/*",
          "close": "*/"
        }
      },
      "categories": {
        "C++ source": {
          "extensions": [
            ".cpp",
            ".cc",
            ".cxx"
          ]
        },
        "C++ header": {
          "extensions": [
            ".hpp",
            ".tpp",
            ".inl"
          ]
        },
        "C source": {
          "extensions": [
            ".c"
          ]
        },
        "C/C++ header": {
          "extensions": [
            ".h"
          ]
        },
        "C++ module": {
          "extensions": [
            ".cppm",
            ".ixx"
          ]
        },
        "Rust": {
          "extensions": [
            ".rs"
          ]
        },
        "JavaScript": {
          "extensions": [
            ".js",
            ".jsx"
          ]
        },
        "TypeScript": {
          "extensions": [
            ".ts",
            ".tsx"
          ]
        },
        "Java": {
          "extensions": [
            ".java"
          ]
        },
        "Kotlin": {
          "extensions": [
            ".kt",
            ".kts"
          ]
        },
        "Go": {
          "extensions": [
            ".go"
          ]
        },
        "CSS": {
          "extensions": [
            ".css",
            ".scss",
            ".sass",
            ".less"
          ]
        },
        "Groovy": {
          "extensions": [
            ".groovy"
          ]
        },
        "JSONC": {
          "extensions": [
            ".jsonc"
          ]
        }
      }
    },
    {
      "comments": {
        "line": "#"
      },
      "categories": {
        "Python": {
          "extensions": [
            ".py"
          ]
        },
        "Shell": {
          "extensions": [
            ".sh",
            ".bash",
            ".zsh",
            ".bat"
          ],
          "filenames": [
            ".profile",
            ".zprofile",
            ".bashrc",
            ".zshrc"
          ]
        },
        "CMake": {
          "extensions": [
            ".cmake"
          ],
          "filenames": [
            "CMakeLists.txt"
          ]
        },
        "Makefile": {
          "filenames": [
            "Makefile"
          ]
        },
        "YAML": {
          "extensions": [
            ".yaml",
            ".yml"
          ]
        },
        "Ruby": {
          "extensions": [
            ".rb",
            ".rake"
          ]
        },
        "Docker": {
          "filenames": [
            "Dockerfile",
            ".dockerfile"
          ]
        },
        "Config": {
          "extensions": [
            ".conf",
			".config",
            ".cfg",
            ".service",
            ".timer",
            ".ini"
          ]
        }
      }
    },
    {
      "comments": {
        "block": {
          "open": "<!--",
          "close": "-->"
        }
      },
      "categories": {
        "HTML": {
          "extensions": [
            ".html",
            ".htm",
            ".xhtml"
          ]
        },
        "XML": {
          "extensions": [
            ".xml"
          ]
        },
        "Markdown": {
          "extensions": [
            ".md"
          ]
        },
        "PHP": {
          "extensions": [
            ".php"
          ]
        }
      }
    },
    {
      "comments": {
        "line": "--",
        "block": {
          "open": "--[[",
          "close": "]]"
        }
      },
      "categories": {
        "Lua": {
          "extensions": [
            ".lua"
          ]
        }
      }
    },
    {
      "categories": {
        "JSON": {
          "extensions": [
            ".json"
          ]
        }
      }
    }
  ]
})"};

constexpr auto default_exclude_substrings_v = std::array{
	".cache"sv,
	".config"sv,
	".git/"sv,
	".idea/"sv,
	".vs/"sv,
	".vscode/"sv,
	"build/"sv,
	"ext/src/"sv,
	"out/"sv,
	"vendor/"sv,
};

void from_json(dj::Json const& json, FileMatch& out) {
	for (auto const& extension : json["extensions"].as_array()) {
		from_json(extension, out.extensions.emplace_back());
	}
	for (auto const& filename : json["filenames"].as_array()) {
		from_json(filename, out.filenames.emplace_back());
	}
}

void from_json(dj::Json const& json, Comments& out) {
	if (auto const& line = json["line"]) {
		from_json(line, out.line);
	}
	if (auto const& block = json["block"]) {
		from_json(block["open"], out.block.open);
		from_json(block["close"], out.block.close);
	}
}

void from_json(dj::Json const& json, Ruleset& out) {
	for (auto const& [name, matches] : json["categories"].as_object()) {
		auto file_match = FileMatch{};
		from_json(matches, file_match);
		out.categories.insert_or_assign(name, std::move(file_match));
	}

	if (auto const& comments = json["comments"]) {
		from_json(comments, out.comments.emplace());
	}
}

[[nodiscard]] auto to_json_error(std::string message) {
	return std::unexpected{JsonError{.message = std::move(message)}};
}

[[nodiscard]] auto rulesets_from_json(dj::Json const& json) {
	auto ret = std::vector<Ruleset>{};

	for (auto const& ruleset : json["rulesets"].as_array()) {
		from_json(ruleset, ret.emplace_back());
	}

	return ret;
}

[[nodiscard]] constexpr auto to_lower(char c) {
	if (c >= 'A' && c <= 'Z') {
		constexpr auto delta = static_cast<char>('a' - 'A');
		c += delta;
	}
	return c;
}

class MetricSerializer {
  public:
	[[nodiscard]] auto serialize(std::int64_t const metric) -> std::string {
		m_buffer.clear();
		std::format_to(std::back_inserter(m_buffer), "{}", metric);
		std::ranges::reverse(m_buffer);

		auto ret = std::string{};
		auto digits_pushed = 0;
		for (auto const c : m_buffer) {
			if (digits_pushed > 0 && digits_pushed % 3 == 0) {
				ret.push_back(',');
			}
			ret.push_back(c);
			++digits_pushed;
		}
		std::ranges::reverse(ret);

		return ret;
	}

  private:
	std::string m_buffer{};
};
} // namespace
} // namespace util

auto util::default_exclude_substrings() -> std::span<std::string_view const> { return default_exclude_substrings_v; }

auto util::default_rulesets_json() -> std::string_view { return default_rulesets_json_v; }

auto util::default_rulesets() -> std::vector<Ruleset> {
	auto ret = load_rulesets_from_string(default_rulesets_json());
	if (!ret) {
		throw std::runtime_error{ret.error().message};
	}
	return std::move(*ret);
}

auto util::load_rulesets_from_string(std::string_view const json_text) -> RulesetsLoadResult {
	auto result = dj::Json::parse(json_text, dj::ParseMode::Jsonc);
	if (!result) {
		return to_json_error(dj::to_string(result.error()));
	}

	return rulesets_from_json(*result);
}

auto util::load_rulesets_from_file(fs::path const& json_path) -> RulesetsLoadResult {
	auto const result = dj::Json::from_file(json_path.generic_string());
	if (!result) {
		auto const error = dj::to_string(result.error());
		return to_json_error(std::format("Failed to load: '{}'\n{}", json_path.generic_string(), error));
	}

	return rulesets_from_json(*result);
}

auto util::split_csv(std::string_view const values) -> std::vector<std::string_view> {
	auto ret = std::vector<std::string_view>{};
	for (auto const& it : std::views::split(values, ',')) {
		ret.emplace_back(it);
	}
	return ret;
}

void util::to_lower(std::string& out) {
	for (char& c : out) {
		c = to_lower(c);
	}
}

void util::sort_by_metric(std::span<Record> records, MetricType const metric_type) {
	auto const pred = [metric_type](Record const& a, Record const& b) {
		return a.metrics[metric_type] > b.metrics[metric_type];
	};
	std::ranges::sort(records, pred);
}

void util::sort_by_category(std::span<Record> records) {
	auto const pred = [](Record const& a, Record const& b) {
		return a.category < b.category;
	};
	std::ranges::sort(records, pred);
}

void util::sort_by(std::span<Record> records, ColumnType const column_type) {
	auto const visitor = klib::Visitor{
		[&](CategoryColumn) {
			sort_by_category(records);
		},
		[&](MetricType const sort_by) {
			sort_by_metric(records, sort_by);
		},
	};
	std::visit(visitor, column_type);
}

auto util::compute_totals(std::span<Record const> records) -> Metrics {
	auto ret = Metrics{};
	for (auto const& record : records) {
		ret += record.metrics;
	}
	return ret;
}

auto util::to_table(std::span<Record const> records, std::span<MetricType const> columns, bool const append_totals)
	-> std::string {
	if (records.empty()) {
		return {};
	}

	auto table_builder = klib::TextTable::Builder{};
	table_builder.add_column("Category");
	for (auto const metric_type : columns) {
		table_builder.add_column(std::string{metric_type_name_map.to_name(metric_type)}, klib::TextTable::Align::Right);
	}
	auto table = table_builder.build();
	auto serializer = MetricSerializer{};

	auto row = std::vector<std::string>{};
	for (auto const& record : records) {
		row.push_back(record.category);
		for (auto const metric_type : columns) {
			auto const metric = record.metrics[metric_type];
			row.push_back(serializer.serialize(metric));
		}

		table.push_row(std::move(row));
	}

	if (append_totals) {
		table.push_separator();
		auto const totals = compute_totals(records);
		row.emplace_back("Totals");
		for (auto const metric_type : columns) {
			auto const metric = totals[metric_type];
			row.push_back(serializer.serialize(metric));
		}

		table.push_row(std::move(row));
	}

	return table.serialize();
}
} // namespace locc
