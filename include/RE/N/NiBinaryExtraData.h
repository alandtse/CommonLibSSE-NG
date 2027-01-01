#pragma once

#include "RE/N/NiExtraData.h"

namespace RE
{
	class NiBinaryExtraData : public NiExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiBinaryExtraData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiBinaryExtraData;
		inline static constexpr auto VTABLE = VTABLE_NiBinaryExtraData;

		~NiBinaryExtraData() override;  // 00

		// override (NiExtraData)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void          LoadBinary(NiStream& a_stream) override;            // 18
		void          LinkObject(NiStream& a_stream) override;            // 19 - { NiExtraData::LinkObject(a_stream); }
		bool          RegisterStreamables(NiStream& a_stream) override;   // 1A - { return NiExtraData::RegisterStreamables(a_stream); }
		void          SaveBinary(NiStream& a_stream) override;            // 1B
		bool          IsEqual(NiObject* a_object) override;               // 1C

		static NiBinaryExtraData* Create(std::string_view a_name, const std::uint8_t* a_data, std::uint32_t a_size);

		std::uint8_t* data;   // 18
		std::uint32_t size;   // 20
		std::uint32_t pad24;  // 24
	};
	static_assert(sizeof(NiBinaryExtraData) == 0x28);
}
