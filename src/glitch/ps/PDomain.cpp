// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Parts of space in which particles are born.
#include "glitch/ps/PDBox.h"
#include "glitch/ps/PDCylinder.h"
#include "glitch/ps/PDSphere.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/ps/PSRandom.h"
#include "glitch/core/math.h"
#include "glitch/core/CMatrix4.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace glitch { namespace ps {

namespace {

const float Pi = static_cast<float>(M_PI);

}

void PDCylinder::transform(const core::matrix4 &matrix)
{
	m_unk_4 = core::vector3df(0.0f, m_unk_50 * -0.5f, 0.0f);
	m_unk_10 = core::vector3df(0.0f, m_unk_50, 0.0f);

	core::vector3df normal = m_unk_10;
	const float lengthSquared = normal.getLengthSQ();
	m_unk_48 = lengthSquared == 0.0f ? 0.0f : 1.0f / lengthSquared;

	// two unit vectors that stand at right angles to each other and to the axis
	normal *= sqrtf(m_unk_48);
	core::vector3df basis(1.0f, 0.0f, 0.0f);
	if (__builtin_fabsf(basis.dotProduct(normal)) > 0.999f)
		basis = core::vector3df(0.0f, 1.0f, 0.0f);
	core::vector3df nc = normal;
	m_unk_1C = basis - normal * basis.dotProduct(nc);
	m_unk_1C.normalize();
	m_unk_28 = m_unk_1C.crossProduct(normal);

	matrix.rotateVect(m_unk_4);
	matrix.rotateVect(m_unk_10);
	matrix.rotateVect(m_unk_1C);
	matrix.rotateVect(m_unk_28);
}

void PDBox::transform(const core::matrix4 &matrix)
{
	m_unk_4 = core::vector3df(m_unk_2C * -0.5f, m_unk_30 * -0.5f, m_unk_34 * -0.5f);
	m_unk_10 = core::vector3df(m_unk_2C * 0.5f, m_unk_30 * 0.5f, m_unk_34 * 0.5f);
	m_unk_38 = core::vector3df(m_unk_2C, 0.0f, 0.0f);
	m_unk_44 = core::vector3df(0.0f, m_unk_30, 0.0f);
	m_unk_50 = core::vector3df(0.0f, 0.0f, m_unk_34);

	matrix.transformVect(m_unk_4);
	matrix.transformVect(m_unk_10);
	matrix.rotateVect(m_unk_38);
	matrix.rotateVect(m_unk_44);
	matrix.rotateVect(m_unk_50);
	m_unk_1C = m_unk_10 - m_unk_4;
}

core::vector3df PDCylinder::generate(PSRandom &random) const
{
	float along;
	float angle;
	float radius;
	const double r1 = random.Rand();
	along = static_cast<float>(r1);
	const double r2 = random.Rand();
	angle = static_cast<float>(r2) * 2.0f * Pi;
	const double r3 = random.Rand();
	radius = m_unk_38 + static_cast<float>(r3) * m_unk_44;
	const float x = radius * cosf(angle);
	const float y = radius * sinf(angle);
	return m_unk_4 + m_unk_10 * along + m_unk_1C * x + m_unk_28 * y;
}

core::vector3df PDSphere::generate(PSRandom &random) const
{
	core::vector3df position;
	do {
		position = random.RandVec() - vHalf;
	} while (position.getLengthSQ() > 0.25f);
	position.normalize();

	if (m_unk_28)
		position = m_unk_4 + position * m_unk_10;
	else
		position = m_unk_4 + position * (m_unk_14 + static_cast<float>(random.Rand()) * m_unk_20);
	return position;
}

core::vector3df PDBox::generate(PSRandom &random) const
{
	const core::vector3df part = random.RandVec();
	return m_unk_4 + m_unk_38 * part.X + m_unk_44 * part.Y + m_unk_50 * part.Z;
}

void PDSphere::transform(const core::matrix4 &matrix)
{
	m_unk_4 = matrix.getTranslation();
}

bool PDCylinder::within(const core::vector3df &point) const
{
	const core::vector3df offset = point - m_unk_4;

	// position along the axis: 0 at the start, 1 at the end
	const float along = offset.dotProduct(m_unk_10) * m_unk_48;
	if (along < 0.0f || along > 1.0f)
		return false;

	const float distanceSquared = (offset - m_unk_10 * along).getLengthSQ();
	return distanceSquared >= m_unk_40 && distanceSquared <= m_unk_3C;
}

bool PDSphere::within(const core::vector3df &point) const
{
	const float distanceSquared = (point - m_unk_4).getLengthSQ();
	return distanceSquared <= m_unk_18 && distanceSquared >= m_unk_1C;
}

bool PDBox::within(const core::vector3df &point) const
{
	return !(point.X < m_unk_4.X || point.X > m_unk_10.X || point.Y < m_unk_4.Y || point.Y > m_unk_10.Y || point.Z < m_unk_4.Z || point.Z > m_unk_10.Z);
}

