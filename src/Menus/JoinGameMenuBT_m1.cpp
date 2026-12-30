#include "Menus/JoinGameMenuBT.h"
#include "game/Application.h"
#include "game/Comms.h"
#include "game/FlashManager.h"
#include "game/GS_Loading.h"
#include "game/MpManager.h"
#include "game/gxStateStack.h"

struct SLevelInfoMP {
    const char *m_mapPath;
};

const SLevelInfoMP *GetLevelInfoMP(int);

static inline MpManager *GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

namespace Menus {

void JoinGameMenuBT::UpdateInternalState()
{
    switch (m_unk_C4) {
    case 1:
        m_unk_C8 = false;
        m_unk_C9 = false;
        GetMpManager()->MP_BeginCommunication();
        GetMpManager()->GetComms()->StartDiscoveryBT(false);
        m_unk_C4 = 2;
        return;
    case 2:
        if (GetMpManager()->GetComms() &&
            (GetMpManager()->GetComms()->IsDiscoveryCanceled() ||
             GetMpManager()->GetComms()->IsBTDeviceMismatch())) {
            GetMpManager()->GetComms()->CleanBT();
            GetMpManager()->MP_EndCommunication();
            FlashManager::GetInstance()->PopMenu(false);
        }
        if (!GetMpManager()->GetComms()) {
            return;
        }
        if (!GetMpManager()->GetComms()->IsBTDeviceConnected()) {
            return;
        }
        if (GetMpManager()->GetComms()->IsBTDeviceMismatch()) {
            return;
        }
        GetMpManager()->MP_ResetGameDetails();
        GetMpManager()->MP_StartClientBT();
        GetMpManager()->GetComms()->SendDeviceDetails(false);
        m_unk_C4 = 3;
        return;
    case 3:
        if (GetMpManager()->GetComms()->IsBluetoothDisconnected()) {
            m_unk_C4 = 1;
            return;
        }
        if (m_unk_C8 && m_unk_C9) {
            m_unk_C4 = 4;
            return;
        }
        HandleIncomingMessage();
        return;
    case 4: {
        GetMpManager()->GetComms()->m_unk_4 = 3;
        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18.assign(GetLevelInfoMP(GetMpManager()->m_unk_8)->m_mapPath);
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        return;
    }
    default:
        return;
    }
}

}
