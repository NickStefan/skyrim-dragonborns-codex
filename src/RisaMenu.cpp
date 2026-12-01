#include "RisaMenu.h"

#include "Hotkeys.h"
#include "Input.h"
#include "Settings.h"

#include "RisaMenuIntegrationAPI.h"

namespace RisaMenu
{
	namespace
	{
		constexpr const char* kMenuId = "NickStefan.DragonbornsCodex.Menu";
		constexpr std::uint32_t kIconCodepoint = 0xF6D5;  // Font Awesome 6 Free Solid: dragon

		bool Open(void*)
		{
			Input::TryOpenMenu();
			return Input::IsMenuOpen();
		}

		void Close(void*) { Input::SetMenuOpen(false); }

		bool IsOpen(void*) { return Input::IsMenuOpen(); }

		void SetHotkeyEnabled(void*, bool a_enabled) { Input::SetMenuHotkeyEnabled(a_enabled); }

		const char* ResultName(RisaMenuIntegrationAPI::RegistrationResult a_result)
		{
			using RisaMenuIntegrationAPI::RegistrationResult;
			switch (a_result) {
			case RegistrationResult::Registration_Success: return "success";
			case RegistrationResult::Registration_InvalidArgument: return "invalid argument";
			case RegistrationResult::Registration_IncompatibleVersion: return "incompatible version";
			case RegistrationResult::Registration_MissingRequiredCallback: return "missing required callback";
			case RegistrationResult::Registration_InvalidId: return "invalid id";
			case RegistrationResult::Registration_DuplicateId: return "duplicate id";
			case RegistrationResult::Registration_CapacityReached: return "capacity reached";
			case RegistrationResult::Registration_NotFound: return "not found";
			default: return "unknown";
			}
		}
	}

	void Register()
	{
		static bool registered = false;
		if (registered) {
			return;
		}
		const auto module = GetModuleHandleW(L"RisaAllInOneMenu.dll");
		if (!module) {
			logger::info("Risa: RisaAllInOneMenu.dll is not installed");
			return;
		}
		const auto getApi = reinterpret_cast<RisaMenuIntegrationAPI::GetInterfaceFn>(
			GetProcAddress(module, "RisaAllInOneMenu_GetIntegrationAPI"));
		if (!getApi) {
			logger::warn("Risa: RisaAllInOneMenu.dll has no integration API");
			return;
		}

		// Prefer the typed v5 interface (menus/actions/toggles). An older Risa
		// that only has v1 can still register the menu.
		const auto* api5 = reinterpret_cast<const RisaMenuIntegrationAPI::InterfaceV5*>(
			getApi(RisaMenuIntegrationAPI::kTypedInterfaceVersion));
		const auto* api1 = api5 ? nullptr : getApi(RisaMenuIntegrationAPI::kInterfaceVersion);
		if (!api5 && !api1) {
			logger::warn("Risa: no compatible integration API");
			return;
		}

		const auto hotkey = Hotkeys::KeyName(Settings::Get().toggleKey);
		RisaMenuIntegrationAPI::MenuRegistrationV1 menu{};
		menu.menuId = kMenuId;
		menu.displayName = "Dragonborn's Codex";
		menu.iconCodepoint = kIconCodepoint;
		menu.nativeHotkeyLabel = hotkey.c_str();
		menu.OpenMenu = Open;
		menu.CloseMenu = Close;
		menu.IsMenuOpen = IsOpen;
		menu.SetHotkeyEnabled = SetHotkeyEnabled;

		const auto result = api5 ? api5->RegisterMenu(&menu) : api1->RegisterMenu(&menu);
		if (result != RisaMenuIntegrationAPI::Registration_Success) {
			logger::error("Risa: RegisterMenu failed: {}", ResultName(result));
			return;
		}

		registered = true;
		Input::SetMenuHotkeyEnabled(false);
		logger::info("Risa: registered '{}' (native hotkey {})", kMenuId, hotkey);
	}
}
