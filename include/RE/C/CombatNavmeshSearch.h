#pragma once

#include "RE/A/AStarNode.h"
#include "RE/B/BSFastNavmeshTriLocation.h"
#include "RE/B/BSPathingRequest.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class CombatNavmeshSearch
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatNavmeshSearch;
		inline static constexpr auto VTABLE = VTABLE_CombatNavmeshSearch;

		enum class Status : std::uint32_t
		{
			kNone = 0,
			kGoalFound = 1,
			kNoGoal = 2
		};

		virtual ~CombatNavmeshSearch();                                                                                     // 00
		virtual void  ExpandNode(AStarNode* a_node, void* a_arg2);                                                          // 01
		virtual bool  IsGoalNode(AStarNode* a_node);                                                                        // 02
		virtual void  QueueStartNode(BSFastNavmeshTriLocation* a_location, float a_cost);                                   // 03
		virtual void  QueueSuccessorNode(BSFastNavmeshTriLocation* a_location, void* a_arg2, float* a_arg3, float a_arg4);  // 04
		virtual bool  RunToCompletion();                                                                                    // 05
		virtual void* GetGoalPolicyByTypeId(std::uint32_t a_typeId);                                                        // 06
		virtual void* GetSearchPolicyByTypeId(std::uint32_t a_typeId);                                                      // 07

		// members
		std::uint8_t                      pad08[0x118 - 0x08];    // 008
		AStarNode*                        savedGoalNode;          // 118
		AStarNode*                        currentNode;            // 120
		std::uint8_t                      pad128[0x08];           // 128
		BSTSmallArray<AStarNode*, 3>      neighbors;              // 130
		bool                              shouldYield;            // 158
		std::uint8_t                      pad159[0x07];           // 159
		void*                             unk160;                 // 160
		BSTSmartPointer<BSPathingRequest> request;                // 168
		std::uint8_t                      pad170[0x1D0 - 0x170];  // 170
		BSFastNavmeshTriLocation*         bestGoal;               // 1D0
		void*                             unk1D8;                 // 1D8
		Status                            status;                 // 1E0
		std::uint32_t                     pad1E4;                 // 1E4
	};
	static_assert(sizeof(CombatNavmeshSearch) == 0x1E8, "size");
}
