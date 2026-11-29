#pragma once

#include "RE/I/IMessageBoxCallback.h"
#include "RE/N/NiPoint3.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class MapMenu;

	class PlacePlayerMarkerCallbackFunctor : public IMessageBoxCallback
	{
	public:
		inline constexpr static auto RTTI = RTTI___PlacePlayerMarkerCallbackFunctor;
		inline constexpr static auto VTABLE = VTABLE___PlacePlayerMarkerCallbackFunctor;

		~PlacePlayerMarkerCallbackFunctor() override;  // 00

		// override (IMessageBoxCallback)
		virtual void Run(std::uint8_t a_button) override;

		VR_ONLY_POINTER_ACCESSOR(NiPoint3, GetVRUnk20, 0x20);

		// members
		MapMenu* mapMenu;     // 10
		float    cursorPosX;  // 18
		float    cursorPosY;  // 1C
#if defined(EXCLUSIVE_SKYRIM_VR)
		NiPoint3      unk20;  // 20
		std::uint32_t pad2C;  // 2C
#endif
	};
	STATIC_ASSERT_SIZE(PlacePlayerMarkerCallbackFunctor, 0x20, 0x20, 0x30, 0x20, 0x20);
}
