// glitch/collada/CColladaDatabase.cpp
// Finds the objects of a COLLADA file by name or index and builds scene nodes, meshes, materials and animators from them.
// The animation tracks of the same original file are in animation_track/TrackInstances.cpp.
#include "glitch/ps/PSHalf.h"
#include "glitch/collada/animation_track/TrackTemplates.h"
#include "glitch/collada/animation_track/CFloatEx.h"
#include "glitch/collada/animation_track/CVector3dEx.h"
#include "glitch/collada/animation_track/CVisibilityEx.h"
#include "glitch/collada/animation_track/CTextureTransformEx.h"
#include "glitch/collada/animation_track/CWeightEx.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/SCollada.h"
#include "glitch/collada/CAnimationStreamingManager.h"
#include "glitch/collada/CBillboardSceneNode.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/CCoronasSceneNode.h"
#include "glitch/collada/CEventsManager.h"
#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/CMesh.h"
#include "glitch/collada/CModularSkinnedMesh.h"
#include "glitch/collada/CModularSkinnedMeshSceneNode.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CParticleSystemSceneNode.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/collada/CSkinnedMesh.h"
#include "glitch/collada/CSkinnedMeshSceneNode.h"
#include "glitch/collada/IMesh.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SCamera.h"
#include "glitch/collada/SChannel.h"
#include "glitch/collada/SController.h"
#include "glitch/collada/SCoronas.h"
#include "glitch/collada/SEffect.h"
#include "glitch/collada/SEmitter.h"
#include "glitch/collada/SEventsTrack.h"
#include "glitch/collada/SForce.h"
#include "glitch/collada/SGNPSEmitter.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/SImage.h"
#include "glitch/collada/SInstanceController.h"
#include "glitch/collada/SInstanceCoronas.h"
#include "glitch/collada/SInstanceEmitter.h"
#include "glitch/collada/SInstanceGNPSEmitter.h"
#include "glitch/collada/SInstanceGeometry.h"
#include "glitch/collada/SInstanceMaterial.h"
#include "glitch/collada/SInstanceModularSkin.h"
#include "glitch/collada/SLight.h"
#include "glitch/collada/SMaterial.h"
#include "glitch/collada/SNewParam.h"
#include "glitch/collada/STriggeredEvent.h"
#include "glitch/collada/SVisualScene.h"
#include "glitch/collada/particle_system/CDeflectorForceSceneNode.h"
#include "glitch/collada/particle_system/CGravityForceSceneNode.h"
#include "glitch/collada/particle_system/CWindForceSceneNode.h"
#include "glitch/core/dual_quaternion.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include <string.h>
#include <strings.h>

namespace glitch { namespace collada {

CColladaFactory CColladaDatabase::DefaultFactory;

namespace {

template<typename T> inline const char *getObjectName(const T &object)
{
    return object.m_unk_0;
}

inline const char *getObjectName(const SController &controller)
{
    return controller.m_unk_4;
}

template<typename T> inline T *findByName(const SCollada::SLibrary<T> &library, const char *name)
{
    const int count = library.m_count;
    for (int i = 0; i < count; ++i) {
        T *object = &library.m_items[i];
        if (!strcmp(getObjectName(*object), name))
            return object;
    }
    return 0;
}

template<typename T> inline bool findByName(const SCollada::SLibrary<T> &library, const char *name, T *&object)
{
    const int count = library.m_count;
    for (int i = 0; i < count; ++i) {
        object = &library.m_items[i];
        if (!strcmp(getObjectName(*object), name))
            return true;
    }
    return false;
}

// the library that holds objects of a kind
inline const SCollada::SLibrary<SAnimation> &getLibrary(const SCollada *collada, const SAnimation *)
{
    return collada->m_animations;
}

inline const SLibraryAnimationClips &getLibrary(const SCollada *collada, const SAnimationClip *)
{
    return collada->m_animationClips;
}

inline const SCollada::SLibrary<SImage> &getLibrary(const SCollada *collada, const SImage *)
{
    return collada->m_images;
}

inline const SCollada::SLibrary<SEffect> &getLibrary(const SCollada *collada, const SEffect *)
{
    return collada->m_effects;
}

inline const SCollada::SLibrary<SMaterial> &getLibrary(const SCollada *collada, const SMaterial *)
{
    return collada->m_materials;
}

inline const SCollada::SLibrary<SGeometry> &getLibrary(const SCollada *collada, const SGeometry *)
{
    return collada->m_geometries;
}

inline const SCollada::SLibrary<SController> &getLibrary(const SCollada *collada, const SController *)
{
    return collada->m_controllers;
}

inline const SCollada::SLibrary<SVisualScene> &getLibrary(const SCollada *collada, const SVisualScene *)
{
    return collada->m_visualScenes;
}

template<typename T> inline bool findObject(const SCollada *collada, const char *name, T *&object)
{
    const int count = getLibrary(collada, object).m_count;
    for (int i = 0; i < count; ++i) {
        object = &getLibrary(collada, object).m_items[i];
        if (!strcmp(getObjectName(*object), name))
            return true;
    }
    return false;
}

inline bool findObject(const SCollada *collada, const char *name, const SAnimationClip *&clip)
{
    const int count = collada->m_animationClips.m_unk_0;
    for (int i = 0; i < count; ++i) {
        clip = &collada->m_animationClips.m_unk_4[i];
        if (!strcmp(clip->pad_0, name))
            return true;
    }
    return false;
}

// keeps the files that are not used any more in memory as long as it lives
struct CKeepUnusedFiles {
    CKeepUnusedFiles() : m_unloadUnused(CResFileManager::Inst->m_unk_28) { CResFileManager::Inst->m_unk_28 = false; }
    ~CKeepUnusedFiles() { CResFileManager::Inst->m_unk_28 = m_unloadUnused; }

