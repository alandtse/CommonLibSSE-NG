#pragma once

#include "RE/N/NiParticles.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiParticleMeshes : public NiParticles
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiParticleMeshes;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiParticleMeshes;
		inline static constexpr auto VTABLE = VTABLE_NiParticleMeshes;

		struct MESHES_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                \
	std::uint32_t unk168; /* 168, VR 1A8 */ \
	bool          unk16C; /* 16C, VR 1AC */ \
	std::uint8_t  pad16D[3];
            RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MESHES_RUNTIME_DATA) == 0x8);

		~NiParticleMeshes() override;  // 00

		// override (NiParticles)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
#ifndef SKYRIM_CROSS_VR
		void SetSelectiveUpdateFlags(bool& a_selectiveUpdate, bool a_selectiveUpdateTransforms, bool& a_rigid) override;  // 2B
		void UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2) override;                                     // 2C
		void UpdateSelectedDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2) override;                             // 2D
		void UpdateRigidDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2) override;                                // 2E
		void UpdateWorldData(NiUpdateData* a_data) override;                                                              // 30
		void OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex) override;                             // 34
#endif

		RUNTIME_DATA_ACCESSOR_EX(MESHES_RUNTIME_DATA, GetMeshesRuntimeData, 0x168, 0x1A8);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;
#endif
	};
	STATIC_ASSERT_SIZE(NiParticleMeshes, 0x170, 0x170, 0x1B0, 0x110);
}
#undef RUNTIME_DATA_CONTENT
