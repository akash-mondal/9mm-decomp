// glitch/scene/CSceneManager.cpp
// After CSceneManager.cpp of the Irrlicht Engine 1.5 by Nikolaus Gebhardt (zlib licence), altered.
#include "glitch/scene/CSceneManager.h"
#include "compare.h"
#include <cstdlib>
#include <sstream>
#include <strings.h>
#include <wchar.h>
#include "glitch/IDevice.h"
#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "glitch/collada/CParticleSystemSceneNode.h"
#include "glitch/core/heapsort_templates.h"
#include "glitch/gui/ICursorControl.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/io/CAttributes.h"
#include "glitch/io/CXMLAttributesReader.h"
#include "glitch/io/CXMLAttributesWriter.h"
#include "glitch/io/CXMLWriter.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IIrrXMLReader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/IXMLWriter.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/scene/CAppendMeshBuffer.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CColladaBinaryFileLoader.h"
#include "glitch/scene/CDefaultSceneNodeAnimatorFactory.h"
#include "glitch/scene/CDefaultSceneNodeFactory.h"
#include "glitch/scene/CMeshCache.h"
#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/scene/CSceneManagerRootNode.h"
#include "glitch/scene/CSceneManager_templates.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "glitch/scene/IMeshLoader.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/ISceneNodeAnimator.h"
#include "glitch/scene/ISceneNodeAnimatorFactory.h"
#include "glitch/scene/ISceneNodeFactory.h"
#include "glitch/scene/ISceneUserDataSerializer.h"
#include "glitch/scene/IShadowReceiverTarget.h"
#include "glitch/scene/IShadowVolumeSceneNode.h"
#include "glitch/scene/SDefaultEndOfBatchCallback.h"
#include "glitch/scene/SDefaultSegmentCompileCallback.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CBatchDriver.h"
#include "glitch/video/CGlobalMaterialParameterManager.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IShader.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SRenderPass.h"
#include "glitch/video/STechnique.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/IMaterialParameters.h"

namespace glitch { namespace core {
void copyMaterialParameters(const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<const glitch::video::CMaterial> &);
}}

namespace {

// How many nodes were registered and how many of them were not drawn
struct SStats {
    int calls;
    int culled;

    SStats() { reset(0); }
    void reset(glitch::io::IAttributes *attributes);
    bool count(bool taken)
    {
        ++calls;
        if (!taken)
            ++culled;
        return taken;
    }
};

void SStats::reset(glitch::io::IAttributes *attributes)
{
    if (attributes) {
        attributes->setAttribute("calls", calls);
        attributes->setAttribute("culled", culled);
    }
    calls = culled = 0;
}

SStats Stats;

typedef glitch::video::detail::IMaterialParameters<glitch::video::CGlobalMaterialParameterManager, glitch::video::detail::globalmaterialparametermanager::SEmptyBase> GlobalParameters;
typedef glitch::video::detail::IMaterialParameters<glitch::video::CMaterialRenderer, glitch::ISharedMemoryBlockHeader<glitch::video::CMaterialRenderer> > RendererParameters;

const float USE_SYSTEM_TIME = -123456.0f;
const int SHADER_VERSION_OPTION = 0x7f;

}

namespace glitch { namespace core {

typedef std::basic_stringstream<char, std::char_traits<char>, SAllocator<char> > stringstream;

stringc randomString(int length)
{
    stringstream result;
    for (int i = 0; i < length; ++i)
        result << "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"[static_cast<unsigned int>(rand()) % 62];
    return result.str();
}

stringc stringw2stringc(const wchar_t *text)
{
    if (!text)
        return "";
    stringc result(text, text + wcslen(text));
    return result;
}

stringw stringc2stringw(const char *text)
{
    if (!text)
        return L"";
    stringw result(text, text + strlen(text));
    return result;
}

} }

namespace glitch { namespace video {

detail::renderpass::SRenderState::SRenderState()
    : m_unk_8(0, 0, 0, 0), m_unk_C(1.0f), m_unk_10(1.0f), m_unk_14(0.0f, 1.0f), m_unk_1C(1.0f)
{
    m_unk_0 = 0x18ff0001;
    m_unk_4 = 0x180007;
}

void CBatchDriver::releaseBuffer()
{
    if (m_appendMeshBuffer) {
        m_unk_E8.clear();
        m_appendMeshBuffer = 0;
    }
    m_referenceCounted = 0;
    clearImplementationDependentData();
}

void CBatchDriver::initBuffer()
{
    if (m_appendMeshBuffer)
        return;
    m_unk_E8.push_back(new scene::CAppendMeshBuffer(m_unk_204, m_unk_208, this, static_cast<E_BUFFER_USAGE>(1), 0xffffffff));
    m_appendMeshBuffer = m_unk_E8[0].get();
}

} }

namespace glitch { namespace scene {

CSceneManager::SDistanceNodeEntry::SDistanceNodeEntry(ISceneNode *node, const core::vector3df &cameraPosition, void *data)
    : m_unk_0(node), m_unk_4(data)
{
    m_unk_8 = m_unk_0->getAbsoluteTransformation().getTranslation().getDistanceFromSQ(cameraPosition);
    m_unk_8 -= m_unk_0->getBoundingBox().getExtent().getLengthSQ() * 0.5;
}

CSceneManager::STransparentNodeEntry::STransparentNodeEntry(ISceneNode *node, const core::vector3df &cameraPosition, boost::intrusive_ptr<video::CMaterial> material, void *data, const core::vector3df *position, int layer)
    : SDefaultNodeEntry(node, material, data, layer)
{
    float distance;
    if (position)
        distance = position->getDistanceFromSQ(cameraPosition);
    else
        distance = m_unk_0->getAbsoluteTransformation().getTranslation().getDistanceFromSQ(cameraPosition);
    m_sceneNode = distance + m_unk_0->getCameraOffset();
}

// Far nodes first; at the same distance the same materials together
bool CSceneManager::STransparentNodeEntry::operator<(const STransparentNodeEntry &other) const
{
    const boost::intrusive_ptr<video::CMaterial> otherMaterial = other.m_material;
    if (m_unk_C > other.m_unk_C)
        return true;
    if (m_unk_C == other.m_unk_C) {
        if (m_sceneNode > other.m_sceneNode)
            return true;
        if (m_sceneNode == other.m_sceneNode) {
            if (m_material) {
                if (otherMaterial) {
                    if (*m_material == *otherMaterial)
                        return m_unk_0->getRenderVertexCount(m_unk_4) < other.m_unk_0->getRenderVertexCount(other.m_unk_4);
                    return *m_material < *otherMaterial;
                }
            } else {
                if (otherMaterial)
                    return m_material < otherMaterial;
                return m_unk_0 < other.m_unk_0;
            }
            return m_material < otherMaterial;
        }
    }
    return false;
}

CSceneManagerRootNode::CSceneManagerRootNode(CSceneManager *sceneManager)
    : CEmptySceneNode(-1)
{
    setSceneManager(sceneManager);
}

CSceneManagerRootNode::~CSceneManagerRootNode()
{
}

E_SCENE_NODE_TYPE CSceneManagerRootNode::getType() const
{
    return static_cast<E_SCENE_NODE_TYPE>(0x72676d73); // 'smgr'
}

void CSceneManagerRootNode::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options) const
{
    m_sceneManager->serializeAttributes(attributes, options);
}

void CSceneManagerRootNode::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options)
{
    m_sceneManager->deserializeAttributes(attributes, options);
}

