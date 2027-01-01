// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "rendering_engine_export.hpp"
#include "vector_definitions.hpp"

namespace rendering_engine
{

class Camera;

/**
 * @brief Provides device-independent navigation of a 3D camera.
 *
 * Supports movement relative to camera orientation and
 * first-person yaw and pitch rotation.
 *
 * Input mapping is the responsibility of the application.
 */
class RE_API CameraController
{
public:
    /**
     * @brief Creates a controller for the specified camera.
     * @param camera Camera controlled by this instance.
     */
    explicit CameraController(Camera& camera);

    /**
     * @brief Sets the camera movement rate.
     * @param rate Movement speed in world units per second.
     */
    void SetMovementRate(float rate);
    /// Returns the movement rate in world units per second.
    float GetMovementRate() const;

    /**
     * @brief Sets the camera angular movement rate.
     * @param rate Rotation speed in degrees per second.
     */
    void SetRotationRate(float rate);

    /// Returns the rotation rate in degrees per second.
    float GetRotationRate() const;

    /**
     * @brief Moves the camera relative to its orientation.
     *
     * @param movementAmount Local-space movement input:
     *                       X - forward
     *                       Y - right
     *                       Z - up
     * @param deltaTime Elapsed time in seconds.
     *
     * Input vectors longer than one are normalized.
     */
    void Move(const glm::vec3& movementAmount, float deltaTime);

    /**
     * @brief Applies an angular displacement to the camera.
     *
     * Pitch is constrained to the range [-89, 89] degrees
     * to avoid singular orientations.
     * Yaw is wrapped periodically.
     * First-person rotation maintains zero roll
     * when applying a nonzero angular displacement.
     *
     * @param pitchDelta Pitch displacement in degrees.
     * @param yawDelta Yaw displacement in degrees.
     */
    void Rotate(float pitchDelta, float yawDelta);

    /**
     * @brief Rotates the camera using continuous angular input.
     *
     * @param pitchAmount Pitch input, normally from -1 to 1.
     * @param yawAmount Yaw input, normally from -1 to 1.
     * @param deltaTime Elapsed time in seconds.
     */
    void RotateAtRate(float pitchAmount, float yawAmount, float deltaTime);

private:
    Camera& mCamera;

    float mMovementRate = 5.0f;
    float mRotationRate = 120.0f;

    static constexpr float sPitchLimit = 89.0f;
};

} // namespace rendering_engine