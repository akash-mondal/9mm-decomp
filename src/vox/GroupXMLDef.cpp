#include "vox/GroupXMLDef.h"
#include "functions.h"
#include "globals.h"

HEADER_IMPLICIT(vox::GroupXMLDef::~GroupXMLDef()
{
})

vox::GroupXMLDef::GroupXMLDef(const vox::GroupXMLDef &groupXMLDef)
    : m_unk_4(groupXMLDef.m_unk_4), m_unk_8(groupXMLDef.m_unk_8), m_unk_0(groupXMLDef.m_unk_0), m_unk_C(groupXMLDef.m_unk_C)
{
}
