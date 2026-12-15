#include "Actor.h"

Actor::Actor()
{}

void Actor::OnCreate(Vec3 pos_, Vec3 vel_, Quaternion orient_, Vec3 scale_)
{
	// Initialize physics base values
	pos = pos_;
	vel = vel_;
	orient = orient_;
	scale = scale_;

	// Set model data
	modelMatrix = MMath::translate(pos_) * MMath::toMatrix4(orient_) * MMath::scale(scale_.x, scale_.y, scale_.z);
}

void Actor::OnDestroy(VulkanRenderer* renderer)
{
	renderer->DestroyPipeline(pipelineInfo);
	if (shadowPipelineInfo.pipeline != VK_NULL_HANDLE) {
		renderer->DestroyPipeline(shadowPipelineInfo);
	}
	renderer->DestroyDescriptorSet(descSetInfo);
	renderer->DestroySampler2D(texture);
	renderer->DestroyIndexedMesh(mesh);
}

void Actor::Update(const float dt)
{
	modelMatrix = MMath::translate(pos) * MMath::toMatrix4(orient) * MMath::scale(scale.x, scale.y, scale.z);
}

void Actor::Render(VulkanRenderer* renderer) const
{

	renderer->BindMesh(mesh);
	renderer->BindDescriptorSet(pipelineInfo.pipelineLayout, descSetInfo.descriptorSet);
	renderer->BindPipeline(pipelineInfo.pipeline);
	renderer->SetPushConstant(pipelineInfo, modelMatrix, highlighted);
	renderer->DrawIndexed(mesh);
}

void Actor::RenderShadow(VulkanRenderer* renderer) const
{
	if (shadowPipelineInfo.pipeline == VK_NULL_HANDLE) {
		return;
	}

	renderer->BindMesh(mesh);
	renderer->BindDescriptorSet(shadowPipelineInfo.pipelineLayout, descSetInfo.descriptorSet);
	renderer->BindPipeline(shadowPipelineInfo.pipeline);
	renderer->SetPushConstant(shadowPipelineInfo, modelMatrix, highlighted);
	renderer->DrawIndexed(mesh);
}

bool Actor::CreateTexture(Sampler2D texture_)
{
	if (!&texture_)
	{
		return false;
	}

	texture = texture_;
	return true;
}

bool Actor::CreateMesh(IndexedVertexBuffer mesh_)
{
	if (!&mesh)
	{
		return false;
	}

	mesh = mesh_;
	return true;
}

void Actor::SetModelMatrix(Matrix4 matrix_)
{
	modelMatrix = matrix_;
}

void Actor::SetShadowPipeline(PipelineInfo shadowPipelineInfo_)
{
	shadowPipelineInfo = shadowPipelineInfo_;
}

void Actor::SetHighlighState(const bool state)
{
	highlighted = state;
}

void Actor::Rotate(const Quaternion& deltaOrient)
{
	orient = QMath::normalize(deltaOrient * orient);
}

void Actor::Translate(const Vec3& delta)
{
	pos += delta;
}

void Actor::SetName(const std::string name_)
{
	name = name_;
}

const Quaternion Actor::GetOriention() const
{
	return orient;
}

const std::string Actor::GetName() const
{
	return name;
}

const Vec3 Actor::GetPos() const
{
	return pos;
}

void Actor::CreatePipeline(Camera& camera, const std::vector<BufferMemory> lights, VulkanRenderer& renderer, const bool shadowType)
{
	DescriptorSetBuilder DescSetBuilder(renderer.getDevice());
	DescSetBuilder.add(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT, 1, camera.getCameraUBO());
	DescSetBuilder.add(1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
		VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 1, lights);
	DescSetBuilder.add(2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT, 1, &texture);
	DescSetBuilder.add(3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT, 1, &renderer.GetShadowMapSampler());
	descSetInfo = DescSetBuilder.BuildDescriptorSet(renderer.getNumSwapchains());
	
	pipelineInfo = renderer.CreateGraphicsPipeline(descSetInfo.descriptorSetLayout, "shaders/multiPhong.vert.spv", "shaders/multiPhong.frag.spv");

	if (shadowType) {
		shadowPipelineInfo = renderer.CreateGraphicsPipeline(
			descSetInfo.descriptorSetLayout, "shaders/shadowMap.vert.spv", nullptr,
			nullptr, nullptr,
			nullptr,
			shadowType
		);

		SetShadowPipeline(shadowPipelineInfo);
	}
}

void Actor::Serialize(Serializer& s) const
{
	// Type start
	s.WriteString("Actor");

	// Actor Name
	s.WriteString(this->name);

	// Pos
	s.WriteString("Position");
	s.WriteFloat(pos.x);
	s.WriteFloat(pos.y);
	s.WriteFloat(pos.z);
	
	// Vel
	s.WriteString("Velocity");
	s.WriteFloat(vel.x);
	s.WriteFloat(vel.y);
	s.WriteFloat(vel.z);

	// Scale
	s.WriteString("Scale");
	s.WriteFloat(scale.x);
	s.WriteFloat(scale.y);
	s.WriteFloat(scale.z);

	// Orient
	s.WriteString("Orientation");
	s.WriteFloat(orient.i);
	s.WriteFloat(orient.j);
	s.WriteFloat(orient.k);
	s.WriteFloat(orient.w);

	// Highlight
	s.WriteString("Highlighted");
	s.WriteInt(highlighted);

	// Delimiter
	s.WriteString("\\Actor");
}

void Actor::Deserialize(Serializer& s)
{
	s.ReadString(); // "Actor" type tag
	name = s.ReadString();

	s.ReadString(); // "Position"
	pos.x = s.ReadFloat();
	pos.y = s.ReadFloat();
	pos.z = s.ReadFloat();

	s.ReadString(); // "Velocity"
	vel.x = s.ReadFloat();
	vel.y = s.ReadFloat();
	vel.z = s.ReadFloat();

	s.ReadString(); // "Scale"
	scale.x = s.ReadFloat();
	scale.y = s.ReadFloat();
	scale.z = s.ReadFloat();

	s.ReadString(); // "Orientation"
	orient.i = s.ReadFloat();
	orient.j = s.ReadFloat();
	orient.k = s.ReadFloat();
	orient.w = s.ReadFloat();

	s.ReadString(); // "Highlighted"
	highlighted = s.ReadInt();

	s.ReadString(); // "Delimiter"

	modelMatrix = MMath::translate(pos) * MMath::toMatrix4(orient) * MMath::scale(scale.x, scale.y, scale.z);
}
