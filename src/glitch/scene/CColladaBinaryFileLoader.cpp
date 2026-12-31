#include "glitch/scene/CColladaBinaryFileLoader.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/CSceneNodeAnimator.h"
#include "glitch/io/IReadFile.h"
#include "glitch/scene/CEmptySceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "functions.h"
#include "globals.h"

glitch::scene::CColladaBinaryFileLoader::CColladaBinaryFileLoader(glitch::scene::CSceneManager *sceneManager, const boost::intrusive_ptr<glitch::io::IFileSystem> &fileSystem)
    : m_sceneManager(sceneManager), m_fileSystem(fileSystem)
{
}

glitch::scene::CColladaBinaryFileLoader::~CColladaBinaryFileLoader()
{
}

bool glitch::scene::CColladaBinaryFileLoader::isALoadableFileExtension(const char *text) const
{
    return strstr(text, ".bdae") != 0;
}

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> glitch::scene::CColladaBinaryFileLoader::createMesh(glitch::io::IReadFile *readFile)
{
    collada::CColladaDatabase database(collada::CResFileManager::Inst->load(readFile, false, 0, false), &collada::CColladaDatabase::DefaultFactory);
    collada::CRootSceneNode *scene = database.constructScene(m_sceneManager->m_unk_14);
    collada::CSceneNodeAnimator *animator = database.constructAnimator();
    scene->addAnimator(animator);
    m_sceneManager->m_name->addChild(scene);
    return boost::intrusive_ptr<IAnimatedMesh>();
}

bool glitch::scene::CColladaBinaryFileLoader::createScene(glitch::io::IReadFile *readFile)
{
    return 0;
}
