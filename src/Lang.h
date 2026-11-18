#pragma once

// Menu text, one file per language in Data/SKSE/Plugins/DragonbornsCodex/lang/: <code>.ini (en.ini, ru.ini, de.ini...)
// with "key=text" lines. en.ini has every key; another language's file may leave keys out, and those show in English.
// Code refers to strings by key ("section.name"); anything that is not a key passes through.
//
// A file describes itself with these keys, all optional:
//   language.name  its name in the language picker, e.g. Deutsch (default: the file name)
//   language.game  the game's sLanguage values it is picked for while DragonbornsCodex.ini sets no language, comma
//                  separated, e.g. GERMAN
//   language.font         a font for only the characters the menu's fonts lack (CJK, for one), e.g.
//                         fonts/NotoSansJP-Regular.ttf
//   language.fontBody     a font that replaces the menu's text font (Jost) while this language is chosen
//   language.fontHeading  the same for headings (Oswald); default: language.fontBody
//   language.fontTitle    the same for the page title (Oswald Light); default: language.fontHeading
// Font paths are relative to Data/SKSE/Plugins/DragonbornsCodex, like the ini's font settings, or absolute. A
// replacement applies only while the player's ini keeps that font at its default.
namespace Lang
{
	struct Info
	{
		std::string           code;  // the file name without .ini, lower case
		std::string           name;
		std::filesystem::path font;  // each font: empty if not set, or the file does not exist
		std::filesystem::path fontBody;
		std::filesystem::path fontHeading;
		std::filesystem::path fontTitle;
	};

	// Reads every file and picks the language from Settings (empty = the game's sLanguage, else English).
	void Load();

	// English first, then by code. Fixed after Load.
	const std::vector<Info>& Languages();

	std::size_t Current();               // index into Languages()
	void        Set(std::size_t a_lang);  // also saves the choice to Settings

	const Info& CurrentInfo();

	// Text for a key in the current language; the input itself when it is not a key or the key is missing.
	// A "##id" / "###id" suffix is kept. The pointer stays valid for the whole session.
	const char* Tr(const char* a_key);

	// std::format with a translated format string; a broken translation falls back to the English one.
	std::string VFmt(const char* a_key, std::format_args a_args);

	template <class... Args>
	std::string Fmt(const char* a_key, const Args&... a_args)
	{
		return VFmt(a_key, std::make_format_args(a_args...));
	}
}

using Lang::Tr;
