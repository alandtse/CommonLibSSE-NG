#pragma once

namespace RE
{
	// Base for the per-package-type runtime data hung off ActorPackage::data (e.g.
	// EscortActorPackageData, GuardActorPackageData, PatrolActorPackageData, SandBoxActorPackageData,
	// UseWeaponActorPackageData, CustomActorPackageData). Holds only the vtable pointer -- derived
	// classes append their own fields starting immediately at offset 08.
	class ActorPackage;
	class BGSLoadGameBuffer;
	class BGSSaveGameBuffer;
	class TESPackage;

	class ActorPackageData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ActorPackageData;
		inline static constexpr auto VTABLE = VTABLE_ActorPackageData;

		virtual ~ActorPackageData();  // 00

		// add
		virtual void Unk_01(void) = 0;                        // 01
		virtual void Unk_02(void);                            // 02
		virtual void Unk_03(void);                            // 03
		virtual void Unk_04(void);                            // 04
		virtual void SaveGame(BGSSaveGameBuffer* a_buf) = 0;  // 05
		virtual void LoadGame(BGSLoadGameBuffer* a_buf) = 0;  // 06
		virtual void Unk_07(ActorPackage* a_package);         // 07
		virtual void Unk_08(TESPackage* a_package);           // 08
	};
	static_assert(sizeof(ActorPackageData) == 0x8);
}
