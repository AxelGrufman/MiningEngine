#include "CameraComponent.h"

#include "TransformComponent.h"

#include  <glm/gtc/matrix_transform.hpp>



glm::mat4 CameraComponent::getViewMatrix(const TransformComponent& transform) const
{
    glm::mat4 cameraWorld(1.0f);

    cameraWorld = glm::translate(cameraWorld, transform.position);

    cameraWorld = glm::rotate(cameraWorld, transform.rotation.z, glm::vec3(0, 0, 1));
    cameraWorld = glm::rotate(cameraWorld, transform.rotation.y, glm::vec3(0, 1, 0));
    cameraWorld = glm::rotate(cameraWorld, transform.rotation.x, glm::vec3(1, 0, 0));

    return glm::inverse(cameraWorld);
}

void CameraComponent::setProjectionMode(ProjectionMode mode)
{
    projectionMode = mode;
}

void CameraComponent::setAspectRatio(float aspect)
{
    if (aspect > 0.0f)
    {
        aspectRatio = aspect;
    }
}

glm::mat4 CameraComponent::getProjectionMatrix() const
{
    if (projectionMode == ProjectionMode::Perspective)
    {
        return glm::perspective(glm::radians(fieldOfView),aspectRatio,nearPlane,farPlane);
    }

    float halfWidth = orthographicSize * aspectRatio;

    return glm::ortho(-halfWidth,halfWidth,-orthographicSize,orthographicSize, nearPlane, farPlane);
}

CameraComponent::ProjectionMode CameraComponent::getProjectionMode() const
{
    return projectionMode;
}

float CameraComponent::getFieldOfView() const
{
    return fieldOfView;
}

float CameraComponent::getOrthographicSize() const
{
    return orthographicSize;
}

float CameraComponent::getNearPlane() const
{
    return nearPlane;
}

float CameraComponent::getFarPlane() const
{
    return farPlane;
}

void CameraComponent::setFieldOfView(float fov)
{
    if (fov >= 1.0f && fov <= 179.0f)
        fieldOfView = fov;
}

void CameraComponent::setOrthographicSize(float size)
{
    if (size > 0.0f)
        orthographicSize = size;
}

void CameraComponent::setNearPlane(float near)
{
    if (near > 0.0f && near < farPlane)
        nearPlane = near;
}

void CameraComponent::setFarPlane(float far)
{
    if (far > nearPlane)
        farPlane = far;
}