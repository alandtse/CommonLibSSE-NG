#include "RE/N/NiGeometry.h"

using namespace REL;

namespace RE
{
#ifdef SKYRIM_CROSS_VR
	void NiGeometry::AttachProperty(NiAlphaProperty* a_property)
	{
		RelocateVirtual<decltype(&NiGeometry::AttachProperty)>(0x27, 0x28, this, a_property);
	}

	void NiGeometry::SetSelectiveUpdateFlags(bool& a_selectiveUpdate, bool a_selectiveUpdateTransforms, bool& a_rigid)
	{
		RelocateVirtual<decltype(&NiGeometry::SetSelectiveUpdateFlags)>(0x2B, 0x2C, this, a_selectiveUpdate, a_selectiveUpdateTransforms, a_rigid);
	}

	void NiGeometry::UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2)
	{
		RelocateVirtual<decltype(&NiGeometry::UpdateDownwardPass)>(0x2C, 0x2D, this, a_data, a_arg2);
	}

	void NiGeometry::UpdateSelectedDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2)
	{
		RelocateVirtual<decltype(&NiGeometry::UpdateSelectedDownwardPass)>(0x2D, 0x2E, this, a_data, a_arg2);
	}

	void NiGeometry::UpdateRigidDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2)
	{
		RelocateVirtual<decltype(&NiGeometry::UpdateRigidDownwardPass)>(0x2E, 0x2F, this, a_data, a_arg2);
	}

	void NiGeometry::UpdateWorldBound()
	{
		RelocateVirtual<decltype(&NiGeometry::UpdateWorldBound)>(0x2F, 0x30, this);
	}

	void NiGeometry::Unk_35()
	{
		RelocateVirtual<decltype(&NiGeometry::Unk_35)>(0x35, 0x36, this);
	}

	void NiGeometry::Unk_36()
	{
		RelocateVirtual<decltype(&NiGeometry::Unk_36)>(0x36, 0x37, this);
	}

	void NiGeometry::Unk_37()
	{
		RelocateVirtual<decltype(&NiGeometry::Unk_37)>(0x37, 0x38, this);
	}

	void* NiGeometry::Unk_38()
	{
		return RelocateVirtual<decltype(&NiGeometry::Unk_38)>(0x38, 0x39, this);
	}

	void NiGeometry::SetGeometryData(NiGeometryData* unk1)
	{
		RelocateVirtual<decltype(&NiGeometry::SetGeometryData)>(0x39, 0x3A, this, unk1);
	}

	void* NiGeometry::Unk_3A()
	{
		return RelocateVirtual<decltype(&NiGeometry::Unk_3A)>(0x3A, 0x3B, this);
	}
#endif
}
