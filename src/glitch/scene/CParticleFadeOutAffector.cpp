#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CParticleFadeOutAffector.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/IParticleFadeOutAffector.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/video/SColor.h"
#include "glitch/ps/SParticle.h"
#include "glitch/scene/SParticle.h"
#include <cfloat>
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "functions.h"
#include "globals.h"



glitch::scene::CParticleFadeOutAffector::~CParticleFadeOutAffector()
{
}

glitch::scene::IParticleFadeOutAffector::~IParticleFadeOutAffector()
{
}

namespace glitch {
namespace scene {
float glitch::scene::CParticleFadeOutAffector::getFadeOutTime() const
{
    return m_fadeOutTime;
}
}
}

const glitch::video::SColor &glitch::scene::CParticleFadeOutAffector::getTargetColor() const
{
    return m_targetColor;
}

namespace glitch {
namespace scene {
void glitch::scene::CParticleFadeOutAffector::setFadeOutTime(float value)
{
    m_fadeOutTime = value;
}
}
}

void glitch::scene::CParticleFadeOutAffector::setTargetColor(const glitch::video::SColor &value)
{
    m_targetColor = value;
}

int glitch::scene::IParticleFadeOutAffector::getType() const
{
    return 2;
}

namespace glitch {
namespace scene {
int CParticleFadeOutAffector::deserializeAttributes(int startIndex, glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	const char* name = in->getAttributeName(startIndex);

	if (!name || strcmp(name, "TargetColor"))
		return startIndex; // attribute not valid

	m_targetColor = in->getColor(startIndex);
	++startIndex;

	name = in->getAttributeName(startIndex);
	if (!name || strcmp(name, "FadeOutTime"))
		return startIndex; // attribute not valid

	m_fadeOutTime = in->getFloat(startIndex);

	++startIndex;
	return startIndex;
}
}
}

namespace glitch {
namespace scene {
void CParticleFadeOutAffector::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	out->addColor("TargetColor", m_targetColor);
	out->addFloat("FadeOutTime", m_fadeOutTime);
}
}
}

namespace glitch {
namespace scene {
void CParticleFadeOutAffector::affect(unsigned int now, glitch::scene::SParticle *particlearray, unsigned int count)
{
	if (!m_enabled)
		return;
	float d;

	for (unsigned int i=0; i<count; ++i)
	{
		if (particlearray[i].m_unk_1C - now < m_fadeOutTime)
		{
			d = (particlearray[i].m_unk_1C - now) / m_fadeOutTime;
			particlearray[i].m_unk_20 = particlearray[i].m_unk_24.getInterpolated(
				m_targetColor, d);
		}
	}
}
}
}

// place unknown
namespace glitch {
namespace scene {
CParticleFadeOutAffector::CParticleFadeOutAffector(const glitch::video::SColor &targetColor, unsigned int fadeOutTime)
: IParticleFadeOutAffector(), m_targetColor(targetColor)
{


	m_fadeOutTime = fadeOutTime ? static_cast<float>(fadeOutTime) : 1.0f;
}
}
}
