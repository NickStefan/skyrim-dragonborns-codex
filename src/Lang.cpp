#include "Lang.h"

#include "Settings.h"

namespace Lang
{
	namespace
	{
		const std::filesystem::path kOwnDir{ "Data/SKSE/Plugins/DragonbornsCodex" };
		const std::filesystem::path kDir{ kOwnDir / "lang" };
		constexpr std::size_t       kEnglish = 0;

		using Table = std::unordered_map<std::string, std::string>;

		// English, empty until Load, so Tr works (passing keys through) before it.
		std::vector<Info>        g_infos{ { "en", "English", {} } };
		std::vector<Table>       g_tables{ 1 };    // parallel to g_infos
		std::atomic<std::size_t> g_current{ kEnglish };
		std::mutex               g_lock;
		std::vector<Table>       g_suffixed{ 1 };  // "key##id" -> "text##id", filled on demand, never erased

		Table ReadFile(const std::filesystem::path& a_path)
		{
			Table table;
			std::ifstream file{ a_path, std::ios::binary };
			if (!file) {
				logger::error("Lang: cannot read {}", a_path.string());
				return table;
			}
			for (std::string line; std::getline(file, line);) {
				if (!line.empty() && line.back() == '\r') {
					line.pop_back();
				}
				if (line.starts_with("\xEF\xBB\xBF")) {
					line.erase(0, 3);
				}
				const auto eq = line.find('=');
				if (line.empty() || line[0] == '#' || line[0] == ';' || eq == std::string::npos) {
					continue;
				}
				std::string value = line.substr(eq + 1);
				for (std::size_t i = 0; (i = value.find("\\n", i)) != std::string::npos;) {
					value.replace(i, 2, "\n");
					++i;
				}
				table.insert_or_assign(line.substr(0, eq), std::move(value));
			}
			return table;
		}

		std::string AsciiCase(std::string_view a_text, bool a_upper)
		{
			std::string out{ a_text };
			for (auto& c : out) {
				c = static_cast<char>(a_upper ? std::toupper(static_cast<unsigned char>(c)) : std::tolower(static_cast<unsigned char>(c)));
			}
			return out;
		}

		std::string_view Trim(std::string_view a_text)
		{
			const auto first = a_text.find_first_not_of(" \t");
			if (first == std::string_view::npos) {
				return {};
			}
			return a_text.substr(first, a_text.find_last_not_of(" \t") - first + 1);
		}

		std::string Meta(const Table& a_table, const char* a_key)
		{
			const auto it = a_table.find(a_key);
			return it != a_table.end() ? std::string{ Trim(it->second) } : std::string{};
		}

		std::optional<std::size_t> IndexOf(std::string_view a_code)
		{
			const auto code = AsciiCase(Trim(a_code), false);
			for (std::size_t i = 0; i < g_infos.size(); ++i) {
				if (g_infos[i].code == code) {
					return i;
				}
			}
			return std::nullopt;
		}

		// The first language whose language.game lists the game's sLanguage.
		std::optional<std::size_t> ForGameLanguage()
		{
			const auto setting = RE::GetINISetting("sLanguage:General");
			if (!setting || !setting->GetString()) {
				return std::nullopt;
			}
			const auto game = AsciiCase(Trim(setting->GetString()), true);
			for (std::size_t i = 0; i < g_tables.size(); ++i) {
				const auto list = AsciiCase(Meta(g_tables[i], "language.game"), true);
				for (const auto part : std::views::split(std::string_view{ list }, ',')) {
					if (Trim(std::string_view{ part.begin(), part.end() }) == game) {
						return i;
					}
				}
			}
			return std::nullopt;
		}

		// "section.name": lower-case latin, digits, '_' and at least one '.'.
		bool IsKey(std::string_view a_text)
		{
			if (a_text.empty() || a_text.front() == '.' || a_text.back() == '.') {
				return false;
			}
			bool dot = false;
			for (const char c : a_text) {
				if (c == '.') {
					dot = true;
				} else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
					return false;
				}
			}
			return dot;
		}

