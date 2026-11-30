#pragma once

#include "RE/I/IMessageBoxCallback.h"

namespace RE
{
	// IMessageBoxCallback for the save-load dialog:
	//   "This save relies on content that is no longer present. Some objects may no longer be
	//    available. Continue Loading?"  (missing masters/plugins).
	// Present in all runtimes (SE/AE/VR). In SE/VR it lives in an anonymous namespace, in AE it is
	// global (hence the generated RTTI___/VTABLE___ names). operator()(a_button) receives the selected button
	// index: 1 ("Continue Loading") builds a LoadRequest and submits it to BGSSaveLoadManager; any
	// other value cancels the load.
	// Sibling: LoadGameUnrecognizedContentCallBack (AE-only, the Creations "unrecognized content" dialog).
	class LoadGameMissingContentCallBack : public IMessageBoxCallback
	{
	public:
		inline static constexpr auto             RTTI = RTTI___LoadGameMissingContentCallBack;
		inline static constexpr auto             VTABLE = VTABLE___LoadGameMissingContentCallBack;
		inline static constexpr std::string_view CLASS_NAME = "LoadGameMissingContentCallBack";

		~LoadGameMissingContentCallBack() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_button) override;  // 01

		// members
		void*         unk10;  // 10 - owned polymorphic object, deleted through vtable slot 0
		std::uint32_t unk18;  // 18
		std::uint32_t pad1C;  // 1C
	};
	static_assert(sizeof(LoadGameMissingContentCallBack) == 0x20);
}
