#pragma once
#include <Matrix.h>
#include "CoreStructs.h"
#include "VulkanRenderer.h"
#include <Quaternion.h>
#include "Camera.h"

#include "StorageSystem.h"

using namespace MATH;

class Actor
{
private:
	Vec3 pos, vel, scale;
	Quaternion orient;
	std::string name;

	Sampler2D texture;
	IndexedVertexBuffer mesh;
	Matrix4 modelMatrix;

	DescriptorSetInfo descSetInfo;
	PipelineInfo pipelineInfo;
	PipelineInfo shadowPipelineInfo{};

	bool highlighted = false;

public:

	Actor();

	void OnCreate(Vec3 pos_, Vec3 vel_, Quaternion orient_, Vec3 scale_ = Vec3(1.0f, 1.0f, 1.0f));

	void OnDestroy(VulkanRenderer* renderer);

	virtual void Update(const float dt);

	void Render(VulkanRenderer* renderer) const;
	void RenderShadow(VulkanRenderer* renderer) const;

	bool CreateTexture(Sampler2D texture_);
	bool CreateMesh(IndexedVertexBuffer mesh_);

	// Setters
	void SetModelMatrix(Matrix4 matrix_);
	void SetShadowPipeline(PipelineInfo shadowPipelineInfo_);
	void SetHighlighState(const bool state);
	void Rotate(const Quaternion& deltaOrient);
	void Translate(const Vec3& delta);
	void SetName(const std::string name_);

	// Getters
	// Non modifiable (or at least shouldn't be)
	const Quaternion GetOriention() const;
	const std::string GetName() const;
	const Vec3 GetPos() const;

	// Helpers

	/// <summary>
	/// CreatePipeline generates the vulkan pipeline for this actor so it can be rendered - supports casting shadows
	/// </summary>
	/// <param name="camera"> The Current Scene's Camera </param>
	/// <param name="lights"> The Current Scene's lights </param>
	/// <param name="renderer"> The Engines Vulkan Renderer </param>
	/// <param name="shadowType" (OPTIONAL) > If this actor casts shadows (default false) </param>
	void CreatePipeline(Camera& camera, const std::vector<BufferMemory> lights, VulkanRenderer& renderer, const bool shadowType = false);

	void Serialize(Serializer& s) const;
	void Deserialize(Serializer& s);
};

