#pragma once

#include "RE/H/hkStringPtr.h"
#include "RE/H/hkbBindable.h"
#include "RE/H/hkbContext.h"
#include "RE/H/hkbEvent.h"
#include "RE/H/hkbNodeInfo.h"

namespace RE
{
	class hkbBehaviorGraph;

	class hkbNode : public hkbBindable
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkbNode;
		inline static constexpr auto VTABLE = VTABLE_hkbNode;

		enum class GetChildrenFlagBits
		{
			kActiveOnly = 1 << 0,
			kGeneratorsOnly = 1 << 1,
			kIgnoreReferencedBehaviour = 1 << 2
		};

		~hkbNode() override;  // 00

		// add
		virtual void                              Activate(const hkbContext& a_context);                                                // 04 - { return; }
		virtual void                              Update(const hkbContext& a_context, float a_timestep);                                // 05 - { userData |= 1; }
		virtual void                              handleEvent(const hkbContext& context, const hkbEvent e);                             // 06 - { return; }
		virtual void                              Deactivate(const hkbContext& a_context);                                              // 07 - { return; }
		[[nodiscard]] virtual std::int32_t        GetMaxNumChildren(GetChildrenFlagBits a_flags);                                       // 08 - { return 2; }
		virtual void                              GetChildren(GetChildrenFlagBits a_flags, void* a_children);                           // 09 - { return; }
		[[nodiscard]] virtual bool                IsValid(hkStringPtr& a_errorString);                                                  // 0A - { return 1; }
		virtual void                              Unk_0B(void);                                                                         // 0B - { return; }
		[[nodiscard]] virtual hkbNode*            Clone(hkbBehaviorGraph& a_rootBehavior);                                              // 0C
		[[nodiscard]] virtual hkReferencedObject* CreateInternalState();                                                                // 0D - { return 0; }
		virtual void                              GetInternalState(hkReferencedObject& a_state);                                        // 0E - { return; }
		virtual void                              Unk_0F(hkbBehaviorGraph& a_rootBehavior, hkReferencedObject& a_state);                // 0F - { return; }
		virtual void                              SetInternalState(const hkReferencedObject& a_state);                                  // 10 - { return; }
		virtual void                              Unk_11(const hkbContext& a_context, const hkReferencedObject& a_state, void* a_map);  // 11 - { return; }
		virtual void                              CollectReferencedEventIds(void* a_ids);                                               // 12 - { return; }
		[[nodiscard]] virtual bool                IsTransitionEffect();                                                                 // 13 - { return 0; }
		virtual void                              CollectReferencedVariableIds(void* a_ids);                                            // 14 - { return; }
		[[nodiscard]] virtual bool                IsGenerator();                                                                        // 15 - { return 0; }
		[[nodiscard]] virtual bool                IsBehaviorGraph();                                                                    // 16 - { return 0; }

		enum class CloneState
		{
			kDefault = 0,
			kTemplate = 1,
			kClone = 2,
			kShareable = 3
		};

		// members
		std::uint64_t                           userData;    // 30
		hkStringPtr                             name;        // 38
		std::uint16_t                           id;          // 40
		REX::TEnumSet<CloneState, std::uint8_t> cloneState;  // 42
		std::uint8_t                            pad43;       // 43
		std::uint32_t                           pad44;       // 44
	};
	static_assert(sizeof(hkbNode) == 0x48);
}