CSceneManager::CSceneManager(video::IVideoDriver *driver, const boost::intrusive_ptr<io::IFileSystem> &fileSystem, gui::ICursorControl *cursorControl, IMeshCache *cache, gui::IGUIEnvironment *guiEnvironment)
    : m_unk_14(driver), m_unk_18(driver),
      m_batchDriver(new video::CBatchDriver(driver->getDevice()->m_creationParameters.m_unk_40, driver->getDevice()->m_creationParameters.m_unk_44, driver)),
      m_unk_20(fileSystem), m_iguiEnvironment(guiEnvironment), m_cursorControl(cursorControl), m_sceneCollisionManager(0),
      m_cameraSceneNode(0), m_unk_E8(0.0f, 0.0f, 0.0f), m_ambientLight(0.0f, 0.0f, 0.0f, 0.0f), m_attributes(0),
      m_meshCache(reinterpret_cast<CMeshCache *>(cache)), m_unk_160(ESNRP_9),
      m_unk_164(L"irr_scene"), m_unk_168(L"node"), m_unk_16C(L"type"),
      m_unk_174(0.0f), m_unk_1A8(true), m_unk_1A9(true), m_unk_1AA(false)
{
    m_unk_14->setClearStencil(SHADER_VERSION_OPTION);

    m_name = new CSceneManagerRootNode(this);
    m_unk_8.push_back(*m_name);
    m_unk_170 = true;

    if (m_unk_14)
        m_unk_14->grab();
    if (m_cursorControl)
        m_cursorControl->grab();
    if (m_iguiEnvironment)
        m_iguiEnvironment->grab();

    // create the mesh cache if there is none
    if (!m_meshCache)
        m_meshCache = new CMeshCache(driver);
    else
        m_meshCache->grab();

    m_sceneCollisionManager = new CSceneCollisionManager(this, m_unk_14);

    m_unk_B4.push_back(new CColladaBinaryFileLoader(this, m_unk_20));

    ISceneNodeFactory *factory = new CDefaultSceneNodeFactory(this, m_cursorControl, m_unk_20);
    registerSceneNodeFactory(factory);
    factory->drop();

    ISceneNodeAnimatorFactory *animatorFactory = new CDefaultSceneNodeAnimatorFactory(this, m_cursorControl);
    registerSceneNodeAnimatorFactory(animatorFactory);
    animatorFactory->drop();

    setShadowColor(video::SColor(150, 0, 0, 0));
}

CSceneManager::~CSceneManager()
{
    clearDeletionList();

    if (m_cursorControl)
        m_cursorControl->drop();
    if (m_sceneCollisionManager)
        m_sceneCollisionManager->drop();
    if (m_iguiEnvironment)
        m_iguiEnvironment->drop();

    for (unsigned int i = 0; i < m_unk_B4.size(); ++i)
        m_unk_B4[i]->drop();

    if (m_cameraSceneNode)
        m_cameraSceneNode->drop();
    m_cameraSceneNode = 0;

    if (m_meshCache)
        m_meshCache->drop();

    for (unsigned int i = 0; i < m_unk_CC.size(); ++i)
        m_unk_CC[i]->drop();
    for (unsigned int i = 0; i < m_unk_D8.size(); ++i)
        m_unk_D8[i]->drop();

    m_unk_8.clear();
    m_name->drop();
    m_unk_190.resize(0);

    if (m_batchDriver)
        m_batchDriver->drop();
    if (m_unk_18)
        m_unk_18->drop();

    collada::CParticleSystemSceneNode::deleteSharedBuffer();
    collada::CGlitchNewParticleSystemSceneNode::deleteSharedBuffer();
}

static inline char toLower(char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 'a' - 'A';
    return c;
}

// The mesh with this name, loaded with the first loader that can read the file
static inline char &stringcCharRef(core::stringc &s, unsigned int i)
{
    return s.begin()[i];
}

boost::intrusive_ptr<IAnimatedMesh> CSceneManager::getMesh(const char *fileName)
{
    boost::intrusive_ptr<IAnimatedMesh> mesh = m_meshCache->getMeshByFilename(fileName);
    if (mesh)
        return mesh;

    io::IReadFile *file = m_unk_20->createAndOpenFile(fileName);
    if (!file) {
        os::Printer::log("Could not load mesh, because file could not be opened.", fileName, ELOGL_3);
        return 0;
    }

    core::stringc name = fileName;
    for (unsigned int i = 0; isLess(i, name.size()); ++i) {
        char c = stringcCharRef(name, i);
        stringcCharRef(name, i) = toLower(c);
    }

    for (int i = static_cast<int>(m_unk_B4.size()) - 1; i >= 0; --i) {
        if (m_unk_B4[i]->isALoadableFileExtension(name.c_str())) {
            file->seek(0);
            mesh = m_unk_B4[i]->createMesh(file);
            if (mesh) {
                m_meshCache->addMesh(fileName, mesh);
                break;
            }
        }
    }
    file->drop();

    if (!mesh)
        os::Printer::log("Could not load mesh, file format seems to be unsupported", fileName, ELOGL_3);
    else
        os::Printer::log("Loaded mesh", fileName, ELOGL_1);
    return mesh;
}

inline ISceneNode *CSceneManager::getRootSceneNode()
{
    return m_name;
}

void CSceneManager::setActiveCamera(ICameraSceneNode *camera)
{
    if (m_cameraSceneNode == camera)
        return;
    if (camera)
        camera->grab();
    if (m_cameraSceneNode)
        m_cameraSceneNode->drop();
    m_cameraSceneNode = static_cast<CCameraSceneNode *>(camera);
    m_unk_1A9 = true;
}

