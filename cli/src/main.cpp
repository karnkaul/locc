import locc.agent;
import locc.util;

import clap;
import klib.log;

namespace locc::cli {
namespace {
auto const log_level_name_map = klib::EnumNameMap<klib::log::Level>{
	{klib::log::Level::Error, "error"},
	{klib::log::Level::Warn, "warn"},
	{klib::log::Level::Info, "info"},
	{klib::log::Level::Debug, "debug"},
};

class App {
  public:
	[[nodiscard]] auto run(int const argc, char const* const* argv) -> ExitCode {
		auto const parse_result = parse_args(argc, argv);
		if (parse_result.should_early_exit()) {
			return static_cast<ExitCode>(parse_result.exit_code());
		}

		if (m_params.print_rulesets) {
			std::println("{}", util::default_rulesets_json());
			return ExitCode::Success;
		}

		auto const log_level = log_level_name_map.to_enum(m_params.log_level).value_or(klib::log::Level::Warn);
		klib::log::set_max_level(log_level);

		auto threads = klib::task::get_max_threads();
		if (m_params.threads > 0) {
			threads = static_cast<klib::task::ThreadCount>(m_params.threads);
		}

		auto agent = Agent{threads};

		if (!m_params.rulesets_path.empty() && !agent.load_rulesets(m_params.rulesets_path)) {
			return ExitCode::InvalidArgument;
		}

		if (m_params.no_excludes) {
			agent.clear_exclude_substrings();
		}

		if (!m_params.exclude.empty()) {
			auto const excludes = util::split_csv(m_params.exclude);
			for (auto const exclude : excludes) {
				agent.add_exclude_substring(std::string{exclude});
			}
		}

		if (m_params.sort_by == "Category") {
			agent.sort_by = CategoryColumn{};
		} else if (auto const metric_type = metric_type_name_map.to_enum(m_params.sort_by)) {
			agent.sort_by = *metric_type;
		}

		agent.max_depth = m_params.max_depth;

		return agent.execute(m_params.path);
	}

  private:
	[[nodiscard]] auto parse_args(int const argc, char const* const* argv) -> clap::Result {
		auto const build_version = std::format("{}", build_version_v);
		auto spec = clap::spec::Parameters{
			.parameters =
				{
					clap::positional_optional(m_params.path, "PATH", "path to file/directory"),
					clap::named_option(m_params.exclude, "e,exclude", "comma-separated list of exclude substrings"),
					clap::named_option(m_params.threads, "t,threads", "number of threads"),
					clap::named_option(m_params.sort_by, "s,sort-by", "sort by (column name)"),
					clap::named_option(m_params.max_depth, "d,max-depth", "max depth when recursing directories"),
					clap::named_option(m_params.rulesets_path, "r,rulesets", "path to custom Rulesets JSON"),
					clap::named_flag(m_params.no_excludes, "no-excludes", "remove built-in exclude substrings"),
					clap::named_option(m_params.log_level, "l,log-level", "log level [error|warn|info]"),
					clap::named_flag(m_params.print_rulesets, "p,print-rulesets", "print default Rulesets and exit"),
				},
			.program =
				{
					.name = "locc",
					.version = build_version,
				},
		};
		return clap::parse_main(std::move(spec), argc, argv);
	}

	struct Params {
		std::string_view path{};
		std::string_view exclude{};
		int threads{};
		std::string_view sort_by{};
		int max_depth{10};
		std::string_view rulesets_path{};
		bool no_excludes{};
		std::string_view log_level{};
		bool print_rulesets{};
	};

	Params m_params{};
};
} // namespace
} // namespace locc::cli

int main(int argc, char** argv) {
	try {
		auto app = locc::cli::App{};
		return static_cast<int>(app.run(argc, argv));
	} catch (std::exception const& e) {
		std::println("PANIC: {}", e.what());
		return 1;
	} catch (...) {
		std::println("PANIC!");
		return 1;
	}
}
