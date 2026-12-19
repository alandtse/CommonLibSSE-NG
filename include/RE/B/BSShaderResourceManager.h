#pragma once

#include "RE/N/NiSourceTexture.h"

namespace RE
{
	/**
	 * @brief Engine-side owner of renderer textures; the virtual calls below are the NiSourceTexture load path.
	 * Only the first 30 virtual slots are declared and the object layout is unknown, so do not construct or derive from it.
	 */
	class BSShaderResourceManager
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSShaderResourceManager;
		inline static constexpr auto VTABLE = VTABLE_BSShaderResourceManager;

		virtual void Unk_00();                                                                                                 // 00
		virtual void Unk_01();                                                                                                 // 01
		virtual void Unk_02();                                                                                                 // 02
		virtual void Unk_03();                                                                                                 // 03
		virtual void Unk_04();                                                                                                 // 04
		virtual void Unk_05();                                                                                                 // 05
		virtual void Unk_06();                                                                                                 // 06
		virtual void Unk_07();                                                                                                 // 07
		virtual void Unk_08();                                                                                                 // 08
		virtual void Unk_09();                                                                                                 // 09
		virtual void Unk_0A();                                                                                                 // 0A
		virtual void Unk_0B();                                                                                                 // 0B
		virtual void Unk_0C();                                                                                                 // 0C
		virtual void Unk_0D();                                                                                                 // 0D
		virtual void Unk_0E();                                                                                                 // 0E
		virtual void Unk_0F();                                                                                                 // 0F
		virtual void Unk_10();                                                                                                 // 10
		virtual void Unk_11();                                                                                                 // 11
		virtual void Unk_12();                                                                                                 // 12
		virtual void Unk_13();                                                                                                 // 13
		virtual void Unk_14();                                                                                                 // 14
		virtual void Unk_15();                                                                                                 // 15
		virtual void Unk_16();                                                                                                 // 16
		virtual void Unk_17();                                                                                                 // 17
		virtual void Unk_18();                                                                                                 // 18
		virtual void Unk_19();                                                                                                 // 19
		virtual void CreateSourceTextureRendererData(NiSourceTexture* a_texture);                                              // 1A
		virtual void Unk_1B();                                                                                                 // 1B
		virtual void ReleaseTexture(BSGraphics::Texture* a_texture);                                                           // 1C
		virtual void GetSourceTextureDimensions(NiSourceTexture* a_texture, std::uint32_t* a_width, std::uint32_t* a_height);  // 1D
	};
}
