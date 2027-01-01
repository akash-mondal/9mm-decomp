// What the particle headers of the engine (glitch/ps/PSConstants.h) put into every file that includes them.
// Written out here because the other headers of the engine do not go together with those of this library.
#pragma once

namespace glitch { namespace core {

template<typename T> struct vector3d
{
	vector3d(T x, T y, T z) : X(x), Y(y), Z(z) {}

	T X, Y, Z;
};
typedef vector3d<float> vector3df;

}}

namespace glitch { namespace ps {

static const core::vector3df vHalf(0.5f, 0.5f, 0.5f);

struct PSManager
{
	~PSManager() {}
	static PSManager& getInstance()
	{
		static PSManager s_Instance;
		return s_Instance;
	}
};

}}
