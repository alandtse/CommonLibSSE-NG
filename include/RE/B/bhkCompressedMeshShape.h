#pragma once

#include "RE/B/bhkShapeCollection.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class NiCloningProcess;
	class bhkCompressedMeshShapeData;

	class bhkCompressedMeshShape : public bhkShapeCollection
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkCompressedMeshShape;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkCompressedMeshShape;
		inline static constexpr auto VTABLE = VTABLE_bhkCompressedMeshShape;

		~bhkCompressedMeshShape() override;  // 00

		// override (bhkShapeCollection)
		const NiRTTI* GetRTTI() const override;                                        // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;               // 17
		void          LoadBinary(NiStream& a_stream) override;                         // 18
		void          LinkObject(NiStream& a_stream) override;                         // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                // 1A
		void          SaveBinary(NiStream& a_stream) override;                         // 1B
		bool          IsEqual(NiObject* a_object) override;                            // 1C
		void          FreeCinfo(bool a_free) override;                                 // 2B
		std::uint32_t GetCinfoSize() override;                                         // 2C - { return 48; }
		std::uint32_t SaveCinfo(NiStream& a_stream) override;                          // 2D
		void          Init(void* a_cinfo) override;                                    // 2E
		void*         CreateCinfo(bool& a_created) override;                           // 2F
		void          Unk_32(bhkShape* a_dest, NiCloningProcess& a_cloning) override;  // 32
		bool          Unk_35(NiCloningProcess& a_cloning) override;                    // 35
		MATERIAL_ID   GetSubShapeMaterialID(hkpShapeKey a_key) override;               // 36

		// members
		NiPointer<bhkCompressedMeshShapeData> data;  // 28
	};
	static_assert(sizeof(bhkCompressedMeshShape) == 0x30);
}
