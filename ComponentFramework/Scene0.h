#ifndef SCENE0_H
#define SCENE0_H
#include "Scene.h"
#include "Vector.h"
#include "Renderer.h"
#include "Camera.h"
#include "CoreStructs.h"
#include "Actor.h"
#include "ObjectPool.h"

using namespace MATH;

/// Forward declarations 
union SDL_Event;

class Scene0 : public Scene {
private:
	// Systems
	Audio& audioSystem;
	StorageSystem& storageSystem;
	Renderer *renderer;
	NetworkManager& network;

	// Camera
	Camera *camera;

	// Actors
	ObjectPool<Actor> actorPool;

	std::unordered_map<std::string, Actor*> actorsLookup;
	std::vector<Actor*> actorLoop;
	std::vector<std::string> actorNames; // For the ImGui display

	int selectedActor;

	// Mario's left-right sine wave motion (for testing network transform updates)
	float marioOscTime = 0.0f;
	float marioOscPrevX = 0.0f;

	// Gamepad
	SDL_Gamepad* gamepad;
	int stickLX, stickRX, stickLY, stickRY;
	const int deadzone = 2000;
	bool cameraMoveMode = false;
	bool cameraRotateMode = false;

	// Lights
	std::vector<BufferMemory> lightsUBO;
	LightsData lights;

	Vec4 redLight = Vec4(1.5f, 0.0f, 0.0f, 0.0f);
	Vec4 greenLight = Vec4(0.0f, 1.5f, 0.0f, 0.0f);
	Vec4 blueLight = Vec4(0.0f, 0.0f, 1.5f, 0.0f);

	CommandBufferData commandBufferData;

public:

	explicit Scene0(Renderer* renderer_, Audio& audioSystem_, StorageSystem& storageSystem_, NetworkManager& network);
	virtual ~Scene0();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
};


#endif // SCENE0_H