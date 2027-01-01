#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkpCdPointCollector.h"
#include "RE/H/hkpRootCdPoint.h"

namespace RE
{
	class hkpAllCdPointTempCollector : public hkpCdPointCollector
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpAllCdPointTempCollector;
		inline static constexpr auto VTABLE = VTABLE_hkpAllCdPointTempCollector;

		~hkpAllCdPointTempCollector() override;  // 00

		// override (hkpCdPointCollector)
		void AddCdPoint(const hkpCdPoint& a_point) override;  // 01
		void Reset() override;                                // 02

		// members
		hkInplaceArray<hkpRootCdPoint, 8> hits;  // 010
	};
	static_assert(sizeof(hkpAllCdPointTempCollector) == 0x220);
}
