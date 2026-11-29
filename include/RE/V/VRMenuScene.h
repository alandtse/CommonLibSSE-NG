#pragma once

#include "RE/B/BSTEvent.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/V/VRDeviceConnectionChange.h"

namespace RE
{
#ifdef ENABLE_SKYRIM_VR
	class NiAVObject;
	class NiNode;

	class VRMenuScene : public BSTEventSink<VRDeviceConnectionChange>
	{
	public:
#	if defined(EXCLUSIVE_SKYRIM_VR)
		inline static constexpr auto RTTI = RTTI_VRMenuScene;
		inline static constexpr auto VTABLE = VTABLE_VRMenuScene;
#	endif

		~VRMenuScene() override;  // 00

		// override (BSTEventSink<VRDeviceConnectionChange>)
		BSEventNotifyControl ProcessEvent(const VRDeviceConnectionChange* a_event, BSTEventSource<VRDeviceConnectionChange>* a_eventSource) override;  // 01

		// members
		bool                  initialized;          // 08
		std::uint8_t          pad09[7];             // 09
		NiPointer<NiNode>     uiQuadNode;           // 10
		NiPointer<NiNode>     playerRoomNode;       // 18 - "VR Menu Player Room Node"
		NiPointer<NiNode>     hmdNode;              // 20
		NiPointer<NiNode>     unk28;                // 28 - child of hmdNode
		NiPointer<NiNode>     leftHandNode;         // 30
		NiPointer<NiNode>     rightHandNode;        // 38
		NiPointer<NiAVObject> controllerModels[2];  // 40 - shown or hidden per VRDeviceConnectionChange
		std::uint32_t         sceneKind;            // 50
		std::uint32_t         pad54;                // 54
	};
	static_assert(sizeof(VRMenuScene) == 0x58);
#endif
}
