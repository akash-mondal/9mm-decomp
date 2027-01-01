#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CSceneNodeAnimatorFollowSpline.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"



glitch::scene::CSceneNodeAnimatorFollowSpline::~CSceneNodeAnimatorFollowSpline()
{
}

namespace glitch {
namespace scene {
E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFollowSpline::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(2);
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFollowSpline::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	m_speed = in->getFloat("Speed");
	m_tightness = in->getFloat("Tightness");
	m_unk_C.clear();

	for(unsigned int i=1; true; ++i)
	{
		core::stringc pname = "Point";
		pname += static_cast<char>(i);

		if (in->existsAttribute(pname.c_str()))
			m_unk_C.push_back(in->getVector3d(pname.c_str()));
		else
			break;
	}

	// remove last point if double entry from editor
	if ( options && (options->m_unk_0 & io::EARWF_FOR_EDITOR) &&
		m_unk_C.size() > 2 && m_unk_C.back() == core::vector3df(0,0,0))
	{
		m_unk_C.erase(m_unk_C.begin() + (m_unk_C.size()-1));

		if (m_unk_C.size() > 2 && m_unk_C.back() == core::vector3df(0,0,0))
			m_unk_C.erase(m_unk_C.begin() + (m_unk_C.size()-1));
	}
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFollowSpline::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addFloat("Speed", m_speed);
	out->addFloat("Tightness", m_tightness);

	unsigned int count = m_unk_C.size();

	if ( options && (options->m_unk_0 & io::EARWF_FOR_EDITOR))
	{
		// add one point in addition when serializing for editors
		// to make it easier to add points quickly
		count += 1;
	}

	for (unsigned int i=0; i<count; ++i)
	{
		core::stringc tname = "Point";
		tname += (int)(i+1);

		out->addVector3d(tname.c_str(), i<m_unk_C.size() ? m_unk_C[i] : core::vector3df(0,0,0) );
	}
}
}
}

namespace glitch {
namespace scene {
void CSceneNodeAnimatorFollowSpline::animateNode(glitch::scene::ISceneNode *node, unsigned int timeMs)
{
	const unsigned int pSize = m_unk_C.size();
	if (pSize==0)
		return;
	if (pSize==1)
	{
		node->setPosition(m_unk_C[0]);
		return;
	}

	const float dt = ( (timeMs-m_unk_20) * m_speed * 0.001f );
	const float u = core::fract ( dt );
	const int idx = core::floor32( dt ) % pSize;
	//const float u = 0.001f * fmodf( dt, 1000.0f );
	
	const core::vector3df& p0 = m_unk_C[ clamp( idx - 1, pSize ) ];
	const core::vector3df& p1 = m_unk_C[ clamp( idx + 0, pSize ) ]; // starting point
	const core::vector3df& p2 = m_unk_C[ clamp( idx + 1, pSize ) ]; // end point
	const core::vector3df& p3 = m_unk_C[ clamp( idx + 2, pSize ) ];

	// hermite polynomials
	const float h1 = 2.0f * u * u * u - 3.0f * u * u + 1.0f;
	const float h2 = -2.0f * u * u * u + 3.0f * u * u;
	const float h3 = u * u * u - 2.0f * u * u + u;
	const float h4 = u * u * u - u * u;

	// tangents
	const core::vector3df t1 = ( p2 - p0 ) * m_tightness;
	const core::vector3df t2 = ( p3 - p1 ) * m_tightness;

	// interpolated point
	node->setPosition(p1 * h1 + p2 * h2 + t1 * h3 + t2 * h4);
}
}
}

namespace glitch {
namespace scene {
ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorFollowSpline::createClone()
{
    glitch::scene::CSceneNodeAnimatorFollowSpline *sceneNodeAnimatorFollowSpline = new glitch::scene::CSceneNodeAnimatorFollowSpline(m_unk_20, m_unk_C, m_speed, m_tightness);
    return sceneNodeAnimatorFollowSpline;
}
}
}

namespace glitch {
namespace scene {
CSceneNodeAnimatorFollowSpline::CSceneNodeAnimatorFollowSpline(unsigned int time, const std::vector<glitch::core::vector3df, glitch::core::SAllocator<glitch::core::vector3df> > &points, float speed, float tightness)
: m_unk_C(points), m_speed(speed), m_tightness(tightness), m_unk_20(time)
{
}
}
}

namespace glitch {
namespace scene {
FORCE_INLINE int CSceneNodeAnimatorFollowSpline::clamp(int idx, int size)
{
	return ( idx<0 ? size+idx : ( idx>=size ? idx-size : idx ) );
}
}
}
