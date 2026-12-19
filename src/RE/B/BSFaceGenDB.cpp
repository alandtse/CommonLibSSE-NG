#include "RE/B/BSFaceGenDB.h"

#include "RE/N/NiAVObject.h"

namespace RE::BSFaceGenDB::TRI::DBTraits
{
	void MorphData::ApplyToBaseData(NiAVObject* a_object, float a_weight)
	{
		using func_t = decltype(&MorphData::ApplyToBaseData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(26343, 26918) };
		func(this, a_object, a_weight);
	}

	void MorphData::ApplyToGeometry(NiAVObject* a_object, float a_weight)
	{
		using func_t = decltype(&MorphData::ApplyToGeometry);
		static REL::Relocation<func_t> func{ RELOCATION_ID(26342, 26917) };
		func(this, a_object, a_weight);
	}

	void StatMorphData::ApplyToBaseData(NiAVObject* a_object, float a_weight)
	{
		using func_t = decltype(&StatMorphData::ApplyToBaseData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(26345, 26920) };
		func(this, a_object, a_weight);
	}

	void StatMorphData::ApplyToGeometry(NiAVObject* a_object, float a_weight)
	{
		using func_t = decltype(&StatMorphData::ApplyToGeometry);
		static REL::Relocation<func_t> func{ RELOCATION_ID(26344, 26919) };
		func(this, a_object, a_weight);
	}
}
