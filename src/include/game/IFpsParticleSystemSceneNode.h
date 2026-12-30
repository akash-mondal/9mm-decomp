#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/rect.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/video/SColor.h"

// size about 0x120 (never allocated alone)
struct IFpsParticleSystemSceneNode : glitch::scene::ISceneNode {
    virtual bool getParticlesAreGlobal() = 0; // slot +0xF4
    virtual void setParticlesAreGlobal(bool) = 0; // slot +0xF8
    virtual bool getDirectionalRotation() = 0; // slot +0xFC
    virtual void setDirectionalRotation(bool) = 0; // slot +0x100
    virtual bool getProjectDirection() = 0; // slot +0x104
    virtual void setProjectDirection(bool) = 0; // slot +0x108
    virtual void setSysMinLifeTime(int) = 0; // slot +0x10C
    virtual void setSysMaxLifeTime(int) = 0; // slot +0x110
    virtual void setRestartTimeMin(int) = 0; // slot +0x114
    virtual void setRestartTimeMax(int) = 0; // slot +0x118
    virtual void setStartDelay(int) = 0; // slot +0x11C
    virtual int getSysMinLifeTime() = 0; // slot +0x120
    virtual int getSysMaxLifeTime() = 0; // slot +0x124
    virtual int getRestartTimeMin() = 0; // slot +0x128
    virtual int getRestartTimeMax() = 0; // slot +0x12C
    virtual int getStartDelay() = 0; // slot +0x130
    virtual glitch::core::rectf GetUVMapping() = 0; // slot +0x134
    virtual void SetUVMapping(glitch::core::rectf) = 0; // slot +0x138
    virtual CFpsParticleBoxEmitter *getEmitter() = 0; // slot +0x13C
    virtual void setEmitter(IFpsParticleEmitter *) = 0; // slot +0x140
    virtual void addAffector(IFpsParticleAffector *) = 0; // slot +0x144
    virtual void removeAffector(IFpsParticleAffector *) = 0; // slot +0x148
    virtual std::list<IFpsParticleAffector *> &getAffectors() = 0; // slot +0x14C
    virtual void removeAllAffectors() = 0; // slot +0x150
    virtual void removeAllSizeAffectors() = 0; // slot +0x154
    virtual CFpsParticleBoxEmitter *createBoxEmitter(const glitch::core::aabbox3df & = glitch::core::aabbox3df(-10.0f, 0.0f, -10.0f, 5.0f, 30.0f, 10.0f), const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.03f, 0.0f), unsigned int = 0, unsigned int = 5, unsigned int = 10, float = 5.0f, float = 5.0f, int = 0, const glitch::video::SColor & = glitch::video::SColor(255, 0, 0, 0), const glitch::video::SColor & = glitch::video::SColor(255, 255, 255, 255), unsigned int = 2000, unsigned int = 4000, int = 0, int = 0, int = 0, int = 0, int = 0) = 0; // slot +0x158
    virtual CFpsParticleAttractionAffector *createAttractionAffector(const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, 0.0f), float = 1.0f, bool = true, bool = true, bool = true, bool = true) = 0; // slot +0x15C
    virtual CFpsParticleFadeOutAffector *createFadeOutParticleAffector(const glitch::video::SColor & = glitch::video::SColor(0, 0, 0, 0), float = 0.0f, float = 1.0f) = 0; // slot +0x160
    virtual CFpsParticleGravityAffector *createGravityAffector(const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, -0.03f), float = 0.0f, float = 1.0f) = 0; // slot +0x164
    virtual CFpsParticleRotationAffector *createRotationAffector(const glitch::core::vector3df & = glitch::core::vector3df(5.0f, 5.0f, 5.0f), const glitch::core::vector3df & = glitch::core::vector3df(5.0f, 5.0f, 5.0f), const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, 0.0f), float = 0.0f, float = 1.0f) = 0; // slot +0x168
    virtual CFpsParticleSizeAffector *createSizeAffector(float = 1.0f, float = 1.0f, unsigned int = 0, float = 0.0f, float = 1.0f) = 0; // slot +0x16C
    virtual CFpsParticleSpinAffector *createSpinAffector(int = 0, int = 360, float = 0.0f, float = 1.0f) = 0; // slot +0x170
    virtual unsigned int getNumberOfParticles() const = 0; // slot +0x174
    virtual void setBillboardType(E_FPS_PARTICLE_BILLBOARD_TYPE) = 0; // slot +0x178
    virtual void setTransparency(float) = 0; // slot +0x17C
    virtual bool IsEnded() = 0; // slot +0x180
    virtual void Restart(bool) = 0; // slot +0x184
    virtual void Pause(bool) = 0; // slot +0x188
    virtual void setMaterial(boost::intrusive_ptr<glitch::video::CMaterial> &) = 0; // slot +0x18C
    virtual glitch::core::stringc &GetMaterialBDAEPath() = 0; // slot +0x190
    virtual void SetMaterialBDAEPath(glitch::core::stringc) = 0; // slot +0x194
    virtual void Deserialize(CMemoryStream &) = 0; // slot +0x198

    IFpsParticleSystemSceneNode(int id, const glitch::core::vector3df &position, const glitch::core::vector3df &rotation, const glitch::core::vector3df &scale) // 0x128114
        : ISceneNode(id, position, glitch::core::quaternion(rotation), scale) {}
};
SIZE_IS(IFpsParticleSystemSceneNode, 0x120); // estimated