void CSceneManager::drawAll(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes)
{
    drawInit(m_unk_14);
    setupCamera();
    registerSceneNodes(nodes);
    drawShadowReceivers();
    renderLists(m_unk_14);
    m_unk_160 = ESNRP_9;
    Stats.reset(&m_attributes);
}

void CSceneManager::drawAll(ISceneNode *node)
{
    drawInit(m_unk_18);
    setupCamera();
    registerSceneNodes(node);
    drawShadowReceivers();
    renderLists(m_unk_18);
    m_unk_160 = ESNRP_9;
    Stats.reset(&m_attributes);
}

void CSceneManager::clearDeletionList()
{
    if (m_unk_C0.empty())
        return;
    for (unsigned int i = 0; i < m_unk_C0.size(); ++i) {
        m_unk_C0[i]->remove();
        m_unk_C0[i]->drop();
    }
    m_unk_C0.clear();
}

bool CSceneManager::postEventFromUser(const SEvent &event)
{
    ICameraSceneNode *camera = m_cameraSceneNode;
    bool ret = false;
    if (camera) {
        ret = camera->onEvent(event);
    }
    return ret;
}

const char *CSceneManager::getSceneNodeTypeName(E_SCENE_NODE_TYPE type) const
{
    const char *name = 0;
    for (int i = static_cast<int>(m_unk_CC.size()) - 1; !name && i >= 0; --i)
        name = m_unk_CC[i]->getCreateableSceneNodeTypeName(type);
    return name;
}

const char *CSceneManager::getAnimatorTypeName(E_SCENE_NODE_ANIMATOR_TYPE type) const
{
    for (int i = 0;; ++i) {
        const unsigned int count = m_unk_D8.size();
        if (count <= i)
            return 0;
        const char *name = m_unk_D8[i]->getCreateableSceneNodeAnimatorTypeName(type);
        if (name)
            return name;
    }
}

ISceneNode *CSceneManager::getNextRenderedNode(void **data, int *layer) const
{
    if (data)
        *data = m_unk_A8.m_unk_4;
    if (layer)
        *layer = m_unk_A8.m_unk_8;
    return m_unk_A8.m_sceneNode;
}

bool CSceneManager::createMeshWriter(EMESH_WRITER_TYPE)
{
    return false;
}

void CSceneManager::registerSceneNodeFactory(ISceneNodeFactory *factory)
{
    if (factory) {
        factory->grab();
        m_unk_CC.push_back(factory);
    }
}

inline void CSceneManager::registerSceneNodeAnimatorFactory(ISceneNodeAnimatorFactory *factory)
{
    if (factory) {
        factory->grab();
        m_unk_D8.push_back(factory);
    }
}

void CSceneManager::setupCamera()
{
    m_unk_E8.set(0.0f, 0.0f, 0.0f);
    if (m_cameraSceneNode) {
        m_cameraSceneNode->onRegisterSceneNode();
        m_unk_E8 = m_cameraSceneNode->getAbsolutePosition();
    }
}

void CSceneManager::drawInit(video::IVideoDriver *driver)
{
    m_unk_14 = driver;
    m_attributes.io::CAttributes::setAttribute("drawn", 0);
    driver->setOption(0x80, m_attributes.io::CAttributes::getBool("Allow_ZWrite_On_Transparent"));
}

void CSceneManager::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *) const
{
    attributes->addString("Name", m_name->getName());
    attributes->addInt("Id", m_name->getID());
    attributes->addColorf("AmbientLight", m_ambientLight);
}

ISceneNode *CSceneManager::getSceneNodeFromUID(const char *uid, ISceneNode *start)
{
    if (!start)
        start = m_name;
    return start->getSceneNodeFromUID(uid);
}

void CSceneManager::update(float time, bool updateTimeOnly)
{
    if (time == USE_SYSTEM_TIME)
        time = os::Timer::getTime();
    else
        time += m_unk_174;
    m_unk_174 = time;

    const unsigned int now = static_cast<unsigned int>(time);
    if (updateTimeOnly)
        m_name->onUpdateTime(now);
    else
        m_name->onAnimate(now);
}

void CSceneManager::addToDeletionQueue(ISceneNode *node)
{
    if (!node)
        return;
    node->grab();
    m_unk_C0.push_back(node);
}

ISceneNode *CSceneManager::getSceneNodeFromName(const char *name, ISceneNode *start)
{
    if (!start)
        start = m_name;
    if (!strcasecmp(start->getName(), name))
        return start;
    for (ISceneNode::ChildList::iterator it = start->m_children.begin(); it != start->m_children.end(); ++it) {
        ISceneNode *node = getSceneNodeFromName(name, &*it);
        if (node)
            return node;
    }
    return 0;
}

bool CSceneManager::loadScene(const char *fileName, ISceneUserDataSerializer *userDataSerializer)
{
    bool result;
    io::IReadFile *file = m_unk_20->createAndOpenFile(fileName);
    if (!file) {
        os::Printer::log("Unable to open scene file", fileName, ELOGL_3);
        result = false;
    } else {
        result = loadScene(file, userDataSerializer);
        file->drop();
    }
    return result;
}

bool CSceneManager::saveScene(const char *fileName, ISceneUserDataSerializer *userDataSerializer)
{
    bool result = false;
    io::IWriteFile *file = m_unk_20->createAndWriteFile(fileName);
    if (file) {
        result = saveScene(file, userDataSerializer);
        file->drop();
    }
    return result;
}

void CSceneManager::getSceneNodesFromType(E_SCENE_NODE_TYPE type, std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes, ISceneNode *start)
{
    if (!start)
        start = m_name;
    if (start->getType() == type || type == ESNT_ANY)
        nodes.push_back(start);
    ISceneNode::ChildList &children = start->m_children;
    for (ISceneNode::ChildList::iterator it = children.begin(); it != children.end(); ++it)
        getSceneNodesFromType(type, nodes, &*it);
}

ISceneNode *CSceneManager::getSceneNodeFromType(E_SCENE_NODE_TYPE type, ISceneNode *start)
{
    if (!start)
        start = m_name;
    if (start->getType() == type || type == ESNT_ANY)
        return start;
    for (ISceneNode::ChildList::iterator it = start->m_children.begin(); start->m_children.end() != it; ++it) {
        ISceneNode *node = getSceneNodeFromType(type, &*it);
        if (node)
            return node;
    }
    return 0;
}

