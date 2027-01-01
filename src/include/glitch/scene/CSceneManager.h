#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IObject.h"
#include "glitch/core/vector3d.h"
#include "glitch/io/CAttributes.h"
#include "glitch/io/IAttributeExchangingObject.h"
#include "glitch/video/SColor.h"
#include "glitch/video/SColorf.h"

namespace glitch { namespace scene {
// size 0x1B4
struct CSceneManager : glitch::IObject, virtual glitch::io::IAttributeExchangingObject {
    struct SDefaultNodeEntry;
    struct SDistanceNodeEntry;
    struct SRenderDataSortNodeEntry;
    struct STransparentNodeEntry;
    struct SUnsortedNodeEntry;
    // the nodes that are to be deleted, the name is a guess
    struct SNodeList : boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > {};
    // a node of the render lists with what its render function gets, the name is a guess
    struct SRenderedNode {
        SRenderedNode() : m_sceneNode(0), m_unk_4(0), m_unk_8(0) {}

        glitch::scene::ISceneNode *m_sceneNode; // +0x0
        void *m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    // size about 0x10 (never allocated alone)
    struct SDefaultNodeEntry {
        SDefaultNodeEntry() : m_unk_0(0), m_unk_4(0), m_unk_C(0) {}
        glitch::scene::ISceneNode *getNode() const { return m_unk_0; }
        void *getData() const { return m_unk_4; }
        int getLayer() const { return m_unk_C; }
        HEADER_INLINE SDefaultNodeEntry(glitch::scene::ISceneNode *, boost::intrusive_ptr<glitch::video::CMaterial>, void *, int); // 0x1c932a
        HEADER_INLINE bool operator<(const glitch::scene::CSceneManager::SDefaultNodeEntry &) const; // 0x1c9238

        glitch::scene::ISceneNode *m_unk_0; // +0x0
        void *m_unk_4; // +0x4
        boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x8
        int m_unk_C; // +0xC
    };
    // size about 0x10 (never allocated alone)
    struct SDistanceNodeEntry {
        SDistanceNodeEntry() : m_unk_0(0), m_unk_4(0), m_unk_8(0) {}
        glitch::scene::ISceneNode *getNode() const { return m_unk_0; }
        void *getData() const { return m_unk_4; }
        int getLayer() const { return 0; }
        bool operator<(const SDistanceNodeEntry &other) const { return m_unk_8 < other.m_unk_8; }
        HEADER_INLINE SDistanceNodeEntry(glitch::scene::ISceneNode *, const glitch::core::vector3df &, void *); // 0x352c02

        glitch::scene::ISceneNode *m_unk_0; // +0x0
        void *m_unk_4; // +0x4
        double m_unk_8; // +0x8
    };
    // size about 0x8 (never allocated alone)
    struct SRenderDataSortNodeEntry {
        SRenderDataSortNodeEntry() : m_sceneNode(0), m_unk_4(0) {}
        SRenderDataSortNodeEntry(glitch::scene::ISceneNode *node, void *data) : m_sceneNode(node), m_unk_4(data) {}
        glitch::scene::ISceneNode *getNode() const { return m_sceneNode; }
        void *getData() const { return m_unk_4; }
        int getLayer() const { return 0; }
        bool operator<(const SRenderDataSortNodeEntry &other) const { return m_unk_4 < other.m_unk_4; }

        glitch::scene::ISceneNode *m_sceneNode; // +0x0
        void *m_unk_4; // +0x4
    };
    // size about 0x24 (never allocated alone)
    struct STransparentNodeEntry : glitch::scene::CSceneManager::SDefaultNodeEntry {
        STransparentNodeEntry() : m_sceneNode(0.0f) {}
        HEADER_INLINE STransparentNodeEntry(glitch::scene::ISceneNode *, const glitch::core::vector3df &, boost::intrusive_ptr<glitch::video::CMaterial>, void *, const glitch::core::vector3df *, int); // 0x35514a
        HEADER_INLINE bool operator<(const glitch::scene::CSceneManager::STransparentNodeEntry &) const; // 0x3552e2

        float m_sceneNode; // +0x10
    };
    // size about 0x8 (never allocated alone)
    struct SUnsortedNodeEntry {
        SUnsortedNodeEntry() : m_sceneNode(0), m_meshLoader(0) {}
        SUnsortedNodeEntry(glitch::scene::ISceneNode *node, void *data) : m_sceneNode(node), m_meshLoader(data) {}
        glitch::scene::ISceneNode *getNode() const { return m_sceneNode; }
        void *getData() const { return m_meshLoader; }
        int getLayer() const { return 0; }

