#include "RE/N/NiObjectNET.h"

#include "RE/N/NiExtraData.h"
#include "RE/N/NiRTTI.h"
#include "RE/N/NiTimeController.h"

namespace RE
{
	bool NiObjectNET::AddExtraData(const BSFixedString& a_key, NiExtraData* a_extra)
	{
		using func_t = bool (*)(NiObjectNET*, const BSFixedString&, NiExtraData*);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69147, 70508) };
		return func(this, a_key, a_extra);
	}

	bool NiObjectNET::AddExtraData(NiExtraData* a_extra)
	{
		using func_t = bool (*)(NiObjectNET*, NiExtraData*);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69148, 70509) };
		return func(this, a_extra);
	}

	void NiObjectNET::DeleteExtraData(std::uint16_t a_extraDataIndex)
	{
		using func_t = decltype(&NiObjectNET::DeleteExtraData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69159, 70520) };
		return func(this, a_extraDataIndex);
	}

	NiTimeController* NiObjectNET::GetControllers() const
	{
		return controllers.get();
	}

	NiTimeController* NiObjectNET::GetController(const NiRTTI* a_rtti) const
	{
		for (auto iter = GetControllers(); iter; iter = iter->GetNext()) {
			if (iter->GetRTTI()->IsKindOf(a_rtti)) {
				return iter;
			}
		}
		return nullptr;
	}

	void NiObjectNET::RemoveController(NiTimeController* a_controller)
	{
		using func_t = decltype(&NiObjectNET::RemoveController);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69156, 70517) };
		return func(this, a_controller);
	}

	NiExtraData* NiObjectNET::GetExtraData(const BSFixedString& a_key) const
	{
		using func_t = NiExtraData* (*)(const NiObjectNET*, const BSFixedString&);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69149, 70510) };
		return func(this, a_key);
	}

	NiExtraData* NiObjectNET::GetExtraDataAt(std::uint16_t a_extraDataIndex) const
	{
		assert(a_extraDataIndex < extraDataSize);
		return extra[a_extraDataIndex];
	}

	std::uint16_t NiObjectNET::GetExtraDataSize() const
	{
		return extraDataSize;
	}

	bool NiObjectNET::HasExtraData(const BSFixedString& a_key) const
	{
		return GetExtraData(a_key) != nullptr;
	}

	bool NiObjectNET::InsertExtraData(NiExtraData* a_extra)
	{
		using func_t = decltype(&NiObjectNET::InsertExtraData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69158, 70519) };
		return func(this, a_extra);
	}

	void NiObjectNET::RemoveAllExtraData()
	{
		using func_t = decltype(&NiObjectNET::RemoveAllExtraData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69152, 70513) };
		return func(this);
	}

	bool NiObjectNET::RemoveExtraData(const BSFixedString& a_key)
	{
		using func_t = bool (*)(NiObjectNET*, const BSFixedString&);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69150, 70511) };
		return func(this, a_key);
	}

	bool NiObjectNET::RemoveExtraData(NiExtraData* a_extra)
	{
		return a_extra && RemoveExtraData(a_extra->GetName());
	}

	bool NiObjectNET::RemoveExtraDataAt(std::uint16_t a_extraDataIndex)
	{
		using func_t = decltype(&NiObjectNET::RemoveExtraDataAt);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69151, 70512) };
		return func(this, a_extraDataIndex);
	}

	bool NiObjectNET::SetExtraDataSize(std::uint16_t a_size)
	{
		using func_t = decltype(&NiObjectNET::SetExtraDataSize);
		static REL::Relocation<func_t> func{ RELOCATION_ID(69153, 70514) };
		return func(this, a_size);
	}
}
