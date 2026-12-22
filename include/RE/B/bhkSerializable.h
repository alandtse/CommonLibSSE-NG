#pragma once

#include "RE/B/bhkRefObject.h"

namespace RE
{
	class ahkpWorld;
	class hkpWorld;
	class bhkWorld;

	class bhkSerializable : public bhkRefObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkSerializable;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkSerializable;
		inline static constexpr auto VTABLE = VTABLE_bhkSerializable;

		~bhkSerializable() override;  // 00

		// override (bhkRefObject)
		const NiRTTI* GetRTTI() const override;                                    // 02
		void          LoadBinary(NiStream& a_stream) override;                     // 18
		void          LinkObject(NiStream& a_stream) override;                     // 19
		bool          RegisterStreamables(NiStream& a_stream) override;            // 1A - { return NiObject::RegisterStreamables(a_stream); }
		void          SaveBinary(NiStream& a_stream) override;                     // 1B
		void          SetReferencedObject(hkReferencedObject* a_object) override;  // 25

		// add
		virtual hkpWorld*     GetWorld1();                       // 27 - { return 0; }
		virtual ahkpWorld*    GetWorld2();                       // 28 - { return 0; }
		virtual void          MoveToWorld(bhkWorld* a_world);    // 29
		virtual void          RemoveFromCurrentWorld();          // 2A
		virtual void          FreeCinfo(bool a_free);            // 2B
		virtual std::uint32_t GetCinfoSize();                    // 2C - { return 1; }
		virtual std::uint32_t SaveCinfo(NiStream& a_stream);     // 2D
		virtual void          Init(void* a_cinfo) = 0;           // 2E
		virtual void*         CreateCinfo(bool& a_created) = 0;  // 2F
		virtual void          Unk_30(void);                      // 30
		virtual void          Unk_31(void);                      // 31

		// members - cinfo's identity confirmed by cross-referencing
		// https://github.com/adamhynek/activeragdoll (GPL-3.0), which independently
		// redeclares a cinfo-typed pointer at this same offset per subclass
		void* cinfo;  // 18 - concrete type is per-subclass (e.g. bhkConstraint's hkConstraintCinfo*, bhkRigidBody's bhkRigidBodyCinfo*)
	};
	static_assert(sizeof(bhkSerializable) == 0x20);
}
