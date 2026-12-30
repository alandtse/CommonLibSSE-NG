#pragma once

#include "RE/N/NiParticlesData.h"
#include "RE/N/NiSmartPointer.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiNode;

	class NiParticleMeshesData : public NiParticlesData
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiParticleMeshesData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiParticleMeshesData;
		inline static constexpr auto VTABLE = VTABLE_NiParticleMeshesData;

		struct MESHES_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT NiPointer<NiNode> meshContainer; /* 90, VR A8 - child per active particle */
			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MESHES_RUNTIME_DATA) == 0x8);

		~NiParticleMeshesData() override;  // 00

		// override (NiParticlesData)
		const NiRTTI* GetRTTI() const override;                                    // 02
		void          LoadBinary(NiStream& a_stream) override;                     // 18
		void          LinkObject(NiStream& a_stream) override;                     // 19
		bool          RegisterStreamables(NiStream& a_stream) override;            // 1A
		void          SaveBinary(NiStream& a_stream) override;                     // 1B
		bool          IsEqual(NiObject* a_object) override;                        // 1C
		void          SetActiveVertexCount(std::uint16_t a_vertexCount) override;  // 25
		void          RemoveParticle(std::uint16_t a_particleCount) override;      // 27

		RUNTIME_DATA_ACCESSOR_EX(MESHES_RUNTIME_DATA, GetMeshesRuntimeData, 0x90, 0xA8);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;
#endif
	};
	STATIC_ASSERT_SIZE(NiParticleMeshesData, 0x98, 0x98, 0xB0, 0x28);
}
#undef RUNTIME_DATA_CONTENT