        glitch::scene::ISceneNode *m_sceneNode; // +0x0
        void *m_meshLoader; // +0x4
    };
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x34ecf2
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x3520b8
    virtual ~CSceneManager(); // slot +0x08 0x35254c
    virtual glitch::scene::ISceneNode *getSceneNodeFromId(int, glitch::scene::ISceneNode * = 0); // slot +0x10 0x34f10e
    virtual glitch::scene::ISceneNode *getSceneNodeFromUID(const char *, glitch::scene::ISceneNode *); // slot +0x14 0x34eda8
    virtual glitch::scene::ISceneNode *getSceneNodeFromName(const char *, glitch::scene::ISceneNode * = 0); // slot +0x18 0x34eeaa
    virtual glitch::scene::ISceneNode *getSceneNodeFromType(glitch::scene::E_SCENE_NODE_TYPE, glitch::scene::ISceneNode * = 0); // slot +0x1C 0x34f090
    virtual void getSceneNodesFromType(glitch::scene::E_SCENE_NODE_TYPE, std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &, glitch::scene::ISceneNode *); // slot +0x20 0x34f004
    virtual unsigned int registerNodeForRendering(glitch::scene::ISceneNode *, const boost::intrusive_ptr<glitch::video::CMaterial> &, void *, glitch::scene::E_SCENE_NODE_RENDER_PASS, const glitch::core::vector3df *, int); // slot +0x24 0x350abe
    virtual void registerSceneNodes(glitch::scene::ISceneNode *); // slot +0x28 0x34f43e
    virtual void registerSceneNodes(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &); // slot +0x2C 0x34f21a
    virtual void registerSceneNodesCompile(glitch::scene::ISceneNode *); // slot +0x30 0x34f178
    virtual void registerSceneNodesCompile(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &); // slot +0x34 0x34f24e
    virtual void drawAll(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &); // slot +0x38 0x34e9b8
    virtual void drawAll(glitch::scene::ISceneNode *); // slot +0x3C 0x34ea20
    virtual void drawInit(glitch::video::IVideoDriver *); // slot +0x40 0x34ec84
    virtual void setupCamera(); // slot +0x44 0x34ec1c
    virtual void renderLists(glitch::video::IVideoDriver *); // slot +0x48 0x350e06
    virtual void drawShadowReceivers(); // slot +0x4C 0x34f618
    virtual void compile(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *, glitch::core::vector3df); // slot +0x50 0x350a3c
    virtual void compile(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *, unsigned int); // slot +0x54 0x3509d6
    virtual void compile(glitch::scene::ISceneNode *, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *, glitch::core::vector3df); // slot +0x58 0x3507f2
    virtual void compile(glitch::scene::ISceneNode *, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *, unsigned int); // slot +0x5C 0x35078c
    virtual void update(float, bool); // slot +0x60 0x34edc8
    virtual bool postEventFromUser(const glitch::SEvent &); // slot +0x64 0x34eaf4
    virtual void clear(); // slot +0x68 0x34f5c8
    virtual glitch::scene::ISceneNode *addSceneNode(const char *, glitch::scene::ISceneNode * = 0); // slot +0x6C 0x34f282
    virtual glitch::scene::CSceneManager *createNewSceneManager(bool); // slot +0x70 0x35001e
    virtual bool saveScene(const char *, glitch::scene::ISceneUserDataSerializer * = 0); // slot +0x74 0x34efa2
    virtual bool saveScene(glitch::io::IWriteFile *, glitch::scene::ISceneUserDataSerializer * = 0); // slot +0x78 0x3516aa
    virtual bool loadScene(const char *, glitch::scene::ISceneUserDataSerializer * = 0); // slot +0x7C 0x34ef2c
    virtual bool loadScene(glitch::io::IReadFile *, glitch::scene::ISceneUserDataSerializer * = 0); // slot +0x80 0x35201a
    virtual bool createMeshWriter(glitch::scene::EMESH_WRITER_TYPE); // slot +0x84 0x34ebea

