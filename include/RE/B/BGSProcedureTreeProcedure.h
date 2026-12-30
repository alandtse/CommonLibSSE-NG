#pragma once

#include "RE/B/BGSProcedureTreeConditionalItem.h"
#include "RE/B/BGSTypedItem.h"

namespace RE
{
	class BGSProcedureBase;

	class BGSProcedureTreeProcedure : public BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSProcedureTreeProcedure;
		inline static constexpr auto VTABLE = VTABLE_BGSProcedureTreeProcedure;

		~BGSProcedureTreeProcedure() override;  // 00

		// override (BGSProcedureTreeConditionalItem)
		void Copy(IProcedureTreeItem* a_src, TESForm* a_owner) override;           // 01
		void InitItem(TESForm* a_owner) override;                                  // 02
		void Load(TESFile* a_mod) override;                                        // 03
		void Execute(IProcedureTreeItem::ExecStateContext* a_execState) override;  // 04
		// Unk_05, Unk_07, Unk_0A and Unk_10 tail-call into procedure's vtable and AV if procedure
		// is null (record loaded without its BGSProcedureBase, e.g. broken record / load order)
		void                     ResolveParameterData(BGSPackageDataList* a_dataList, bool a_resolve) override;  // 05
		BSFixedString*           GetPoolKey() override;                                                          // 06
		IProcedureTreeExecState* CreateExecState() override;                                                     // 07
		bool                     GetSuccessCompletesPackage() override;                                          // 08
		bool                     Unk_09() override;                                                              // 09
		bool                     CheckPackageData(void* a_context) override;                                     // 0A
		bool                     GetCanSucceed() override;                                                       // 0B
		void                     Process(IProcedureTreeVisitor* a_visitor) override;                             // 0C
		void*                    GetFlagsOverride() override;                                                    // 0D
		void                     SetFlagsOverride(void* a_override) override;                                    // 0E
		bool                     Unk_0F() override;                                                              // 0F - { return 1; }
		bool                     ValidateExecState(IProcedureTreeExecState* a_execState) override;               // 10

		// members
		BGSProcedureBase* procedure;  // 10
	};
	static_assert(sizeof(BGSProcedureTreeProcedure) == 0x18);
}
