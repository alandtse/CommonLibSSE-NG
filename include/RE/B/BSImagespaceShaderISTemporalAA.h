#pragma once

#include "RE/B/BSImagespaceShader.h"

namespace RE
{
	class BSImagespaceShaderISTemporalAA : public BSImagespaceShader
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSImagespaceShaderISTemporalAA;
		inline static constexpr auto VTABLE = VTABLE_BSImagespaceShaderISTemporalAA;

		~BSImagespaceShaderISTemporalAA() override;  // 00

		// override (BSImagespaceShader)
	};
	static_assert(sizeof(BSImagespaceShaderISTemporalAA) == 0x1A8);
}