ISceneNode *CSceneManager::getSceneNodeFromId(int id, ISceneNode *start)
{
    if (!start)
        start = m_name;
    if (start->getID() == id)
        return start;
    for (ISceneNode::ChildList::iterator it = start->m_children.begin(); it != start->m_children.end(); ++it) {
        ISceneNode *node = getSceneNodeFromId(id, &*it);
        if (node)
            return node;
    }
    return 0;
}

// Registers a node with all its children; the children of a node that does not register itself are left out
void CSceneManager::registerSceneNodesCompile(ISceneNode *node)
{
    if (!node)
        node = m_name;

    ISceneNode::ChildList::iterator it = ISceneNode::ChildList::s_iterator_to(*node);
    ISceneNode *const top = node->getParent();
    ISceneNode *parent = top;
    ISceneNode::ChildList::iterator end = it;
    ++end;
    do {
        if ((it->m_unk_108 & 1) && it->onRegisterSceneNode()) {
            parent = &*it;
            end = parent->m_children.end();
            it = parent->m_children.begin();
        } else {
            ++it;
        }
        while (end == it && parent != top) {
            ISceneNode *next = parent->getParent();
            it = ISceneNode::ChildList::s_iterator_to(*parent);
            ++it;
            end = next->m_children.end();
            parent = next;
        }
    } while (parent != top);
}

void CSceneManager::registerSceneNodes(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes)
{
    for (std::vector<ISceneNode *, core::SAllocator<ISceneNode *> >::const_iterator it = nodes.begin(); it != nodes.end(); ++it)
        registerSceneNodes(*it);
}

void CSceneManager::registerSceneNodesCompile(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes)
{
    for (std::vector<ISceneNode *, core::SAllocator<ISceneNode *> >::const_iterator it = nodes.begin(); it != nodes.end(); ++it)
        registerSceneNodesCompile(*it);
}

ISceneNode *CSceneManager::addSceneNode(const char *typeName, ISceneNode *parent)
{
    if (!parent)
        parent = m_name;
    ISceneNode *node = 0;
    for (int i = static_cast<int>(m_unk_CC.size()) - 1; i >= 0 && !node; --i)
        node = m_unk_CC[i]->addSceneNode(typeName, parent);
    return node;
}

void CSceneManager::notifyHierarchyChanged()
{
    m_unk_1A8 = true;
    m_unk_1A9 = true;
}

bool CSceneManager::isCulled(const ISceneNode *node) const
{
    if (!m_unk_170)
        return false;
    const ICameraSceneNode *camera = m_cameraSceneNode;
    if (!camera)
        return false;

    switch (node->m_automaticCulling) {
    case ECT_BOX: {
        const core::aabbox3df &nodeBox = node->getTransformedBoundingBox();
        const core::aabbox3df box(nodeBox.MinEdge, nodeBox.MaxEdge);
        return !box.intersectsWithBox(camera->getViewFrustum().m_unk_6C);
    }
    case ECT_FRUSTUM_BOX: {
        const core::aabbox3df &box = node->getTransformedBoundingBox();
        return !camera->getViewFrustum().intersects(box);
    }
    case ECT_FRUSTUM_BOX_3: {
        const core::aabbox3df &box = node->getTransformedBoundingBox();
        return !camera->getViewFrustum().intersects3(box);
    }
    default:
        return false;
    }
}

// Like registerSceneNodesCompile, but leaves out what the camera cannot see
void CSceneManager::registerSceneNodes(ISceneNode *node)
{
    if (!node)
        node = m_name;

    ISceneNode::ChildList::iterator it = ISceneNode::ChildList::s_iterator_to(*node);
    ISceneNode *const top = node->getParent();
    ISceneNode *parent = top;
    ISceneNode::ChildList::iterator end = it;
    ++end;
    do {
        if ((it->m_unk_108 & 1) && !isCulled(&*it) && it->onRegisterSceneNode()) {
            parent = &*it;
            end = parent->m_children.end();
            it = parent->m_children.begin();
        } else {
            ++it;
        }
        while (end == it && parent != top) {
            ISceneNode *next = parent->getParent();
            it = ISceneNode::ChildList::s_iterator_to(*parent);
            ++it;
            end = next->m_children.end();
            parent = next;
        }
    } while (parent != top);
}

bool CSceneManager::isCulled(const core::aabbox3df &box, E_CULLING_TYPE culling) const
{
    const ICameraSceneNode *camera = m_cameraSceneNode;
    if (!camera)
        return false;

    bool visible;
    switch (culling) {
    case ECT_BOX:
        visible = box.intersectsWithBox(camera->getViewFrustum().m_unk_6C);
        break;
    case ECT_FRUSTUM_BOX:
        visible = camera->getViewFrustum().intersects(box);
        break;
    case ECT_FRUSTUM_BOX_3:
        visible = camera->getViewFrustum().intersects3(box);
        break;
    default:
        return false;
    }
    return !visible;
}

void CSceneManager::clear()
{
    m_name->removeAll();
    m_unk_90.clear();
}

// Draws the shadow receivers from the view of every target, upside down
void CSceneManager::drawShadowReceivers()
{
    if (!m_unk_90.empty() && !m_unk_30.empty()) {
        ICameraSceneNode *oldCamera = m_cameraSceneNode;
        oldCamera->grab();
        const video::SColor oldClearColor = m_unk_14->getClearColor();

        for (std::vector<boost::intrusive_ptr<IShadowReceiverTarget>, core::SAllocator<boost::intrusive_ptr<IShadowReceiverTarget> > >::iterator it = m_unk_90.begin(); it != m_unk_90.end(); ++it) {
            IShadowReceiverTarget *target = it->get();
            const video::SColor clearColor = target->m_color;
            m_unk_14->setClearColor(clearColor);
            CCameraSceneNode *camera = target->m_cameraSceneNode;
            setActiveCamera(camera);
            target->begin(m_unk_14);

            const int passCount = target->getPassCount();
            for (int pass = 0; pass < passCount; ++pass) {
                target->setupPass(pass);
                camera->updateAbsolutePosition(false);
                camera->recalculateMatrices();
                core::matrix4 projection = camera->getProjectionMatrix();
                projection.M[0] = -projection.M[0];
                projection.M[4] = -projection.M[4];
                projection.M[8] = -projection.M[8];
                projection.M[12] = -projection.M[12];
                camera->setProjectionMatrix(projection);
                camera->render(0);

                target->beginPass(m_unk_14);
                m_unk_14->clearBuffers(3);
                renderList(ESNRP_7, m_unk_30, pass == passCount - 1, true);
                target->endPass(m_unk_14);
            }
        }

        m_unk_14->setClearColor(oldClearColor);
        setActiveCamera(oldCamera);
        oldCamera->drop();
    }
}

