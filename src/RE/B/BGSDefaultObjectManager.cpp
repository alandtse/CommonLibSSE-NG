#include "RE/B/BGSDefaultObjectManager.h"

#include "SKSE/Version.h"

using namespace REL;

namespace RE
{
	namespace
	{
		constexpr auto kInvalid = (std::numeric_limits<std::size_t>::max)();
		constexpr auto kAbsentFlag = 0x40000000;

		// SE and AE before 1.6.629 have 364 objects, later AE 366, AE 1.7.99+ 372
		inline std::size_t ObjectCount() noexcept
		{
			if (Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99)) {
				return 372;
			}
			const std::size_t flatCount = Module::IsAtLeast(SKSE::RUNTIME_SSE_1_6_629) ? 366 : 364;
			return Relocate(flatCount, flatCount, std::size_t{ 369 });
		}

		inline std::size_t MapIndex(std::underlying_type_t<DefaultObjectID> a_idx) noexcept
		{
			if (a_idx & kAbsentFlag) {
				return kInvalid;
			}
			if (a_idx <= std::to_underlying(DefaultObjectID::kKeywordActivatorFurnitureNoPlayer)) {
				return a_idx;
			}
			std::size_t result;
			if SKYRIM_REL_CONSTEXPR (Module::IsVR()) {
#if defined(EXCLUSIVE_SKYRIM_VR)
				result = a_idx;
#else
				result = (0xFFFF0000 & a_idx) >> 16;
#endif
			} else {
				result = 0x0000FFFF & a_idx;
				// 1.6.629+ inserts the two Creation Club help manuals before ModsHelpFormList
#if defined(ENABLE_SKYRIM_AE) && !defined(ENABLE_SKYRIM_SE)
				// AE-only builds number the objects as 1.6.629+ does
				if (!Module::IsAtLeast(SKSE::RUNTIME_SSE_1_6_629)) {
					if (result == 363 || result == 364) {
						return kInvalid;
					}
					if (result == 365) {
						result = 363;
					}
				}
#else
				if (result == 363 && Module::IsAtLeast(SKSE::RUNTIME_SSE_1_6_629)) {
					result = 365;
				}
#endif
				if (Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99)) {
					if (result >= 263) {
						result += 6;
					} else if (result >= 188) {
						result += 1;
					}
				}
			}
			return result ? result : kInvalid;
		}
	}

	TESForm** BGSDefaultObjectManager::GetObject(DefaultObjectID a_object) noexcept
	{
		auto idx = MapIndex(std::to_underlying(a_object));
		if (idx == kInvalid) {
			return nullptr;
		}
		assert(idx < ObjectCount());
		return IsObjectInitialized(idx) ?
		           &(&RelocateMember<TESForm*>(this, 0x20, 0x20))[idx] :
		           nullptr;
	}

	bool BGSDefaultObjectManager::IsObjectInitialized(DefaultObjectID a_object) const noexcept
	{
		const auto idx = MapIndex(std::to_underlying(a_object));
		return idx != kInvalid && IsObjectInitialized(idx);
	}

	bool BGSDefaultObjectManager::IsObjectInitialized(std::size_t a_idx) const noexcept
	{
		const auto count = ObjectCount();
		if (a_idx >= count) {
			return false;
		}
		// the init flags directly follow the object array
		const std::uintptr_t objectInitOffset = 0x20 + count * sizeof(TESForm*);
		return (&RelocateMember<bool>(this, objectInitOffset, objectInitOffset))[a_idx];
	}

	TESForm** BGSDefaultObjectManager::GetAe1799Object(Ae1799Object a_object) noexcept
	{
		if (!Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99)) {
			return nullptr;
		}
		const auto idx = std::to_underlying(a_object);
		return IsObjectInitialized(idx) ?
		           &(&RelocateMember<TESForm*>(this, 0x20, 0x20))[idx] :
		           nullptr;
	}

	bool BGSDefaultObjectManager::SupportsVR(DefaultObjectID a_object) noexcept
	{
		const auto idx = std::to_underlying(a_object);
		if (idx <= std::to_underlying(DefaultObjectID::kKeywordActivatorFurnitureNoPlayer)) {
			return true;
		}
#if defined(EXCLUSIVE_SKYRIM_VR)
		return !(idx & kAbsentFlag);
#elif defined(SKYRIM_CROSS_VR)
		return (idx & 0xFFFF0000) != 0;
#else
		// flat values carry no VR index; only the survival objects are missing on VR
		return (idx & kAbsentFlag) != 0 ||
		       idx < std::to_underlying(DefaultObjectID::kSurvivalModeToggle) ||
		       idx > std::to_underlying(DefaultObjectID::kSurvivalKeywordClothingHead);
#endif
	}

	bool BGSDefaultObjectManager::SupportsSE(DefaultObjectID a_object) noexcept
	{
		const auto idx = std::to_underlying(a_object);
		if (idx <= std::to_underlying(DefaultObjectID::kKeywordActivatorFurnitureNoPlayer)) {
			return true;
		}
#if defined(SKYRIM_CROSS_VR)
		return (idx & 0x0000FFFF) != 0;
#elif defined(EXCLUSIVE_SKYRIM_VR)
		// VR-only values carry no SE index
		switch (a_object) {
		case DefaultObjectID::kisJarlChair:
		case DefaultObjectID::kFurnitureAnimatesFast:
		case DefaultObjectID::isCartTravelPlayer:
		case DefaultObjectID::kHelpManualUnknown1:
		case DefaultObjectID::kHelpManualUnknown2:
		case DefaultObjectID::kHelp270:
		case DefaultObjectID::kHelp271:
		case DefaultObjectID::kHelp272:
		case DefaultObjectID::kHelpSwimming:
		case DefaultObjectID::kHelpArchery:
		case DefaultObjectID::kHelp275:
		case DefaultObjectID::kVrPlayerStaggerImod:
		case DefaultObjectID::kVRPlayroomQuest:
		case DefaultObjectID::kVRPlayroom:
		case DefaultObjectID::kVRSettingsWarning:
			return false;
		default:
			return true;
		}
#else
		return !(idx & kAbsentFlag);
#endif
	}

	bool BGSDefaultObjectManager::SupportsCurrentRuntime(DefaultObjectID a_object) noexcept
	{
		return MapIndex(std::to_underlying(a_object)) != kInvalid;
	}
}
