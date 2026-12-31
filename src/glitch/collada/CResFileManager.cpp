// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CResFileReader.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/collada/SCollada.h"
#include "glitch/collada/SController.h"
#include "glitch/collada/SEffect.h"
#include "glitch/collada/SEmitter.h"
#include "glitch/collada/SGeometry.h"
#include "glitch/collada/SImage.h"
#include "glitch/collada/SInstanceMaterial.h"
#include "glitch/collada/SMaterial.h"
#include "glitch/collada/SMesh.h"
#include "glitch/collada/SNewParam.h"
#include "glitch/collada/SProfile.h"
#include "glitch/collada/SSkin.h"
#include "glitch/io/CMemoryReadFile.h"
#include "glitch/io/CZipReader.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/ITexture.h"
#include "glitch/IDevice.h"
#include "functions.h"
#include "globals.h"

namespace glitch {
namespace res {

#ifndef __clang__
inline File::File(void *data, unsigned int *offsetTable, void **externalData, bool isSplit, void *a5, void *a6)
    : m_unk_0(data), m_unk_4(false), m_unk_8(a5), m_unk_C(a6), m_unk_30(offsetTable), m_unk_34(externalData), m_unk_38(isSplit)
{
    if (data) {
        m_unk_4 = Init() == 0;
    }
}

inline int File::Init(void *data)
{
    *this = File(data, 0, 0, false, 0, 0);
    return !m_unk_4;
}
#endif

}

namespace collada {
namespace {

const char *const EXPECTED_VERSION = "0,0,0,777";
const ELOG_LEVEL ELL_WARNING = ELOGL_2;
const ELOG_LEVEL ELL_ERROR = ELOGL_3;

// what a sampler stands for: the number of an image in the file, after loading its address
union SImageReference {
    int m_index;
    SImage *m_image;
};

inline SImageReference *getImageReference(void *data)
{
    return *static_cast<SImageReference **>(data);
}

inline bool isSampler(unsigned int type)
{
    if (type < EPT_SAMPLER2D) {
        return false;
    }
    return type <= EPT_SAMPLER_RECT;
}

template<typename T>
inline void resolveImages(SProfile<T> *profile, SCollada *collada)
{
    if (!profile) {
        return;
    }
    for (int i = 0, count = profile->m_parameterCount; i < count; ++i) {
        const SNewParam &parameter = profile->m_parameters[i];
        if (isSampler(parameter.m_type)) {
            SImageReference *reference = getImageReference(parameter.m_data);
            if (reference->m_index != -1) {
                if (reference->m_index < collada->m_images.m_count) {
                    reference->m_image = &collada->m_images.m_items[reference->m_index];
                }
            } else {
                reference->m_image = 0;
            }
        }
    }
}

// a file that is loaded already becomes the one that external references of other files point into
inline void selectFile(const res::File &file)
{
    res::File::ExternalFilePtr[file.getHeader()->m_base >> 31] = reinterpret_cast<unsigned int>(file.getHeader());
    res::File::ExternalFileOffsetTableSize[file.getHeader()->m_base >> 31] = res::File::SizeOfHeader + (file.getHeader()->m_offsetCount << 2);
    res::File::SizeOfHeader = file.getHeader()->m_headerSize;
}

// files must not disappear while other files that need them are being loaded
struct SAutoUnloadLock {
    SAutoUnloadLock() : m_wasEnabled(CResFileManager::Inst->m_unk_28) { CResFileManager::Inst->m_unk_28 = false; }
    ~SAutoUnloadLock() { CResFileManager::Inst->m_unk_28 = m_wasEnabled; }