CSceneManager *CSceneManager::createNewSceneManager(bool cloneContent)
{
    CSceneManager *manager = new CSceneManager(m_unk_14, m_unk_20, m_cursorControl, reinterpret_cast<IMeshCache *>(m_meshCache), m_iguiEnvironment);
    if (cloneContent) {
        manager->m_name->drop();
        manager->m_name = static_cast<CEmptySceneNode *>(m_name->clone());
    }
    return manager;
}

// Draws the nodes into the batch mesh of the batch node
CBatchSceneNode *CSceneManager::compileInternal(ISceneNode *node, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback)
{
    if (!batchNode)
        batchNode = new CBatchSceneNode(-1);

    SDefaultSegmentCompileCallback segmentCompileCallback(batchNode, this, segmentCallback);
    SDefaultEndOfBatchCallback endOfBatchCallback(batchNode, &segmentCompileCallback, m_unk_18, static_cast<video::E_BUFFER_USAGE>(4));
    m_batchDriver->m_unk_20C = &endOfBatchCallback;
    m_batchDriver->m_unk_210 = &segmentCompileCallback;
    m_batchDriver->m_splitSegmentChoiceCallback = splitCallback;
    m_batchDriver->initBuffer();

    drawInit(m_batchDriver);
    if (!m_unk_1AA) {
        m_unk_1AA = true;
        registerSceneNodesCompile(node);
        m_unk_1AA = false;
    } else {
        registerSceneNodesCompile(node);
    }
    renderLists(m_batchDriver);
    m_batchDriver->flush();
    endOfBatchCallback.finalize();
    batchNode->setup(isStatic, m_unk_18);

    m_unk_14 = m_unk_18;
    m_batchDriver->releaseBuffer();
    return batchNode;
}

void CSceneManager::compile(ISceneNode *node, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback, unsigned int maxSegmentSize)
{
    video::CBatchDriver *driver = m_batchDriver;
    driver->m_unk_234 = maxSegmentSize;
    driver->m_unk_238 = true;
    compileInternal(node, batchNode, isStatic, segmentCallback, splitCallback);
}

void CSceneManager::compile(ISceneNode *node, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback, core::vector3df segmentExtent)
{
    video::CBatchDriver *driver = m_batchDriver;
    driver->m_unk_228 = segmentExtent;
    driver->m_unk_238 = false;
    compileInternal(node, batchNode, isStatic, segmentCallback, splitCallback);
}

CBatchSceneNode *CSceneManager::compileInternal(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback)
{
    if (!batchNode)
        batchNode = new CBatchSceneNode(-1);

    SDefaultSegmentCompileCallback segmentCompileCallback(batchNode, this, segmentCallback);
    SDefaultEndOfBatchCallback endOfBatchCallback(batchNode, &segmentCompileCallback, m_unk_18, static_cast<video::E_BUFFER_USAGE>(4));
    m_batchDriver->m_unk_20C = &endOfBatchCallback;
    m_batchDriver->m_unk_210 = &segmentCompileCallback;
    m_batchDriver->m_splitSegmentChoiceCallback = splitCallback;
    m_batchDriver->initBuffer();

    drawInit(m_batchDriver);
    if (!m_unk_1AA) {
        m_unk_1AA = true;
        registerSceneNodesCompile(nodes);
        m_unk_1AA = false;
    } else {
        registerSceneNodesCompile(nodes);
    }
    renderLists(m_batchDriver);
    m_batchDriver->flush();
    endOfBatchCallback.finalize();
    batchNode->setup(isStatic, m_unk_18);

    m_unk_14 = m_unk_18;
    m_batchDriver->releaseBuffer();
    return batchNode;
}

void CSceneManager::compile(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback, unsigned int maxSegmentSize)
{
    video::CBatchDriver *driver = m_batchDriver;
    driver->m_unk_234 = maxSegmentSize;
    driver->m_unk_238 = true;
    compileInternal(nodes, batchNode, isStatic, segmentCallback, splitCallback);
}

void CSceneManager::compile(const std::vector<ISceneNode *, core::SAllocator<ISceneNode *> > &nodes, CBatchSceneNode *batchNode, bool isStatic, ISegmentCompileCallback *segmentCallback, ISplitSegmentChoiceCallback *splitCallback, core::vector3df segmentExtent)
{
    video::CBatchDriver *driver = m_batchDriver;
    driver->m_unk_228 = segmentExtent;
    driver->m_unk_238 = false;
    compileInternal(nodes, batchNode, isStatic, segmentCallback, splitCallback);
}

// Puts a node into the render list of its pass; false if it is not drawn
unsigned int CSceneManager::registerNodeForRendering(ISceneNode *node, const boost::intrusive_ptr<video::CMaterial> &material, void *data, E_SCENE_NODE_RENDER_PASS pass, const core::vector3df *position, int layer)
{
    bool taken = true;

    switch (pass) {
    case ESNRP_0: // cameras, every one once
        for (unsigned int i = 0, count = m_unk_3C.size(); i != count; ++i) {
            if (m_unk_3C[i].m_sceneNode == node) {
                taken = false;
                break;
            }
        }
        if (taken)
            m_unk_3C.push_back(SUnsortedNodeEntry(node, data));
        break;
    case ESNRP_1: // lights
        m_unk_48.push_back(SDistanceNodeEntry(node, m_unk_E8, data));
        break;
    case ESNRP_2: // sky boxes
        m_unk_6C.push_back(SUnsortedNodeEntry(node, data));
        break;
    case ESNRP_4: // solid
        m_unk_78.push_back(SDefaultNodeEntry(node, material, data, layer));
        break;
    case ESNRP_8: // transparent
        if (m_unk_1AA)
            m_unk_78.push_back(SDefaultNodeEntry(node, material, data, layer));
        else
            m_unk_84.push_back(STransparentNodeEntry(node, m_unk_E8, material, data, position, layer));
        break;
    case ESNRP_3: // the material decides
        if (material) {
            if (material->getBlendEnable() && !m_unk_1AA) {
                m_unk_84.push_back(STransparentNodeEntry(node, m_unk_E8, material, data, position, layer));
                break;
            }
        }
        m_unk_78.push_back(SDefaultNodeEntry(node, material, data, layer));
        break;
    case ESNRP_5: // shadow volumes
        m_unk_54.push_back(SRenderDataSortNodeEntry(node, data));
        break;
    case ESNRP_6:
        m_unk_60.push_back(SRenderDataSortNodeEntry(node, data));
        break;
    case ESNRP_7: // shadow receivers
        m_unk_30.push_back(SUnsortedNodeEntry(node, data));
        break;
    default:
        taken = false;
        break;
    }

    ++Stats.calls;
    if (taken)
        return true;
    ++Stats.culled;
    return false;
}

