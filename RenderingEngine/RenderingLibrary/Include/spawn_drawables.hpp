// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

/**
 * @file spawn_drawables.hpp
 * @brief Scene::Spawn<T> specializations for built-in drawable types.
 *
 * This file provides explicit template specializations of Scene::Spawn<T>()
 * for engine-supported drawable classes (e.g. StaticMesh, Sprite2D, TextBlock2D).
 *
 * Including this file enables spawning of the corresponding drawable types.
 * Scene itself remains generic and unaware of concrete drawable implementations.
 */

#pragma once

#include "scene.hpp"
#include "scene_manager.hpp"

#include "static_mesh.hpp"
#include "text_block_3d.hpp"
#include "text_block_billboard.hpp"

#include "sprite_2d.hpp"
#include "text_block_2d.hpp"
#include "rectangle_2d.hpp"
#include "quad_2d.hpp"
#include "circle_2d.hpp"

namespace rendering_engine
{
	
template <>
inline StaticMesh* Scene::Spawn<StaticMesh, StaticMeshParams>(StaticMeshParams param);

template <>
inline TextBlock3D* Scene::Spawn<TextBlock3D, TextBlock3D::Properties>(TextBlock3D::Properties prop);

template <>
inline Sprite2D* Scene::Spawn<Sprite2D, std::string>(std::string textureName);

template <>
inline TextBlock2D* Scene::Spawn<TextBlock2D, TextBlock2D::Properties>(TextBlock2D::Properties prop);

template <>
inline Quad2D* Scene::Spawn<Quad2D, std::string>(std::string materialName);

template <>
inline Rectangle2D* Scene::Spawn<Rectangle2D, Rectangle2D::Properties>(Rectangle2D::Properties prop);

template <>
inline Circle2D* Scene::Spawn<Circle2D, Circle2D::Properties>(Circle2D::Properties prop);

template <>
inline StaticMesh* Scene::Spawn<StaticMesh, StaticMeshParams>(StaticMeshParams param)
{
	mDrawables3D.push_back(new StaticMesh(mSceneManager.GetRenderResourceContext(), *this, param));
	StaticMesh* staticMesh = static_cast<StaticMesh*>(mDrawables3D.back());
	staticMesh->Initialize();
	return staticMesh;
}

template <>
inline TextBlock3D* Scene::Spawn<TextBlock3D, TextBlock3D::Properties>(TextBlock3D::Properties prop)
{
	mDrawables3D.push_back(new TextBlock3D(*this, mSceneManager.GetTextRenderer(), prop));
	TextBlock3D* textBlock3D = static_cast<TextBlock3D*>(mDrawables3D.back());
	textBlock3D->Initialize();
	return textBlock3D;
}

template <>
inline TextBlockBillboard* Scene::Spawn<TextBlockBillboard, TextBlockBillboard::Properties>(TextBlockBillboard::Properties prop)
{
	mDrawables3D.push_back(new TextBlockBillboard(*this, mSceneManager.GetTextRenderer(), prop));
	TextBlockBillboard* textBlockBillboard = static_cast<TextBlockBillboard*>(mDrawables3D.back());
	textBlockBillboard->Initialize();
	return textBlockBillboard;
}

template <>
inline Sprite2D* Scene::Spawn<Sprite2D, std::string>(std::string textureName)
{
	mDrawables2D.push_back(new Sprite2D(mSceneManager.GetRenderResourceContext(), *this, textureName));
	Sprite2D* sprite2D = static_cast<Sprite2D*>(mDrawables2D.back());
	sprite2D->Initialize();
	return sprite2D;
}
template <>
inline TextBlock2D* Scene::Spawn<TextBlock2D, TextBlock2D::Properties>(TextBlock2D::Properties prop)
{
	mDrawables2D.push_back(new TextBlock2D(*this, mSceneManager.GetTextRenderer(), prop));
	TextBlock2D* textBlock = static_cast<TextBlock2D*>(mDrawables2D.back());
	return textBlock;
}

template <>
inline Rectangle2D* Scene::Spawn<Rectangle2D, Rectangle2D::Properties>(Rectangle2D::Properties prop)
{
	mDrawables2D.push_back(new Rectangle2D(mSceneManager.GetRenderResourceContext(), *this, prop));
	Rectangle2D* rectangle2D = static_cast<Rectangle2D*>(mDrawables2D.back());
	rectangle2D->Initialize();
	return rectangle2D;
}

template <>
inline Circle2D* Scene::Spawn<Circle2D, Circle2D::Properties>(Circle2D::Properties prop)
{
	mDrawables2D.push_back(new Circle2D(mSceneManager.GetRenderResourceContext(), *this, prop));
	Circle2D* circle2D = static_cast<Circle2D*>(mDrawables2D.back());
	circle2D->Initialize();
	return circle2D;
}

template <>
inline Quad2D* Scene::Spawn<Quad2D, std::string>(std::string materialName)
{
	mDrawables2D.push_back(new Quad2D(materialName, mSceneManager.GetRenderResourceContext(), *this));
	Quad2D* quad2D = static_cast<Quad2D*>(mDrawables2D.back());
	quad2D->Initialize();
	return quad2D;
}

} // namespace rendering_engine