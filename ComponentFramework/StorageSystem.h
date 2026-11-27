#pragma once
#include <fstream>
#include <istream>
#include <string>
#include <iostream>
#include <vector>

#include "ObjectPool.h"

class Actor;

class StorageSystem
{

public:

	// Save methods
	void Save(Actor* actor_);
	void Save(std::vector<Actor*> actors_);

	// Load methods
	std::vector<Actor*> Load(ObjectPool<Actor>& pool);
};

enum class Mode { Read, Write };

class Serializer
{
private:
	std::fstream file;
	Mode mode;

public:
	Serializer(const std::string& filename, Mode mode);

	// Write methods
	void WriteString(const std::string& value);
	void WriteInt(int value);
	void WriteFloat(float value);

	// Read methods
	std::string ReadString();
	int ReadInt();
	float ReadFloat();

};