		const std::string* Find(std::size_t a_lang, std::string_view a_key)
		{
			const auto& table = g_tables[a_lang];
			const auto  it = table.find(std::string{ a_key });
			if (it != table.end()) {
				return &it->second;
			}
			const auto& english = g_tables[kEnglish];
			const auto  en = english.find(std::string{ a_key });
			return en != english.end() ? &en->second : nullptr;
		}
	}

	void Load()
	{
		std::vector<std::filesystem::path> files;
		std::error_code                    ec;
		for (const auto& entry : std::filesystem::directory_iterator{ kDir, ec }) {
			if (entry.is_regular_file(ec) && AsciiCase(entry.path().extension().string(), false) == ".ini") {
				files.push_back(entry.path());
			}
		}
		std::ranges::sort(files);

		g_infos = { { "en", "English", {} } };
		g_tables = { {} };
		for (const auto& path : files) {
			const auto code = AsciiCase(path.stem().string(), false);
			const auto index = code == "en" ? kEnglish : g_infos.size();
			if (index != kEnglish) {
				g_infos.push_back({ code, code, {} });
				g_tables.emplace_back();
			}
			auto& info = g_infos[index];
			auto& table = g_tables[index] = ReadFile(path);
			if (const auto name = Meta(table, "language.name"); !name.empty()) {
				info.name = name;
			}
			const auto fontPath = [&](const char* a_key) -> std::filesystem::path {
				const auto value = Meta(table, a_key);
				if (value.empty()) {
					return {};
				}
				std::filesystem::path font{ std::u8string{ value.begin(), value.end() } };
				if (font.is_relative()) {
					font = kOwnDir / font;
				}
				if (!std::filesystem::exists(font, ec)) {
					logger::warn("Lang: {} {}: the font does not exist: {}", path.filename().string(), a_key, font.string());
					return {};
				}
				return font;
			};
			info.font = fontPath("language.font");
			info.fontBody = fontPath("language.fontBody");
			info.fontHeading = fontPath("language.fontHeading");
			info.fontTitle = fontPath("language.fontTitle");
			if (info.fontHeading.empty()) {
				info.fontHeading = info.fontBody;
			}
			if (info.fontTitle.empty()) {
				info.fontTitle = info.fontHeading;
			}
			std::string fonts;
			for (const auto& [label, font] : { std::pair{ "font", &info.font }, { "body", &info.fontBody }, { "heading", &info.fontHeading }, { "title", &info.fontTitle } }) {
				if (!font->empty()) {
					fonts += std::format(", {} {}", label, font->string());
				}
			}
			logger::info("Lang: {} ({}), {} strings{}", info.code, info.name, table.size(), fonts);
		}
		if (g_tables[kEnglish].empty()) {
			logger::error("Lang: no en.ini in {}; the menu shows string keys", kDir.string());
		}
		g_suffixed.assign(g_infos.size(), {});

		const auto& chosen = Settings::Get().language;
		auto        current = chosen.empty() ? ForGameLanguage() : IndexOf(chosen);
		if (!chosen.empty() && !current) {
			logger::warn("Lang: language={} has no lang/{}.ini; using English", chosen, chosen);
		}
		g_current = current.value_or(kEnglish);
		logger::info("Lang: using {}", g_infos[g_current].code);
	}

	const std::vector<Info>& Languages() { return g_infos; }

	std::size_t Current() { return g_current; }

	void Set(std::size_t a_lang)
	{
		if (a_lang >= g_infos.size()) {
			return;
		}
		g_current = a_lang;
		Settings::Get().language = g_infos[a_lang].code;
		Settings::Save();
	}

	const Info& CurrentInfo() { return g_infos[g_current]; }

	const char* Tr(const char* a_key)
	{
		if (!a_key) {
			return "";
		}
		const std::string_view text{ a_key };
		const auto             hash = text.find("##");
		const auto             key = text.substr(0, hash);
		if (!IsKey(key)) {
			return a_key;
		}
		const std::size_t lang = g_current;
		if (hash == std::string_view::npos) {
			const auto* value = Find(lang, key);
			return value ? value->c_str() : a_key;
		}
		std::scoped_lock lock{ g_lock };
		auto&            cache = g_suffixed[lang];
		auto             it = cache.find(std::string{ text });
		if (it == cache.end()) {
			const auto* value = Find(lang, key);
			it = cache.emplace(std::string{ text }, (value ? *value : std::string{ key }) + std::string{ text.substr(hash) }).first;
		}
		return it->second.c_str();
	}

	std::string VFmt(const char* a_key, std::format_args a_args)
	{
		try {
			return std::vformat(Tr(a_key), a_args);
		} catch (const std::format_error&) {
			const auto* english = IsKey(a_key) ? Find(kEnglish, a_key) : nullptr;
			try {
				return english ? std::vformat(*english, a_args) : std::string{ a_key };
			} catch (const std::format_error&) {
				return a_key;
			}
		}
	}
}
