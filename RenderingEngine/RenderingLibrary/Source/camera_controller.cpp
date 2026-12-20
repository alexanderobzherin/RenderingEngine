#include "camera_controller.hpp"
#include "camera.hpp"

#include <algorithm>
#include <cmath>

namespace rendering_engine
{

CameraController::CameraController(Camera& camera)
    :
    mCamera(camera)
{
}

void CameraController::SetMovementRate(float rate)
{
    mMovementRate = std::max(0.0f, rate);
}

float CameraController::GetMovementRate() const
{
    return mMovementRate;
}

void CameraController::SetRotationRate(float rate)
{
    mRotationRate = std::max(0.0f, rate);
}

float CameraController::GetRotationRate() const
{
    return mRotationRate;
}

void CameraController::Move(const glm::vec3& movementAmount, float deltaTime)
{
    glm::vec3 movement = movementAmount;

    const float length = glm::length(movement);

    if (length > 1.0f)
    {
        movement /= length;
    }

    const glm::vec3 direction =
        mCamera.GetForward() * movement.x +
        mCamera.GetRight() * movement.y +
        mCamera.GetUp() * movement.z;

    const glm::vec3 displacement = direction * mMovementRate * deltaTime;

    mCamera.SetPosition(mCamera.GetPosition() + displacement);
}

void CameraController::Rotate(float pitchDelta, float yawDelta)
{
    if (pitchDelta == 0.0f && yawDelta == 0.0f)
    {
        return;
    }

    const glm::vec3 forward = mCamera.GetForward();

    // Extract the current pitch and yaw according
    // to the engine's coordinate conventions.
    float pitch = glm::degrees(std::atan2(
        forward.z,
        std::sqrt(
            forward.x * forward.x +
            forward.y * forward.y)));

    float yaw = glm::degrees(std::atan2(-forward.y, forward.x));

    pitch = std::clamp(pitch + pitchDelta, -sPitchLimit, sPitchLimit);
    yaw = std::remainder(yaw + yawDelta, 360.0f);
    mCamera.SetRotation(glm::vec3(pitch, yaw, 0.0f));
}

void CameraController::RotateAtRate(float pitchAmount, float yawAmount, float deltaTime)
{
    Rotate(
        pitchAmount * mRotationRate * deltaTime,
        yawAmount * mRotationRate * deltaTime);
}

} // namespace rendering_engine