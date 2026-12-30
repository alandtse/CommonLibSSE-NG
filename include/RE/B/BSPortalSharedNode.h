#pragma once

#include "RE/B/BSTArray.h"
#include "RE/N/NiNode.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSLight;
	class BSPortal;

	class BSPortalSharedNode : public NiNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSPortalSharedNode;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSPortalSharedNode;
		inline static constexpr auto VTABLE = VTABLE_BSPortalSharedNode;

		~BSPortalSharedNode() override;  // 00

		// override (NiNode)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
#ifndef SKYRIM_CROSS_VR
		// The following are virtual functions past the point where VR compatibility breaks.
		void OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex) override;  // 34
#endif
		struct PORTAL_SHARED_RUNTIME_DATA
		{
#define PORTAL_SHARED_RUNTIME_DATA_CONTENT \
	BSTArray<BSLight*> lights; /* 00 */    \
	BSPortal*          portal; /* 18 */

			PORTAL_SHARED_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(PORTAL_SHARED_RUNTIME_DATA) == 0x20);

		RUNTIME_DATA_ACCESSOR_EX(PORTAL_SHARED_RUNTIME_DATA, GetPortalSharedRuntimeData, 0x128, 0x150);

		// members
#ifndef SKYRIM_CROSS_VR
		PORTAL_SHARED_RUNTIME_DATA_CONTENT;  // 128, 150
#endif
	};
	STATIC_ASSERT_SIZE(BSPortalSharedNode, 0x148, 0x148, 0x170, 0x110);
}
#undef PORTAL_SHARED_RUNTIME_DATA_CONTENT
