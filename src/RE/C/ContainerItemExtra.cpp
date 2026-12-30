#include "RE/C/ContainerItemExtra.h"
#include "RE/T/TESForm.h"

namespace RE
{
	ContainerItemExtra::Conditional::Conditional() :
		global(nullptr)
	{}

	ContainerItemExtra::ContainerItemExtra() :
		ContainerItemExtra(nullptr)
	{}

	ContainerItemExtra::ContainerItemExtra(TESForm* a_owner) :
		owner(a_owner),
		conditional(),
		healthMult(1.0f),
		pad14(0)
	{}

	bool ContainerItemExtra::IsDefault() const
	{
		using func_t = decltype(&ContainerItemExtra::IsDefault);
		static REL::Relocation<func_t> func{ RELOCATION_ID(11389, 11520) };
		return func(this);
	}

	void ContainerItemExtra::ApplyTo(ExtraDataList* a_extraList, TESForm* a_object)
	{
		using func_t = decltype(&ContainerItemExtra::ApplyTo);
		static REL::Relocation<func_t> func{ RELOCATION_ID(11390, 11535) };
		return func(this, a_extraList, a_object);
	}
}
