// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CBillboardSceneNode.h"
#include "functions.h"
#include <cstring>
#include "globals.h"
#include "glitch/collada/SNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch
{
namespace collada
{

enum
{
	FLAG_BOX_DIRTY = 0x100,
	FLAG_ABSOLUTE_CHANGED = 0x20
};

static inline core::vector3df transform(const core::matrix4 &m, const core::vector3df &v)
{
	return core::vector3df(v.X * m[0] + v.Y * m[4] + v.Z * m[8] + m[12],
		v.X * m[1] + v.Y * m[5] + v.Z * m[9] + m[13],
		v.X * m[2] + v.Y * m[6] + v.Z * m[10] + m[14]);
}

CBillboardSceneNode::~CBillboardSceneNode()
{
}

void CBillboardSceneNode::updateAbsolutePosition(bool updateChildren)
{
	if (m_sceneManager)
	{
		core::matrix4 parentRotation(m_parent->getAbsoluteTransformation(), core::matrix4::EM4CONST_COPY);
		parentRotation.setTranslation(core::vector3df(0.0f, 0.0f, 0.0f));
		core::vector3df position = m_parent->getAbsolutePosition();

		const scene::CCameraSceneNode *camera = m_sceneManager->m_cameraSceneNode;
		core::vector3df cameraPosition = camera->getAbsolutePosition();
		core::matrix4 view(camera->getViewMatrix(), core::matrix4::EM4CONST_COPY);
		core::vector3df viewUp(view[1], view[5], view[9]);
		core::vector3df viewDirection(view[2], view[6], view[10]);
		core::vector3df viewRight(view[0], view[4], view[8]);

		core::vector3df front = m_node->m_unk_4C->m_front;
		front = transform(parentRotation, front);
		front.normalize();
		core::vector3df axis = m_node->m_unk_4C->m_axis;
		axis = transform(parentRotation, axis);
		axis.normalize();

		core::vector3df right = axis.crossProduct(front).normalize();
		core::vector3df up = front.crossProduct(right).normalize();

		core::matrix4 rotation;
		if (m_node->m_unk_4C->m_type == SBillboard::TYPE_AXIAL)
		{
			// Turn around the axis only.
			core::vector3df look;
			if (m_node->m_unk_4C->m_facing == SBillboard::FACING_VIEW_PLANE)
				look = -viewDirection;
			else
				look = (cameraPosition - position).normalize();

			core::vector3df target = axis.crossProduct(look).crossProduct(axis).normalize();
			core::vector3df current = right.crossProduct(axis).normalize();

			const float cosine = target.dotProduct(current);
			float angle = acosf(core::clamp(cosine, -1.0f, 1.0f));
			if (!(current.crossProduct(target).dotProduct(axis) < 0.0f))
				angle = -angle;

			core::quaternion turn;
			turn.fromAngleAxis(angle, axis);
			rotation = turn.getMatrix();
		}
		else
		{
			core::vector3df lookRight;
			core::vector3df lookUp;
			core::vector3df look;
			if (m_node->m_unk_4C->m_facing == SBillboard::FACING_VIEW_PLANE)
			{
				look = -viewDirection;
				lookRight = viewRight;
				lookUp = viewUp;
			}
			else
			{
				look = (cameraPosition - position).normalize();
				lookRight = -look.crossProduct(viewUp).normalize();
				lookUp = look.crossProduct(lookRight).normalize();
			}

			core::matrix4 facing;
			facing[0] = lookRight.X;
			facing[1] = lookRight.Y;
			facing[2] = lookRight.Z;
			facing[3] = 0.0f;
			facing[4] = lookUp.X;
			facing[5] = lookUp.Y;
			facing[6] = lookUp.Z;
			facing[7] = 0.0f;
			facing[8] = look.X;
			facing[9] = look.Y;
			facing[10] = look.Z;
			facing[11] = 0.0f;
			rotation[0] = right.X;
			rotation[1] = right.Y;
			rotation[2] = right.Z;
			rotation[3] = 0.0f;
			rotation[4] = up.X;
			rotation[5] = up.Y;
			rotation[6] = up.Z;
			rotation[7] = 0.0f;
			rotation[8] = front.X;
			rotation[9] = front.Y;
			rotation[10] = front.Z;
			rotation[11] = 0.0f;
			if (rotation.makeInverse())
			{
				core::detail::CMatrix4Base<float> product;
				product.m_unk_40 = false;
				facing.base().mult34(rotation.base(), product);
				memcpy(rotation.M, &product, sizeof(rotation.M));
				rotation.definitelyIdentityMatrix = product.m_unk_40;
			}
			else
			{
				for (int i = 0; i < 16; ++i)
					rotation[i] = 0.0f;
			}
		}

		core::matrix4 translation;
		translation.setTranslation(position);

		core::matrix4 rotated;
		translation.base().mult34(rotation.base(), rotated.base());
		core::matrix4 parentTransformation;
		rotated.base().mult34(parentRotation.base(), parentTransformation.base());

		m_unk_108 |= FLAG_ABSOLUTE_CHANGED;
		parentTransformation.base().mult34(getRelativeTransformation().base(), m_absoluteTransformation.base());
	}
	else
	{
		ISceneNode::updateAbsolutePosition(updateChildren);
	}

	if (updateChildren)
	{
		for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
			it->updateAbsolutePosition(true);
	}
}

void CBillboardSceneNode::computeBoundingBox()
{
	CSceneNode::computeBoundingBox();

	const float minLength = m_boundingBox.MinEdge.getLength();
	const float maxLength = m_boundingBox.MaxEdge.getLength();
	const float radius = minLength > maxLength ? minLength : maxLength;

	if (m_node->m_unk_4C->m_type == SBillboard::TYPE_AXIAL)
	{
		// The extent along the axis stays.
		core::vector3df axis = m_node->m_unk_4C->m_axis;
		if (axis == core::vector3df(1.0f, 0.0f, 0.0f))
		{
			m_boundingBox.MinEdge = core::vector3df(m_boundingBox.MinEdge.X, -radius, -radius);
			m_boundingBox.MaxEdge = core::vector3df(m_boundingBox.MaxEdge.X, radius, radius);
		}
		else if (axis == core::vector3df(0.0f, 1.0f, 0.0f))
		{
			m_boundingBox.MinEdge = core::vector3df(-radius, m_boundingBox.MinEdge.Y, -radius);
			m_boundingBox.MaxEdge = core::vector3df(radius, m_boundingBox.MaxEdge.Y, radius);
		}
		else if (axis == core::vector3df(0.0f, 0.0f, 1.0f))
		{
			m_boundingBox.MinEdge = core::vector3df(-radius, -radius, m_boundingBox.MinEdge.Z);
			m_boundingBox.MaxEdge = core::vector3df(radius, radius, m_boundingBox.MaxEdge.Z);
		}
		else
		{
			m_boundingBox.MinEdge = core::vector3df(-radius, -radius, -radius);
			m_boundingBox.MaxEdge = core::vector3df(radius, radius, radius);
		}
	}
	else
	{
		m_boundingBox.MinEdge = core::vector3df(-radius, -radius, -radius);
		m_boundingBox.MaxEdge = core::vector3df(radius, radius, radius);
	}
}

const core::aabbox3df &CBillboardSceneNode::getTransformedBoundingBox() const
{
	if (m_unk_108 & FLAG_BOX_DIRTY)
	{
		m_unk_C0 = getBoundingBox();
		getParent()->getAbsoluteTransformation().transformBoxEx(m_unk_C0);
		m_unk_108 &= ~FLAG_BOX_DIRTY;
	}
	return m_unk_C0;
}

}
}