void CSceneManager::renderLists(video::IVideoDriver *driver)
{
    renderList(ESNRP_0, m_unk_3C, true, false);

    // the nearest lights only
    driver->deleteAllDynamicLights();
    reinterpret_cast<GlobalParameters *>(driver->m_globalMaterialParameterManager)->setParameter(driver->m_unk_10E, 0, m_ambientLight);
    if (m_unk_48.size() > 1)
        core::heapsort(&m_unk_48[0], m_unk_48.size());
    m_unk_48.resize(core::min_<unsigned int>(driver->m_unk_14, m_unk_48.size()));
    renderList(ESNRP_1, m_unk_48, true, false);

    renderList(ESNRP_2, m_unk_6C, true, false);

    if (m_unk_78.size() > 1)
        core::heapsort(&m_unk_78[0], m_unk_78.size());
    renderList(ESNRP_4, m_unk_78, true, false);

    // the shadow volumes change the stencil buffer only
    const unsigned char shadowCount = m_unk_54.size();
    driver->setColorMask(false, false, false, false);
    if (shadowCount > 1)
        core::heapsort(&m_unk_54[0], m_unk_54.size());
    renderList(ESNRP_5, m_unk_54, true, false);
    driver->setColorMask(true, true, true, true);
    if (shadowCount) {
        IShadowVolumeSceneNode::Material->setTechnique(IShadowVolumeSceneNode::TechniqueDraw);
        driver->setMaterial(IShadowVolumeSceneNode::Material, 0);
        driver->drawFullScreenQuad(m_color);
    }

    const int count = m_unk_60.size();
    if (static_cast<unsigned char>(count) > 1)
        core::heapsort(&m_unk_60[0], count);
    renderList(ESNRP_6, m_unk_60, true, false);

    if (m_unk_84.size() > 1)
        core::heapsort(&m_unk_84[0], m_unk_84.size());
    renderList(ESNRP_8, m_unk_84, true, false);

    clearDeletionList();
}

void CSceneManager::writeSceneNode(io::IXMLWriter *writer, const ISceneNode *node, ISceneUserDataSerializer *userDataSerializer)
{
    const int isSkipped = !writer || !node || node->isDebugObject();
    if (isSkipped)
        return;

    const wchar_t *name;
    const ISceneNode *root = m_name;
    if (node == root) {
        name = m_unk_164.c_str();
        writer->writeElement(name, false);
    } else {
        name = m_unk_168.c_str();
        writer->writeElement(name, false, m_unk_16C.c_str(), core::stringc2stringw(getSceneNodeTypeName(node->getType())).c_str());
    }
    writer->writeLineBreak();
    writer->writeLineBreak();

    // the properties
    io::IAttributes *attributes = m_unk_20->createEmptyAttributes(m_unk_14);
    node->serializeAttributes(attributes, 0);
    if (attributes->getAttributeCount() != 0) {
        io::CXMLAttributesWriter attributesWriter(writer, true, 0);
        attributesWriter.write(attributes);
        writer->writeLineBreak();
    }

    // the materials
    if (node->getMaterialCount() && m_unk_14) {
        const wchar_t *materialElement = L"materials";
        writer->writeElement(materialElement);
        writer->writeLineBreak();
        for (unsigned int i = 0; i < node->getMaterialCount(); ++i) {
            // the materials of this engine have no attributes
        }
        writer->writeClosingTag(materialElement);
        writer->writeLineBreak();
    }

    // the animators
    if (!node->getAnimators().empty()) {
        const wchar_t *animatorElement = L"animators";
        writer->writeElement(animatorElement);
        writer->writeLineBreak();
        std::list<ISceneNodeAnimator *, core::SAllocator<ISceneNodeAnimator *> >::const_iterator it = node->getAnimators().begin();
        for (; node->getAnimators().end() != it; ++it) {
            attributes->clear();
            attributes->addString("Type", getAnimatorTypeName((*it)->getType()));
            (*it)->serializeAttributes(attributes, 0);
            io::CXMLAttributesWriter attributesWriter(writer, true, 0);
            attributesWriter.write(attributes);
        }
        writer->writeClosingTag(animatorElement);
        writer->writeLineBreak();
    }

    // the data of the game
    if (userDataSerializer) {
        io::IAttributes *userData = userDataSerializer->createUserData(node);
        if (userData) {
            const wchar_t *userDataElement = L"userData";
            writer->writeLineBreak();
            writer->writeElement(userDataElement);
            writer->writeLineBreak();
            io::CXMLAttributesWriter attributesWriter(writer, true, 0);
            attributesWriter.write(userData);
            writer->writeClosingTag(userDataElement);
            writer->writeLineBreak();
            writer->writeLineBreak();
            userData->drop();
        }
    }

    ISceneNode::ChildList::const_iterator it = node->getChildren().begin();
    for (; node->getChildren().end() != it; ++it)
        writeSceneNode(writer, &*it, userDataSerializer);

    attributes->drop();
    writer->writeClosingTag(name);
    writer->writeLineBreak();
    writer->writeLineBreak();
}

bool CSceneManager::saveScene(io::IWriteFile *file, ISceneUserDataSerializer *userDataSerializer)
{
    if (!file)
        return false;
    io::IXMLWriter *writer = m_unk_20->createXMLWriter(file);
    if (!writer)
        return false;
    writer->writeXMLHeader();
    writeSceneNode(writer, m_name, userDataSerializer);
    writer->drop();
    return true;
}

