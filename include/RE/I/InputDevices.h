#pragma once

#include "SKSE/Version.h"

namespace RE
{
	struct INPUT_DEVICES
	{
		enum INPUT_DEVICE
		{
			kNone = static_cast<std::underlying_type_t<INPUT_DEVICE>>(-1),
			kKeyboard = 0,
			kMouse = 1,
			kGamepad = 2,
			kFlatVirtualKeyboard = 3,  // SE, and AE before 1.7.99
			kFlatTotal = 4,            // SE, and AE before 1.7.99
			kAE1799VirtualKeyboard = 5,
			kAE1799Total = 6,
#ifdef ENABLE_SKYRIM_VR
			kVivePrimary = 3,
			kViveSecondary = 4,
			kOculusPrimary = 5,
			kOculusSecondary = 6,
			kWMRPrimary = 7,
			kWMRSecondary = 8,
			kVRVirtualKeyboard = 9,
			kVRTotal = 10,
			kTotal = 10,
#else
			kTotal = 4,
#endif
		};
		static_assert(sizeof(INPUT_DEVICE) == 0x4);

	public:
		// Number of devices the running game creates.
		[[nodiscard]] static SKYRIM_REL std::uint32_t Total()
		{
			if SKYRIM_REL_VR_CONSTEXPR (REL::Module::IsVR()) {
				return INPUT_DEVICES::kTotal;
			} else {
				return REL::Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99) ? INPUT_DEVICES::kAE1799Total : INPUT_DEVICES::kFlatTotal;
			}
		}

		[[nodiscard]] static SKYRIM_REL INPUT_DEVICE VirtualKeyboard()
		{
			if SKYRIM_REL_VR_CONSTEXPR (REL::Module::IsVR()) {
				return static_cast<INPUT_DEVICE>(INPUT_DEVICES::kTotal - 1);
			} else {
				return REL::Module::IsAtLeast(SKSE::RUNTIME_SSE_1_7_99) ? INPUT_DEVICES::kAE1799VirtualKeyboard : INPUT_DEVICES::kFlatVirtualKeyboard;
			}
		}
	};
	using INPUT_DEVICE = INPUT_DEVICES::INPUT_DEVICE;
}
