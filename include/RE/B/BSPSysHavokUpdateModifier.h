#pragma once

#include "RE/N/NiPSysMeshUpdateModifier.h"

namespace RE
{
	class NiAVObject;
	class NiPoint3;

	class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSPSysHavokUpdateModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSPSysHavokUpdateModifier;
		inline static constexpr auto VTABLE = VTABLE_BSPSysHavokUpdateModifier;

		// Owned by the modifier; the implementation attaches a Havok collision object to each spawned particle
		class ICollisionObjectHandler
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSPSysHavokUpdateModifier__ICollisionObjectHandler;
			inline static constexpr auto VTABLE = VTABLE_BSPSysHavokUpdateModifier__ICollisionObjectHandler;

			virtual ~ICollisionObjectHandler();  // 00

			// add
			virtual void Unk_01(NiAVObject* a_particle, const NiPoint3* a_position, const NiPoint3* a_velocity) = 0;  // 01 - attaches a collision object to the particle and sets its velocity
			virtual void Unk_02(NiAVObject* a_particle) = 0;                                                          // 02 - detaches the collision object
		};
		static_assert(sizeof(ICollisionObjectHandler) == 0x8);

		~BSPSysHavokUpdateModifier() override;  // 00

		// override (NiPSysMeshUpdateModifier)
		const NiRTTI* GetRTTI() const override;                                                                                                  // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                                                         // 17
		void          LoadBinary(NiStream& a_stream) override;                                                                                   // 18
		void          LinkObject(NiStream& a_stream) override;                                                                                   // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                                                          // 1A
		void          SaveBinary(NiStream& a_stream) override;                                                                                   // 1B
		bool          IsEqual(NiObject* a_object) override;                                                                                      // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;                                                                        // 1D
		void          PostLinkObject(NiStream& a_stream) override;                                                                               // 1E
		bool          Update(float a_time, NiPSysData* a_particleData, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation) override;  // 25
		void          Initialize(NiPSysData* a_particleData, std::uint16_t a_index, NiPoint3* a_position) override;                              // 26

		// members
		ICollisionObjectHandler*  collisionHandler;  // 48
		NiPointer<NiPSysModifier> modifier;          // 50
	};
	static_assert(sizeof(BSPSysHavokUpdateModifier) == 0x58);
}