void CSceneManager::readUserData(io::IIrrXMLReader<wchar_t, IReferenceCounted> *reader, ISceneNode *node, ISceneUserDataSerializer *userDataSerializer)
{
    while (reader->read()) {
        const wchar_t *name = reader->getNodeName();
        switch (reader->getNodeType()) {
        case io::EXN_ELEMENT_END:
            if (core::stringw(L"userData") == name)
                return;
            break;
        case io::EXN_ELEMENT:
            if (core::stringw(L"attributes") == name) {
                io::IAttributes *attributes = m_unk_20->createEmptyAttributes(m_unk_14);
                io::CXMLAttributesReader attributesReader(reader, false, 0);
                attributesReader.read(attributes);
                if (node && userDataSerializer)
                    userDataSerializer->onReadUserData(node, attributes);
                attributes->drop();
            }
            break;
        default:
            break;
        }
    }
}

void CSceneManager::readAnimators(io::IIrrXMLReader<wchar_t, IReferenceCounted> *reader, ISceneNode *node)
{
    while (reader->read()) {
        const wchar_t *name = reader->getNodeName();
        switch (reader->getNodeType()) {
        case io::EXN_ELEMENT_END:
            if (core::stringw(L"animators") == name)
                return;
            break;
        case io::EXN_ELEMENT:
            if (core::stringw(L"attributes") == name) {
                io::IAttributes *attributes = m_unk_20->createEmptyAttributes(m_unk_14);
                io::CXMLAttributesReader attributesReader(reader, false, 0);
                attributesReader.read(attributes);
                if (node) {
                    core::stringc typeName = attributes->getString("Type");
                    ISceneNodeAnimator *animator = 0;
                    for (int i = 0; i < static_cast<int>(m_unk_D8.size()) && !animator; ++i)
                        animator = m_unk_D8[i]->createSceneNodeAnimator(typeName.c_str(), node);
                    if (animator) {
                        animator->deserializeAttributes(attributes, 0);
                        animator->drop();
                    }
                }
                attributes->drop();
            }
            break;
        default:
            break;
        }
    }
}

void CSceneManager::readMaterials(io::IIrrXMLReader<wchar_t, IReferenceCounted> *reader, ISceneNode *node)
{
    while (reader->read()) {
        const wchar_t *name = reader->getNodeName();
        switch (reader->getNodeType()) {
        case io::EXN_ELEMENT_END:
            if (core::stringw(L"materials") == name)
                return;
            break;
        case io::EXN_ELEMENT:
            if (core::stringw(L"attributes") == name) {
                io::IAttributes *attributes = m_unk_20->createEmptyAttributes(m_unk_14);
                io::CXMLAttributesReader attributesReader(reader, false, 0);
                attributesReader.read(attributes);
                if (node)
                    node->getMaterialCount();
                attributes->drop();
            }
            break;
        default:
            break;
        }
    }
}

void CSceneManager::readSceneNode(io::IIrrXMLReader<wchar_t, IReferenceCounted> *reader, ISceneNode *parent, ISceneUserDataSerializer *userDataSerializer)
{
    if (!reader)
        return;

    ISceneNode *node = 0;
    if (!parent && m_unk_164 == reader->getNodeName()) {
        node = m_name;
    } else if (parent && m_unk_168 == reader->getNodeName()) {
        // find the node type and create it
        core::stringc typeName = core::stringw2stringc(reader->getAttributeValue(m_unk_16C.c_str()));
        for (int i = static_cast<int>(m_unk_CC.size()) - 1; i >= 0 && !node; --i)
            node = m_unk_CC[i]->addSceneNode(typeName.c_str(), parent);
        if (!node)
            os::Printer::log("Could not create scene node of unknown type", typeName.c_str(), ELOGL_1);
    }

    while (reader->read()) {
        bool endReached = false;
        switch (reader->getNodeType()) {
        case io::EXN_ELEMENT_END:
            if (m_unk_168 == reader->getNodeName() || m_unk_164 == reader->getNodeName())
                endReached = true;
            break;
        case io::EXN_ELEMENT:
            if (core::stringw(L"attributes") == reader->getNodeName()) {
                io::IAttributes *attributes = m_unk_20->createEmptyAttributes(m_unk_14);
                io::CXMLAttributesReader attributesReader(reader, true, 0);
                attributesReader.read(attributes);
                if (node)
                    node->deserializeAttributes(attributes, 0);
                attributes->drop();
            } else if (core::stringw(L"materials") == reader->getNodeName()) {
                readMaterials(reader, node);
            } else if (core::stringw(L"animators") == reader->getNodeName()) {
                readAnimators(reader, node);
            } else if (core::stringw(L"userData") == reader->getNodeName()) {
                readUserData(reader, node, userDataSerializer);
            } else if (m_unk_168 == reader->getNodeName() || m_unk_164 == reader->getNodeName()) {
                readSceneNode(reader, node, userDataSerializer);
            } else {
                os::Printer::log("Found unknown element in irrlicht scene file", core::stringw2stringc(reader->getNodeName()).c_str(), ELOGL_1);
            }
            break;
        default:
            break;
        }
        if (endReached)
            break;
    }

    if (node && userDataSerializer)
        userDataSerializer->onCreateNode(node);
}

bool CSceneManager::loadScene(io::IReadFile *file, ISceneUserDataSerializer *userDataSerializer)
{
    if (!file) {
        os::Printer::log("Unable to open scene file", ELOGL_3);
        return false;
    }
    io::IIrrXMLReader<wchar_t, IReferenceCounted> *reader = m_unk_20->createXMLReader(file);
    if (!reader) {
        os::Printer::log("Scene is not a valid XML file", file->getFileName(), ELOGL_3);
        return false;
    }
    while (reader->read())
        readSceneNode(reader, 0, userDataSerializer);
    reader->drop();
    return true;
}

void CSceneManager::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *)
{
    getRootSceneNode()->setName(attributes->getString("Name"));
    getRootSceneNode()->setID(attributes->getInt("Id"));
    m_ambientLight = attributes->getColorf("AmbientLight");

    getRootSceneNode()->setPosition(core::vector3df(0.0f, 0.0f, 0.0f));
    getRootSceneNode()->setRotation(core::quaternion(0.0f, 0.0f, 0.0f, 1.0f));
    getRootSceneNode()->setScale(core::vector3df(1.0f, 1.0f, 1.0f));
    getRootSceneNode()->setVisible(true);
    getRootSceneNode()->setAutomaticCulling(ECT_FALSE);
    getRootSceneNode()->setIsDebugObject(false);
    getRootSceneNode()->updateAbsolutePosition(false);
}

video::CPrimitiveStream CAppendMeshBuffer::getConfiguredPrimitiveStream(const boost::intrusive_ptr<video::IBuffer> &indexBuffer) const
{
    return video::CPrimitiveStream(indexBuffer, 0, m_unk_38 / m_unk_40, 0, m_unk_30 / m_unk_3C, 1, 6);
}

