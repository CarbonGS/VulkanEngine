#pragma once
#include <SDL3_net\SDL_net.h>

#include <Vector.h>
#include <Quaternion.h>

using namespace MATH;

constexpr Uint16 SERVER_PORT = 0x1A2B;

class NetworkManager
{
private:
	bool isRunning;

	Uint8 dataBuffer[1024];

	NET_DatagramSocket* datagramSocket;
	NET_Address* serverAddress;

public:
	void InitalizeNetwork();
	void CloseConnection();

	// Sends positional data
	void Update(Vec3 pos, Quaternion orient);

};