    bool m_wasEnabled;
};

}

CResFile *CResFileManager::get(CResFile *resFile, const char *fileName, bool create)
{
    core::stringc directory = m_device->m_fileSystem->getFileDir(resFile->m_unk_C);
    CResFile *result;
    if (directory.size()) {
        if (directory.at(directory.size() - 1) != '\\' && directory.at(directory.size() - 1) != '/') {
            directory += "/";
        }
        const bool isAdded = m_device->m_fileSystem->addFolderFileArchive(directory.c_str(), true, true);
        result = get(fileName, create);
        if (isAdded) {
            m_device->m_fileSystem->removeFileArchive(directory.c_str());
        }
    } else {
        result = get(fileName, create);
    }
    return result;
}

CResFile *CResFileManager::load(const char *fileName, bool isAsync, void (*callback)(const char *, const SCollada *))
{
    if (!isAsync) {
        return get(fileName, true);
    }
    return 0;
}

CResFile *CResFileManager::get(const char *fileName, bool create)
{
    SAutoUnloadLock lock;
    const io::IFileSystem *fileSystem = m_device->m_fileSystem.get();
    const core::stringc path = fileSystem->getAbsolutePath(fileName);
    CResFile *resFile;
    if (m_unk_8.find(path.c_str()) == m_unk_8.end()) {
        resFile = 0;
        if (create) {
            io::IReadFile *readFile = m_device->m_fileSystem->createAndOpenFile(fileName);
            if (!readFile) {
                os::Printer::log("- Error - File not found   -", ELL_ERROR);
                os::Printer::log(fileName, ELL_ERROR);
                os::Printer::log("----------------------------", ELL_ERROR);
                return 0;
            }
            resFile = new CResFile(path.c_str(), readFile, false);
            if (resFile) {
                m_unk_8[path.c_str()] = resFile;
                if (!resFile->m_file.getHeader()->m_base) {
                    io::IReadFile *contents = getReadFile(readFile);
                    const int error = postLoadProcess(resFile, contents);
                    contents->drop();
                    if (error) {
                        unload(path.c_str(), false);
                        readFile->drop();
                        return 0;
                    }
                }
                readFile->drop();
            } else {
                readFile->drop();
            }
        }
    } else {
        resFile = m_unk_8[path.c_str()];
        selectFile(resFile->m_file);
    }
    return resFile;
}

CResFile *CResFileManager::load(io::IReadFile *readFile, bool isAsync, void (*callback)(const char *, const SCollada *), bool useBuffer)
{
    if (!isAsync) {
        return get(readFile, true, useBuffer);
    }
    return 0;
}

CResFile *CResFileManager::get(io::IReadFile *readFile, bool create, bool useBuffer)
{
    SAutoUnloadLock lock;
    const io::IFileSystem *fileSystem = m_device->m_fileSystem.get();
    const core::stringc path = fileSystem->getAbsolutePath(readFile->getFileName());
    CResFile *resFile = 0;
    if (m_unk_8.find(path) == m_unk_8.end()) {
        if (create) {
            resFile = new CResFile(path.c_str(), readFile, useBuffer);
            m_unk_8[path.c_str()] = resFile;
            if (!resFile->m_file.getHeader()->m_base) {
                io::IReadFile *contents = getReadFile(readFile);
                const int error = postLoadProcess(resFile, contents);
                contents->drop();
                if (error) {
                    resFile = 0;
                }
            }
        }
    } else {
        resFile = m_unk_8[path];
        resFile = m_unk_8[path.c_str()];
        selectFile(resFile->m_file);
    }
    return resFile;
}

int CResFileManager::postLoadProcess(CResFile *resFile, io::IReadFile *readFile)
{
    SCollada *collada = static_cast<SCollada *>(resFile->m_file.getHeader()->m_root);
    CColladaDatabase database(resFile, &CColladaDatabase::DefaultFactory);
    if (collada->m_isResolved) {
        updateExternalResources(resFile, readFile);
        return 0;
    }

    if (strcmp(database.getVersion(), EXPECTED_VERSION) != 0) {
        os::Printer::log("- Error - Collada binary version check failed -----", ELL_WARNING);
        os::Printer::log("- Expected versions : 0,0,0,777", ELL_WARNING);
        os::Printer::log(resFile->m_unk_C.c_str(), ELL_WARNING);
        os::Printer::log(database.getVersion(), ELL_WARNING);
        os::Printer::log("- The file will be loaded\t\t\t\t\t\t\t -", ELL_WARNING);
        os::Printer::log("- see CColladaDatabase::setVersionCheckBehavior(...) -", ELL_WARNING);
        os::Printer::log("------------------------------------------------------", ELL_WARNING);
    }

    if (resFile->m_file.m_unk_3C) {
        collada->m_sourceName = new core::stringc(readFile->getFullPath());
    } else {
        collada->m_sourceName = 0;
    }

    for (int i = 0, count = collada->m_animations.m_count; i < count; ++i) {
        SAnimation &animation = collada->m_animations.m_items[i];
        animation.m_trackEx = CColladaDatabase::getAnimationTrackEx(&animation);
    }

    const int imageCount = collada->m_images.m_count;
    core::stringc directory;
    directory = m_device->m_fileSystem->getFileDir(resFile->m_unk_C);
    video::CTextureManager *textureManager = m_device->m_nullDriver->m_textureManager;
    boost::intrusive_ptr<io::IFileSystem> fileSystem(m_device->m_fileSystem);
    for (int i = 0; i < imageCount; ++i) {
        SImage &image = collada->m_images.m_items[i];
        if (!image.m_unk_C) {
            const ELOG_LEVEL logLevel = os::Printer::getLogLevel();
            os::Printer::setLogLevel(ELL_ERROR);
            boost::intrusive_ptr<video::ITexture> texture = m_unk_24->getTexture(resFile, directory, readFile, textureManager, &image);
            os::Printer::setLogLevel(logLevel);
            if (texture) {
                image.m_texture = texture;
            }
        }
    }

    for (int i = 0, count = collada->m_materials.m_count; i < count; ++i) {
        SMaterial &material = collada->m_materials.m_items[i];
        if (material.m_effectIndex > collada->m_effects.m_count) {
            material.m_effect = 0;
            continue;
        }
        for (int j = 0, parameterCount = material.m_parameterCount; j < parameterCount; ++j) {
            const SSetParam &parameter = material.m_parameters[j];
            if (isSampler(parameter.m_type)) {
                SImageReference *reference = getImageReference(parameter.m_data);
                if (reference->m_index == -1) {
                    reference->m_image = 0;
                } else {
                    reference->m_image = &collada->m_images.m_items[reference->m_index];
                }
            }
        }
        if (material.m_effectIndex == -1) {
            if (!material.m_unk_8) {
                material.m_effect = 0;
            } else {
                CColladaDatabase effectDatabase(material.m_unk_8, &CColladaDatabase::DefaultFactory);
                if (!effectDatabase.m_resFile) {
                    os::Printer::logf(ELL_ERROR, "File : [%s] not found", material.m_unk_8);
                    material.m_effect = 0;
                } else {
                    material.m_effect = effectDatabase.getEffect(material.m_unk_C + 1);
                }
            }
        } else {
            material.m_effect = &collada->m_effects.m_items[material.m_effectIndex];
        }
    }

    for (int i = 0, count = collada->m_effects.m_count; i < count; ++i) {
        SEffect *effect = &collada->m_effects.m_items[i];
        resolveImages(&effect->m_profileGLES, collada);
        resolveImages(&effect->m_profileGLES2, collada);
        resolveImages(&effect->m_unk_3C, collada);
        resolveImages(&effect->m_unk_58, collada);
    }

    for (int i = 0, count = database.getCollada()->m_controllers.m_count; i < count; ++i) {
        const SController *controller = database.getController(i);
        if (controller->m_unk_0 == 1) {
            const SController::SMorph *morph = controller->m_morph;
            for (int j = 0, targetCount = morph->m_targetCount; j < targetCount; ++j) {
                if (morph->m_targets[j].m_index <= static_cast<unsigned int>(database.getCollada()->m_geometries.m_count)) {
                    SController::SMorph::SGeometryReference &target = morph->m_targets[j];
                    target.m_geometry = database.getGeometry(target.m_index);
                }
            }
        }
    }

    for (int i = 0, count = database.getCollada()->m_emitters.m_count; i < count; ++i) {
        SEmitter *emitter = database.getEmitter(i);
        if (emitter->m_unk_50 == 2) {
            emitter->m_shape->m_instanceGeometry = database.getNode(emitter->m_shape->m_nodeUrl + 1)->m_unk_44->m_geometry;
        }
    }

    collada->m_isResolved = 1;
    return 0;
}

void CResFileManager::updateExternalResources(CResFile *resFile, io::IReadFile *readFile)
{
    SCollada *collada = static_cast<SCollada *>(resFile->m_file.getHeader()->m_root);
    const int imageCount = collada->m_images.m_count;
    core::stringc directory;
    directory = m_device->m_fileSystem->getFileDir(resFile->m_unk_C);
    video::CTextureManager *textureManager = m_device->m_nullDriver->m_textureManager;
    for (int i = 0; i < imageCount; ++i) {
        SImage &image = collada->m_images.m_items[i];
        const ELOG_LEVEL logLevel = os::Printer::getLogLevel();
        os::Printer::setLogLevel(ELL_ERROR);
        boost::intrusive_ptr<video::ITexture> texture = m_unk_24->getTexture(resFile, directory, readFile, textureManager, &image);
        os::Printer::setLogLevel(logLevel);
        if (texture) {
            image.m_texture = texture;
        } else {
            image.m_texture = 0;
        }
    }
}

int CResFileManager::unload(const char *fileName, bool isForced)
{
    const io::IFileSystem *fileSystem = m_device->m_fileSystem.get();
    return unload(m_unk_8.find(fileSystem->getAbsolutePath(fileName)), isForced);
}

boost::intrusive_ptr<video::ITexture> CResFactory::getTexture(CResFile *resFile, const core::stringc &directory, io::IReadFile *readFile,
                                                              video::CTextureManager *textureManager, SImage *image)
{
    return getTextureImpl(directory, readFile, textureManager, image->m_unk_8, CResFileManager::Inst->m_unk_29 ? image->m_unk_0 : 0);
}

boost::intrusive_ptr<video::ITexture> CResFactory::getTextureImpl(const core::stringc &directory, io::IReadFile *readFile,
                                                                  video::CTextureManager *textureManager, const char *fileName, const char *name)
{
    boost::intrusive_ptr<video::ITexture> texture = textureManager->getTexture((directory + "/" + fileName).c_str(), name);
    if (!texture) {
        texture = textureManager->getTexture(fileName, name);
    }
    if (!texture && readFile) {
        long size;
        void *buffer = reinterpret_cast<void *>(readFile->getExternalBuffer(fileName, &size));
        if (buffer) {
            io::CMemoryReadFile memoryFile(buffer, size, (directory + "/" + fileName).c_str(), false);
            texture = textureManager->getTexture(&memoryFile, name, false);
        }
    }
    return texture;
}

CResFile::~CResFile()
{
    releaseObjects();
    if (m_readFile) {
        m_readFile->drop();
        m_readFile = 0;
    } else {
        if (m_file.m_unk_34) {
            if (m_file.m_unk_38) {
                for (int i = 0; i < m_file.m_unk_24; ++i) {
                    delete[] static_cast<char *>(m_file.m_unk_34[i]);
                    m_file.m_unk_34[i] = 0;
                }
            } else {
                delete[] static_cast<char *>(m_file.m_unk_34[0]);
            }
            delete[] m_file.m_unk_34;
            m_file.m_unk_34 = 0;
            delete[] m_file.m_unk_30;
            m_file.m_unk_30 = 0;
        }
        GlitchFree(m_file.m_unk_0);
    }
}

CResFileManager::~CResFileManager()
{
    for (std::map<core::stringc, CResFile *>::iterator it = m_unk_8.begin(); it != m_unk_8.end(); ++it) {
        it->second->drop();
    }
    Inst = 0;
}

int CResFileManager::unload(std::map<core::stringc, CResFile *>::iterator position, bool isForced)
{
    int result = 3;
    if (position != m_unk_8.end()) {
        result = 0;
        if (static_cast<unsigned int>(position->second->m_refCounter) > 1) {
            result = 2;
            if (!isForced) {
                return result;
            }
            result = 1;
        }
        position->second->drop();
        m_unk_8.erase(position);
    }
    return result;
}

CResFileManager::CResFileManager(IDevice *device)
    : m_device(device), m_unk_24(&DefaultResFactory), m_unk_28(true), m_unk_29(false), m_unk_2A(true), m_unk_2B(true)
{
    Inst = this;
}

CResFactory CResFileManager::DefaultResFactory;
CResFileManager *CResFileManager::Inst = 0;

CResFile::CResFile(const char *fileName, io::IReadFile *readFile, bool useBuffer)
    : m_readFile(0), m_unk_C(fileName), m_file(0, 0, 0, false, 0, 0)
{
    if (useBuffer && readFile->isAllInMemory()) {
        m_readFile = readFile;
        m_readFile->grab();
        m_file.Init(m_readFile->getBuffer(0));
    } else {
        io::IReadFile *contents = CResFileManager::Inst->getReadFile(readFile);
        CResFileReader reader(contents);
        m_file.Init(&reader);
        contents->drop();
    }
}

void CResFile::releaseObjects()
{
    SCollada *collada = static_cast<SCollada *>(m_file.getHeader()->m_root);
    CColladaDatabase database(this, &CColladaDatabase::DefaultFactory);

    const int imageCount = collada->m_images.m_count;
    video::CTextureManager *textureManager = CResFileManager::Inst->m_device->m_nullDriver->m_textureManager;
    for (int i = 0; i < imageCount; ++i) {
        SImage &image = collada->m_images.m_items[i];
        if (video::ITexture *texture = image.m_texture.get()) {
            image.m_texture = 0;
            if (CResFileManager::Inst->m_unk_28 && texture->m_refCounter == 1) {
                textureManager->removeTexture(texture);
            }
        }
    }

    for (SInstanceMaterial *material = collada->m_instanceMaterials; material; material = material->m_unk_38) {
        if (material->m_unk_34) {
            material->m_unk_34 = 0;
        }
    }

    for (int i = 0, count = collada->m_geometries.m_count; i < count; ++i) {
        SGeometry &geometry = collada->m_geometries.m_items[i];
        if (!geometry.m_unk_8) {
            SMesh *mesh = geometry.m_mesh;
            if (mesh->m_isInterleaved) {
                releaseBuffer(mesh->m_interleaved->m_buffer);
                mesh->m_interleaved->m_buffer = 0;
            } else {
                for (int j = 0, streamCount = mesh->m_streamCount; j < streamCount; ++j) {
                    releaseBuffer(mesh->m_streams[j].m_buffer);
                    mesh->m_streams[j].m_buffer = 0;
                }
            }
            for (int j = 0, primitivesCount = mesh->m_primitivesCount; j < primitivesCount; ++j) {
                SMesh::SPrimitives &primitives = mesh->m_primitives[j];
                releaseBuffer(primitives.m_indexBuffer);
                primitives.m_indexBuffer = 0;
                primitives.m_meshBuffer = 0;
            }
        }
    }

    for (int i = 0, count = collada->m_controllers.m_count; i < count; ++i) {
        SController &controller = collada->m_controllers.m_items[i];
        if (!controller.m_unk_0) {
            releaseBuffer(controller.m_skin->m_buffer);
        }
    }
}

void CResFile::releaseBuffer(boost::intrusive_ptr<video::IBuffer> &buffer)
{
    if (buffer && static_cast<unsigned int>(buffer->m_refCounter) > 1) {
        if (buffer->m_unk_12 & 8) {
            buffer->reset(buffer->m_unk_C, 0, true);
        } else {
            buffer->reset(0, 0, true);
        }
    }
    buffer = 0;
}

io::IReadFile *CResFileManager::getReadFile(io::IReadFile *readFile)
{
    if (m_unk_2A && io::CZipReader::isValid(readFile)) {
        readFile->seek(0, false);
        io::CZipReader *zipReader = new io::CZipReader(readFile, true, true, 1);
        io::IReadFile *contents = zipReader->openFile("little_endian_not_quantized.bdae");
        zipReader->drop();
        return contents;
    }
    if (m_unk_2B && m_unk_2A) {
        m_unk_2A = false;
    }
    readFile->grab();
    return readFile;
}

CResFactory::~CResFactory()
{
}

int CResFileReader::getSize()
{
    return m_unk_4->getSize();
}

int CResFileReader::seek(long position, bool isRelative)
{
    return m_unk_4->seek(position, isRelative);
}

int CResFileReader::read(void *buffer, unsigned int size)
{
    return m_unk_4->read(buffer, size);
}

int CResFileReader::tell()
{
    return m_unk_4->getPos();
}

}
}
