#pragma once

#include "RE/I/IProcedureTreeItem.h"
#include "RE/T/TESCondition.h"

namespace RE
{
	class BGSProcedureTreeConditionalItem : public IProcedureTreeItem
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSProcedureTreeConditionalItem;
		inline static constexpr auto VTABLE = VTABLE_BGSProcedureTreeConditionalItem;

		~BGSProcedureTreeConditionalItem() override;  // 00

		// override (IProcedureTreeItem)
		void                     Copy(IProcedureTreeItem* a_src, TESForm* a_owner) override;  // 01
		void                     InitItem(TESForm* a_owner) override;                         // 02
		void                     Load(TESFile* a_mod) override;                               // 03
		IProcedureTreeExecState* CreateExecState() override;                                  // 07

		// members
		TESCondition conditions;  // 08
	};
	static_assert(sizeof(BGSProcedureTreeConditionalItem) == 0x10);
}