boost::intrusive_ptr<video::CVertexStreams> CAppendMeshBuffer::allocateConfiguredVertexStreams(const boost::intrusive_ptr<video::IBuffer> &vertexBuffer) const
{
    unsigned int streamMask = 0;
    for (std::vector<unsigned char, core::SAllocator<unsigned char> >::const_iterator it = m_unk_58.begin(); it != m_unk_58.end(); ++it)
        streamMask |= 1 << *it;

    boost::intrusive_ptr<video::CVertexStreams> streams = video::CVertexStreams::allocate(streamMask);
    std::vector<video::SVertexStreamData> streamData(m_unk_58.size(), video::SVertexStreamData(boost::intrusive_ptr<video::IBuffer>(), 0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(0xff), 0, 0));
    for (std::vector<unsigned char, core::SAllocator<unsigned char> >::const_iterator it = m_unk_58.begin(); it != m_unk_58.end(); ++it) {
        const video::SVertexStream &source = m_unk_8->getStreams()[*it];
        video::SVertexStreamData data(vertexBuffer, source.m_unk_4, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(source.m_unk_A), source.m_unk_C, source.m_unk_E);
        streams->setStream(streams->getStream(static_cast<video::E_VERTEX_ATTRIBUTE>(source.m_unk_8), streams->getStreams(), streams->m_unk_10), data, false);
    }
    streams->m_data = m_unk_30 / m_unk_3C;
    return streams;
}

void SDefaultSegmentCompileCallback::operator()(CBatchMesh *, void *, const SCompileInfo &info)
{
    CBatchMesh *mesh = m_unk_4->m_batchMesh.get();
    if (m_unk_10 == -1)
        m_unk_10 = mesh->addBatch();

    const int segment = mesh->addSegment(info.m_primitiveStream->m_unk_10 - info.m_primitiveStream->m_unk_C,
                                         info.m_primitiveStream->getPrimitiveCount() * 3, m_unk_8->m_unk_9C.m_sceneNode->getRenderingLayer());
    if (info.m_meshBuffer && info.m_meshBuffer->m_unk_28) {
        const core::aabbox3df &box = m_unk_8->m_unk_9C.m_sceneNode->getBoundingBox();
        mesh->getSegment(segment).setSourceBuffer(info.m_meshBuffer.get(), &box);
    }
    if (m_unk_C) {
        SCompileInfo nodeInfo = info;
        nodeInfo.m_sceneManager = m_unk_8;
        (*m_unk_C)(mesh, reinterpret_cast<void *>(segment), nodeInfo);
    }
}

// Copies the finished batch into buffers of its own and keeps its material until finalize
void SDefaultEndOfBatchCallback::operator()(const CAppendMeshBuffer &meshBuffer, const boost::intrusive_ptr<video::CMaterial> &material)
{
    boost::intrusive_ptr<video::IBuffer> vertexBuffer = m_unk_C->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), m_unk_10, meshBuffer.m_unk_30, new char[meshBuffer.m_unk_30], true);
    boost::intrusive_ptr<video::IBuffer> indexBuffer = m_unk_C->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), static_cast<video::E_BUFFER_USAGE>(4), meshBuffer.m_unk_38, new char[meshBuffer.m_unk_38], true);

    void *vertices = const_cast<Vertex *>(vertexBuffer->map(static_cast<video::E_BUFFER_MAP_ACCESS>(4)));
    void *indices = const_cast<Vertex *>(indexBuffer->map(static_cast<video::E_BUFFER_MAP_ACCESS>(4)));
    meshBuffer.copyVertexData(vertices);
    meshBuffer.copyIndexData(indices);
    vertexBuffer->unmap();
    indexBuffer->unmap();

    boost::intrusive_ptr<video::CVertexStreams> vertexStreams = meshBuffer.allocateConfiguredVertexStreams(vertexBuffer);
    video::CPrimitiveStream primitiveStream;
    primitiveStream = meshBuffer.getConfiguredPrimitiveStream(indexBuffer);
    boost::intrusive_ptr<CMeshBuffer> buffer(new CMeshBuffer(vertexStreams, primitiveStream));

    SBatchConfig config;
    config.m_unk_0 = material->clone(core::randomString(14).c_str());
    config.m_unk_4 = material->m_unk_4->getRenderPass(material->getTechnique(), 0).getRenderState();
    material->getTechnique(); // the other render state is empty
    config.m_referenceCounted = buffer;
    m_unk_14[m_unk_8->m_unk_10] = config;
    m_unk_8->m_unk_10 = -1;
}

// Makes a material with a renderer of its own for every batch
void SDefaultEndOfBatchCallback::finalize()
{
    video::CMaterialRendererManager *rendererManager = m_unk_C->m_unk_B4;
    for (std::map<unsigned int, SBatchConfig>::iterator it = m_unk_14.begin(); it != m_unk_14.end(); ++it) {
        const unsigned int batch = it->first;
        SBatchConfig &config = it->second;
        const boost::intrusive_ptr<video::CMaterialRenderer> sourceRenderer = config.m_unk_0->m_unk_4;
        const video::SRenderPass &sourcePass = sourceRenderer->getRenderPass(config.m_unk_0->getTechnique(), 0);
        const boost::intrusive_ptr<const video::IShader> &shader = reinterpret_cast<const boost::intrusive_ptr<const video::IShader> &>(sourcePass.m_shader);

        core::stringc name = core::randomString(20);
        rendererManager->beginMaterialRenderer(name.c_str(), true);
        rendererManager->beginTechnique("ZeTechnique", true);
        rendererManager->addRenderPass(shader, config.m_unk_4, config.m_unk_24);
        rendererManager->endTechnique(true, sourceRenderer->getBindedLightCount(config.m_unk_0->getTechnique(), 0));
        rendererManager->endMaterialRenderer();

        const unsigned short id = rendererManager->getId(name.c_str());
        boost::intrusive_ptr<video::CMaterialRenderer> renderer = rendererManager->get(id);
        reinterpret_cast<RendererParameters *>(renderer.get())->initParametersToIdentity();
        boost::intrusive_ptr<video::CMaterial> material = rendererManager->getMaterialInstance(id, false);
        config.m_unk_0->getTechnique();
        material->getTechnique();
        core::copyMaterialParameters(material, config.m_unk_0);
        m_unk_4->m_batchMesh->setBuffer(batch, config.m_referenceCounted, material);
    }
}

} }
