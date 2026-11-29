#include "RE/U/UI3DSceneManager.h"

namespace RE
{
	UI3DSceneManager* UI3DSceneManager::GetSingleton()
	{
		static REL::Relocation<UI3DSceneManager**> singleton{ RELOCATION_ID(517052, 403560) };
		return *singleton;
	}

	void UI3DSceneManager::AttachChild(NiAVObject* a_obj)
	{
		AttachChild(a_obj, GetSchemeData().currentlightScheme);
	}

	void UI3DSceneManager::AttachChild(NiAVObject* a_obj, INTERFACE_LIGHT_SCHEME a_scheme, bool a_vrSecondaryList)
	{
		// only the VR function reads the fourth argument
		using func_t = void (*)(UI3DSceneManager*, NiAVObject*, INTERFACE_LIGHT_SCHEME, bool);
		static REL::Relocation<func_t> func{ RELOCATION_ID(51859, 52731) };
		return func(this, a_obj, a_scheme, a_vrSecondaryList);
	}

	void UI3DSceneManager::DetachChild(NiAVObject* a_obj, bool a_vrSecondaryList)
	{
		// SE/AE game callers pass false; on VR the flag selects the node list
		using func_t = void (*)(UI3DSceneManager*, NiAVObject*, bool);
		static REL::Relocation<func_t> func{ RELOCATION_ID(51861, 52733) };
		return func(this, a_obj, REL::Module::IsVR() && a_vrSecondaryList);
	}

	void UI3DSceneManager::SetCameraFOV(float a_fov)
	{
		using func_t = decltype(&UI3DSceneManager::SetCameraFOV);
		static REL::Relocation<func_t> func{ RELOCATION_ID(51870, 52742) };
		return func(this, a_fov);
	}

	void UI3DSceneManager::SetCameraRotate(const NiMatrix3& a_rotate)
	{
		using func_t = decltype(&UI3DSceneManager::SetCameraRotate);
		static REL::Relocation<func_t> func{ RELOCATION_ID(51869, 52741) };
		return func(this, a_rotate);
	}

	void UI3DSceneManager::SetCameraPosition(const NiPoint3& a_pos)
	{
		using func_t = decltype(&UI3DSceneManager::SetCameraRotate);
		static REL::Relocation<func_t> func{ RELOCATION_ID(51867, 52739) };
		return func(this, a_pos);
	}
}
