#include "catch2/catch_all.hpp"

#include "RE/Skyrim.h"

namespace
{
	std::size_t g_calledSlot = 0;

	// Returned by every fake slot, so a caller of a class-returning virtual reads valid memory
	alignas(16) std::uintptr_t g_result[8]{};

	template <std::size_t N>
	std::uintptr_t RecordSlot()
	{
		g_calledSlot = N;
		return reinterpret_cast<std::uintptr_t>(g_result);
	}

	template <std::size_t... I>
	auto MakeVTable(std::index_sequence<I...>)
	{
		return std::array<std::uintptr_t (*)(), sizeof...(I)>{ &RecordSlot<I>... };
	}

	// An object whose only content is a vtable that records which slot was called
	template <class T>
	T* Fake()
	{
		static const auto  vtable = MakeVTable(std::make_index_sequence<0x60>{});
		static const void* vptr = vtable.data();
		return reinterpret_cast<T*>(&vptr);
	}

	template <class T>
	const T& FakeArg()
	{
		alignas(16) static const std::byte storage[0x100]{};
		return reinterpret_cast<const T&>(storage);
	}
}

#define CHECK_SLOT(a_call, a_slot) \
	(void)a_call;                  \
	CHECK(g_calledSlot == a_slot)

TEST_CASE("TESBoundObject virtual calls use the engine's vtable slots", "[vtable]")
{
	auto* object = Fake<RE::TESBoundObject>();

	CHECK_SLOT(object->SetObjectVoiceType(nullptr), 0x48);
	CHECK_SLOT(object->GetObjectVoiceType(), 0x49);
	CHECK_SLOT(object->Clone3D(nullptr), 0x4A);
	CHECK_SLOT(object->ReplaceModel(""), 0x4B);
	CHECK_SLOT(object->OnFinishScale(), 0x52);
}

TEST_CASE("Overloaded virtuals use the engine's vtable slots", "[vtable]")
{
	auto* keyframe = Fake<RE::BSFaceGenKeyframe>();
	CHECK_SLOT(keyframe->Interpolate(nullptr, nullptr, 0.0f), 0x02);
	CHECK_SLOT(keyframe->Interpolate(nullptr, 0.0f, false, false), 0x03);

	auto* shape = Fake<RE::BSMultiBoundShape>();
	CHECK_SLOT(shape->CheckBound(FakeArg<RE::BSMultiBound>()), 0x27);
	CHECK_SLOT(shape->CheckBound(FakeArg<RE::NiBound>()), 0x28);

	auto* motion = Fake<RE::hkpMotion>();
	CHECK_SLOT(motion->ApplyForce(0.0f, FakeArg<RE::hkVector4>()), 0x16);
	CHECK_SLOT(motion->ApplyForce(0.0f, FakeArg<RE::hkVector4>(), FakeArg<RE::hkVector4>()), 0x17);

	auto* movie = Fake<RE::GFxMovieView>();
	CHECK_SLOT(movie->TranslateToScreen(FakeArg<RE::GRectF>(), nullptr), 0x3F);
	CHECK_SLOT(movie->TranslateToScreen(FakeArg<RE::GPointF>(), nullptr), 0x40);

	auto* heap = Fake<RE::GMemoryHeap>();
	CHECK_SLOT(heap->Alloc(1, 8), 0x09);
	CHECK_SLOT(heap->Alloc(1), 0x0A);
	CHECK_SLOT(heap->AllocAutoHeap(nullptr, 1, 8), 0x0D);
	CHECK_SLOT(heap->AllocAutoHeap(nullptr, 1), 0x0E);
}
