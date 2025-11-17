#ifndef MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA
#define MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA
// SOLUTION_TAGS: gl-(ex-[^12]|cw-2)

#include <cmath>
#include <cassert>
#include <cstdlib>

#include "vec3.hpp"
#include "vec4.hpp"
#include <numbers>

/** Mat44f: 4x4 matrix with floats
 *
 * See vec2f.hpp for discussion. Similar to the implementation, the Mat44f is
 * intentionally kept simple and somewhat bare bones.
 *
 * The matrix is stored in row-major order (careful when passing it to OpenGL).
 *
 * The overloaded operator () allows access to individual elements. Example:
 *    Mat44f m = ...;
 *    float m12 = m(1,2);
 *    m(0,3) = 3.f;
 *
 * The matrix is arranged as:
 *
 *   ⎛ 0,0  0,1  0,2  0,3 ⎞
 *   ⎜ 1,0  1,1  1,2  1,3 ⎟
 *   ⎜ 2,0  2,1  2,2  2,3 ⎟
 *   ⎝ 3,0  3,1  3,2  3,3 ⎠
 */
struct Mat44f
{
	float v[16];

	constexpr
	float& operator() (std::size_t aI, std::size_t aJ) noexcept
	{
		assert( aI < 4 && aJ < 4 );
		return v[aI*4 + aJ];
	}
	constexpr
	float const& operator() (std::size_t aI, std::size_t aJ) const noexcept
	{
		assert( aI < 4 && aJ < 4 );
		return v[aI*4 + aJ];
	}
};

// Identity matrix
constexpr Mat44f kIdentity44f = { {
	1.f, 0.f, 0.f, 0.f,
	0.f, 1.f, 0.f, 0.f,
	0.f, 0.f, 1.f, 0.f,
	0.f, 0.f, 0.f, 1.f
} };

// Common operators for Mat44f.
// Note that you will need to implement these yourself.

constexpr
Mat44f operator*( Mat44f const& aLeft, Mat44f const& aRight ) noexcept
{
	// Matrix multiplication
	Mat44f ret;

	for (std::size_t i = 0; i < 4; ++i)
	{
		for (std::size_t j = 0; j < 4; ++j)
		{
			ret(i, j) = 0.f;
			for (std::size_t k = 0; k < 4; ++k)
				ret(i, j) += aLeft(i, k) * aRight(k, j);
		}
	}

	return ret;
}

constexpr
Vec4f operator*( Mat44f const& aLeft, Vec4f const& aRight ) noexcept
{
	// Matrix-vector multiplication
	Vec4f ret;

	for (std::size_t i = 0; i < 4; ++i)
	{
		ret[i] = 0.f;
		for (std::size_t j = 0; j < 4; ++j)
			ret[i] += aLeft(i, j) * aRight[j];
	}

	return ret;
}

// Functions:

Mat44f invert( Mat44f const& aM ) noexcept;

inline
Mat44f transpose( Mat44f const& aM ) noexcept
{
	Mat44f ret;
	for( std::size_t i = 0; i < 4; ++i )
	{
		for( std::size_t j = 0; j < 4; ++j )
			ret(j,i) = aM(i,j);
	}
	return ret;
}

inline
Mat44f make_rotation_x( float aAngle ) noexcept
{
	// Creates the rotation matrax around the x-axis or angle aAngle.
	// The angle is in degrees.
	float const c = std::cos(aAngle);
	float const s = std::sin(aAngle);

	return Mat44f{ {
		1.f, 0.f, 0.f, 0.f,
		0.f, c, -s, 0.f,
		0.f, s, c, 0.f,
		0.f, 0.f, 0.f, 1.f
	} };
}


inline
Mat44f make_rotation_y( float aAngle ) noexcept
{
	// Creates the rotation matrax around the y-axis or angle aAngle.
	// The angle is in degrees.

	float const c = std::cos(aAngle);
	float const s = std::sin(aAngle);

	return Mat44f{ {
		c, 0.f, s, 0.f,
		0.f, 1.f, 0.f, 0.f,
		-s, 0.f, c, 0.f,
		0.f, 0.f, 0.f, 1.f
	} };
}

inline
Mat44f make_rotation_z( float aAngle ) noexcept
{
	// Creates the rotation matrax around the z-axis or angle aAngle.
	// The angle is in degrees.

	float const c = std::cos(aAngle);
	float const s = std::sin(aAngle);

	return Mat44f{ {
		c, -s, 0.f, 0.f,
		s, c, 0.f, 0.f,
		0.f, 0.f, 1.f, 0.f,
		0.f, 0.f, 0.f, 1.f
	} };
}

inline
Mat44f make_translation( Vec3f aTranslation ) noexcept
{
	// Creates the translation matrix for the given translation vector.

	return Mat44f{ {
		1.f, 0.f, 0.f, aTranslation.x,
		0.f, 1.f, 0.f, aTranslation.y,
		0.f, 0.f, 1.f, aTranslation.z,
		0.f, 0.f, 0.f, 1.f
	} };
}
inline
Mat44f make_scaling( float aSX, float aSY, float aSZ ) noexcept
{
	// Creates the scaling matrix for the given scaling factors.

	return Mat44f{ {
		aSX, 0.f, 0.f, 0.f,
		0.f, aSY, 0.f, 0.f,
		0.f, 0.f, aSZ, 0.f,
		0.f, 0.f, 0.f, 1.f
	} };
}

inline
Mat44f make_perspective_projection( float aFovInRadians, float aAspect, float aNear, float aFar ) noexcept
{
	// Creates the prejection matrix
	float s = 1 / tan(aFovInRadians / 2);
	float sx = s / aAspect;
	float sy = s;
	float a = -(aFar + aNear) / (aFar - aNear);
	float b = (-2 * aFar * aNear) / (aFar - aNear);

	//return kIdentity44f;

	return Mat44f{ {
		sx, 0.f, 0.f, 0.f,
		0.f, sy, 0.f, 0.f,
		0.f, 0.f, a, b,
		0.f, 0.f, -1.f, 0.f
	} };
}

float DegreesToRadians(float degrees);

#endif // MAT44_HPP_E7187A26_469E_48AD_A3D2_63150F05A4CA
