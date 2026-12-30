#include "RE/B/BSShaderTextureSet.h"

namespace RE
{
	BSShaderTextureSet* BSShaderTextureSet::Ctor()
	{
		using func_t = decltype(&BSShaderTextureSet::Ctor);
		static REL::Relocation<func_t> func{ REL::ID(99886) };
		return func(this);
	}

	BSShaderTextureSet* BSShaderTextureSet::Create()
	{
		if SKYRIM_REL_CONSTEXPR (REL::Module::IsAE()) {
			using func_t = decltype(&BSShaderTextureSet::Create);
			static REL::Relocation<func_t> func{ REL::ID(107172) };
			return func();
		} else {
			auto textureset = malloc<BSShaderTextureSet>();
			if (textureset) {
				std::memset((void*)textureset, 0, sizeof(BSShaderTextureSet));
				textureset->Ctor();
			}
			return textureset;
		}
	}
}
