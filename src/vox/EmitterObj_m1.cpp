#include "vox/EmitterObj.h"
#include "functions.h"
#include "globals.h"

void vox::EmitterObj::Update3D()
{
    if (m_unk_104) {
        m_driverSourceInterface->Set3DParameter(0, &m_unk_E4);
        m_unk_104 = 0;
    }
    if (m_unk_105) {
        m_driverSourceInterface->Set3DParameter(1, &m_unk_E8);
        m_unk_105 = 0;
    }
    if (m_unk_106) {
        m_driverSourceInterface->Set3DParameter(2, &m_unk_EC);
        m_unk_106 = 0;
    }
    if (m_unk_107) {
        m_driverSourceInterface->Set3DParameter(3, &m_unk_F0);
        m_unk_107 = 0;
    }
    if (m_unk_108) {
        m_driverSourceInterface->Set3DParameter(4, &m_unk_F4);
        m_unk_108 = 0;
    }
    if (m_unk_109) {
        m_driverSourceInterface->Set3DParameter(5, &m_unk_F8);
        m_unk_109 = 0;
    }
    if (m_unk_10A) {
        m_driverSourceInterface->Set3DParameter(6, &m_unk_FC);
        m_unk_10A = 0;
    }
    if (m_unk_10C) {
        m_driverSourceInterface->Set3DParameter(8, &m_unk_C0);
        m_unk_10C = 0;
    }
    if (m_unk_10D) {
        m_driverSourceInterface->Set3DParameter(9, &m_unk_D8);
        m_unk_10D = 0;
    }
    if (m_unk_10E) {
        m_driverSourceInterface->Set3DParameter(10, &m_unk_CC);
        m_unk_10E = 0;
    }
}
