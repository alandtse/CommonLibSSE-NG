#include "catch2/catch_all.hpp"

#include "RE/N/NiMath.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"

#include <cmath>
#include <numbers>

namespace
{
	/** @brief Difference between two angles, wrapped to [-pi, pi]. */
	float Apart(float a_left, float a_right)
	{
		return std::remainder(a_left - a_right, 2.0F * std::numbers::pi_v<float>);
	}
}

TEST_CASE("NiMath/NiFastATan2 agrees with atan2 all the way round", "[NiMath]")
{
	for (int degrees = -179; degrees <= 180; ++degrees) {
		const float angle = static_cast<float>(degrees) * std::numbers::pi_v<float> / 180.0F;
		const float y = std::sin(angle);
		const float x = std::cos(angle);
		CAPTURE(degrees);
		CHECK(std::abs(Apart(RE::NiFastATan2(y, x), std::atan2(y, x))) < 0.001F);
	}
	CHECK(RE::NiFastATan2(0.0F, 0.0F) == 0.0F);
}

TEST_CASE("NiMatrix3/ToEulerAnglesXYZ gives back the angles it was made from", "[NiMath]")
{
	for (int degrees = -170; degrees <= 170; degrees += 10) {
		const float   heading = static_cast<float>(degrees) * std::numbers::pi_v<float> / 180.0F;
		RE::NiMatrix3 matrix;
		matrix.SetEulerAnglesXYZ(0.25F, 0.0F, heading);
		RE::NiPoint3 angles;
		REQUIRE(matrix.ToEulerAnglesXYZ(angles));
		CAPTURE(degrees);
		CHECK(std::abs(Apart(angles.z, heading)) < 0.001F);
		CHECK(std::abs(Apart(angles.x, 0.25F)) < 0.001F);
	}
}
