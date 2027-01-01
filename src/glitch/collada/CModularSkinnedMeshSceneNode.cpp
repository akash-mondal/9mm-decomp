#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CModularSkinnedMeshSceneNode.h"
#include "glitch/collada/CModularSkinnedMesh.h"
#include "glitch/collada/ISkinnedMesh.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <vector>

namespace glitch {
namespace collada {
namespace {
inline CModularSkinnedMesh *getModularMesh(const boost::intrusive_ptr<IMesh> &mesh)
{
    return static_cast<CModularSkinnedMesh *>(mesh.get());
}
}
}
}

namespace glitch {
namespace collada {
CSkinnedMeshSceneNode::~CSkinnedMeshSceneNode()
{
}
}
}

namespace glitch {
namespace collada {
const core::matrix4 &CSkinnedMeshSceneNode::getAbsoluteTransformation() const
{
    const ISkinnedMesh *mesh = static_cast<const ISkinnedMesh *>(m_mesh.get());
    if (mesh->m_isSkinningEnabled)
        return core::IdentityMatrix;
    if (mesh->m_unk_14 & 1)
        return core::IdentityMatrix;
    m_unk_120 = mesh->getTransform(m_absoluteTransformation);
    return m_unk_120;
}
}
}

namespace glitch {
namespace collada {
void CSkinnedMeshSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    scene::ISceneNode::deserializeAttributes(in, options);
}
}
}

namespace glitch {
namespace collada {
void CSkinnedMeshSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    scene::ISceneNode::serializeAttributes(out, options);
}
}
}

namespace glitch {
namespace collada {
void CModularSkinnedMeshSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    scene::ISceneNode::deserializeAttributes(in, options);
    for (int category = 0; category < getModularMesh(m_mesh)->getCategoryCount(); ++category) {
        const int module = getModularMesh(m_mesh)->getModuleId(in->getEnum(getModularMesh(m_mesh)->getCategoryName(category)));
        getModularMesh(m_mesh)->setCategoryModule(category, module, true);
    }
}
}
}

namespace glitch {
namespace collada {
void CModularSkinnedMeshSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    scene::ISceneNode::serializeAttributes(out, options);
    std::vector<const char *, core::SAllocator<const char *> > names;
    for (int category = 0; category < getModularMesh(m_mesh)->getCategoryCount(); ++category) {
        names.clear();
        for (int module = 0; module < getModularMesh(m_mesh)->getCategoryModuleCount(category); ++module)
            names.push_back(getModularMesh(m_mesh)->getModuleName(category, module));
        names.push_back("not used (-1)");
        names.push_back(0);
        out->addEnum(getModularMesh(m_mesh)->getCategoryName(category), getModularMesh(m_mesh)->getCurrentModuleId(category), &names[0]);
    }
}
}
}

namespace glitch {
namespace collada {
CModularSkinnedMeshSceneNode::CModularSkinnedMeshSceneNode(const boost::intrusive_ptr<IMesh> &mesh, SNode *node, int id, const core::vector3df &position, const core::quaternion &rotation, const core::vector3df &scale)
    : CSkinnedMeshSceneNode(mesh, node, id, position, rotation, scale)
{
}
}
}

namespace glitch {
namespace collada {
scene::E_SCENE_NODE_TYPE CModularSkinnedMeshSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x4d656164);
}
}
}