    const bool m_unloadUnused;
};

}

void CColladaDatabase::linkInstanceMaterial(SInstanceMaterial *instance) const
{
    SCollada *collada = getCollada();
    instance->m_unk_38 = collada->m_instanceMaterials;
    collada->m_instanceMaterials = instance;
}

const SAnimation *CColladaDatabase::getAnimation(int index) const
{
    return &getCollada()->m_animations.m_items[index];
}

SGeometry *CColladaDatabase::getGeometry(int index) const
{
    return &getCollada()->m_geometries.m_items[index];
}

SController *CColladaDatabase::getController(int index) const
{
    return &getCollada()->m_controllers.m_items[index];
}

SEmitter *CColladaDatabase::getEmitter(int index) const
{
    return &getCollada()->m_emitters.m_items[index];
}

CLightSceneNode *CColladaDatabase::getExternalLightSceneNode(const boost::intrusive_ptr<const video::CMaterial> &material, unsigned short parameter, unsigned int index, const char *url) const
{
    return m_colladaFactory->getExternalLightSceneNode(*this, material, parameter, index, url);
}

CLightSceneNode *CColladaDatabase::getExternalLightSceneNode(const boost::intrusive_ptr<const video::CMaterialRenderer> &renderer, unsigned short parameter, unsigned int index, const char *url) const
{
    return m_colladaFactory->getExternalLightSceneNode(*this, renderer, parameter, index, url);
}

boost::intrusive_ptr<video::CMaterialRenderer> CColladaDatabase::constructEffect(video::IVideoDriver *driver, SEffect *effect, CRootSceneNode *root) const
{
    return m_colladaFactory->createMaterialRenderer(*this, driver, effect, effect ? effect->m_unk_0 : "", m_resFile ? m_resFile->m_unk_C.c_str() : 0, root);
}

particle_system::CForceSceneNode *CColladaDatabase::constructForce(SForce *force, CRootSceneNode *) const
{
    if (!force)
        return 0;
    switch (force->m_unk_8) {
    case 0:
        return m_colladaFactory->createParticleSystemGravityForce(*this, force);
    case 1:
        return m_colladaFactory->createParticleSystemWindForce(*this, force);
    case 2:
        return m_colladaFactory->createParticleSystemDeflectorForce(*this, force);
    }
    return 0;
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructModularSkin(SInstanceModularSkin *instance, CRootSceneNode *root) const
{
    return m_colladaFactory->createModularSkin(*this, instance, root);
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructSkin(video::IVideoDriver *driver, SController *controller, CRootSceneNode *root) const
{
    boost::intrusive_ptr<CSkinnedMesh> skin = m_colladaFactory->createSkin(*this, driver, controller, root);
    root->attachSkin(skin.get());
    return skin;
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructMorph(video::IVideoDriver *driver, SController *controller, CRootSceneNode *root) const
{
    boost::intrusive_ptr<CMorphingMesh> mesh = m_colladaFactory->createMorph(*this, driver, controller, root);
    root->addMorphingMesh(mesh.get());
    return mesh;
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructController(video::IVideoDriver *driver, SController *controller, CRootSceneNode *root) const
{
    switch (controller->m_unk_0) {
    case 0:
        return constructSkin(driver, controller, root);
    case 1:
        return constructMorph(driver, controller, root);
    }
    return boost::intrusive_ptr<IMesh>();
}

CSceneNodeAnimator *CColladaDatabase::constructAnimator() const
{
    SCollada *collada = getCollada();
    unsigned int animatedImageCount = 0;
    for (int i = 0; i < collada->m_images.m_count; ++i) {
        if (collada->m_images.m_items[i].m_unk_C == 1)
            ++animatedImageCount;
    }

    CSceneNodeAnimator *animator = 0;
    if (collada->m_animations.m_count || animatedImageCount || collada->m_eventsTrack) {
        animator = m_colladaFactory->createAnimator(*this, &collada->m_animationClips);
        const int animCount = getCollada()->m_animations.m_count;
        for (int i = 0; i < animCount; ++i) {
            SAnimation *animation = &getCollada()->m_animations.m_items[i];
            if (animation->m_unk_14)
                animator->addAnimationTrack(animation);
        }
        animator->setEventsTrack(getCollada()->m_eventsTrack);
    }
    return animator;
}

CCameraSceneNode *CColladaDatabase::constructCamera(SCamera *camera, CRootSceneNode *root) const
{
    CCameraSceneNode *node = 0;
    if (camera) {
        node = m_colladaFactory->createCameraNode(*this, camera);
        root->addCamera(node);
    }
    return node;
}

CLightSceneNode *CColladaDatabase::constructLight(SLight *light, CRootSceneNode *root) const
{
    CLightSceneNode *node = 0;
    if (light) {
        CLightSceneNode *created = m_colladaFactory->createLight(*this, light);
        node = created;
        root->addLight(node);
    }
    return node;
}

CColladaDatabase::~CColladaDatabase()
{
    if (!m_resFile)
        return;
    if (m_resFile->m_refCounter) {
        m_resFile->drop();
        if (CResFileManager::Inst->m_unk_28 && m_resFile->m_refCounter == 1) {
            CAnimationStreamingManager::Instance[0]->release(this);
            CResFileManager::Inst->unload(m_resFile->m_unk_C.c_str(), false);
            m_resFile = 0;
        }
    }
}

const SAnimationClip *CColladaDatabase::getAnimationClip(int index) const
{
    return &getCollada()->m_animationClips.m_unk_4[index];
}

const SLibraryAnimationClips *CColladaDatabase::getAnimationClipLibrary() const
{
    return &getCollada()->m_animationClips;
}

const char *CColladaDatabase::getVersion() const
{
    return getCollada()->m_version;
}

namespace {

using namespace animation_track;

enum EKeyType { KEY_CHAR = 0, KEY_SHORT = 1, KEY_FLOAT = 2 };

inline unsigned int getKeyType(const SAnimation *animation)
{
    return animation->m_unk_1C ? animation->m_unk_1C->m_type : static_cast<unsigned int>(KEY_FLOAT);
}

// The keys of a track are stored as float, short or char: without a description they are floats.
#define TRACK_OF_KEY_TYPE(FLOAT_MIXIN, SHORT_MIXIN, CHAR_MIXIN, VALUE) \
    switch (getKeyType(animation)) { \
    case KEY_FLOAT: \
        return CVirtualEx<CApplyValueEx<VALUE, FLOAT_MIXIN > >::getInstance(); \
    case KEY_SHORT: \
        return CVirtualEx<CApplyValueEx<VALUE, SHORT_MIXIN > >::getInstance(); \
    case KEY_CHAR: \
        return CVirtualEx<CApplyValueEx<VALUE, CHAR_MIXIN > >::getInstance(); \
    } \
    break;
#define TRACK_OF_NODE(MIXIN, VALUE) TRACK_OF_KEY_TYPE(MIXIN<float>, MIXIN<short>, MIXIN<char>, VALUE)
#define TRACK_OF_COMPONENT(MIXIN, COMPONENT, INDEX) \
    TRACK_OF_KEY_TYPE(MIXIN<COMPONENT<float> COMMA INDEX COMMA float>, MIXIN<COMPONENT<short> COMMA INDEX COMMA short>, MIXIN<COMPONENT<char> COMMA INDEX COMMA char>, core::vector3df)
#define COMMA ,

template<int COUNT, int INDEX> struct SFloatParameter {
    typedef CVirtualEx<CApplyValueEx<float[COUNT], CMixin<float, COUNT, SMaterialSetParam<SAnimationTypes<float[COUNT], float[COUNT]> >, INDEX, float> > > Track;
};

template<> struct SFloatParameter<1, -1> {
    typedef CVirtualEx<CApplyValueEx<float, CMixin<float, 1, SMaterialSetParam<SAnimationTypes<float, float> >, -1, float> > > Track;
};

template<int COUNT, int INDEX> struct SColorParameter {
    typedef CVirtualEx<CApplyValueEx<unsigned char[COUNT], CMixin<unsigned char, COUNT, SMaterialSetParam<SAnimationTypes<unsigned char[COUNT], video::SColor> >, INDEX, unsigned char> > > Track;
};

inline int getComponentIndex(int componentMask)
{
    switch (componentMask) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 4:
        return 3;
    case 8:
        return 4;
    }
    return 0;
}

}

const CAnimationTrackEx *CColladaDatabase::getAnimationTrackEx(const SAnimation *animation)
{
    if (!animation)
        return 0;
    const CAnimationTrackEx *track = 0;
    switch (animation->m_unk_10->m_unk_8) {
    case 33: case 39: case 57: case 58: case 67:
        track = &CVector3dEx::s_Instance;
        break;
    case 5:
        TRACK_OF_NODE(CSceneNodeQuaternionMixin, core::quaternion)
    case 6: case 7: case 8: case 9:
        TRACK_OF_NODE(CSceneNodeQuaternionAngleMixin, core::quaternion)
    case 1:
        TRACK_OF_NODE(CSceneNodePositionMixin, core::vector3df)
    case 2:
        TRACK_OF_COMPONENT(CSceneNodePositionComponentMixin, CSceneNodePositionXEx, 0)
    case 3:
        TRACK_OF_COMPONENT(CSceneNodePositionComponentMixin, CSceneNodePositionYEx, 1)
    case 4:
        TRACK_OF_COMPONENT(CSceneNodePositionComponentMixin, CSceneNodePositionZEx, 2)
    case 10:
        TRACK_OF_NODE(CSceneNodeScaleMixin, core::vector3df)
    case 11:
        TRACK_OF_COMPONENT(CSceneNodeScaleComponentMixin, CSceneNodeScaleXEx, 0)
    case 12:
        TRACK_OF_COMPONENT(CSceneNodeScaleComponentMixin, CSceneNodeScaleYEx, 1)
    case 13:
        TRACK_OF_COMPONENT(CSceneNodeScaleComponentMixin, CSceneNodeScaleZEx, 2)
    case 14:
        track = &CWeightEx::s_Instance;
        break;
    case 87: case 88: case 89: case 90: case 91:
        track = &CTextureTransformEx::s_Instance;
        break;
    case 16:
        return CVirtualEx<CApplyValueEx<core::vector3df, CLightColorMixin<unsigned char> > >::getInstance();
    case 20:
        track = &CVisibilityEx::s_Instance;
        break;
    case 28: case 29: case 30: case 31: case 32: case 34: case 35: case 36: case 37: case 38:
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 59: case 60: case 61:
    case 62: case 63: case 64: case 65: case 66: case 68: case 69: case 70:
        track = &CFloatEx::s_Instance;
        break;
    case SChannel::TYPE_86: {
        const SAnimation::SSampler *sampler = animation->m_unk_8;
        switch (sampler->m_type) {
        case 6:
            switch (sampler->m_componentCount) {
            case 1: {
                static const CAnimationTrackEx *tracks[4][5] = {
                    { SFloatParameter<1, -1>::Track::getInstance(), SFloatParameter<1, -1>::Track::getInstance() },
                    { SFloatParameter<2, -1>::Track::getInstance(), SFloatParameter<2, 0>::Track::getInstance(), SFloatParameter<2, 1>::Track::getInstance() },
                    { SFloatParameter<3, -1>::Track::getInstance(), SFloatParameter<3, 0>::Track::getInstance(), SFloatParameter<3, 0>::Track::getInstance(), SFloatParameter<3, 0>::Track::getInstance() },
                    { SFloatParameter<4, -1>::Track::getInstance(), SFloatParameter<4, 0>::Track::getInstance(), SFloatParameter<4, 1>::Track::getInstance(), SFloatParameter<4, 2>::Track::getInstance(), SFloatParameter<4, 3>::Track::getInstance() }
                };
                return tracks[animation->m_unk_18->m_componentCount - 1][getComponentIndex(animation->m_unk_18->m_componentMask)];
            }
            case 2:
                return SFloatParameter<2, -1>::Track::getInstance();
            case 3:
                return SFloatParameter<3, -1>::Track::getInstance();
            case 4:
                return SFloatParameter<4, -1>::Track::getInstance();
            }
            break;
        case 1:
            switch (sampler->m_componentCount) {
            case 1:
                if (animation->m_unk_18->m_componentCount > 1) {
                    switch (animation->m_unk_18->m_componentMask) {
                    case 1:
                        return SColorParameter<4, 0>::Track::getInstance();
                    case 2:
                        return SColorParameter<4, 1>::Track::getInstance();
                    case 4:
                        return SColorParameter<4, 2>::Track::getInstance();
                    case 8:
                        return SColorParameter<4, 3>::Track::getInstance();
                    case 15:
                        return SColorParameter<4, -1>::Track::getInstance();
                    }
                }
                break;
            case 3:
                return SColorParameter<3, -1>::Track::getInstance();
            case 4:
                return SColorParameter<4, -1>::Track::getInstance();
            }
            break;
        }
        break;
    }
    }
    return track;
}

SAnimationSegment *CColladaDatabase::getAnimationSegment(int time) const
{
    const SCollada::SLibrary<SAnimationSegment> *segments = getCollada()->m_animationSegments;
    const int count = segments->m_count;
    if (!count)
        return 0;
    for (int i = 0; i < count; ++i) {
        SAnimationSegment *segment = &segments->m_items[i];
        if (time >= segment->m_unk_0 && time < segment->m_unk_4)
            return segment;
    }
    const int last = count - 1;
    return &segments->m_items[last];
}

CCameraSceneNode *CColladaDatabase::constructCamera(const char *name, CRootSceneNode *root) const
{
    return constructCamera(findByName(getCollada()->m_cameras, name), root);
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructGeometry(video::IVideoDriver *driver, SGeometry *geometry) const
{
    if (!geometry || geometry->m_unk_8)
        return boost::intrusive_ptr<IMesh>();
    return m_colladaFactory->createGeometry(*this, driver, geometry);
}

CSceneNodeAnimator *CColladaDatabase::constructAnimator(const char *fileName, CColladaFactory *factory)
{
    if (!factory)
        factory = &DefaultFactory;
    CSceneNodeAnimator *animator = 0;
    if (CResFile *resFile = CResFileManager::Inst->load(fileName, false, 0)) {
        CKeepUnusedFiles keepUnusedFiles;
        CColladaDatabase database(resFile, factory);
        animator = database.constructAnimator();
    }
    return animator;
}

SAnimation *CColladaDatabase::getAnimation(const char *target, SChannel::Type type, const char *parameterName) const
{
    SCollada *collada = getCollada();
    for (int i = 0; i < collada->m_animations.m_count; ++i) {
        SAnimation *animation = &collada->m_animations.m_items[i];
        const SChannel *channel = animation->m_unk_10;
        const bool isFlag6 = channel->m_unk_8 == type && !strcasecmp(channel->m_parameterName, parameterName) && !strcmp(channel->m_unk_4, target);
        if (isFlag6) {
            return animation;
        }
    }
    return 0;
}

SEffect *CColladaDatabase::getEffect(const char *name) const
{
    return findByName(getCollada()->m_effects, name);
}

SAnimation *CColladaDatabase::getAnimation(const char *name) const
{
    return findByName(getCollada()->m_animations, name);
}

SNode *CColladaDatabase::getNode(const char *name, SNode &node) const
{
    if (!strcmp(getObjectName(node), name))
        return &node;
    const int childCount = node.m_unk_38;
    for (int i = 0; i < childCount; ++i) {
        if (SNode *found = getNode(name, node.m_unk_3C[i]))
            return found;
    }
    return 0;
}

SNode *CColladaDatabase::getNode(const char *name) const
{
    SCollada *collada = getCollada();
    SVisualScene *scene = collada->m_visualScenes.m_count > 0 ? collada->m_visualScenes.m_items : 0;
    if (scene) {
        const int nodeCount = scene->m_unk_8;
        for (int i = 0; i < nodeCount; ++i) {
            if (SNode *found = getNode(name, scene->m_unk_C[i]))
                return found;
        }
    }
    return 0;
}

SAnimation *CColladaDatabase::getAnimation(const char *target, SChannel::Type type, unsigned char index) const
{
    const unsigned char flag = index;
    int count;
    SCollada *collada = getCollada();
    count = collada->m_animations.m_count;
    for (int i = 0; i < count; ++i) {
        SAnimation *animation = &collada->m_animations.m_items[i];
        const SChannel *channel = animation->m_unk_10;
        switch (static_cast<unsigned int>(type)) {
        case 1: case 2: case 3: case 4:
            if (channel->m_unk_8 >= 1 && channel->m_unk_8 <= 4 && !strcmp(channel->m_unk_4, target))
                return animation;
            break;
        case 5: case 9:
            if ((channel->m_unk_8 == 5 || channel->m_unk_8 == 9) && !strcmp(channel->m_unk_4, target))
                return animation;
            break;
        case 87: case 88: case 89: case 90: case 91: case SChannel::TYPE_256:
            if (channel->m_unk_8 >= 87 && channel->m_unk_8 <= 91 && !strcmp(channel->m_unk_4, target))
                return animation;
            break;
        default:
            if (channel->m_unk_8 == type && channel->m_index == flag && !strcmp(channel->m_unk_4, target))
                return animation;
            break;
        }
    }
    return 0;
}

SAnimation *CColladaDatabase::getBlendableAnimation(const SChannel *channel) const
{
    if (!channel)
        return 0;
    return getAnimation(channel->m_unk_4, static_cast<SChannel::Type>(channel->m_unk_8), channel->m_index);
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructController(video::IVideoDriver *driver, const char *name, CRootSceneNode *root) const
{
    return constructController(driver, findByName(getCollada()->m_controllers, name), root);
}

CLightSceneNode *CColladaDatabase::constructLight(const char *name, CRootSceneNode *root) const
{
    return constructLight(findByName(getCollada()->m_lights, name), root);
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructGeometry(video::IVideoDriver *driver, const char *name) const
{
    return constructGeometry(driver, findByName(getCollada()->m_geometries, name));
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructGeometry(video::IVideoDriver *driver, const char *fileName, const char *name) const
{
    CResFile *resFile = CResFileManager::Inst->get(m_resFile, fileName, true);
    if (!resFile) {
        os::Printer::log("File not found", ELOGL_3);
        os::Printer::log(fileName, ELOGL_3);
        return boost::intrusive_ptr<IMesh>();
    }

    CKeepUnusedFiles keepUnusedFiles;
    CColladaDatabase database(resFile, m_colladaFactory);
    boost::intrusive_ptr<IMesh> mesh = database.constructGeometry(driver, name);
    if (!mesh) {
        os::Printer::log("Geometry not found", ELOGL_3);
        os::Printer::log(fileName, ELOGL_3);
        os::Printer::log(name, ELOGL_3);
        return boost::intrusive_ptr<IMesh>();
    }
    return mesh;
}

CCoronasSceneNode *CColladaDatabase::constructCoronas(const char *name, video::IVideoDriver *driver, CRootSceneNode *root) const
{
    SCoronas *coronas;
    if (findByName(getCollada()->m_coronas, name, coronas))
        return m_colladaFactory->createCoronas(*this, driver, coronas, root);
    return 0;
}

CCoronasSceneNode *CColladaDatabase::constructCoronas(SInstanceCoronas *instance, video::IVideoDriver *driver, CRootSceneNode *root) const
{
    CCoronasSceneNode *node = constructCoronas(instance->m_unk_4 + 1, driver, root);
    if (node) {
        for (int i = 0; i < instance->m_unk_C; ++i)
            node->setMaterial(getCollada()->m_materials.m_items[instance->m_unk_10[i].m_unk_8], driver);
    }
    return node;
}

particle_system::CForceSceneNode *CColladaDatabase::constructForce(const char *name, CRootSceneNode *root) const
{
    return constructForce(findByName(getCollada()->m_forces, name), root);
}

CParticleSystemSceneNode *CColladaDatabase::constructEmitter(const char *name, video::IVideoDriver *driver, res::vector<res::String> *forces, CRootSceneNode *root) const
{
    SEmitter *emitter;
    if (findByName(getCollada()->m_emitters, name, emitter))
        return m_colladaFactory->createParticleSystem(*this, driver, emitter, forces, root);
    return 0;
}

CParticleSystemSceneNode *CColladaDatabase::constructEmitter(SInstanceEmitter *instance, video::IVideoDriver *driver, CRootSceneNode *root) const
{
    CParticleSystemSceneNode *node = constructEmitter(instance->m_unk_4 + 1, driver, &instance->m_unk_18, root);
    if (node) {
        for (int i = 0; i < instance->m_unk_C; ++i)
            node->addMaterial(getCollada()->m_materials.m_items[instance->m_unk_10[i].m_unk_8], driver);
    }
    return node;
}

CGlitchNewParticleSystemSceneNode *CColladaDatabase::constructGNPSEmitter(const char *name, video::IVideoDriver *driver, res::vector<res::String> *forces, CRootSceneNode *root) const
{
    SGNPSEmitter *emitter;
    if (findByName(getCollada()->m_gnpsEmitters, name, emitter))
        return m_colladaFactory->createGlitchNewParticleSystem(*this, driver, emitter, forces, root);
    return 0;
}

CGlitchNewParticleSystemSceneNode *CColladaDatabase::constructGNPSEmitter(SInstanceGNPSEmitter *instance, video::IVideoDriver *driver, CRootSceneNode *root) const
{
    CGlitchNewParticleSystemSceneNode *node = constructGNPSEmitter(instance->m_unk_4 + 1, driver, &instance->m_unk_18, root);
    if (node) {
        for (int i = 0; i < instance->m_unk_C; ++i)
            node->addMaterial(getCollada()->m_materials.m_items[instance->m_unk_10[i].m_unk_8], driver);
    }
    return node;
}

CColladaDatabase::CColladaDatabase(const char *fileName, CColladaFactory *factory)
    : m_resFile(CResFileManager::Inst->load(fileName, false, 0)), m_colladaFactory(factory)
{
    if (m_resFile)
        m_resFile->m_refCounter = m_resFile->m_refCounter + 1;
}

CColladaDatabase::CColladaDatabase(io::IReadFile *file, CColladaFactory *factory)
    : m_resFile(CResFileManager::Inst->load(file, false, 0, false)), m_colladaFactory(factory)
{
    if (m_resFile)
        m_resFile->m_refCounter = m_resFile->m_refCounter + 1;
}

SMaterial *CColladaDatabase::getMaterial(const char *fileName, const char *name) const
{
    CColladaDatabase database(CResFileManager::Inst->get(m_resFile, fileName, true));
    return findByName(database.getCollada()->m_materials, name);
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructController(video::IVideoDriver *driver, SInstanceController *instance, CRootSceneNode *root, bool keepBuffers) const
{
    boost::intrusive_ptr<IMesh> mesh = constructController(driver, instance->m_unk_4 + 1, root);
    if (mesh) {
        for (int i = 0; i < instance->m_unk_C; ++i) {
            const SInstanceMaterial &instanceMaterial = instance->m_unk_10[i];
            SMaterial *description = instanceMaterial.m_unk_0 ? getMaterial(instanceMaterial.m_unk_0, instanceMaterial.m_unk_4 + 1)
                                                              : &getCollada()->m_materials.m_items[instanceMaterial.m_unk_8];
            boost::intrusive_ptr<video::CMaterial> material = root->getMaterial(description, driver);
            mesh->setMaterial(i, material, 0);
        }
        mesh->init(driver, keepBuffers);
        for (int i = 0; i < instance->m_unk_C; ++i) {
            boost::intrusive_ptr<video::CMaterial> material = mesh->getMaterial(i);
            boost::intrusive_ptr<video::CMaterialVertexAttributeMap> attributeMap = m_colladaFactory->createMaterialVertexAttributeMap(*this, &instance->m_unk_10[i], mesh, material, i, false);
            mesh->setMaterial(i, material, attributeMap);
        }
    }
    return mesh;
}

boost::intrusive_ptr<IMesh> CColladaDatabase::constructGeometry(video::IVideoDriver *driver, SInstanceGeometry *instance, CRootSceneNode *root) const
{
    boost::intrusive_ptr<IMesh> mesh;
    const char *name = instance->m_unk_4 + 1;
    if (instance->m_unk_0)
        mesh = constructGeometry(driver, instance->m_unk_0, name);
    else
        mesh = constructGeometry(driver, name);
    if (mesh) {
        for (int i = 0; i < instance->m_unk_C; ++i) {
            SInstanceMaterial &instanceMaterial = instance->m_instanceMaterial[i];
            SMaterial *description = instanceMaterial.m_unk_0 ? getMaterial(instanceMaterial.m_unk_0, instanceMaterial.m_unk_4 + 1)
                                                              : &getCollada()->m_materials.m_items[instanceMaterial.m_unk_8];
            boost::intrusive_ptr<video::CMaterial> material = root->getMaterial(description, driver);
            boost::intrusive_ptr<video::CMaterialVertexAttributeMap> attributeMap = m_colladaFactory->createMaterialVertexAttributeMap(*this, &instanceMaterial, boost::static_pointer_cast<IMesh>(mesh), material, i, false);
            mesh->setMaterial(i, material, attributeMap);
        }
    }
    return mesh;
}

namespace {

template<typename T> inline void attachChild(CSceneNode *node, T *child)
{
    if (child) {
        node->addChild(child);
        child->drop();
    }
}

}

// a position, rotation or scale of the file, copied for a call
template<typename T> struct SFileValue {
    SFileValue(const T &value) { reinterpret_cast<T &>(m_values) = value; }
    operator const T &() const { return reinterpret_cast<const T &>(m_values); }

    float m_values[sizeof(T) / sizeof(float)];
};

CSceneNode *CColladaDatabase::constructNode(video::IVideoDriver *driver, SNode *description, CRootSceneNode *root) const
{
    CSceneNode *node = 0;
    if (!description)
        return node;

    if (description->m_unk_4C)
        node = m_colladaFactory->createBillboard(*this, description);
    else
        node = m_colladaFactory->createNode(*this, description);

    for (int i = 0; i < description->m_unk_40; ++i) {
        SNode::SInstance &instance = description->m_unk_44[i];
        switch (instance.m_type) {
        case SNode::SInstance::LIGHT:
            attachChild(node, constructLight(instance.m_url->m_url + 1, root));
            break;
        case SNode::SInstance::CAMERA:
            attachChild(node, constructCamera(instance.m_url->m_url + 1, root));
            break;
        case SNode::SInstance::GEOMETRY: {
            boost::intrusive_ptr<IMesh> mesh = boost::static_pointer_cast<IMesh>(constructGeometry(driver, instance.m_geometry, root));
            if (mesh) {
                CMeshSceneNode *meshNode = m_colladaFactory->createMeshNode(*this, mesh, description->m_unk_48);
                if (meshNode) {
                    meshNode->setRenderingLayer(description->m_unk_44[i].m_url->m_renderingLayer);
                    node->addChild(meshNode);
                    meshNode->drop();
                }
            }
            break;
        }
        case SNode::SInstance::CONTROLLER: {
            boost::intrusive_ptr<IMesh> mesh = constructController(driver, instance.m_controller, root, true);
            CMeshSceneNode *meshNode;
            if (mesh->getType() == 2 || mesh->getType() == 3)
                meshNode = m_colladaFactory->createSkinNode(*this, mesh, description->m_unk_48);
            else
                meshNode = m_colladaFactory->createMeshNode(*this, mesh, description->m_unk_48);
            if (meshNode) {
                meshNode->setRenderingLayer(description->m_unk_44[i].m_url->m_renderingLayer);
                meshNode->setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(2));
                node->addChild(meshNode);
                meshNode->drop();
            }
            break;
        }
        case SNode::SInstance::EMITTER: {
            CParticleSystemSceneNode *emitter = constructEmitter(instance.m_emitter, driver, root);
            if (emitter) {
                emitter->setRenderingLayer(description->m_unk_44[i].m_url->m_renderingLayer);
                emitter->init();
                node->addChild(emitter);
                emitter->drop();
            }
            break;
        }
        case SNode::SInstance::GNPS_EMITTER: {
            CGlitchNewParticleSystemSceneNode *emitter = constructGNPSEmitter(instance.m_gnpsEmitter, driver, root);
            if (emitter) {
                emitter->setRenderingLayer(description->m_unk_44[i].m_url->m_renderingLayer);
                emitter->init();
                node->addChild(emitter);
                emitter->drop();
            }
            break;
        }
        case SNode::SInstance::CORONAS:
            attachChild(node, constructCoronas(instance.m_coronas, driver, root));
            break;
        case SNode::SInstance::FORCE:
            attachChild(node, constructForce(instance.m_url->m_url + 1, root));
            break;
        case SNode::SInstance::MODULAR_SKIN: {
            boost::intrusive_ptr<IMesh> mesh = constructModularSkin(instance.m_modularSkin, root);
            CMeshSceneNode *meshNode = m_colladaFactory->createModularSkinNode(*this, mesh, description->m_unk_48);
            if (meshNode) {
                meshNode->setRenderingLayer(description->m_unk_44[i].m_url->m_renderingLayer);
                meshNode->setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(2));
                node->addChild(meshNode);
                meshNode->drop();
            }
            break;
        }
        }
    }

    node->setName(description->m_unk_4);
    node->setPosition(SFileValue<core::vector3df>(description->m_unk_C));
    node->setRotation(SFileValue<core::quaternion>(description->m_unk_18));
    node->setScale(SFileValue<core::vector3df>(description->m_unk_28));
    node->setVisible(description->m_unk_34 != 0);

    for (int i = 0; i < description->m_unk_38; ++i) {
        CSceneNode *child = constructNode(driver, &description->m_unk_3C[i], root);
        node->addChild(child);
        child->drop();
    }
    return node;
}

CRootSceneNode *CColladaDatabase::constructVisualScene(video::IVideoDriver *driver, SVisualScene *scene, CRootSceneNode *root) const
{
    CRootSceneNode *result = 0;
    if (scene) {
        if (!root)
            root = m_colladaFactory->createScene(*this);
        root->setName(scene->m_unk_4);
        for (int i = 0; i < scene->m_unk_8; ++i) {
            CSceneNode *node = constructNode(driver, &scene->m_unk_C[i], root);
            root->addChild(node);
            node->drop();
        }
        result = root;
    }
    return result;
}

CRootSceneNode *CColladaDatabase::constructVisualScene(video::IVideoDriver *driver, const char *name, CRootSceneNode *root) const
{
    return constructVisualScene(driver, findByName(getCollada()->m_visualScenes, name), root);
}

CRootSceneNode *CColladaDatabase::constructScene(video::IVideoDriver *driver) const
{
    CRootSceneNode *root = 0;
    CResFile *resFile = m_resFile;
    if (resFile) {
        root = m_colladaFactory->createScene(*this);
        for (int i = 0; i < static_cast<SCollada **>(resFile->m_file.m_unk_0)[8]->m_scenes.m_count; ++i) {
            if (static_cast<SCollada **>(resFile->m_file.m_unk_0)[8]->m_scenes.m_items[i].m_type == SNode::SInstance::VISUAL_SCENE)
                constructVisualScene(driver, static_cast<SCollada **>(resFile->m_file.m_unk_0)[8]->m_scenes.m_items[i].m_url->m_url + 1, root);
        }
        root->onPostLoad();
        root->resolveURLs();
    }
    return root;
}

CRootSceneNode *CColladaDatabase::constructScene(video::IVideoDriver *driver, bool withAnimator) const
{
    CRootSceneNode *root = constructScene(driver);
    if (root && withAnimator) {
        CSceneNodeAnimator *animator = constructAnimator();
        if (animator) {
            root->addAnimator(animator);
            animator->drop();
        }
    }
    return root;
}

CRootSceneNode *CColladaDatabase::constructScene(video::IVideoDriver *driver, const char *fileName, CColladaFactory *factory)
{
    if (!factory)
        factory = &DefaultFactory;
    CRootSceneNode *root = 0;
    if (CResFile *resFile = CResFileManager::Inst->load(fileName, false, 0)) {
        CKeepUnusedFiles keepUnusedFiles;
        CColladaDatabase database(resFile, factory);
        root = database.constructScene(driver, true);
    }
    return root;
}

boost::intrusive_ptr<video::CMaterialRenderer> CColladaDatabase::constructEffect(video::IVideoDriver *driver, const char *name, CRootSceneNode *root) const
{
    CResFile *resFile = m_resFile;
    const int count = getCollada()->m_effects.m_count;
    SEffect *effect = 0;
    for (int i = 0; i < count; ++i) {
        if (strcmp(getCollada()->m_effects.m_items[i].m_unk_0, name) == 0) {
            effect = &getCollada()->m_effects.m_items[i];
            break;
        }
    }
    return constructEffect(driver, effect, root);
}

void *CColladaDatabase::find(const char *name, unsigned int &kinds) const
{
    enum { ANIMATION = 1, ANIMATION_CLIP = 2, IMAGE = 4, EFFECT = 8, MATERIAL = 0x10, GEOMETRY = 0x20, CONTROLLER = 0x40, VISUAL_SCENE = 0x80 };

    void *result;
    if (kinds & ANIMATION) {
        SAnimation *animation;
        if (findObject(getCollada(), name, animation)) {
            result = animation;
            kinds = ANIMATION;
            return result;
        }
    }
    if (kinds & ANIMATION_CLIP) {
        const SAnimationClip *clip;
        if (findObject(getCollada(), name, clip)) {
            result = const_cast<SAnimationClip *>(clip);
            kinds = ANIMATION_CLIP;
            return result;
        }
    }
    if (kinds & IMAGE) {
        SImage *image;
        if (findObject(getCollada(), name, image)) {
            result = image;
            kinds = IMAGE;
            return result;
        }
    }
    if (kinds & EFFECT) {
        SEffect *effect;
        if (findObject(getCollada(), name, effect)) {
            result = effect;
            kinds = EFFECT;
            return result;
        }
    }
    if (kinds & MATERIAL) {
        SMaterial *material;
        if (findObject(getCollada(), name, material)) {
            result = material;
            kinds = MATERIAL;
            return result;
        }
    }
    if (kinds & GEOMETRY) {
        SGeometry *geometry;
        if (findObject(getCollada(), name, geometry)) {
            result = geometry;
            kinds = GEOMETRY;
            return result;
        }
    }
    if (kinds & CONTROLLER) {
        SController *controller;
        if (findObject(getCollada(), name, controller)) {
            result = controller;
            kinds = CONTROLLER;
            return result;
        }
    }
    if (kinds & VISUAL_SCENE) {
        SVisualScene *scene;
        if (findObject(getCollada(), name, scene)) {
            result = scene;
            kinds = VISUAL_SCENE;
            return result;
        }
    }
    return 0;
}

boost::intrusive_ptr<video::CMaterial> CColladaDatabase::constructMaterial(video::IVideoDriver *driver, SMaterial *material, CRootSceneNode *root) const
{
    if (!material)
        return boost::intrusive_ptr<video::CMaterial>();

    boost::intrusive_ptr<io::IFileSystem> fileSystem = driver->m_device->m_fileSystem;
    core::stringc workingDirectory = fileSystem->getWorkingDirectory();
    core::stringc directory = fileSystem->getFileDir(m_resFile ? m_resFile->m_unk_C.c_str() : 0);
    if (!directory.empty()) {
        // the textures of the material are searched next to the file
        if (directory[directory.size() - 1] != '\\' && directory[directory.size() - 1] != '/')
            directory.append("/");
        const bool added = fileSystem->addFolderFileArchive(directory.c_str(), true, true);
        const boost::intrusive_ptr<video::CMaterial> built = m_colladaFactory->createMaterial(*this, driver, material, root);
        if (added)
            fileSystem->removeFileArchive(directory.c_str());
        return built;
    }
    return m_colladaFactory->createMaterial(*this, driver, material, root);
}

boost::intrusive_ptr<video::CMaterial> CColladaDatabase::constructMaterial(video::IVideoDriver *driver, const char *name, CRootSceneNode *root) const
{
    return constructMaterial(driver, findByName(getCollada()->m_materials, name), root);
}

boost::intrusive_ptr<video::CMaterial> CColladaDatabase::constructMaterial(video::IVideoDriver *driver, int index, CRootSceneNode *root) const
{
    return constructMaterial(driver, &getCollada()->m_materials.m_items[index], root);
}

bool CColladaDatabase::getDefaultValue(const char *target, SChannel::Type type, void **data, void *parameter) const
{
    switch (type) {
    case 0:
        getNode(target);
        break;
    case 1: case 2: case 3: case 4:
        if (SNode *node = getNode(target)) {
            *data = &node->m_unk_C;
            return true;
        }
        break;
    case 5: case 6: case 7: case 8: case 9:
        if (SNode *node = getNode(target)) {
            *data = &node->m_unk_18;
            return true;
        }
        break;
    case 10: case 11:
        if (SNode *node = getNode(target)) {
            *data = &node->m_unk_28;
            return true;
        }
        break;
    case 12: {
        SNode *node = getNode(target);
        if (!node)
            return false;
        *data = &node->m_unk_28.Y;
        return true;
    }
    case 13:
        if (SNode *node = getNode(target)) {
            *data = &node->m_unk_28.Z;
            return true;
        }
        break;
    case SChannel::TYPE_86: {
        SMaterial *material;
        const SCollada *collada = getCollada();
        if (findByName(collada->m_materials, target, material)) {
            const int parameterCount = material->m_parameterCount;
            for (int i = 0; i < parameterCount; ++i) {
                if (*static_cast<const char **>(parameter) == material->m_parameters[i].m_unk_4)
                    os::Printer::log("TODO - SetParam Default Values", ELOGL_1);
            }
        } else {
            os::Printer::log((core::stringc("Material \"") + target + core::stringc("\" not found.")).c_str(), ELOGL_2);
        }
        break;
    }
    case 14: {
        SController *controller;
        if (findByName(getCollada()->m_controllers, target, controller)) {
            *data = &controller->m_morph->m_weights[*static_cast<unsigned char *>(parameter)];
            return true;
        }
        break;
    }
    case 16: {
        SLight *light;
        if (findByName(getCollada()->m_lights, target, light)) {
            *data = &light->m_unk_C;
            return true;
        }
        break;
    }
    case 20:
        if (SNode *node = getNode(target)) {
            *data = &node->m_unk_34;
            return true;
        }
        break;
    case 87: case 88: case 89: case 90: case 91:
        break;
    default:
        *data = 0;
        break;
    }
    *data = 0;
    return false;
}

bool CColladaDatabase::getDefaultValue(const SChannel *channel, void **data) const
{
    return getDefaultValue(channel->m_unk_4, static_cast<SChannel::Type>(channel->m_unk_8), data, const_cast<unsigned char *>(&channel->m_index));
}

template<typename T, int FPS> FORCE_INLINE int CEventsManager::findEntryEx(int time)
{
    const float frame = static_cast<float>(time) / (1000.0f / FPS);
    const int count = m_eventsTrack->m_unk_8;
    for (int i = 0; i < count; ++i) {
        if (frame < static_cast<float>(static_cast<const T *>(m_eventsTrack->m_unk_C)[i]))
            return i - 1;
    }
    return count - 1;
}

int CEventsManager::findEntry(int time)
{
    switch (m_eventsTrack->m_unk_0) {
    case SEventsTrack::TIME_MILLISECONDS:
        return findEntryEx<int, 1000>(time);
    case SEventsTrack::TIME_FRAMES_16BIT:
        return findEntryEx<unsigned short, 30>(time);
    case SEventsTrack::TIME_FRAMES_8BIT:
        return findEntryEx<unsigned char, 30>(time);
    }
    return 0;
}

// reports the events of the entries first to last with the time that has passed since each
template<typename T, int FPS> void CEventsManager::dispatchEventsEx(int first, int last, int time)
{
    for (int i = first; i <= last; ++i) {
        for (int j = 0; j < m_eventsTrack->m_unk_14[i].m_count; ++j) {
            STriggeredEvent event;
            event.m_unk_0 = static_cast<int>(static_cast<float>(time) - static_cast<float>(static_cast<const T *>(m_eventsTrack->m_unk_C)[i]) * (1000.0f / FPS));
            event.m_unk_4 = m_eventsTrack->m_unk_14[i].m_names[j];
            m_unk_8(event, m_component);
        }
    }
}

void CEventsManager::dispatchEvents(int first, int last, int time)
{
    switch (m_eventsTrack->m_unk_0) {
    case SEventsTrack::TIME_MILLISECONDS:
        dispatchEventsEx<int, 1000>(first, last, time);
        break;
    case SEventsTrack::TIME_FRAMES_16BIT:
        dispatchEventsEx<unsigned short, 30>(first, last, time);
        break;
    case SEventsTrack::TIME_FRAMES_8BIT:
        dispatchEventsEx<unsigned char, 30>(first, last, time);
        break;
    }
}

void CEventsManager::onUpdate(int lastTime, int time, int start, int end)
{
    if (lastTime == time || !m_unk_8)
        return;

    int first = findEntry(lastTime - 1) + 1;
    const int last = findEntry(time);
    if (m_unk_10 == first)
        ++first;
    if (lastTime <= time) {
        dispatchEvents(first, last, time);
    } else {
        // the animation has started again
        dispatchEvents(first, findEntry(end), end - start + time);
        dispatchEvents(findEntry(start - 1) + 1, last, time);
    }
    m_unk_10 = last;
}

void CEventsManager::onUpdate(int lastTime, int time)
{
    if (m_unk_8) {
        const int last = findEntry(time);
        dispatchEvents(findEntry(lastTime) + 1, last, time);
    }
}

CEventsManager::~CEventsManager()
{
}

void ISceneNodeAnimator::setEventsTrack(const SEventsTrack *track)
{
    if (m_eventsManager)
        m_eventsManager->drop();
    if (track) {
        m_eventsManager = new CEventsManager(track);
        m_eventsManager->setCallback(m_unk_1C, m_playerAnimationComponent);
    } else {
        m_eventsManager = 0;
    }
}

template<typename T, int FPS> int CEventsManager::getEventTimeFromEventNameEx(const char *name)
{
    const SEventsTrack *track = m_eventsTrack;
    const int entryCount = track->m_unk_10;
    int time = -1;
    for (int i = 0; i < entryCount; ++i) {
        const SEventsTrack::SEvents &events = track->m_unk_14[i];
        const int eventCount = events.m_count;
        for (int j = 0; j < eventCount; ++j) {
            if (!strcmp(name, events.m_names[j]))
                time = static_cast<int>(static_cast<float>(static_cast<const T *>(track->m_unk_C)[i]) * (1000.0f / FPS));
        }
    }
    return time;
}

int CEventsManager::getEventTimeFromEventName(const char *name)
{
    switch (m_eventsTrack->m_unk_0) {
    case SEventsTrack::TIME_MILLISECONDS:
        return getEventTimeFromEventNameEx<int, 1000>(name);
    case SEventsTrack::TIME_FRAMES_16BIT:
        return getEventTimeFromEventNameEx<unsigned short, 30>(name);
    case SEventsTrack::TIME_FRAMES_8BIT:
        return getEventTimeFromEventNameEx<unsigned char, 30>(name);
    }
    return 0;
}

void IParticleSystemSceneNode::addMaterial(SMaterial &description, video::IVideoDriver *driver)
{
    boost::intrusive_ptr<video::CMaterial> material = m_rootSceneNode->addMaterial(&description, driver);
    if (material)
        m_unk_140.push_back(material);
}

void CCoronasSceneNode::setMaterial(SMaterial &description, video::IVideoDriver *driver)
{
    boost::intrusive_ptr<video::CMaterial> material = m_rootSceneNode->getMaterial(&description, driver);
    if (material)
        m_unk_150 = material;
}

}}
