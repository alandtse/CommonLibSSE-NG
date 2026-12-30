#pragma once

#include "RE/N/NiPSysEmitter.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/N/NiTArray.h"

namespace RE
{
	class BSTriShape;
	class NiGeometry;

	class NiPSysMeshEmitter : public NiPSysEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysMeshEmitter;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysMeshEmitter;
		inline static constexpr auto VTABLE = VTABLE_NiPSysMeshEmitter;

		enum class VelocityType
		{
			kUseNormals = 0,
			kUseRandom = 1,
			kUseDirection = 2
		};

		enum class EmissionType
		{
			kFromVertices = 0,
			kFromFaceCenter = 1,
			kFromEdgeCenter = 2,
			kFromFaceSurface = 3,
			kFromEdgeSurface = 4
		};

		~NiPSysMeshEmitter() override;  // 00

		// override (NiPSysEmitter)
		const NiRTTI* GetRTTI() const override;                                                         // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                // 17
		void          LoadBinary(NiStream& a_stream) override;                                          // 18
		void          LinkObject(NiStream& a_stream) override;                                          // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                 // 1A
		void          SaveBinary(NiStream& a_stream) override;                                          // 1B
		bool          IsEqual(NiObject* a_object) override;                                             // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;                               // 1D
		void          GetEmitPositionAndVelocity(NiPoint3* a_position, NiPoint3* a_velocity) override;  // 2B

		// members
		NiTObjectArray<NiPointer<BSTriShape>>      meshes;               // 70
		NiTObjectArray<NiPointer<NiGeometry>>      legacyMeshes;         // 88
		REX::TEnumSet<VelocityType, std::uint32_t> initialVelocityType;  // A0
		REX::TEnumSet<EmissionType, std::uint32_t> emissionType;         // A4
		NiPoint3                                   emissionAxis;         // A8
		std::uint32_t                              padB4;                // B4
	};
	static_assert(sizeof(NiPSysMeshEmitter) == 0xB8);
}
