#pragma once

#include "RE/A/AITimer.h"
#include "RE/B/BGSWorldLocation.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/C/CombatObject.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class CombatController;
	class TESForm;

	class CombatArea : public CombatObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatArea;
		inline static constexpr auto VTABLE = VTABLE_CombatArea;

		~CombatArea() override;  // 00

		// add
		virtual bool            Unk_05(const void* a_location, float a_margin) = 0;        // 05
		virtual bool            IsInside(const NiPoint3& a_position, float a_margin) = 0;  // 06
		virtual bool            Unk_07(const NiPoint3& a_from, NiPoint3& a_to) = 0;        // 07
		virtual const NiPoint3& GetCenter() = 0;                                           // 08
		virtual float           GetRadius() = 0;                                           // 09
		virtual void            Unk_0A(void* a_arg) = 0;                                   // 0A
		virtual void            Unk_0B();                                                  // 0B

		// members
		CombatController* combatController;  // 10
		TESForm*          unk18;             // 18
		AITimer           unk20;             // 20
		std::int32_t      priority;          // 28
		bool              enabled;           // 2C
		bool              selectable;        // 2D
	};
	static_assert(sizeof(CombatArea) == 0x30);

	class CombatAreaRadius : public CombatArea
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaRadius;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaRadius;

		~CombatAreaRadius() override;  // 00

		// override (CombatArea)
		bool            Unk_05(const void* a_location, float a_margin) override;        // 05
		bool            IsInside(const NiPoint3& a_position, float a_margin) override;  // 06
		bool            Unk_07(const NiPoint3& a_from, NiPoint3& a_to) override;        // 07
		const NiPoint3& GetCenter() override;                                           // 08
		float           GetRadius() override;                                           // 09
		void            Unk_0A(void* a_arg) override;                                   // 0A

		// members
		BGSWorldLocation center;  // 30
		float            radius;  // 48
	};
	static_assert(sizeof(CombatAreaRadius) == 0x50);

	class CombatAreaStandard : public CombatAreaRadius
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaStandard;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaStandard;

		~CombatAreaStandard() override;  // 00

		// override (CombatArea)
		void Unk_0B() override;  // 0B
	};
	static_assert(sizeof(CombatAreaStandard) == 0x50);

	class CombatAreaReference : public CombatAreaRadius
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaReference;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaReference;

		~CombatAreaReference() override;  // 00

		// override (CombatArea)
		void Unk_0B() override;  // 0B

		// members
		ObjectRefHandle refHandle;  // 50
		AITimer         unk54;      // 54
	};
	static_assert(sizeof(CombatAreaReference) == 0x60);

	class CombatAreaHoldPosition : public CombatAreaReference
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatAreaHoldPosition;
		inline static constexpr auto VTABLE = VTABLE_CombatAreaHoldPosition;

		~CombatAreaHoldPosition() override;  // 00

		// override (CombatArea)
		void Unk_0B() override;  // 0B
	};
	static_assert(sizeof(CombatAreaHoldPosition) == 0x60);
}
