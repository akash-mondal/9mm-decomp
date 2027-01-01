// glitch/collada/animation_track/TrackInstances.cpp
// All kinds of animation tracks of the engine, in the order in which the original creates their objects.
// The code is in TrackTemplates.h. For each kind it makes
//   the track object CVirtualEx: getInstance, getValueSize, getIdentityValue, getBlendedValue, getAddedValue, getKeyBasedValue,
//     applyBlendedValue, applyAddedValue, applyKeyBasedValue, applyValue, retrieveValue
//   the static functions behind it: getValueSizeEx, getIdentityValueEx, getBlendedValueEx, getAddedValueEx, getKeyBasedValueEx,
//     applyBlendedValueEx, applyAddedValueEx, applyKeyBasedValueEx, applyValueEx, retrieveValueEx
//   the reader of the keys, CInputReader: get
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/TrackTemplates.h"
namespace glitch { namespace collada { namespace animation_track {
#define TRACK(...) template struct CVirtualEx<__VA_ARGS__ >;
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionMixin<float> >)
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionMixin<short> >)
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionMixin<char> >)
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionAngleMixin<float> >)
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionAngleMixin<short> >)
TRACK(CApplyValueEx<glitch::core::quaternion, CSceneNodeQuaternionAngleMixin<char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionMixin<float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionMixin<short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionMixin<char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionXEx<float>, 0, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionXEx<short>, 0, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionXEx<char>, 0, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionYEx<float>, 1, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionYEx<short>, 1, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionYEx<char>, 1, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionZEx<float>, 2, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionZEx<short>, 2, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodePositionComponentMixin<CSceneNodePositionZEx<char>, 2, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleMixin<float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleMixin<short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleMixin<char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleXEx<float>, 0, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleXEx<short>, 0, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleXEx<char>, 0, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleYEx<float>, 1, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleYEx<short>, 1, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleYEx<char>, 1, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleZEx<float>, 2, float> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleZEx<short>, 2, short> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CSceneNodeScaleComponentMixin<CSceneNodeScaleZEx<char>, 2, char> >)
TRACK(CApplyValueEx<glitch::core::vector3d<float>, CLightColorMixin<unsigned char> >)
TRACK(CApplyValueEx<float, CMixin<float, 1, SMaterialSetParam<SAnimationTypes<float, float> >, -1, float> >)
TRACK(CApplyValueEx<float [2], CMixin<float, 2, SMaterialSetParam<SAnimationTypes<float [2], float [2]> >, -1, float> >)
TRACK(CApplyValueEx<float [2], CMixin<float, 2, SMaterialSetParam<SAnimationTypes<float [2], float [2]> >, 0, float> >)
TRACK(CApplyValueEx<float [2], CMixin<float, 2, SMaterialSetParam<SAnimationTypes<float [2], float [2]> >, 1, float> >)
TRACK(CApplyValueEx<float [3], CMixin<float, 3, SMaterialSetParam<SAnimationTypes<float [3], float [3]> >, -1, float> >)
TRACK(CApplyValueEx<float [3], CMixin<float, 3, SMaterialSetParam<SAnimationTypes<float [3], float [3]> >, 0, float> >)
TRACK(CApplyValueEx<float [4], CMixin<float, 4, SMaterialSetParam<SAnimationTypes<float [4], float [4]> >, -1, float> >)
TRACK(CApplyValueEx<float [4], CMixin<float, 4, SMaterialSetParam<SAnimationTypes<float [4], float [4]> >, 0, float> >)
TRACK(CApplyValueEx<float [4], CMixin<float, 4, SMaterialSetParam<SAnimationTypes<float [4], float [4]> >, 1, float> >)
TRACK(CApplyValueEx<float [4], CMixin<float, 4, SMaterialSetParam<SAnimationTypes<float [4], float [4]> >, 2, float> >)
TRACK(CApplyValueEx<float [4], CMixin<float, 4, SMaterialSetParam<SAnimationTypes<float [4], float [4]> >, 3, float> >)
TRACK(CApplyValueEx<unsigned char [4], CMixin<unsigned char, 4, SMaterialSetParam<SAnimationTypes<unsigned char [4], glitch::video::SColor> >, 0, unsigned char> >)
TRACK(CApplyValueEx<unsigned char [4], CMixin<unsigned char, 4, SMaterialSetParam<SAnimationTypes<unsigned char [4], glitch::video::SColor> >, 1, unsigned char> >)
TRACK(CApplyValueEx<unsigned char [4], CMixin<unsigned char, 4, SMaterialSetParam<SAnimationTypes<unsigned char [4], glitch::video::SColor> >, 2, unsigned char> >)
TRACK(CApplyValueEx<unsigned char [4], CMixin<unsigned char, 4, SMaterialSetParam<SAnimationTypes<unsigned char [4], glitch::video::SColor> >, 3, unsigned char> >)
TRACK(CApplyValueEx<unsigned char [4], CMixin<unsigned char, 4, SMaterialSetParam<SAnimationTypes<unsigned char [4], glitch::video::SColor> >, -1, unsigned char> >)
TRACK(CApplyValueEx<unsigned char [3], CMixin<unsigned char, 3, SMaterialSetParam<SAnimationTypes<unsigned char [3], glitch::video::SColor> >, -1, unsigned char> >)
}}}
