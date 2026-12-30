#pragma once
#include "BSFadeNode.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSLeafAnimNode : public BSFadeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSLeafAnimNode;
		inline static auto           Ni_RTTI = NiRTTI_BSLeafAnimNode;

		~BSLeafAnimNode() override;  //00

		// override (BSFadeNode)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void          LoadBinary(NiStream& a_stream) override;            // 18
		void          LinkObject(NiStream& a_stream) override;            // 19
		bool          RegisterStreamables(NiStream& a_stream) override;   // 1A
		void          SaveBinary(NiStream& a_stream) override;            // 1B
		bool          IsEqual(NiObject* a_object) override;               // 1C
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		void            OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex) override;  // 34
		BSLeafAnimNode* AsLeafAnimNode() override;                                                        // 3F
#elif defined(EXCLUSIVE_SKYRIM_VR)
		// VR has different vtable layout - these functions don't exist
#else
		void            OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex);  // 34 - Multi-runtime (non-virtual)
		BSLeafAnimNode* AsLeafAnimNode();                                                        // 3F - Multi-runtime (non-virtual)
#endif
		struct LEAF_ANIM_RUNTIME_DATA
		{
#define LEAF_ANIM_RUNTIME_DATA_CONTENT          \
	float         sqrDistanceToCamera; /* 00 */ \
	float         leafAmplitudeRefr;   /* 04 */ \
	float         leafFrequency;       /* 08 */ \
	float         runningTime;         /* 0C */ \
	float         previousTimer;       /* 10 */ \
	std::uint32_t pad14;               /* 14 */
			LEAF_ANIM_RUNTIME_DATA_CONTENT
		};

		RUNTIME_DATA_ACCESSOR_EX(LEAF_ANIM_RUNTIME_DATA, GetLeafAnimRuntimeData, 0x158, 0x180);

#ifndef SKYRIM_CROSS_VR
	private:
		LEAF_ANIM_RUNTIME_DATA_CONTENT
#endif
	};
	STATIC_ASSERT_SIZE(BSLeafAnimNode, 0x170, 0x170, 0x198, 0x110, 0x170);
}
#undef LEAF_ANIM_RUNTIME_DATA_CONTENT
