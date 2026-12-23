#pragma once

#include "RE/B/BGSProcedureTreeConditionalItem.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSProcedureTreeBranch;
		inline static constexpr auto VTABLE = VTABLE_BGSProcedureTreeBranch;

		~BGSProcedureTreeBranch() override;  // 00

		// override (BGSProcedureTreeConditionalItem)
		void  Copy(IProcedureTreeItem* a_src, TESForm* a_owner) override;                     // 01
		void  InitItem(TESForm* a_owner) override;                                            // 02
		void  Load(TESFile* a_mod) override;                                                  // 03
		void  ResolveParameterData(BGSPackageDataList* a_dataList, bool a_resolve) override;  // 05
		bool  CheckPackageData(void* a_context) override;                                     // 0A - { return 1; }
		bool  GetCanSucceed() override;                                                       // 0B
		void  Process(IProcedureTreeVisitor* a_visitor) override;                             // 0C
		void* GetFlagsOverride() override;                                                    // 0D - { return 0; }
		void  SetFlagsOverride(void* a_override) override;                                    // 0E - { return; }
		bool  Unk_0F() override;                                                              // 0F - { return 0; }
		bool  ValidateExecState(IProcedureTreeExecState* a_execState) override;               // 10

		// add
		virtual void AddConditionalItem(BGSProcedureTreeConditionalItem* a_item);  // 11

		// members
		BSTArray<BGSProcedureTreeConditionalItem*> conditions;  // 10
		std::uint64_t                              unk28;       // 28
	};
	static_assert(sizeof(BGSProcedureTreeBranch) == 0x30);
}
