#pragma once
#include <istream>
#include <fstream>
#include <string>
#include <iostream>

class StorageSystem
{

public:


private:


	std::string SavedModelsPath; // Path of 3d models to load
	std::string CachedActors; // Loads in last saved (cached) states of actors that we're previously loaded

	std::string SavedAudioPath;

};

