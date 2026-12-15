#include "NetworkManager.h"
#include <iostream>
#include <cstring>
#include <QMath.h>

void NetworkManager::InitalizeNetwork()
{
	if (NET_Init() == false)
	{
		std::cerr << SDL_GetError() << std::endl;
		exit(EXIT_FAILURE);
	}

	datagramSocket = NET_CreateDatagramSocket(NULL, SERVER_PORT, 0);

	if (!datagramSocket) {
		std::cerr << SDL_GetError() << std::endl;
		exit(EXIT_FAILURE);
	}

	serverAddress = NET_ResolveHostname("127.0.0.1");
	if (!serverAddress)
	{
		std::cerr << SDL_GetError() << std::endl;
		exit(EXIT_FAILURE);
	}
	
	isRunning = true;
}

void NetworkManager::CloseConnection()
{
	isRunning = false;
	NET_Quit();
}

void NetworkManager::Update(Vec3 pos, Quaternion orient)
{
	if (!isRunning) return;

	Vec3 forward = QMath::rotate(Vec3(0.0f, 0.0f, -1.0f), orient);
	Vec3 up = QMath::rotate(Vec3(0.0f, 1.0f, 0.0f), orient);

	constexpr size_t dataSize = sizeof(Vec3) * 3; // pos.xyz + forward.xyz + up.xyz

	memcpy(dataBuffer, &pos, sizeof(Vec3));
	memcpy(dataBuffer + sizeof(Vec3), &forward, sizeof(Vec3));
	memcpy(dataBuffer + sizeof(Vec3) * 2, &up, sizeof(Vec3));
	std::cout << "Sending pos: " << pos.x << ", " << pos.y << ", " << pos.z << std::endl;

	if (!NET_SendDatagram(datagramSocket, serverAddress, SERVER_PORT, dataBuffer, static_cast<int>(dataSize))) {
		std::cout << SDL_GetError() << std::endl;
	}
}
