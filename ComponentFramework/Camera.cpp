#include "Camera.h"

Camera::Camera(VulkanRenderer* renderer_) : renderer(renderer_) {
	if (renderer) {
		cameraUBO = renderer->CreateUniformBuffers<CameraData>();
	}
};

bool Camera::OnCreate(float aspectRatio_, DualQuat& orientPos_) {

	if (aspectRatio_ <= 0.0f) {
		return false;
	}

	orientationPosition = orientPos_;
	data.viewMatrix = getViewMatrix();

	perspective = Vec4(45.0f, aspectRatio_, 0.5f, 100.0f);
	RecalculateProjection();

	return true;
}

bool Camera::OnDestroy()
{
	if (renderer) {
		renderer->DestroyUBO(cameraUBO);
	}
	return true;
}

bool Camera::setPerspective(Vec4 perspective_)
{
	if (perspective_[0] == 0.0f)
	{
		return false;
	}

	perspective = perspective_;
	RecalculateProjection();
	return true;
}

// orientationPosition is used directly as the view transform (not the camera's world pose),
// so moving the camera by delta_ in world space means composing with translate(-delta_).
void Camera::translate(const Vec3& delta_) {
	orientationPosition = DQMath::translate(-delta_) * orientationPosition;
	data.viewMatrix = getViewMatrix();

	if (renderer) {
		renderer->UpdateUniformBuffer<CameraData>(data, cameraUBO);
	}
}

// Same inverted-transform reasoning as translate() above - negate the angles so a positive
// yaw/pitch turns the camera the intuitive way rather than turning the world around it.
void Camera::rotate(float yawDeg_, float pitchDeg_) {
	DualQuat yaw = DQMath::rotate(-yawDeg_, Vec3(0.0f, 1.0f, 0.0f));
	DualQuat pitch = DQMath::rotate(-pitchDeg_, Vec3(1.0f, 0.0f, 0.0f));
	orientationPosition = pitch * yaw * orientationPosition;
	data.viewMatrix = getViewMatrix();

	if (renderer) {
		renderer->UpdateUniformBuffer<CameraData>(data, cameraUBO);
	}
}

void Camera::RecalculateProjection() {
	data.projectionMatrix = MMath::perspective(perspective[0], perspective[1], perspective[2], perspective[3]);
	data.projectionMatrix[5] *= -1.0f;

	if (renderer) {
		renderer->UpdateUniformBuffer<CameraData>(data, cameraUBO);
	}
}
