// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "scene.hpp"

#include <memory>

using namespace rendering_engine;

namespace rendering_engine
{
class SceneManager;
class StaticMesh;
class Sprite2D;
}

namespace application
{

class StartLevel : public Scene
{
public:
	StartLevel(SceneManager& sceneManager);
	~StartLevel() override;

	void Initialize() override;
	void Update(float deltaTime) override;

private:
	StaticMesh* mTestCube;
	StaticMesh* mTestDice1;
	StaticMesh* mTestDice2;
	Sprite2D* mSprite2D;
};


} //application