    CSceneManager(glitch::video::IVideoDriver *, const boost::intrusive_ptr<glitch::io::IFileSystem> &, glitch::gui::ICursorControl *, glitch::scene::IMeshCache * = 0, glitch::gui::IGUIEnvironment * = 0); // 0x34fa76
    void setActiveCamera(glitch::scene::ICameraSceneNode *); // 0x34e962
    void clearDeletionList(); // 0x34ea88
    const char *getSceneNodeTypeName(glitch::scene::E_SCENE_NODE_TYPE) const; // 0x34eb20
    const char *getAnimatorTypeName(glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE) const; // 0x34eb76
    glitch::scene::ISceneNode *getNextRenderedNode(void **, int *) const; // 0x34ebbc
    void registerSceneNodeFactory(glitch::scene::ISceneNodeFactory *); // 0x34ebf2
    void addToDeletionQueue(glitch::scene::ISceneNode *); // 0x34ee7c
    void notifyHierarchyChanged(); // 0x34f2ec
    bool isCulled(const glitch::scene::ISceneNode *) const; // 0x34f302
    bool isCulled(const glitch::core::aabbox3df &, glitch::scene::E_CULLING_TYPE) const; // 0x34f502
    boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMesh(const char *); // 0x34f83e
    glitch::scene::CBatchSceneNode *compileInternal(glitch::scene::ISceneNode *, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *); // 0x35062a
    glitch::scene::CBatchSceneNode *compileInternal(const std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > &, glitch::scene::CBatchSceneNode *, bool, glitch::scene::ISegmentCompileCallback *, glitch::scene::ISplitSegmentChoiceCallback *); // 0x350874
    void writeSceneNode(glitch::io::IXMLWriter *, const glitch::scene::ISceneNode *, glitch::scene::ISceneUserDataSerializer *); // 0x35110c
    void readUserData(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::scene::ISceneNode *, glitch::scene::ISceneUserDataSerializer *); // 0x35170c
    void readAnimators(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::scene::ISceneNode *); // 0x351862
    void readMaterials(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::scene::ISceneNode *); // 0x351a4e
    void readSceneNode(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *, glitch::scene::ISceneNode *, glitch::scene::ISceneUserDataSerializer *); // 0x351b92
    template<typename M0> void renderList(glitch::scene::E_SCENE_NODE_RENDER_PASS, std::vector<M0, glitch::core::SAllocator<M0> > &, bool, bool); // 0x1c8d6a
    video::IVideoDriver * getVideoDriver(); // only inlined in the original
    ISceneNode * getRootSceneNode(); // only inlined in the original
    ICameraSceneNode * getActiveCamera(); // only inlined in the original
    void removeAll(); // only inlined in the original
    io::IAttributes * getParameters(); // only inlined in the original
    void registerSceneNodeAnimatorFactory(ISceneNodeAnimatorFactory * factoryToAdd); // only inlined in the original

