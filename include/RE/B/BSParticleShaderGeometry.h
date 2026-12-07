#pragma once

#include "RE/B/BSDynamicTriShape.h"

namespace RE
{
	class BSParticleShaderGeometry : public BSDynamicTriShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleShaderGeometry;
		inline static constexpr auto VTABLE = VTABLE_BSParticleShaderGeometry;

		~BSParticleShaderGeometry() override;  // 00

#ifndef SKYRIM_CROSS_VR
		// override (BSDynamicTriShape)
		void UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2) override;  // 2C
#endif
	};
	STATIC_ASSERT_SIZE(BSParticleShaderGeometry, 0x180, 0x180, 0x1C0, 0x110);
}
