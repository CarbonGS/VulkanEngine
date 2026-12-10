#include "StorageSystem.h"
#include "Actor.h"


void StorageSystem::Save(Actor* actor_)
{
	Serializer s("saveActors.dat", Mode::Write);

	s.WriteInt(1);

	actor_->Serialize(s);

	std::cout << "Saved actor" << std::endl;
}

void StorageSystem::Save(std::vector<Actor*> actors_)
{
	Serializer s("saveActors.dat", Mode::Write);

	s.WriteInt(static_cast<int>(actors_.size()));

	for (auto& actor : actors_)
	{
		actor->Serialize(s);
	}

	std::cout << "Saved actors" << std::endl;
}

std::vector<Actor*> StorageSystem::Load(ObjectPool<Actor>& pool)
{
	Serializer s("saveActors.dat", Mode::Read);

	int count = s.ReadInt();

	std::vector<Actor*> loaded;
	loaded.reserve(count); // size vector to total actors saved
	for (int i = 0; i < count; ++i)
	{
		Actor* actor = pool.Acquire();
		actor->Deserialize(s);
		loaded.push_back(actor);
	}

	return loaded;
}

Serializer::Serializer(const std::string& filename_, Mode mode_) : mode(mode_)
{
	file.open(filename_, mode == Mode::Read
		? std::ios::in | std::ios::binary
		: std::ios::out | std::ios::binary);
}

void Serializer::WriteString(const std::string& value)
{
	if (!file.is_open())
	{
		std::cerr << "File is not open for writing" << std::endl;
	}

	uint32_t len = value.size();

	file.write(reinterpret_cast<const char*>(&len), sizeof(len));
	file.write(value.c_str(), len);
	
}

void Serializer::WriteInt(int value)
{
	if (!file.is_open())
	{
		std::cerr << "File is not open for writing" << std::endl;
	}

	file.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

void Serializer::WriteFloat(float value)
{
	if (!file.is_open())
	{
		std::cerr << "File is not open for writing" << std::endl;
	}

	file.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

std::string Serializer::ReadString()
{
	uint32_t len = 0;
	file.read(reinterpret_cast<char*>(&len), sizeof(len));

	std::string value(len, '\0');
	file.read(value.data(), len);
	return value;
}

int Serializer::ReadInt()
{
	int value = 0;
	file.read(reinterpret_cast<char*>(&value), sizeof(value));
	return value;
}

float Serializer::ReadFloat()
{
	float value = 0.0f;
	file.read(reinterpret_cast<char*>(&value), sizeof(value));
	return value;
}

