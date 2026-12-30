#include "glitch/video/SShaderParameterDef.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "functions.h"
#include "globals.h"

glitch::video::SShaderParameterDef &glitch::video::SShaderParameterDef::operator=(const glitch::video::SShaderParameterDef &shaderParameterDef)
{
    int number;
    glitch::core::detail::SSharedStringHeapEntry::SData *data = shaderParameterDef.m_data;
    if (data) {
        data->m_unk_0 = data->m_unk_0 + 1;
    }
    glitch::core::detail::SSharedStringHeapEntry::SData *data2 = m_data;
    m_data = data;
    if (data2 != 0 && (number = data2->m_unk_0 - 1, (data2->m_unk_0 = number, !number))) {
        glitch::core::detail::SSharedStringHeapEntry::SData::release(data2);
    }
    m_type = shaderParameterDef.m_type;
    m_valueType = shaderParameterDef.m_valueType;
    m_subID = shaderParameterDef.m_subID;
    m_arraySize = shaderParameterDef.m_arraySize;
    m_index = shaderParameterDef.m_index;
    return *this;
}
