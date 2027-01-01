// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/CCameraSceneNode.h"
#include "glitch/collada/CLightSceneNode.h"
#include "glitch/collada/CMorphingMesh.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CSkinnedMesh.h"
#include "glitch/collada/IParticleSystemSceneNode.h"
#include "glitch/collada/SCamera.h"
#include "glitch/collada/SMaterial.h"
#include "glitch/core/dual_quaternion.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/res/String.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"
#include <string.h>

namespace glitch { namespace collada {

namespace {

const unsigned int ObjectTypeMaterial = 0x10;

template<typename T> inline video::detail::IMaterialParameters<T, ISharedMemoryBlockHeader<T> > *getParameters(T *owner)
{
	return reinterpret_cast<video::detail::IMaterialParameters<T, ISharedMemoryBlockHeader<T> > *>(owner);
}

}

CRootSceneNode::~CRootSceneNode()
{
	removeAll();
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::getMaterial(const char *name, video::IVideoDriver *driver)
{
	boost::intrusive_ptr<video::CMaterial> material = hasMaterial(name);
	if (!material && driver)
		material = addMaterial(name, driver);
	return material;
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::addMaterial(const char *name, video::IVideoDriver *driver)
{
	unsigned int type = ObjectTypeMaterial;
	void *const object = m_colladaDatabase.find(name, type);
	if (object && type == ObjectTypeMaterial)
		return addMaterial(static_cast<SMaterial *>(object), driver);
	return 0;
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::getMaterial(SMaterial *source, video::IVideoDriver *driver)
{
	boost::intrusive_ptr<video::CMaterial> material = hasMaterial(source->m_unk_0);
	if (!material && driver)
		material = addMaterial(source, driver);
	return material;
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::addMaterial(SMaterial *source, video::IVideoDriver *driver)
{
	boost::intrusive_ptr<video::CMaterial> material = m_colladaDatabase.constructMaterial(driver, source, this);
	if (material)
		m_unk_160.push_back(SMaterialInfo(source, material));
	return material;
}

void CRootSceneNode::onPostLoad()
{
	attachSkin();
	attachCameras();
	attachParticleSystems();
	updateAbsolutePosition(1);
	computeBoundingBox();
	m_unk_108 = m_unk_108 | 0x100;
	m_unk_190 = 1;
}

void CRootSceneNode::attachSkin()
{
	for (std::list<CSkinnedMesh *, core::SAllocator<CSkinnedMesh *> >::iterator it = m_unk_148.begin(); it != m_unk_148.end(); ++it)
		(*it)->attach(this);
	m_unk_148.clear();
}

// Lights were not known yet when the materials that use them were made.
void CRootSceneNode::resolveURLs()
{
	std::list<SURLLink, core::SAllocator<SURLLink> >::iterator it, end;
	for (it = m_unk_19C.begin(), end = m_unk_19C.end(); static_cast<__typeof__(end)>(it) != end; ++it) {
		switch (it->m_targetType) {
		case SURLLink::ET_MATERIAL:
		case SURLLink::ET_MATERIAL_RENDERER:
			{
				CLightSceneNode *light = 0;
				if (it->m_url[0] == '#') {
					light = getLight(it->m_url + 1);
				}

				if (!light) {
					if (it->m_targetType == SURLLink::ET_MATERIAL) {
						light = m_colladaDatabase.getExternalLightSceneNode(it->m_material, it->m_parameter, it->m_arrayIndex, it->m_url);
					} else {
						light = m_colladaDatabase.getExternalLightSceneNode(it->m_materialRenderer, it->m_parameter, it->m_arrayIndex, it->m_url);
					}
				}

				if (!light) {
					os::Printer::log("failed to resolve light parameter", ELOGL_3);
				} else if (it->m_targetType == SURLLink::ET_MATERIAL) {
					getParameters(it->m_material)->setParameter(it->m_parameter, it->m_arrayIndex, light->m_unk_11C);
				} else {
					getParameters(it->m_materialRenderer)->setParameter(it->m_parameter, it->m_arrayIndex, light->m_unk_11C);
				}
			}
			break;
		}
	}
	m_unk_19C.clear();
}


void CRootSceneNode::addURLToResolve(const boost::intrusive_ptr<video::CMaterialRenderer> &materialRenderer, unsigned short parameter, unsigned int arrayIndex, const res::String &url)
{
	SURLLink link;
	link.m_targetType = SURLLink::ET_MATERIAL_RENDERER;
	link.m_url = url.m_unk_0;
	link.m_materialRenderer = materialRenderer.get();
	link.m_parameter = parameter;
	link.m_arrayIndex = arrayIndex;
	m_unk_19C.push_back(link);
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::hasMaterial(const char *name) const
{
	for (std::list<SMaterialInfo, core::SAllocator<SMaterialInfo> >::const_iterator it = m_unk_160.begin(); it != m_unk_160.end(); ++it)
		if (!strcmp(it->m_material->m_unk_0, name))
			return it->m_instance;
	return 0;
}

static inline bool sameId(const CMorphingMesh *mesh, const char *name)
{
	return !strcmp(mesh->m_id, name);
}

CMorphingMesh *CRootSceneNode::getMorphingMesh(const char *name)
{
	for (std::list<CMorphingMesh *, core::SAllocator<CMorphingMesh *> >::iterator it = m_unk_150.begin(); it != m_unk_150.end(); ++it) {
		CMorphingMesh *mesh = *it;
		if (sameId(mesh, name))
			return mesh;
	}
	return 0;
}

CRootSceneNode::CRootSceneNode(const CColladaDatabase &database)
	: CSceneNode(database, 0)
	, m_unk_190(false)
	, m_unk_194(1)
{
	setAutomaticCulling(scene::ECT_FALSE);
}

void CRootSceneNode::removeMorphingMesh(CMorphingMesh *mesh)
{
	for (std::list<CMorphingMesh *, core::SAllocator<CMorphingMesh *> >::iterator it = m_unk_150.begin(); it != m_unk_150.end(); ++it) {
		if (*it == mesh) {
			m_unk_150.erase(it);
			break;
		}
	}
}

boost::intrusive_ptr<video::CMaterial> CRootSceneNode::getMaterial(unsigned int index) const
{
	std::list<SMaterialInfo, core::SAllocator<SMaterialInfo> >::const_iterator it = m_unk_160.begin();
	while (index-- && it != m_unk_160.end())
		++it;
	if (it == m_unk_160.end())
		return 0;
	return it->m_instance;
}

void CRootSceneNode::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options) const
{
	ISceneNode::serializeAttributes(attributes, options);
	attributes->addString("Source", CRootSceneNode::getUID(), false);
}

IParticleSystemSceneNode *CRootSceneNode::getParticleSystem(const char *name)
{
	for (std::list<IParticleSystemSceneNode *, core::SAllocator<IParticleSystemSceneNode *> >::iterator it = m_unk_140.begin(); it != m_unk_140.end(); ++it)
		if (!strcasecmp((*it)->getUID(), name))
			return *it;
	return 0;
}

CLightSceneNode *CRootSceneNode::getLight(const char *name)
{
	for (std::list<CLightSceneNode *, core::SAllocator<CLightSceneNode *> >::iterator it = m_unk_170.begin(); it != m_unk_170.end(); ++it)
		if (!strcmp((*it)->getUID(), name))
			return *it;
	return 0;
}

bool CRootSceneNode::onRegisterSceneNode()
{
	if (m_unk_194 == 0) {
		if (m_automaticCulling != 0 || !m_sceneManager->isCulled(getTransformedBoundingBox(), scene::ECT_FRUSTUM_BOX))
			ISceneNode::onAnimate(m_unk_198);
	}
	return true;
}

void CRootSceneNode::attachSkin(CSkinnedMesh *skinnedMesh)
{
	if (m_unk_190)
		skinnedMesh->attach(this);
	else
		m_unk_148.push_back(skinnedMesh);
}

void CRootSceneNode::attachCameras()
{
	for (std::list<CCameraSceneNode *, core::SAllocator<CCameraSceneNode *> >::iterator it = m_unk_158.begin(); it != m_unk_158.end(); ++it)
		(*it)->attach(this);
}

void CRootSceneNode::addCamera(CCameraSceneNode *camera)
{
	m_unk_158.push_back(camera);
}

void CRootSceneNode::addMorphingMesh(CMorphingMesh *mesh)
{
	m_unk_150.push_back(mesh);
}

void CRootSceneNode::addLight(CLightSceneNode *light)
{
	m_unk_170.push_back(light);
}

void CRootSceneNode::addParticleSystem(IParticleSystemSceneNode *particleSystem)
{
	m_unk_140.push_back(particleSystem);
}

void CRootSceneNode::addURLToResolve(const boost::intrusive_ptr<video::CMaterial> &material, unsigned short parameter, unsigned int arrayIndex, const res::String &url)
{
	SURLLink link;
	link.m_targetType = SURLLink::ET_MATERIAL;
	link.m_url = url.m_unk_0;
	link.m_material = material.get();
	link.m_parameter = parameter;
	link.m_arrayIndex = arrayIndex;
	m_unk_19C.push_back(link);
}

void CRootSceneNode::onAnimate(unsigned int time)
{
	if (m_unk_194 == 1)
		ISceneNode::onAnimate(time);
	else
		updateAbsolutePosition(false);
	m_unk_198 = time;
}

void CRootSceneNode::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options)
{
	ISceneNode::deserializeAttributes(attributes, options);
}

unsigned int CRootSceneNode::getMaterialCount() const
{
	return m_unk_160.size();
}

void CRootSceneNode::attachParticleSystems()
{
	for (std::list<IParticleSystemSceneNode *, core::SAllocator<IParticleSystemSceneNode *> >::iterator it = m_unk_140.begin(); it != m_unk_140.end(); ++it)
		(*it)->attach(this);
}

scene::E_SCENE_NODE_TYPE CRootSceneNode::getType() const
{
	return scene::ESNT_COLLADA_ROOT;
}

char *CRootSceneNode::getUID() const
{
	return m_colladaDatabase.m_resFile ? const_cast<char *>(m_colladaDatabase.m_resFile->m_unk_C.c_str()) : 0;
}

void CCameraSceneNode::attach(scene::ISceneNode *root)
{
	const char *url = m_camera->m_unk_18;
	if (url[0]) {
		scene::ISceneNode *node = root->getSceneNodeFromUID(url + 1);
		if (node)
			node->grab();
		if (m_targetNode)
			m_targetNode->drop();
		m_targetNode = node;
	}
}

DEFINED_IN_HEADER(CSceneNode::~CSceneNode() {})

}}
