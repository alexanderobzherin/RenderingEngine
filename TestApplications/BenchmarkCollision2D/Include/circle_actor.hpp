// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor_2d.hpp"

using namespace rendering_engine;

namespace rendering_engine
{
class Circle2D;
struct HitResult2D;
}

namespace application
{

class CircleActor : public Actor2D
{
public:
	CircleActor(Scene& scene);

	void Initialize() override;
	void Update(float deltaTime) override;
	void SetVelocity(const glm::vec2& velocity);
	const glm::vec2& GetVelocity() const;
	static constexpr float sRadius = 18.0f;

protected:
    void OnLifetimeIsOver() override;

private:
    void OnPressed();
    void UpdateMovement(float deltaTime);
    void UpdateColor();
    void OnCollisionBegin(const HitResult2D& hitResult);

private:
    Circle2D* mCircle = nullptr;
    bool bIsExpiring = false;
    float mExpirationStartTime = 0.0f;
    static constexpr float sExpirationDuration = 3.0f;
};

} // namespace application