PDCylinder::PDCylinder(float height, float radius)
{
	m_unk_50 = height;
	m_unk_4 = core::vector3df(0.0f, height * -0.5f, 0.0f);
	m_unk_10 = core::vector3df(0.0f, height, 0.0f);

	core::vector3df normal = m_unk_10;
	const float lengthSquared = normal.getLengthSQ();
	const float length = sqrtf(lengthSquared);
	m_unk_48 = lengthSquared == 0.0f ? 0.0f : 1.0f / lengthSquared;

	// two unit vectors that stand at right angles to each other and to the axis
	normal *= sqrtf(m_unk_48);
	core::vector3df basis(1.0f, 0.0f, 0.0f);
	if (__builtin_fabsf(basis.dotProduct(normal)) > 0.999f)
		basis = core::vector3df(0.0f, 1.0f, 0.0f);
	m_unk_1C = basis - normal * basis.dotProduct(normal);
	m_unk_1C.normalize();
	m_unk_28 = m_unk_1C.crossProduct(normal);

	m_unk_38 = 0.0f;
	m_unk_34 = m_unk_44 = radius;
	m_unk_3C = radius * radius;
	m_unk_40 = 0.0f;
	m_unk_54 = false;
	m_unk_4C = length * static_cast<float>(M_PI * m_unk_3C - M_PI * m_unk_40);
}

PDomain *PDBox::copy() const
{
	return new PDBox(*this);
}

PDomain *PDCylinder::copy() const
{
	return new PDCylinder(*this);
}

PDomain *PDSphere::copy() const
{
	return new PDSphere(*this);
}

float PDSphere::size() const
{
	return m_unk_24;
}

PDSphere::PDSphere(const core::vector3df &center, float radius1, float radius2)
{
	m_unk_4 = center;
	if (radius1 < radius2) {
		m_unk_10 = radius2;
		m_unk_14 = radius1;
	} else {
		m_unk_10 = radius1;
		m_unk_14 = radius2;
	}
	m_unk_18 = m_unk_10 * m_unk_10;
	m_unk_1C = m_unk_14 * m_unk_14;
	m_unk_28 = m_unk_14 == m_unk_10;
	m_unk_20 = m_unk_10 - m_unk_14;

	// the surface of a hollow sphere, otherwise the volume between both radii
	if (m_unk_28)
		m_unk_24 = 4.0 * M_PI * m_unk_18;
	else
		m_unk_24 = static_cast<float>((4.0f / 3.0f) * M_PI * m_unk_18 * m_unk_10) - static_cast<float>((4.0f / 3.0f) * M_PI * m_unk_1C * m_unk_14);
}

float PDCylinder::size() const
{
	return m_unk_4C;
}

float PDBox::size() const
{
	return m_unk_28;
}

PDBox::PDBox(float width, float height, float depth)
	: m_unk_2C(width)
	, m_unk_30(height)
	, m_unk_34(depth)
{
	m_unk_4 = core::vector3df(width * -0.5f, height * -0.5f, depth * -0.5f);
	m_unk_10 = core::vector3df(width * 0.5f, height * 0.5f, depth * 0.5f);
	m_unk_1C = core::vector3df(width, height, depth);
	m_unk_38 = core::vector3df(width, 0.0f, 0.0f);
	m_unk_44 = core::vector3df(0.0f, height, 0.0f);
	m_unk_50 = core::vector3df(0.0f, 0.0f, depth);
	m_unk_28 = width + height + depth;
}

PDBox::PDBox(const core::vector3df &corner1, const core::vector3df &corner2)
{
	m_unk_4 = corner1;
	m_unk_10 = corner2;
	if (corner2.X < corner1.X) {
		m_unk_4.X = corner2.X;
		m_unk_10.X = corner1.X;
	}
	if (corner2.Y < corner1.Y) {
		m_unk_4.Y = corner2.Y;
		m_unk_10.Y = corner1.Y;
	}
	if (corner2.Z < corner1.Z) {
		m_unk_4.Z = corner2.Z;
		m_unk_10.Z = corner1.Z;
	}
	m_unk_1C = m_unk_10 - m_unk_4;
	m_unk_38 = core::vector3df(m_unk_1C.X, 0.0f, 0.0f);
	m_unk_2C = m_unk_1C.X;
	m_unk_44 = core::vector3df(0.0f, m_unk_1C.Y, 0.0f);
	m_unk_30 = m_unk_1C.Y;
	m_unk_50 = core::vector3df(0.0f, 0.0f, m_unk_1C.Z);
	m_unk_34 = m_unk_1C.Z;
	m_unk_28 = m_unk_1C.X + m_unk_1C.Y + m_unk_1C.Z;
}

int PDBox::getType() const
{
	return 0;
}

int PDSphere::getType() const
{
	return 1;
}

int PDCylinder::getType() const
{
	return 2;
}

PDBox::~PDBox()
{
}

PDSphere::~PDSphere()
{
}

PDCylinder::~PDCylinder()
{
}

}}
