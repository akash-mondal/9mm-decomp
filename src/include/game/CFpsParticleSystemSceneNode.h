#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CParticleArray.h"
#include "game/IFpsParticleSystemSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/video/SColor.h"
#include "glitch/core/vector3d.h"

// size 0x20C
struct CFpsParticleSystemSceneNode : IFpsParticleSystemSceneNode {
    virtual ~CFpsParticleSystemSceneNode(); // slot +0x08 0x124e6a
    virtual bool onRegisterSceneNode(); // slot +0x10 0x12438c
    virtual void onAnimate(unsigned int); // slot +0x14 0x124b9e
    virtual void render(void *); // slot +0x1C 0x1261a6
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x123da4
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x123df8
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x123d88
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const { return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x6c637470); } // slot +0xBC 0x128006
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x127672
    virtual bool getParticlesAreGlobal(); // slot +0xF4 0x123db2
    virtual void setParticlesAreGlobal(bool); // slot +0xF8 0x123dc2
    virtual bool getDirectionalRotation() { return m_directionalRotation; } // slot +0xFC 0x127f22
    virtual void setDirectionalRotation(bool directionalRotation) { m_directionalRotation = directionalRotation; } // slot +0x100 0x127f32
    virtual bool getProjectDirection() { return m_projectDirection; } // slot +0x104 0x127f44
    virtual void setProjectDirection(bool projectDirection) { m_projectDirection = projectDirection; } // slot +0x108 0x127f54
    virtual void setSysMinLifeTime(int sysMinLifeTime) { m_sysMinLifeTime = sysMinLifeTime; } // slot +0x10C 0x127f66
    virtual void setSysMaxLifeTime(int sysMaxLifeTime) { m_sysMaxLifeTime = sysMaxLifeTime; } // slot +0x110 0x127f78
    virtual void setRestartTimeMin(int restartTimeMin) { m_restartTimeMin = restartTimeMin; } // slot +0x114 0x127f8a
    virtual void setRestartTimeMax(int restartTimeMax) { m_restartTimeMax = restartTimeMax; } // slot +0x118 0x127f9c
    virtual void setStartDelay(int startDelay) { m_startDelay = startDelay; } // slot +0x11C 0x127fae
    virtual int getSysMinLifeTime() { return m_sysMinLifeTime; } // slot +0x120 0x127fc0
    virtual int getSysMaxLifeTime() { return m_sysMaxLifeTime; } // slot +0x124 0x127fce
    virtual int getRestartTimeMin() { return m_restartTimeMin; } // slot +0x128 0x127fdc
    virtual int getRestartTimeMax() { return m_restartTimeMax; } // slot +0x12C 0x127fea
    virtual int getStartDelay() { return m_startDelay; } // slot +0x130 0x127ff8
    virtual glitch::core::rectf GetUVMapping() { return glitch::core::rectf(m_uvMapping, m_unk_13C, m_unk_140, m_unk_144); } // slot +0x134 0x12801e
    virtual void SetUVMapping(glitch::core::rectf); // slot +0x138 0x1258a6
    virtual CFpsParticleBoxEmitter *getEmitter(); // slot +0x13C 0x123d36
    virtual void setEmitter(IFpsParticleEmitter *); // slot +0x140 0x123d44
    virtual void addAffector(IFpsParticleAffector *); // slot +0x144 0x124224
    virtual void removeAffector(IFpsParticleAffector *); // slot +0x148 0x124340
    virtual std::list<IFpsParticleAffector *> &getAffectors() { return m_affectors; } // slot +0x14C 0x127f14
    virtual void removeAllAffectors(); // slot +0x150 0x12445c
    virtual void removeAllSizeAffectors(); // slot +0x154 0x124402
    virtual CFpsParticleBoxEmitter *createBoxEmitter(const glitch::core::aabbox3df & = glitch::core::aabbox3df(-10.0f, 0.0f, -10.0f, 5.0f, 30.0f, 10.0f), const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.03f, 0.0f), unsigned int = 0, unsigned int = 5, unsigned int = 10, float = 5.0f, float = 5.0f, int = 0, const glitch::video::SColor & = glitch::video::SColor(255, 0, 0, 0), const glitch::video::SColor & = glitch::video::SColor(255, 255, 255, 255), unsigned int = 2000, unsigned int = 4000, int = 0, int = 0, int = 0, int = 0, int = 0); // slot +0x158 0x12416e
    virtual CFpsParticleAttractionAffector *createAttractionAffector(const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, 0.0f), float = 1.0f, bool = true, bool = true, bool = true, bool = true); // slot +0x15C 0x1240e4
    virtual CFpsParticleFadeOutAffector *createFadeOutParticleAffector(const glitch::video::SColor & = glitch::video::SColor(0, 0, 0, 0), float = 0.0f, float = 1.0f); // slot +0x160 0x12408e
    virtual CFpsParticleGravityAffector *createGravityAffector(const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, -0.03f), float = 0.0f, float = 1.0f); // slot +0x164 0x124038
    virtual CFpsParticleRotationAffector *createRotationAffector(const glitch::core::vector3df & = glitch::core::vector3df(5.0f, 5.0f, 5.0f), const glitch::core::vector3df & = glitch::core::vector3df(5.0f, 5.0f, 5.0f), const glitch::core::vector3df & = glitch::core::vector3df(0.0f, 0.0f, 0.0f), float = 0.0f, float = 1.0f); // slot +0x168 0x123fce
    virtual CFpsParticleSizeAffector *createSizeAffector(float = 1.0f, float = 1.0f, unsigned int = 0, float = 0.0f, float = 1.0f); // slot +0x16C 0x123f6a
    virtual CFpsParticleSpinAffector *createSpinAffector(int = 0, int = 360, float = 0.0f, float = 1.0f); // slot +0x170 0x123f0e
    virtual unsigned int getNumberOfParticles() const { return m_particleArray.size(); } // slot +0x174 0x128060
    virtual void setBillboardType(E_FPS_PARTICLE_BILLBOARD_TYPE); // slot +0x178 0x123dd4
    virtual void setTransparency(float); // slot +0x17C 0x123d92
    virtual bool IsEnded(); // slot +0x180 0x123ec0
    virtual void Restart(bool); // slot +0x184 0x1242f6
    virtual void Pause(bool); // slot +0x188 0x123de6
    virtual void setMaterial(boost::intrusive_ptr<glitch::video::CMaterial> &); // slot +0x18C 0x124be0
    virtual glitch::core::stringc &GetMaterialBDAEPath() { return m_materialBDAEPath; } // slot +0x190 0x128010
    virtual void SetMaterialBDAEPath(glitch::core::stringc path) { m_materialBDAEPath = path; } // slot +0x194 0x128196
    virtual void Deserialize(CMemoryStream &); // slot +0x198 0x1258f0

    CFpsParticleSystemSceneNode(bool, int, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x12509e
    bool project3DTo2D(const glitch::core::vector3df &, glitch::core::vector2df *); // 0x123e16
    void SetRandomLifeTime(); // 0x124254
    void doParticleSystem(unsigned int); // 0x1244c2
    void reallocateBuffers(bool, bool); // 0x125482
    void Init(); // 0x12732c

    static glitch::core::stringc m_savePath; // 0x597828
    static bool m_bInterrupt; // 0x518c50

    std::list<IFpsParticleAffector *> m_affectors; // +0x118
    CFpsParticleBoxEmitter *m_emitter; // +0x120
    CParticleArray m_particleArray; // +0x124
    unsigned int m_unk_130; // +0x130
    int m_unk_134; // +0x134
    float m_uvMapping; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
    float m_unk_144; // +0x144
    bool m_directionalRotation; // +0x148
    bool m_projectDirection; // +0x149
    int m_sysMinLifeTime; // +0x14C
    int m_sysMaxLifeTime; // +0x150
    int m_restartTimeMin; // +0x154
    int m_restartTimeMax; // +0x158
    int m_startDelay; // +0x15C
    unsigned int m_unk_160; // +0x160
    unsigned int m_unk_164; // +0x164
    unsigned int m_unk_168; // +0x168
    unsigned int m_unk_16C; // +0x16C
    int m_unk_170; // +0x170
    bool m_unk_174; // +0x174
    boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x178
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_17C; // +0x17C
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_vertexStreams; // +0x180
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_184; // +0x184
    unsigned int m_unk_188; // +0x188
    glitch::core::aabbox3df m_boundingBox; // +0x18C
    int m_unk_1A4; // +0x1A4
    E_FPS_PARTICLE_BILLBOARD_TYPE m_billboardType; // +0x1A8
    bool m_particlesAreGlobal; // +0x1AC
    float m_transparency; // +0x1B0
    glitch::core::stringc m_materialBDAEPath; // +0x1B4
    glitch::core::matrix4 m_unk_1B8; // +0x1B8
    int m_unk_1FC; // +0x1FC
    int m_unk_200; // +0x200
};
SIZE_IS(CFpsParticleSystemSceneNode, 0x20C);
AT(CFpsParticleSystemSceneNode, m_affectors, 0x118);
AT(CFpsParticleSystemSceneNode, m_unk_168, 0x168);
AT(CFpsParticleSystemSceneNode, m_unk_200, 0x200);
