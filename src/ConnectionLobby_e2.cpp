#include "game/ConnectionLobby.h"
#include "functions.h"
#include "globals.h"
#include "game/DataPacket.h"
#include "game/DataPacketLobby.h"

ConnectionLobby::~ConnectionLobby()
{
}

void ConnectionLobby::sendLeaveLobbyPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x13);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLunchLobbyGamePackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x2a);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" int XP_API_GET_RANDOM(...);
extern "C" int XP_API_GET_TIME(...);

void ConnectionLobby::sendEstablishConnectionPackage()
{
    m_unk_2044 = 0;
    m_unk_204C = 0;
    m_unk_2048 = 0;
    unsigned int number = XP_API_GET_RANDOM(0);
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(1);
    dataPacket->addInt(number);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    m_unk_2038 = XP_API_GET_TIME();
    m_unk_2050 = XP_API_GET_TIME();
}

void ConnectionLobby::sendFinishConnectionPackage()
{
    unsigned int number = XP_API_GET_RANDOM(0);
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(3);
    dataPacket->addInt(number);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    m_unk_2038 = XP_API_GET_TIME();
}

void ConnectionLobby::sendSetPlayerStatusPackage(unsigned char value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x27);
    dataPacket->addByte(static_cast<unsigned int>(value));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendRejoinLobbyPackage(int value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x2d);
    dataPacket->addInt(value);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLobbyLoginPackage(long value, char *text, short value2, unsigned char value3, int value4)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x86);
    dataPacket->addInt(value);
    dataPacket->addShortLenString(text, value2);
    dataPacket->addByte(static_cast<unsigned int>(value3));
    dataPacket->addInt(value4);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendJoinLobbyPackage(int value, unsigned char value2, char *text, int value3)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0xf);
    dataPacket->addInt(value);
    dataPacket->addByte(static_cast<unsigned int>(value2));
    short number = value3;
    dataPacket->addBlob(text, number);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" int XP_API_STRLEN(...);

void ConnectionLobby::sendLobbyLoginPackageWithGameCenter(long value, char *text, short value2, unsigned char value3, unsigned char value4, char *text2, char *text3, int value5)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x86);
    dataPacket->addInt(value);
    dataPacket->addShortLenString(text, value2);
    dataPacket->addByte(static_cast<unsigned int>(value3));
    dataPacket->addInt(value5);
    dataPacket->addByte(static_cast<unsigned int>(value4));
    dataPacket->addShortLenString(text2, static_cast<short>(XP_API_STRLEN(text2)));
    dataPacket->addShortLenString(text3, static_cast<short>(XP_API_STRLEN(text3)));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}