    glitch::scene::CEmptySceneNode *m_name; // +0x4
    SNodeList m_unk_8; // +0x8
    glitch::video::IVideoDriver *m_unk_14; // +0x14
    glitch::video::IVideoDriver *m_unk_18; // +0x18
    glitch::video::CBatchDriver *m_batchDriver; // +0x1C
    boost::intrusive_ptr<glitch::io::IFileSystem> m_unk_20; // +0x20
    glitch::gui::IGUIEnvironment *m_iguiEnvironment; // +0x24
    glitch::gui::ICursorControl *m_cursorControl; // +0x28
    glitch::scene::CSceneCollisionManager *m_sceneCollisionManager; // +0x2C
    std::vector<glitch::scene::CSceneManager::SUnsortedNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SUnsortedNodeEntry> > m_unk_30; // +0x30
    std::vector<glitch::scene::CSceneManager::SUnsortedNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SUnsortedNodeEntry> > m_unk_3C; // +0x3C
    std::vector<glitch::scene::CSceneManager::SDistanceNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SDistanceNodeEntry> > m_unk_48; // +0x48
    std::vector<glitch::scene::CSceneManager::SRenderDataSortNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SRenderDataSortNodeEntry> > m_unk_54; // +0x54
    std::vector<glitch::scene::CSceneManager::SRenderDataSortNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SRenderDataSortNodeEntry> > m_unk_60; // +0x60
    std::vector<glitch::scene::CSceneManager::SUnsortedNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SUnsortedNodeEntry> > m_unk_6C; // +0x6C
    std::vector<glitch::scene::CSceneManager::SDefaultNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SDefaultNodeEntry> > m_unk_78; // +0x78
    std::vector<glitch::scene::CSceneManager::STransparentNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::STransparentNodeEntry> > m_unk_84; // +0x84
    std::vector<boost::intrusive_ptr<glitch::scene::IShadowReceiverTarget>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::scene::IShadowReceiverTarget> > > m_unk_90; // +0x90
    void setNextRenderedNode(glitch::scene::ISceneNode *node, void *data, int layer) // only inlined in the original
    {
        m_unk_9C.m_sceneNode = m_unk_A8.m_sceneNode;
        m_unk_9C.m_unk_4 = m_unk_A8.m_unk_4;
        m_unk_9C.m_unk_8 = m_unk_A8.m_unk_8;
        m_unk_A8.m_sceneNode = node;
        m_unk_A8.m_unk_4 = data;
        m_unk_A8.m_unk_8 = layer;
    }
    void setShadowColor(glitch::video::SColor color) // only inlined in the original
    {
        for (int i = 0; i < 4; ++i)
            m_color[i] = color;
    }
    SRenderedNode m_unk_9C; // +0x9C, the current node
    SRenderedNode m_unk_A8; // +0xA8, the next node
    std::vector<glitch::scene::IMeshLoader *, glitch::core::SAllocator<glitch::scene::IMeshLoader *> > m_unk_B4; // +0xB4
    std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > m_unk_C0; // +0xC0
    std::vector<glitch::scene::ISceneNodeFactory *, glitch::core::SAllocator<glitch::scene::ISceneNodeFactory *> > m_unk_CC; // +0xCC
    std::vector<glitch::scene::ISceneNodeAnimatorFactory *, glitch::core::SAllocator<glitch::scene::ISceneNodeAnimatorFactory *> > m_unk_D8; // +0xD8
    glitch::scene::CCameraSceneNode *m_cameraSceneNode; // +0xE4
    glitch::core::vector3df m_unk_E8; // +0xE8
    glitch::video::SColor m_color[4]; // +0xF4, of the shadow volumes
    glitch::video::SColorf m_ambientLight; // +0x104
    glitch::io::CAttributes m_attributes; // +0x114
    glitch::scene::CMeshCache *m_meshCache; // +0x15C
    glitch::scene::E_SCENE_NODE_RENDER_PASS m_unk_160; // +0x160
    glitch::core::stringw m_unk_164; // +0x164
    glitch::core::stringw m_unk_168; // +0x168
    glitch::core::stringw m_unk_16C; // +0x16C
    bool m_unk_170; // +0x170
    float m_unk_174; // +0x174
    std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > m_unk_178; // +0x178
    std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > m_unk_184; // +0x184
    std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > m_unk_190; // +0x190
    std::vector<glitch::scene::ISceneNode *, glitch::core::SAllocator<glitch::scene::ISceneNode *> > m_unk_19C; // +0x19C
    bool m_unk_1A8; // +0x1A8
    bool m_unk_1A9; // +0x1A9
    bool m_unk_1AA; // +0x1AA
    bool m_unk_1AB; // +0x1AB
};
}}
SIZE_IS(glitch::scene::CSceneManager, 0x1B4);
AT(glitch::scene::CSceneManager, m_name, 0x4);
AT(glitch::scene::CSceneManager, m_unk_C0, 0xC0);
AT(glitch::scene::CSceneManager, m_unk_1AB, 0x1AB);
SIZE_IS(glitch::scene::CSceneManager::SDefaultNodeEntry, 0x10); // estimated
AT(glitch::scene::CSceneManager::SDefaultNodeEntry, m_unk_0, 0x0);
AT(glitch::scene::CSceneManager::SDefaultNodeEntry, m_unk_C, 0xC);
SIZE_IS(glitch::scene::CSceneManager::SDistanceNodeEntry, 0x10); // estimated
AT(glitch::scene::CSceneManager::SDistanceNodeEntry, m_unk_0, 0x0);
AT(glitch::scene::CSceneManager::SDistanceNodeEntry, m_unk_8, 0x8);
SIZE_IS(glitch::scene::CSceneManager::SRenderDataSortNodeEntry, 0x8); // estimated
AT(glitch::scene::CSceneManager::SRenderDataSortNodeEntry, m_sceneNode, 0x0);
AT(glitch::scene::CSceneManager::SRenderDataSortNodeEntry, m_unk_4, 0x4);
SIZE_IS(glitch::scene::CSceneManager::STransparentNodeEntry, 0x14); // estimated
AT(glitch::scene::CSceneManager::STransparentNodeEntry, m_sceneNode, 0x10);
SIZE_IS(glitch::scene::CSceneManager::SUnsortedNodeEntry, 0x8); // estimated
AT(glitch::scene::CSceneManager::SUnsortedNodeEntry, m_sceneNode, 0x0);
AT(glitch::scene::CSceneManager::SUnsortedNodeEntry, m_meshLoader, 0x4);
