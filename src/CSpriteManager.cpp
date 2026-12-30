#include "game/CSpriteManager.h"

CSpriteManager::CSpriteManager()
{
    if (Singleton != NULL)
        printf("assert %s failed (%d) %s\n", "0 == Singleton", 57,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Lib2D/SpriteManager.cpp");

    Singleton = this;
    SpriteEntry entry = {0, 0};
    m_unk_0.resize(0x20, entry);
}
