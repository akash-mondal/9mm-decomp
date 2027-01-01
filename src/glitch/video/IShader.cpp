// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/IShader.h"
#include "glitch/io/IAttributes.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace io {

template<typename M0>
typename boost::disable_if<boost::is_integral<M0>, void>::type

IAttributes::addEnum(const char *attributeName, M0 enumValue, bool readOnly)
{
    const char *const *names = video::getStringsInternal(static_cast<M0 *>(0));
    addEnum(attributeName, static_cast<int>(enumValue), names, readOnly);
}

template<typename M0>
M0 IAttributes::getEnum(const char *attributeName)
{
    return static_cast<M0>(getEnum(attributeName, video::getStringsInternal(static_cast<M0 *>(0))));
}

}}

namespace glitch { namespace video {

IShader::IShader(unsigned short id, const char *name, IVideoDriver *driver)
    : IReferenceCounted(0), m_videoDriver(driver), m_name(name), m_unk_10(0), m_unk_24(0), m_unk_28(0), m_unk_29(0xff), m_unk_2A(true), m_unk_2C(id)
{
}

bool IShaderManager::removeBatchBaker(unsigned short id)
{
    if (!get(id))
        return false;

    const boost::intrusive_ptr<IReferenceCounted> none;
    m_entries[id].m_name->second.m_unk_0 = none;
    return true;
}

boost::intrusive_ptr<IBatchBaker> IShaderManager::getBatchBaker(unsigned short id) const
{
    const boost::intrusive_ptr<IShader> &shader = get(id);
    if (shader.get() == 0)
        return boost::intrusive_ptr<IBatchBaker>();

    detail::shadermanager::SShaderProperties &properties = m_entries[id].m_name->second;
    if (!properties.m_unk_0) {
        boost::intrusive_ptr<CGenericBaker> baker = createBatchBaker(shader.get());
        CGenericBaker *created = baker.get();
        properties.m_unk_0 = baker;
        created->drop();
    }
    return static_cast<IBatchBaker *>(properties.m_unk_0.get());
}

void SShaderParameterDef::deserializeAttributes(io::IAttributes *attributes)
{
    attributes->push(m_data ? reinterpret_cast<const char *>(&m_data->m_unk_4) : 0);
    m_type = attributes->getEnum<E_SHADER_PARAMETER_TYPE>("Type");
    m_subID = attributes->getInt("SubID");
    attributes->pop();
}

void SShaderVertexAttributeDef::deserializeAttributes(io::IAttributes *attributes)
{
    attributes->push(m_unk_0 ? reinterpret_cast<const char *>(&m_unk_0->m_unk_4) : 0);
    m_type = attributes->getEnum<E_VERTEX_ATTRIBUTE>("Type");
    m_index = attributes->getInt("Index");
    attributes->pop();
}

void SShaderParameterDef::serializeAttributes(io::IAttributes *attributes) const
{
    attributes->push(m_data ? reinterpret_cast<const char *>(&m_data->m_unk_4) : 0);
    attributes->addEnum("Type", static_cast<E_SHADER_PARAMETER_TYPE>(m_type), false);
    attributes->addEnum("ValueType", static_cast<E_SHADER_PARAMETER_VALUE_TYPE>(m_valueType), true);
    attributes->addInt("SubID", m_subID, false);
    attributes->addInt("ArraySize", m_arraySize, true);
    attributes->addInt("Index", m_index, true);
    attributes->pop();
}

void SShaderVertexAttributeDef::serializeAttributes(io::IAttributes *attributes) const
{
    attributes->push(m_unk_0 ? reinterpret_cast<const char *>(&m_unk_0->m_unk_4) : 0);
    attributes->addEnum("Type", static_cast<E_VERTEX_ATTRIBUTE>(m_type), false);
    attributes->addInt("Index", m_index, false);
    attributes->pop();
}

void IShader::deserializeAttributes(io::IAttributes *attributes)
{
    const SShaderParameterDef *firstStage = m_parameterLists[0].m_parameters;
    m_name = attributes->getString("Name");

    attributes->push("Vertex Attributes");
    m_unk_24 = 0;
    for (SShaderVertexAttributeDef *def = m_unk_10, *end = def + m_unk_28; def != end; ++def) {
        def->deserializeAttributes(attributes);
        m_unk_24 |= 1 << def->m_type;
    }
    attributes->pop();

    char stageName[] = "Stage 0";
    int stage = 0;
    for (SParameterList *list = m_parameterLists; stage < 2; ++stage, ++list) {
        stageName[6] = '0' + stage;
        attributes->push(stageName);
        if (firstStage) {
            const unsigned short count = list->m_count;
            attributes->push("Parameter");
            for (int i = 0; i != count; ++i)
                list->m_parameters[i].deserializeAttributes(attributes);
            attributes->pop();
        }
        attributes->pop();
    }
    m_unk_24 = attributes->getInt("VertexAttributeMask");
}

void IShader::serializeAttributes(io::IAttributes *attributes) const
{
    attributes->addString("Name", m_name.c_str(), true);

    attributes->push("Vertex Attributes");
    for (const SShaderVertexAttributeDef *def = m_unk_10, *end = def + m_unk_28; def != end; ++def)
        def->serializeAttributes(attributes);
    attributes->pop();
    attributes->addInt("VertexAttributeMask", m_unk_24, true);

    core::stringc stageName("Stage 0");
    for (int stage = 1; stage != 3; ++stage) {
        stageName[6] = '0' + stage - 1;
        attributes->push(stageName.c_str());
        attributes->addInt("ParameterCount", m_parameterLists[stage - 1].m_count, true);
        attributes->push("Parameters");
        unsigned short count = m_parameterLists[stage - 1].m_count;
        for (unsigned short i = 0; i != count; ++i)
            m_parameterLists[stage - 1].m_parameters[i].serializeAttributes(attributes);
        attributes->pop();
        attributes->pop();
    }
}

IShader::~IShader()
{
    m_videoDriver->onShaderDestroyed(this);
}

void IShader::removeBatchBaker() const
{
    m_videoDriver->m_shaderManager->removeBatchBaker(m_unk_2C);
}

boost::intrusive_ptr<IBatchBaker> IShader::getBatchBaker() const
{
    return m_videoDriver->m_shaderManager->getBatchBaker(m_unk_2C);
}

unsigned short IShader::getParameterID(E_SHADER_PARAMETER_TYPE type, E_SHADER_STAGE stage, unsigned short index) const
{
    unsigned short count = m_parameterLists[stage].m_count;
    unsigned short i = index;
    int found;
    for (; i < count; ++i) {
        found = i;
        if (m_parameterLists[stage].m_parameters[found].m_type == type)
            return found;
    }
    found = 0xffff;
    return found;
}

unsigned short IShader::getParameterID(const char *name, E_SHADER_STAGE stage, unsigned short index) const
{
    core::SSharedString text(name, false);
    unsigned int result = 0xffff;
    if (!(text == 0)) {
        unsigned short i = index;
        while (i < m_parameterLists[stage].m_count) {
            const boost::intrusive_ptr<core::detail::SSharedStringHeapEntry::SData> &data = m_parameterLists[stage].m_parameters[i].m_data;
            if (text.c_str() == (data ? reinterpret_cast<const char *>(&data->m_unk_4) : 0)) {
                result = i;
                break;
            }
            ++i;
        }
    }
    return result;
}

}}
