#pragma once

#include "RE/N/NiPSysData.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/N/NiTArray.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiAVObject;
	class NiNode;

	class NiMeshPSysData : public NiPSysData
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiMeshPSysData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiMeshPSysData;
		inline static constexpr auto VTABLE = VTABLE_NiMeshPSysData;

		struct MESH_PSYS_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                   \
	NiPointer<NiNode>                                         node;            /* A8, VR C0 */ \
	bool                                                      fillPoolsOnLoad; /* B0, VR C8 */ \
	std::uint8_t                                              padB1[3];        /* B1, VR C9 */ \
	std::uint32_t                                             defaultPoolSize; /* B4, VR CC */ \
	NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> generationPools; /* B8, VR D0 */
			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MESH_PSYS_RUNTIME_DATA) == 0x28);

		~NiMeshPSysData() override;  // 00

		// override (NiPSysData)
		const NiRTTI* GetRTTI() const override;                                    // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;           // 17
		void          LoadBinary(NiStream& a_stream) override;                     // 18
		void          LinkObject(NiStream& a_stream) override;                     // 19
		bool          RegisterStreamables(NiStream& a_stream) override;            // 1A
		void          SaveBinary(NiStream& a_stream) override;                     // 1B
		bool          IsEqual(NiObject* a_object) override;                        // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;          // 1D
		void          SetActiveVertexCount(std::uint16_t a_vertexCount) override;  // 25
		void          RemoveParticle(std::uint16_t a_particleCount) override;      // 27
		void          ResolveAddedParticles() override;                            // 2A

		RUNTIME_DATA_ACCESSOR_EX(MESH_PSYS_RUNTIME_DATA, GetMeshPSysRuntimeData, 0xA8, 0xC0);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;
#endif
	};
	STATIC_ASSERT_SIZE(NiMeshPSysData, 0xD0, 0xD0, 0xE8, 0x28);
}
#undef RUNTIME_DATA_CONTENT
