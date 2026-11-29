#pragma once

#include "RE/N/NiNode.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiBillboardNode : public NiNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiBillboardNode;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiBillboardNode;
		inline static constexpr auto VTABLE = VTABLE_NiBillboardNode;

		enum
		{
			FACE_MODE_POS = 0,
			FACE_MODE_MASK = 7,
		};

		enum class FaceMode
		{
			kAlwaysFaceCamera,
			kRotateAboutUp,
			kRigidFaceCamera,
			kAlwaysFaceCenter,
			kRigidFaceCenter,
			kBSRotateAboutUp
		};

		~NiBillboardNode() override;  // 00

		// override (NiNode)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void          LoadBinary(NiStream& a_stream) override;            // 18
		void          LinkObject(NiStream& a_stream) override;            // 19
		bool          RegisterStreamables(NiStream& a_stream) override;   // 1A
		void          SaveBinary(NiStream& a_stream) override;            // 1B
		bool          IsEqual(NiObject* a_object) override;               // 1C
#ifndef SKYRIM_CROSS_VR
		void UpdateWorldBound() override;                                                      // 2F
		void UpdateWorldData(NiUpdateData* a_data) override;                                   // 30
		void OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex) override;  // 34
#endif
		[[nodiscard]] FaceMode GetMode() const
		{
			return static_cast<FaceMode>(GetBillboardRuntimeData().userFlags & FACE_MODE_MASK);
		}

		void SetMode(FaceMode a_mode)
		{
			auto& billboardFlags = GetBillboardRuntimeData().userFlags;
			billboardFlags = static_cast<uint16_t>((std::to_underlying(a_mode) << FACE_MODE_POS) | (billboardFlags & ~FACE_MODE_MASK));
		}

		struct BILLBOARD_RUNTIME_DATA
		{
#define BILLBOARD_RUNTIME_DATA_CONTENT \
	std::uint16_t userFlags; /* 00 */

			BILLBOARD_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(BILLBOARD_RUNTIME_DATA) == 0x2);

		RUNTIME_DATA_ACCESSOR_EX(BILLBOARD_RUNTIME_DATA, GetBillboardRuntimeData, 0x128, 0x150);

		// members
#ifndef SKYRIM_CROSS_VR
		BILLBOARD_RUNTIME_DATA_CONTENT;  // 128, 150
#endif
	};
	STATIC_ASSERT_SIZE(NiBillboardNode, 0x130, 0x130, 0x158, 0x110);
}
#undef BILLBOARD_RUNTIME_DATA_CONTENT
