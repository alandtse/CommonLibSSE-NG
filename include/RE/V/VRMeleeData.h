#pragma once

#include "RE/B/BSTArray.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class Actor;
	class bhkWorld;
	class NiAVObject;
	class NiNode;

	// VR-only per-hand melee state. Layout from activeragdoll; the ring buffer fields
	// (0x2C, 0x70, stride 0xC) are confirmed against the VR 1.4.15 angular velocity code.
	struct VRMeleeData
	{
	public:
		enum class SwingDirection : std::uint32_t
		{
			kNone = 0,
			kDown = 1,
			kLeft = 3,
			kRight = 4,
			kForward = 5,
			kUp = 6
		};

		// members
		std::uint64_t      unk00;                         // 00
		std::uint64_t      unk08;                         // 08
		bhkWorld*          world;                         // 10
		NiNode*            collisionNode;                 // 18
		NiAVObject*        offsetNode;                    // 20
		std::uint32_t      unk28;                         // 28
		std::uint32_t      currentArrayOffset;            // 2C - index of the current frame in the wand arrays
		NiPoint3           position;                      // 30
		BSTArray<float>    wandPositionDiffLengths;       // 40
		BSTArray<NiPoint3> wandPositionDiffs;             // 58
		BSTArray<NiPoint3> wandPositionsRoomspace;        // 70
		BSTArray<Actor*>   sweepActors;                   // 88
		float              unkA0;                         // A0
		float              linearVelocityThreshold;       // A4
		float              impactConfirmRumbleIntensity;  // A8
		float              impactConfirmRumbleDuration;   // AC
		float              impactRumbleIntensity;         // B0
		float              impactRumbleDuration;          // B4
		float              meleeForceMultLinear;          // B8
		bool               enableCollision;               // BC
		bool               applyImpulseOnHit;             // BD
		SwingDirection     swingDirection;                // C0
		float              cooldown;                      // C4
		float              duration;                      // C8
	};
	static_assert(offsetof(VRMeleeData, currentArrayOffset) == 0x2C);
	static_assert(offsetof(VRMeleeData, wandPositionsRoomspace) == 0x70);
	static_assert(offsetof(VRMeleeData, swingDirection) == 0xC0);
	static_assert(sizeof(VRMeleeData) == 0xD0);
}
