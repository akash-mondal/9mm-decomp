#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/material.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SShaderParameterDef.h"
#include "glitch/video/detail/materialrenderermanager/SProperties.h"

namespace glitch { namespace video {
// size 0x98
struct CMaterialRendererManager : glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::CMaterialRenderer>, unsigned short, false, glitch::video::detail::materialrenderermanager::SProperties, glitch::core::detail::sidedcollection::SValueTraits> {
    struct SCreationState;
    struct SHasMaterialRendererName;
    struct STemporaryID;
    // size not seen
    struct STemporaryID {
        unsigned int m_value; // the address of the technique or parameter in the creation state

        explicit STemporaryID(const void *object = 0) : m_value(reinterpret_cast<unsigned int>(object)) {}
        glitch::video::STechnique *getTechnique() const { return reinterpret_cast<glitch::video::STechnique *>(m_value); }
        glitch::video::SShaderParameterDef *getParameter() const { return reinterpret_cast<glitch::video::SShaderParameterDef *>(m_value); } // a SCreationState::SParameterDef
    };
    // size about 0x58 (never allocated alone)
    struct SCreationState {
        struct SHasTechniqueName;
        struct SParameterDef;
        struct SPinkBind;
        // size 0x20
        struct SParameterDef : glitch::video::SShaderParameterDef {
            SParameterDef(const glitch::core::SSharedString &name, glitch::video::E_SHADER_PARAMETER_TYPE type, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE valueType, unsigned int arraySize)
                : glitch::video::SShaderParameterDef(name, static_cast<unsigned short>(type), static_cast<unsigned char>(valueType), arraySize, -1), m_unk_10(0), m_unk_14(0xffff), m_unk_18(0),
                  m_unk_1C(type == ESPT_255), m_unk_1D(valueType == ESPVT_255), m_unk_1E(arraySize == 0xffffffff)
            {
            }

            SParameterDef *m_unk_10; // +0x10, the next one
            unsigned int m_unk_14; // +0x14, the id in the renderer
            int m_unk_18; // +0x18, how many bindings use it
            bool m_unk_1C; // +0x1C, the type is taken from the shader
            bool m_unk_1D; // +0x1D, the value type is taken from the shader
            bool m_unk_1E; // +0x1E, the array size is taken from the shader
        };
        // size 0x8, what one parameter of a shader is bound to while the renderer is made
        struct SBinding {
            bool m_unk_0; // +0x0, a global parameter
            union {
                unsigned short m_globalID; // +0x4
                SParameterDef *m_parameter; // +0x4
            };
        };
        struct SHasTechniqueName {
            explicit SHasTechniqueName(const glitch::video::CMaterialRendererManager *manager) : m_manager(manager) {}
            bool operator()(const char *name) const { return m_manager->getTechniqueID(name).m_value != 0; }

            const glitch::video::CMaterialRendererManager *m_manager;
        };
        // size 0x8
        struct SPinkBind {
            SPinkBind(glitch::video::CMaterialRendererManager::STemporaryID parameter, unsigned char pass, unsigned short shaderParameter) : m_unk_0(parameter), m_unk_4(pass), m_unk_6(shaderParameter) {}

            glitch::video::CMaterialRendererManager::STemporaryID m_unk_0; // +0x0
            unsigned char m_unk_4; // +0x4, the pass
            unsigned short m_unk_6; // +0x6, the parameter of the shader
        };
        HEADER_INLINE SCreationState(char *); // 0x37d366
        HEADER_INLINE ~SCreationState(); // 0x37e452
        HEADER_INLINE void addPinkBind(glitch::video::CMaterialRendererManager::STemporaryID, unsigned short); // 0x37d820
        HEADER_INLINE void addRenderPass(const boost::intrusive_ptr<const glitch::video::IShader> &, const glitch::video::detail::renderpass::SRenderState &, const glitch::video::detail::material::SRenderState &); // 0x37d996
        HEADER_INLINE glitch::video::STechnique *findTechnique(const char *); // 0x37e13a
        HEADER_INLINE glitch::video::STechnique *makeTechnique(); // 0x37e1d8
        HEADER_INLINE glitch::video::CMaterialRendererManager::SCreationState::SParameterDef *addParameter(const glitch::core::SSharedString &, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37ee18

        char *m_unk_0; // +0x0
        glitch::core::SSharedString m_sharedString; // +0x4
        std::list<glitch::video::STechnique, glitch::core::SProcessBufferAllocator<glitch::video::STechnique> > m_unk_8; // +0x8
        std::list<glitch::video::SRenderPass, glitch::core::SProcessBufferAllocator<glitch::video::SRenderPass> > m_unk_10; // +0x10
        std::list<glitch::video::SRenderPass, glitch::core::SProcessBufferAllocator<glitch::video::SRenderPass> >::iterator m_unk_18; // +0x18
        std::list<glitch::video::SRenderPass *, glitch::core::SProcessBufferAllocator<glitch::video::SRenderPass *> > m_unk_1C; // +0x1C
        unsigned char m_unk_24; // +0x24, the passes of the technique in construction
        unsigned char m_unk_25; // +0x25, the finished techniques
        std::list<glitch::video::CMaterialRendererManager::SCreationState::SPinkBind> m_unk_28; // +0x28
        std::list<glitch::video::CMaterialRendererManager::SCreationState::SPinkBind>::iterator m_unk_30; // +0x30
        typedef std::map<glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef, std::less<glitch::core::SSharedString>, glitch::core::SProcessBufferAllocator<std::pair<const glitch::core::SSharedString, glitch::video::CMaterialRendererManager::SCreationState::SParameterDef> > > Parameters;
        Parameters m_unk_34; // +0x34
        glitch::video::CMaterialRendererManager::SCreationState::SParameterDef *m_unk_4C; // +0x4C, the first parameter
        glitch::video::CMaterialRendererManager::SCreationState::SParameterDef *m_unk_50; // +0x50, the last parameter
        int m_unk_54; // +0x54
    };
    struct SHasMaterialRendererName {
        explicit SHasMaterialRendererName(const glitch::video::CMaterialRendererManager *manager) : m_manager(manager) {}
        bool operator()(const char *name) const { return m_manager->getId(name) != 0xffff; }

