// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2026 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "scene.hpp"

#include <memory>

using namespace rendering_engine;

namespace rendering_engine
{
class SceneManager;
class StaticMesh;
class CameraController;
}

namespace application
{

class StartLevel : public Scene
{
public:
	StartLevel(SceneManager& sceneManager);

	void Initialize() override;
	void Update(float deltaTime) override;

	void ProcessCameraInput(float deltaTime);
private:
	StaticMesh* mTestCube;

	std::unique_ptr<CameraController> mCameraController;

	glm::dvec2 mPreviousMousePosition{ 0.0 };
	bool mWasRotatingCamera = false;

	float mMouseSensitivity = 0.15f;

};

} //application