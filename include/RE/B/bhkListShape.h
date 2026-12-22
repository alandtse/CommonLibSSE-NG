#pragma once

#include "RE/B/bhkShapeCollection.h"

namespace RE
{
	class NiCloningProcess;
	class bhkListShape : public bhkShapeCollection
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkListShape;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkListShape;
		inline static constexpr auto VTABLE = VTABLE_bhkListShape;

		~bhkListShape() override;  // 00

		// override (bhkShapeCollection)
		const NiRTTI* GetRTTI() const override;                                        // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;               // 17
		void          LoadBinary(NiStream& a_stream) override;                         // 18
		void          LinkObject(NiStream& a_stream) override;                         // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                // 1A
		void          SaveBinary(NiStream& a_stream) override;                         // 1B
		void          AdjustRefCount(bool a_increment) override;                       // 26
		void          FreeCinfo(bool a_free) override;                                 // 2B
		std::uint32_t GetCinfoSize() override;                                         // 2C - { return 40; }
		std::uint32_t SaveCinfo(NiStream& a_stream) override;                          // 2D
		void          Init(void* a_cinfo) override;                                    // 2E
		void*         CreateCinfo(bool& a_created) override;                           // 2F
		void          Unk_32(bhkShape* a_dest, NiCloningProcess& a_cloning) override;  // 32
		bool          Unk_35(NiCloningProcess& a_cloning) override;                    // 35
		MATERIAL_ID   GetSubShapeMaterialID(hkpShapeKey a_key) override;               // 36

		// members
		std::uint64_t unk28;  // 28
	};
	static_assert(sizeof(bhkListShape) == 0x30);
}
