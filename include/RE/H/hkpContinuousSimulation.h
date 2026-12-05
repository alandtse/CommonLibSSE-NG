#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkpSimulation.h"

namespace RE
{
	class hkpToiResourceMgr;

	struct hkpToiEvent
	{
	public:
		// members
		std::uint8_t unk00[0x90];  // 00
	};
	static_assert(sizeof(hkpToiEvent) == 0x90);

	class hkpContinuousSimulation : public hkpSimulation
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpContinuousSimulation;
		inline static constexpr auto VTABLE = VTABLE_hkpContinuousSimulation;

		~hkpContinuousSimulation() override;  // 00

		// override (hkReferencedObject)
		void CalcContentStatistics(hkStatisticsCollector* a_collector, const hkClass* a_class) const override;  // 02

		// override (hkpSimulation)
		hkpStepResult AdvanceTime() override;  // 06
		void          Unk_0C() override;       // 0C
		void          Unk_0D() override;       // 0D - { return; }
		void          Unk_0E() override;       // 0E
		void          Unk_0F() override;       // 0F - { return; }
		void          Unk_10() override;       // 10
		void          Unk_11() override;       // 11
		void          Unk_12() override;       // 12

		// add
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14
		virtual void Unk_15();  // 15

		// members
		hkArray<hkpToiEvent> toiEvents;       // 40
		std::uint8_t         unk50[0x10];     // 50 - hkPointerMap
		hkpToiResourceMgr*   toiResourceMgr;  // 60
		std::uint32_t        unk68;           // 68
		std::uint32_t        pad6C;           // 6C
	};
	static_assert(sizeof(hkpContinuousSimulation) == 0x70);
}
