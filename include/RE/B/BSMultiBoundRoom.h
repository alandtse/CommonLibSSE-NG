#pragma once

#include "RE/B/BSMultiBoundNode.h"
#include "RE/N/NiTPointerList.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSLight;
	class BSOcclusionShape;
	class BSPortal;

	class BSMultiBoundRoom : public BSMultiBoundNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSMultiBoundRoom;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSMultiBoundRoom;
		inline static constexpr auto VTABLE = VTABLE_BSMultiBoundRoom;

		~BSMultiBoundRoom() override;  // 00

		// override (BSMultiBoundNode)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void          LoadBinary(NiStream& a_stream) override;            // 18
		void          LinkObject(NiStream& a_stream) override;            // 19
		bool          RegisterStreamables(NiStream& a_stream) override;   // 1A
		void          SaveBinary(NiStream& a_stream) override;            // 1B
		bool          IsEqual(NiObject* a_object) override;               // 1C
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		// The following are virtual functions past the point where VR compatibility breaks.
		void              UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2) override;          // 2C
		void              UpdateWorldBound() override;                                                      // 2F
		void              OnVisible(NiCullingProcess& a_process, std::int32_t a_alphaGroupIndex) override;  // 34
		BSMultiBoundRoom* GetMultiBoundRoom() override;                                                     // 3E - { return this; }
		bool              QPointWithin(const NiPoint3& a_point) override;                                   // 3F
		bool              CheckBound1(const BSMultiBound& a_targetBound) override;                          // 40
		bool              CheckBound2(const NiBound& a_targetBound) override;                               // 41
#endif

		struct MULTI_BOUND_ROOM_RUNTIME_DATA
		{
#define MULTI_BOUND_ROOM_RUNTIME_DATA_CONTENT                              \
	NiTPointerList<BSPortal*>               portalList;           /* 00 */ \
	NiTPointerList<BSOcclusionShape*>       occluderList;         /* 18 */ \
	NiTPointerList<NiPointer<BSMultiBound>> joinedMultiBoundList; /* 30 */ \
	BSTArray<BSLight*>                      lights;               /* 48 */

			MULTI_BOUND_ROOM_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MULTI_BOUND_ROOM_RUNTIME_DATA) == 0x60);

		RUNTIME_DATA_ACCESSOR_EX(MULTI_BOUND_ROOM_RUNTIME_DATA, GetMultiBoundRoomRuntimeData, 0x138, 0x160);

		// members
#ifndef SKYRIM_CROSS_VR
		MULTI_BOUND_ROOM_RUNTIME_DATA_CONTENT;  // 138, 160
#endif
	};
	STATIC_ASSERT_SIZE(BSMultiBoundRoom, 0x198, 0x198, 0x1C0, 0x110, 0x198);
}
#undef MULTI_BOUND_ROOM_RUNTIME_DATA_CONTENT
