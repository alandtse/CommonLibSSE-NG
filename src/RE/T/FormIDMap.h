#pragma once

#include "RE/F/FormTypes.h"

#include "REX/W32/KERNEL32.h"

namespace RE
{
	class TESFile;
}

namespace RE::detail
{
	// Start of the function table of the optional Index Mapper NG, which only grows at the end. It lets plugins
	// share an index: the index does not tell the plugin then, and a record can have another local ID in the game.
	struct FormIDMap
	{
		std::uint32_t version;
		FormID (*GetFormID)(const char* a_fileName, FormID a_localFormID);  // 0: none
		const TESFile* (*GetFile)(FormID a_formID);
		FormID (*GetLocalFormID)(FormID a_formID);
	};

	// Null when it is not installed or has not read the load order yet
	inline const FormIDMap* GetFormIDMap()
	{
		using func_t = const FormIDMap* (*)();
		// SKSE has loaded every plugin before the first TESFile or TESForm exists, so one look is enough
		static const auto func = []() -> func_t {
			const auto module = REX::W32::GetModuleHandleW(L"IndexMapperNG");
			return module ? reinterpret_cast<func_t>(REX::W32::GetProcAddress(module, "IndexMapperNG_GetAPI")) : nullptr;
		}();
		return func ? func() : nullptr;
	}
}
