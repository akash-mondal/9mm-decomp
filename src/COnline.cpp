#include "game/COnline.h"
#include "game/GLXPlayerMessage.h"
#include "game/XPlayerLeaderBoard.h"

COnline::COnline(char *uid, int ggi)
{
    m_unk_4 = new XPlayerLeaderBoard();
    m_unk_4->RegisterObserver(this);
    m_unk_4->SetUID(uid);
    m_unk_4->SetGGI(ggi);

    m_unk_8 = new GLXPlayerMessage();
    m_unk_8->RegisterObserver(this);
    m_unk_8->SetUID(uid);
    m_unk_8->SetGGI(ggi);
}

COnline::~COnline()
{
    delete m_unk_4;
    m_unk_4 = 0;
    delete m_unk_8;
    m_unk_8 = 0;
}

void COnline::Update()
{
    m_unk_4->Update();
    m_unk_8->Update();
}

void COnline::OnNetworkError()
{
}

void COnline::OnRequestTimeout(int)
{
}

void COnline::OnRequestFailure(int, int)
{
}

void COnline::OnRequestSuccess(int, char *, int)
{
}
