#include "game/ConnectionLobby.h"
#include "game/DataPacket.h"
#include "game/DataPacketLobby.h"
#include "functions.h"
#include "globals.h"
#include "game/CLobbyParameterAndQuery.h"

void ConnectionLobby::sendCancelAutoMatchPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x4a);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendGetPlayerCounter()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x65);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLeaveTeamPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x72);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" int XP_API_GET_TIME(...);

void ConnectionLobby::sendSetUserParameter(char *text, short value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x24);
    dataPacket->addBlob(text, value);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendGetLobbyInfo(int value, bool enabled)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x16);
    dataPacket->addInt(value);
    dataPacket->addByte(static_cast<unsigned int>(enabled));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

bool ConnectionLobby::keepConnectionAlive()
{
    int number = XP_API_GET_TIME();
    if ((number - m_unk_2034) <= 10000) {
        return 0;
    }
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(9);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    return 1;
}

extern "C" int XP_API_STRLEN(...);

void ConnectionLobby::sendSetGameParameter(char *text, short value, CLobbyParameterAndQuery *lobbyParameterAndQuery)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x21);
    dataPacket->addBlob(text, value);
    if (lobbyParameterAndQuery) {
        int number = 0;
        char *text2 = lobbyParameterAndQuery->PackParameter(*&number);
        if (text2) {
            dataPacket->addQueryString(text2, static_cast<short>(number));
            delete text2;
        } else {
            dataPacket->addByte(0);
        }
    }
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendRankedGamePackage(char *text, int value, char *text2, int value2, unsigned short value3)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x69);
    dataPacket->addBlob(text, static_cast<short>(value));
    short number = value2;
    dataPacket->addBlob(text2, number);
    dataPacket->addShort(static_cast<short>(value3));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendAutoMatchPackage(char *text, int value, char *text2, int value2, int value3, int value4, unsigned short value5)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x38);
    dataPacket->addBlob(text, static_cast<short>(value));
    dataPacket->addShort(0xffffffff);
    dataPacket->addShort(0xffffffff);
    short number = value2;
    dataPacket->addBlob(text2, number);
    dataPacket->addInt(value3);
    dataPacket->addInt(value4);
    dataPacket->addShort(static_cast<short>(value5));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendCreateTeamPackage(short value, char *text, int value2, char *text2, int value3, int value4)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x6b);
    dataPacket->addBlob(text, static_cast<short>(value2));
    short number = value3;
    dataPacket->addBlob(text2, number);
    dataPacket->addShort(value);
    dataPacket->addInt(value4);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendJoinTeamPackage(char *text, char *text2, int value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x6d);
    dataPacket->addBlob(text2, static_cast<short>(value));
    dataPacket->addBlob(text, XP_API_STRLEN(text));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendKickOutPackage(char *text)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x18);
    dataPacket->addShortLenString(text, static_cast<short>(XP_API_STRLEN(text)));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

ConnectionLobby::~ConnectionLobby()
{
}