        const glitch::video::CMaterialRendererManager *m_manager;
    };
    CMaterialRendererManager(glitch::video::IVideoDriver *); // 0x37a6c0
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> getMaterialRenderer(unsigned short id) const { return get(id); } // inlined everywhere
    ~CMaterialRendererManager(); // 0x37b6ea
    HEADER_INLINE boost::intrusive_ptr<glitch::video::CMaterial> getMaterialInstance(glitch::video::E_MATERIAL_TYPE, bool); // 0x11374
    BODY_INLINE int removeUnused() // 0x11416
    {
        clearUnusedInstances();
        return removeAll(0) & 0xffff;
    }
    HEADER_INLINE glitch::video::CMaterialRendererManager::STemporaryID getParameterID(const char *) const; // 0x2d4d9a
    const glitch::video::STechnique *getTechnique(glitch::video::CMaterialRendererManager::STemporaryID) const; // 0x37a2ca
    bool isCreatingTechnique(const char *) const; // 0x37a346
    boost::intrusive_ptr<glitch::video::IShader> createPinkWireFrameShader(); // 0x37a3ae
    bool beginMaterialRenderer(const char *, bool); // 0x37a7fe
    glitch::video::CMaterialRendererManager::STemporaryID getTechniqueID(const char *) const; // 0x37a94a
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
    glitch::video::CMaterialRendererManager::STemporaryID addParameterInternal(const glitch::core::SSharedString &, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37bae4
    void createPinkWireFrameRenderPass(); // 0x37bb66
    bool addRenderPass(const boost::intrusive_ptr<const glitch::video::IShader> &, const glitch::video::detail::renderpass::SRenderState &, const glitch::video::detail::material::SRenderState &); // 0x37bc7e
    glitch::video::CMaterialRendererManager::STemporaryID getParameterIDInternal(const glitch::core::SSharedString &) const; // 0x37bce8
    unsigned short autoAddAndBindParameter(glitch::video::SRenderPass &, unsigned short, glitch::video::E_SHADER_STAGE, unsigned short, unsigned short); // 0x37bd3e
    glitch::video::CMaterialRendererManager::STemporaryID endTechnique(bool, unsigned short); // 0x37c10e
    void createPinkWireFrameTechnique(const char *); // 0x37c2a0
    unsigned short endMaterialRenderer(); // 0x37c2e8
    boost::intrusive_ptr<glitch::video::CMaterialRenderer> createPinkWireFrameMaterialRenderer(const char *); // 0x37d038
    HEADER_INLINE bool bindParameter(glitch::video::CMaterialRendererManager::STemporaryID, glitch::video::CMaterialRendererManager::STemporaryID, unsigned char, unsigned short, glitch::video::E_SHADER_STAGE); // 0x37e574
    HEADER_INLINE bool remove(unsigned short); // 0x37ec4a
    HEADER_INLINE glitch::video::CMaterialRendererManager::STemporaryID addParameterInternal(const char *, glitch::video::E_SHADER_PARAMETER_TYPE, glitch::video::E_SHADER_PARAMETER_VALUE_TYPE, unsigned int, bool); // 0x37f074

    glitch::video::IVideoDriver *m_videoDriver; // +0x28
    unsigned short m_unk_2C[EMT_COUNT]; // +0x2C, the renderers of the material types
    std::map<glitch::core::SSharedString, unsigned int, std::less<glitch::core::SSharedString>, glitch::core::SAllocator<std::pair<const glitch::core::SSharedString, unsigned int> > > m_unk_50[2]; // +0x50
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    boost::scoped_array<char> m_unk_8C; // +0x8C
    glitch::video::CMaterialRendererManager::SCreationState *m_creationState; // +0x90
    unsigned short m_unk_94; // +0x94
};

namespace detail { namespace materialrenderermanager {
template<typename T> void SProperties::onRemove(T &collection)
{
    if (m_unk_8 < EMT_COUNT)
        static_cast<glitch::video::CMaterialRendererManager &>(collection).m_unk_2C[m_unk_8] = 0xffff;
}
}}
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
SIZE_IS(glitch::video::CMaterialRendererManager::SCreationState::SParameterDef, 0x20);
