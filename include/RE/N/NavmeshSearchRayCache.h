#pragma once

#include "RE/B/BSTArray.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class BSNavmesh;

	// members are not modelled: do not use sizeof or derive from this
	class NavmeshSearchRayCache
	{
	public:
		bool Init(const BSScrapArray<BSTSmartPointer<BSNavmesh>>& a_navmeshes)
		{
			using func_t = bool(NavmeshSearchRayCache*, const BSScrapArray<BSTSmartPointer<BSNavmesh>>&);
			static REL::Relocation<func_t> func{ RELOCATION_ID(89188, 91659) };
			return func(this, a_navmeshes);
		}

		bool FindFirstReachedTriangle(BSTSmartPointer<BSNavmesh>& a_outNavmesh, std::uint16_t& a_outTriangle)
		{
			using func_t = bool(NavmeshSearchRayCache*, BSTSmartPointer<BSNavmesh>&, std::uint16_t&);
			static REL::Relocation<func_t> func{ RELOCATION_ID(89190, 91661) };
			return func(this, a_outNavmesh, a_outTriangle);
		}

		bool GetTriangleForSlot(std::uint32_t a_slot, BSTSmartPointer<BSNavmesh>& a_outNavmesh, std::uint16_t& a_outTriangle)
		{
			using func_t = bool(NavmeshSearchRayCache*, std::uint32_t, BSTSmartPointer<BSNavmesh>&, std::uint16_t&);
			static REL::Relocation<func_t> func{ RELOCATION_ID(89189, 91660) };
			return func(this, a_slot, a_outNavmesh, a_outTriangle);
		}
	};
}
