#pragma once

#include "RE/I/IDEvent.h"

namespace RE
{
	class VRWandEvent : public IDEvent
	{
	public:
		std::int32_t  trackedDeviceIndex;  // 28 - same as BSTrackedControllerDevice::trackedDeviceIndex (+0x7C)
		std::uint32_t padVR2C;             // 2C

		[[nodiscard]] VRWandEvent* AsVRWandEvent() noexcept
		{
			if (!REL::Module::IsVR()) {
				return nullptr;
			}
			return &REL::RelocateMember<VRWandEvent>(this, 0, 0x0);
		}

		[[nodiscard]] const VRWandEvent* AsVRWandEvent() const noexcept
		{
			return const_cast<VRWandEvent*>(this)->AsVRWandEvent();
		}
	};
	static_assert(sizeof(VRWandEvent) == 0x30);
}
