#pragma once

#include "RE/N/NiPSysVolumeEmitter.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/N/NiTArray.h"

namespace RE
{
	class BSPSysArrayEmitter : public NiPSysVolumeEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSPSysArrayEmitter;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSPSysArrayEmitter;
		inline static constexpr auto VTABLE = VTABLE_BSPSysArrayEmitter;

		enum class NodeFilter
		{
			kGeometry = 0,
			kPArrayPoint = 1,
			kAll = 2
		};

		~BSPSysArrayEmitter() override;  // 00

		// override (NiPSysVolumeEmitter)
		const NiRTTI* GetRTTI() const override;                                                                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                                  // 17
		void          LoadBinary(NiStream& a_stream) override;                                                            // 18
		void          LinkObject(NiStream& a_stream) override;                                                            // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                                   // 1A
		void          SaveBinary(NiStream& a_stream) override;                                                            // 1B
		bool          IsEqual(NiObject* a_object) override;                                                               // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;                                                 // 1D
		void          PostLinkObject(NiStream& a_stream) override;                                                        // 1E
		void          SetEmitterObject(NiAVObject* a_object) override;                                                    // 2C
		void          EmitInVolume(const NiTransform& a_transform, NiPoint3* a_position, NiPoint3* a_velocity) override;  // 2D

		// members
		REX::TEnumSet<NodeFilter, std::uint32_t> nodeFilter;    // 78
		std::uint32_t                            pad7C;         // 7C
		NiTPrimitiveArray<NiPointer<NiAVObject>> emitterNodes;  // 80
	};
	static_assert(sizeof(BSPSysArrayEmitter) == 0x98);
}
