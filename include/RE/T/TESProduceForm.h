#pragma once

#include "RE/B/BaseFormComponent.h"

namespace RE
{
	class TESForm;
	class BGSSoundDescriptorForm;
	class TESBoundObject;
	class TESObjectREFR;

	struct SEASON
	{
		enum : std::uint32_t
		{
			kNone = static_cast<std::uint32_t>(-1),
			kSpring = 0,
			kSummer,
			kFall,
			kWinter,

			kTotal,
		};
	};

	class TESProduceForm : public BaseFormComponent
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESProduceForm;
		inline static constexpr auto VTABLE = VTABLE_TESProduceForm;

		~TESProduceForm() override;  // 00

		// override (BaseFormComponent)
		void InitializeDataComponent() override;              // 01
		void ClearDataComponent() override;                   // 02 - { return; }
		void CopyComponent(BaseFormComponent* rhs) override;  // 03

		void InitComponent(TESForm* a_owner)
		{
			using func_t = void(TESProduceForm*, TESForm*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(14691, 14863) };
			func(this, a_owner);
		}

		bool Harvest(TESObjectREFR* a_ref, TESObjectREFR* a_activator)
		{
			using func_t = decltype(&TESProduceForm::Harvest);
			static REL::Relocation<func_t> func{ RELOCATION_ID(14692, 14864) };
			return func(this, a_ref, a_activator);
		}

		// members
		BGSSoundDescriptorForm* harvestSound;                   // 08 - SNAM
		TESBoundObject*         produceItem;                    // 10 - PFIG
		std::int8_t             produceChance[SEASON::kTotal];  // 18 - PFPC
		std::uint32_t           pad1C;                          // 1C
	};
	static_assert(sizeof(TESProduceForm) == 0x20);
}
