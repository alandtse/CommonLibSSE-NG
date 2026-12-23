#pragma once

#include "RE/I/IProcedureTreeExecState.h"

namespace RE
{
	class Actor;
	struct BGSPackageDataList;
	class IProcedureTreeVisitor;
	class TESForm;
	class ActorPackage;
	class TESFile;
	class TESQuest;

	class IProcedureTreeItem
	{
	public:
		inline static constexpr auto RTTI = RTTI_IProcedureTreeItem;
		inline static constexpr auto VTABLE = VTABLE_IProcedureTreeItem;

		// Per-invocation execution context, built on the caller's stack (e.g. SE Character::sub_1405E20D0
		// -> FUN_1406429D0) and passed down through Execute(). No RTTI (plain struct).
		struct ProcedureExecContext
		{
			Actor*    actor;                  // 00
			TESQuest* ownerQuest;             // 08 - TESPackage::ownerQuest of the running package
			void*     packageDataTail;        // 10 - ActorPackage::data cast past ActorPackageData's 8-byte vtable
											  //      ptr; points to the concrete subclass's own fields (e.g.
											  //      EscortActorPackageData, GuardActorPackageData) -- type depends
											  //      on the running package's PACKAGE_PROCEDURE_TYPE
			ActorPackage* package;            // 18 - the currently executing package
			bool          packageComplete;    // 20 - set when a node whose GetSuccessCompletesPackage() is true completes
			bool          recheckConditions;  // 21 - constant true in normal AI-tick callers; computed from
											  //      TESCustomPackageData::alwaysRecheckConditions in one caller;
											  //      false in the query-only GameFunc::IsWarningAbout
			bool          continueFlag;       // 22 - cleared before each Execute call; caller checks it after
			std::uint8_t  pad23[5];           // 23
			void*         manager;            // 28 - stack-local BGSVisitProceduresProcess; vtable[1] runs the visited procedure
			float         deltaTime;          // 30 - gSecondsSinceLastFrame_WorldTime at every observed call site
			std::uint32_t processType;        // 34 - RE::PROCESS_TYPE in the low byte (see Character::GetActorProcessType)
		};
		static_assert(sizeof(ProcedureExecContext) == 0x38);

		// Per-node state passed to Execute(), built on the caller's stack.
		struct ExecStateContext
		{
			ProcedureExecContext*    context;                  // 00
			IProcedureTreeExecState* nodeState;                // 08 - node-specific state (e.g. BGSProcedureTreeOneChildExecState)
			bool                     isComplete;               // 10 - set by a procedure when it finishes
			bool                     markedComplete;           // 11 - set by MarkComplete only, not by SetComplete
			bool                     successCompletesPackage;  // 12 - initialised from the tree item's GetSuccessCompletesPackage()
			std::uint8_t             pad13[5];                 // 13
		};
		static_assert(sizeof(ExecStateContext) == 0x18);

		virtual ~IProcedureTreeItem();  // 00

		// add
		virtual void                     Copy(IProcedureTreeItem* a_src, TESForm* a_owner) = 0;                     // 01
		virtual void                     InitItem(TESForm* a_owner) = 0;                                            // 02
		virtual void                     Load(TESFile* a_mod) = 0;                                                  // 03
		virtual void                     Execute(ExecStateContext* a_execState) = 0;                                // 04
		virtual void                     ResolveParameterData(BGSPackageDataList* a_dataList, bool a_resolve) = 0;  // 05
		virtual BSFixedString*           GetPoolKey() = 0;                                                          // 06
		virtual IProcedureTreeExecState* CreateExecState() = 0;                                                     // 07
		virtual bool                     GetSuccessCompletesPackage();                                              // 08 - base returns false
		virtual bool                     Unk_09();                                                                  // 09
		virtual bool                     CheckPackageData(void* a_context) = 0;                                     // 0A
		virtual bool                     GetCanSucceed() = 0;                                                       // 0B
		virtual void                     Process(IProcedureTreeVisitor* a_visitor) = 0;                             // 0C
		virtual void*                    GetFlagsOverride() = 0;                                                    // 0D
		virtual void                     SetFlagsOverride(void* a_override) = 0;                                    // 0E
		virtual bool                     Unk_0F() = 0;                                                              // 0F
		virtual bool                     ValidateExecState(IProcedureTreeExecState* a_execState) = 0;               // 10
	};
	static_assert(sizeof(IProcedureTreeItem) == 0x8);
}
