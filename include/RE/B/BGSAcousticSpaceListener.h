#pragma once

#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSTHashMap.h"
#include "RE/B/bhkEntityListener.h"

namespace RE
{
	class BGSAcousticSpaceListener : public bhkEntityListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSAcousticSpaceListener;
		inline static constexpr auto VTABLE = VTABLE_BGSAcousticSpaceListener;

		~BGSAcousticSpaceListener() override;  // 00

		// override (bhkEntityListener)
		void EntityAddedCallback(hkpEntity* a_entity) override;              // 01 - { return; }
		void EntityRemovedCallback(hkpEntity* a_entity) override;            // 02
		void EntityDeletedCallback(hkpEntity* a_entity) override;            // 05 - { return; }
		void Update(float a_delta) override;                                 // 06
		bool ContactPointAddedCallback(hkpRootCdPoint& a_point) override;    // 07
		bool ContactPointRemovedCallback(hkpRootCdPoint& a_point) override;  // 08

		// members
		bool                                       deferExits;    // 18 - false: an exit deactivates at once
		std::uint8_t                               pad19[7];      // 19
		BSTHashMap<ObjectRefHandle, std::uint32_t> pendingExits;  // 20 - frame countdown per reference; re-entry cancels it, Update deactivates the acoustic space when it runs out
	};
	static_assert(sizeof(BGSAcousticSpaceListener) == 0x50);
}
