#include "RE/T/TESForm.h"

#include "RE/B/BGSDefaultObjectManager.h"
#include "RE/B/BGSKeywordForm.h"
#include "RE/F/FormTraits.h"
#include "RE/I/IObjectHandlePolicy.h"
#include "RE/I/InventoryEntryData.h"
#include "RE/T/TESDataHandler.h"
#include "RE/T/TESFullName.h"
#include "RE/T/TESGlobal.h"
#include "RE/T/TESModel.h"
#include "RE/T/TESNPC.h"
#include "RE/T/TESObjectREFR.h"
#include "RE/T/TESRace.h"
#include "RE/V/VirtualMachine.h"

#include "FormIDMap.h"

namespace RE
{
	std::int32_t TESForm::GetGoldValue() const
	{
		const auto obj = As<TESBoundObject>();
		if (obj) {
			const InventoryEntryData entry{ const_cast<TESBoundObject*>(obj), 1 };
			return entry.GetValue();
		} else {
			return -1;
		}
	}

	FormID TESForm::GetLocalFormID() const
	{
		auto file = GetFile(0);
		if (!file) {
			return formID;
		}

		if (const auto map = detail::GetFormIDMap()) {
			return map->GetLocalFormID(formID);
		}

		RE::FormID fileIndex = file->compileIndex << (3 * 8);
		fileIndex += file->smallFileCompileIndex << ((1 * 8) + 4);

		return formID & ~fileIndex;
	}

	const char* TESForm::GetName() const
	{
		const auto fullName = As<TESFullName>();
		if (fullName) {
			const auto str = fullName->GetFullName();
			return str ? str : "";
		} else {
			return "";
		}
	}

	const TESFile* TESForm::GetOwnerFile() const
	{
		if (const auto map = detail::GetFormIDMap()) {
			return map->GetFile(formID);
		}

		const auto dataHandler = TESDataHandler::GetSingleton();
		const auto index = static_cast<std::uint8_t>(formID >> 24);
		// Without SkyrimVRESL, VR has no light plugins and 0xFE is a regular index
		if (index == 0xFE && (!REL::Module::IsVR() || TESDataHandler::HasValidVRCompiledFileCollection(TESDataHandler::GetVRCompiledFileCollection(false)))) {
			return dataHandler->LookupLoadedLightModByIndex(static_cast<std::uint16_t>((formID >> 12) & 0xFFF));
		}
		return dataHandler->LookupLoadedModByIndex(index);
	}

	float TESForm::GetWeight() const
	{
		using func_t = decltype(&TESForm::GetWeight);
		static REL::Relocation<func_t> func{ RELOCATION_ID(14809, 14988) };
		return func(this);
	}

	bool TESForm::HasAnyKeyword(const std::function<bool(const BGSKeyword*)>& a_callback) const
	{
		const auto has_any_keyword = [&](const BGSKeywordForm* a_keywordForm) {
			return a_keywordForm && a_keywordForm->FindKeyword(a_callback) != nullptr;
		};

		const TESForm* base = this;
		if (const auto ref = AsReference()) {
			base = ref->GetObjectReference();
			if (!base) {
				return false;
			}
		}

		if (base->Is(FormType::NPC)) {
			const auto npc = static_cast<const TESNPC*>(base);
			return has_any_keyword(npc) || has_any_keyword(npc->GetRace());
		}

		return has_any_keyword(base->As<BGSKeywordForm>());
	}

	bool TESForm::HasKeywordByEditorID(std::string_view a_editorID) const
	{
		return HasAnyKeyword([&](const BGSKeyword* a_keyword) {
			return a_keyword->formEditorID == a_editorID;
		});
	}

	bool TESForm::HasKeywordByID(FormID a_formID) const
	{
		return HasAnyKeyword([&](const BGSKeyword* a_keyword) {
			return a_keyword->GetFormID() == a_formID;
		});
	}

	bool TESForm::HasKeywordContaining(std::string_view a_str) const
	{
		return HasAnyKeyword([&](const BGSKeyword* a_keyword) {
			return a_keyword->formEditorID.contains(a_str);
		});
	}

