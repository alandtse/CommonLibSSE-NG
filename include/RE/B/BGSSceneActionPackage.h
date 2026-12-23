#pragma once

#include "RE/B/BGSSceneAction.h"
#include "RE/B/BSContainer.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class TESPackage;

	class BGSSceneActionPackage : public BGSSceneAction
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSceneActionPackage;
		inline static constexpr auto VTABLE = VTABLE_BGSSceneActionPackage;
		inline static constexpr auto TYPE = Type::kPackage;

		~BGSSceneActionPackage() override;  // 00

		// override (BGSSceneAction)
		bool LoadSceneAction(TESFile* a_mod) override;                                         // 01
		void InitItem(BGSScene* a_scene) override;                                             // 02
		Type GetType() const override;                                                         // 07 - { return kPackage; }
		bool Unk_08(BGSScene* a_scene, TESPackage* a_package, TESObjectREFR* a_ref) override;  // 08
		void LoadBuffer(void* a_arg1, BGSLoadGameBuffer* a_buf) override;                      // 09
		void SaveBuffer(BGSSaveFormBuffer* a_buf) override;                                    // 0A
		void ClearActiveFlags() override;                                                      // 0B
		void StartAction(BGSScene* a_scene) override;                                          // 10
		void EndAction(BGSScene* a_scene) override;                                            // 11
		void Unk_12(BGSScene* a_scene) override;                                               // 12
		void Update(BGSScene* a_scene) override;                                               // 13

		static BSContainer::ForEachResult TryStartPackage(void* a_context, TESPackage* a_package)
		{
			using func_t = BSContainer::ForEachResult(void*, TESPackage*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(23801, 24253) };
			return func(a_context, a_package);
		}
		// SE and VR only: AE has no equivalent function.
		static BSContainer::ForEachResult StartFirstValidPackage(BSTArray<TESPackage*>* a_packages, void* a_context)
		{
			using func_t = BSContainer::ForEachResult(BSTArray<TESPackage*>*, void*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(23802, 0) };
			return func(a_packages, a_context);
		}

		// members
		std::uint64_t         unk20;     // 20
		BSTArray<TESPackage*> packages;  // 28 - PNAM
	};
	static_assert(sizeof(BGSSceneActionPackage) == 0x40);
}
