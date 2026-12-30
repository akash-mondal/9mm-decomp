#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/detail/materialrenderermanager/SProperties.h"

namespace glitch { namespace video {
// size 0x98
struct CMaterialRendererManager : glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::CMaterialRenderer>, unsigned short, false, glitch::video::detail::materialrenderermanager::SProperties, glitch::core::detail::sidedcollection::SValueTraits> {
    struct SCreationState;
    struct SHasMaterialRendererName;
    struct STemporaryID;
    // size about 0x58 (never allocated alone)
    struct SCreationState {
        struct SHasTechniqueName;
        struct SParameterDef;
        struct SPinkBind;
        // size not seen
        struct SParameterDef {
            int m_unk_0[8]; // 32 bytes; the first word is copied like a shared string
        };
        // size 0x8
        struct SPinkBind {

            int m_unk_0; // +0x0
            int m_unk_4; // +0x4
        };
        HEADER_INLINE SCreationState(char *); // 0x37d366
        HEADER_INLINE ~SCreationState(); // 0x37e452
        HEADER_INLINE void addPinkBind(glitch::video::CMaterialRendererManager::STemporaryID, unsigned short); // 0x37d820
        HEADER_INLINE void addRenderPass(const boost::intrusive_ptr<const glitch::video::IShader> &, const glitch::video::detail::renderpass::SRenderState &, const glitch::video::detail::material::SRenderState &); // 0x37d996
        HEADER_INLINE glitch::video::STechnique *findTechnique(const char *); // 0x37e13a
        HEADER_INLINE glitch::video::STechnique *makeTechnique(); // 0x37e1d8
        HEADER_INLINE std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *addParameter(const glitch::core::SSharedString &, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37ee18

        char *m_unk_0; // +0x0
        glitch::core::SSharedString m_sharedString; // +0x4
        std::list<glitch::video::STechnique, glitch::core::SProcessBufferAllocator<glitch::video::STechnique> > m_unk_8; // +0x8
        std::list<glitch::video::SRenderPass, glitch::core::SProcessBufferAllocator<glitch::video::SRenderPass> > m_unk_10; // +0x10
        std::_List_node<glitch::video::SRenderPass> *m_unk_18; // +0x18
        std::list<glitch::video::SRenderPass *, glitch::core::SProcessBufferAllocator<glitch::video::SRenderPass *> > m_unk_1C; // +0x1C
        bool m_unk_24; // +0x24
        bool m_unk_25; // +0x25
        std::list<glitch::video::CMaterialRendererManager::SCreationState::SPinkBind> m_unk_28; // +0x28
        std::list<glitch::video::CMaterialRendererManager::SCreationState::SPinkBind> *m_unk_30; // +0x30
        std::map<glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef, std::less<glitch::core::SSharedString>, glitch::core::SProcessBufferAllocator<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > > m_unk_34; // +0x34
        std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *m_unk_4C; // +0x4C
        std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *m_unk_50; // +0x50
        int m_unk_54; // +0x54
    };
    // size not seen
    struct STemporaryID {
        unsigned int m_value; // 4 bytes, meaning of the halves not checked
    };
    CMaterialRendererManager(glitch::video::IVideoDriver *); // 0x37a6c0
    ~CMaterialRendererManager(); // 0x37b6ea
    HEADER_INLINE boost::intrusive_ptr<glitch::video::CMaterial> getMaterialInstance(glitch::video::E_MATERIAL_TYPE, bool); // 0x11374
    HEADER_INLINE int removeUnused(); // 0x11416
    HEADER_INLINE std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *getParameterID(const char *) const; // 0x2d4d9a
    glitch::video::CMaterialRendererManager::STemporaryID getTechnique(glitch::video::CMaterialRendererManager::STemporaryID) const; // 0x37a2ca
    bool isCreatingTechnique(const char *) const; // 0x37a346
    boost::intrusive_ptr<glitch::video::IShader> createPinkWireFrameShader(); // 0x37a3ae
    bool beginMaterialRenderer(const char *, bool); // 0x37a7fe
    glitch::video::STechnique *getTechniqueID(const char *) const; // 0x37a94a
    void clearCreationState(); // 0x37a992
    bool bindParameter(const glitch::video::SShaderParameterDef *, unsigned short, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::SRenderPass &, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37a9c8
    bool bindGlobalParameter(unsigned short, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::CMaterialRendererManager::STemporaryID, unsigned char, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37ad46
    bool bindGlobalParameter(unsigned short, glitch::video::CMaterialRendererManager::STemporaryID, unsigned char, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37ae3c
    bool bindParameter(glitch::video::CMaterialRendererManager::STemporaryID, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::CMaterialRendererManager::STemporaryID, unsigned char, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37af5c
    bool beginTechnique(const char *, bool); // 0x37afee
    void removeAllBatchBaker(); // 0x37b1ba
    boost::intrusive_ptr<glitch::video::CMaterial> getMaterialInstance(unsigned short, bool); // 0x37b312
    unsigned int createMaterialRenderer(glitch::video::E_MATERIAL_TYPE); // 0x37b44e
    boost::intrusive_ptr<glitch::video::CMaterial> createMaterialInstance(glitch::video::E_MATERIAL_TYPE); // 0x37b56e
    void clearUnusedInstance(unsigned short); // 0x37b622
    void clearUnusedInstances(); // 0x37b6b0
    std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *addParameterInternal(const glitch::core::SSharedString &, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37bae4
    void createPinkWireFrameRenderPass(); // 0x37bb66
    bool addRenderPass(const boost::intrusive_ptr<const glitch::video::IShader> &, const glitch::video::detail::renderpass::SRenderState &, const glitch::video::detail::material::SRenderState &); // 0x37bc7e
    std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *getParameterIDInternal(const glitch::core::SSharedString &) const; // 0x37bce8
    unsigned short autoAddAndBindParameter(glitch::video::SRenderPass &, unsigned short, glitch::video::E_SHADER_STAGE, unsigned short, unsigned short); // 0x37bd3e
    glitch::video::STechnique *endTechnique(bool, unsigned short); // 0x37c10e
    void createPinkWireFrameTechnique(const char *); // 0x37c2a0
    unsigned short endMaterialRenderer(); // 0x37c2e8
    boost::intrusive_ptr<glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialRenderer> > createPinkWireFrameMaterialRenderer(const char *); // 0x37d038
    HEADER_INLINE bool bindParameter(glitch::video::CMaterialRendererManager::STemporaryID, glitch::video::CMaterialRendererManager::STemporaryID, unsigned char, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37e574
    HEADER_INLINE bool remove(unsigned short); // 0x37ec4a
    HEADER_INLINE std::_Rb_tree_node<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > *addParameterInternal(const char *, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37f074

    glitch::video::IVideoDriver *m_videoDriver; // +0x28
    unsigned short m_unk_2C[42]; // +0x2C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    glitch::collada::SMesh *m_mesh; // +0x90
    unsigned short m_unk_94; // +0x94
};
}}
SIZE_IS(glitch::video::CMaterialRendererManager, 0x98);
AT(glitch::video::CMaterialRendererManager, m_videoDriver, 0x28);
AT(glitch::video::CMaterialRendererManager, m_unk_88, 0x88);
AT(glitch::video::CMaterialRendererManager, m_unk_94, 0x94);
SIZE_IS(glitch::video::CMaterialRendererManager::SCreationState, 0x58); // estimated
AT(glitch::video::CMaterialRendererManager::SCreationState, m_unk_0, 0x0);
AT(glitch::video::CMaterialRendererManager::SCreationState, m_unk_25, 0x25);
AT(glitch::video::CMaterialRendererManager::SCreationState, m_unk_54, 0x54);
SIZE_IS(glitch::video::CMaterialRendererManager::SCreationState::SPinkBind, 0x8);
AT(glitch::video::CMaterialRendererManager::SCreationState::SPinkBind, m_unk_0, 0x0);
AT(glitch::video::CMaterialRendererManager::SCreationState::SPinkBind, m_unk_4, 0x4);