	bool TESForm::HasKeywordInArray(const std::vector<BGSKeyword*>& a_keywords, bool a_matchAll) const
	{
		const auto keywordForm = As<BGSKeywordForm>();
		if (!keywordForm) {
			return false;
		}

		bool hasKeyword = false;

		for (const auto& keyword : a_keywords) {
			if (hasKeyword = keyword && keywordForm->HasKeyword(keyword); hasKeyword != a_matchAll) {
				break;
			}
		}

		return hasKeyword;
	}

	bool TESForm::HasKeywordInList(BGSListForm* a_keywordList, bool a_matchAll) const
	{
		if (!a_keywordList) {
			return false;
		}

		const auto keywordForm = As<BGSKeywordForm>();
		if (!keywordForm) {
			return false;
		}

		bool hasKeyword = false;

		a_keywordList->ForEachForm([&](const TESForm* a_form) {
			const auto keyword = a_form->As<BGSKeyword>();
			if (hasKeyword = keyword && keywordForm->HasKeyword(keyword); hasKeyword != a_matchAll) {
				return BSContainer::ForEachResult::kStop;
			}
			return BSContainer::ForEachResult::kContinue;
		});

		return hasKeyword;
	}

	bool TESForm::HasVMAD() const
	{
		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		if (!vm) {
			return false;
		}

		const auto policy = vm->GetObjectHandlePolicy();
		if (!policy) {
			return false;
		}

		const auto handle = policy->GetHandleForObject(GetFormType(), this);
		return handle != policy->EmptyHandle();
	}

	bool TESForm::HasWorldModel() const noexcept
	{
		return As<TESModel>() != nullptr;
	}

	FormID TESForm::GetRawFormID() const
	{
		const auto* modFile = GetFile(0);
		if (!modFile) {
			return 0;
		}

		const auto* expectedFile = GetOwnerFile();
		const auto  map = detail::GetFormIDMap();

		std::uint32_t fullMasters = 0;

		if (!map && REL::Module::IsVR() && !TESDataHandler::HasValidVRCompiledFileCollection(TESDataHandler::GetVRCompiledFileCollection(false))) {
			for (std::uint32_t i = 0; i < modFile->masterCount; ++i) {
				const auto* master = modFile->masterPtrs[i];
				if (master == expectedFile) {
					return (fullMasters << 24) | (formID & 0x00FFFFFF);
				}
				++fullMasters;
			}
			return (formID & 0x00FFFFFF) | (fullMasters << 24);
		} else {
			std::uint32_t  masterIndex = modFile->masterCount;
			const TESFile* owner = modFile;
			if (expectedFile && modFile->masterPtrs) {
				for (std::uint32_t i = 0; i < modFile->masterCount; ++i) {
					if (modFile->masterPtrs[i] == expectedFile) {
						masterIndex = i;
						owner = expectedFile;
						break;
					}
				}
			}
			const auto localMask = owner->compileIndex == 0xFE ? 0x00000FFFu : 0x00FFFFFFu;
			return (masterIndex << 24) | (map ? map->GetLocalFormID(formID) : formID & localMask);
		}
	}

	bool TESForm::IsInventoryObject() const
	{
		switch (GetFormType()) {
		case FormType::Scroll:
		case FormType::Armor:
		case FormType::Book:
		case FormType::Ingredient:
		case FormType::Light:
		case FormType::Misc:
		case FormType::Apparatus:
		case FormType::Weapon:
		case FormType::Ammo:
		case FormType::KeyMaster:
		case FormType::AlchemyItem:
		case FormType::Note:
		case FormType::ConstructibleObject:
		case FormType::SoulGem:
		case FormType::LeveledItem:
			return true;
		default:
			return false;
		}
	}

	void TESForm::SetFile(TESFile* a_file)
	{
		using func_t = decltype(&TESForm::SetFile);
		static REL::Relocation<func_t> func{ RELOCATION_ID(14467, 14623) };
		return func(this, a_file);
	}

	void TESForm::SetPlayerKnows(bool a_known)
	{
		using func_t = decltype(&TESForm::SetPlayerKnows);
		static REL::Relocation<func_t> func{ RELOCATION_ID(14482, 14639) };
		return func(this, a_known);
	}
}
