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

#include <utility>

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
	Sprite2D* sprite2D = new Sprite2D(mSceneManager.GetRenderResourceContext(), *this, textureName);
	RegisterDrawable2D(sprite2D);
	sprite2D->Initialize();
	return sprite2D;
}
template <>
inline TextBlock2D* Scene::Spawn<TextBlock2D, TextBlock2D::Properties>(TextBlock2D::Properties prop)
{
	TextBlock2D* textBlock = new TextBlock2D(*this, mSceneManager.GetTextRenderer(), prop);
	RegisterDrawable2D(textBlock);
	return textBlock;
}

template <>
inline Rectangle2D* Scene::Spawn<Rectangle2D, Rectangle2D::Properties>(Rectangle2D::Properties prop)
{
	Rectangle2D* rectangle2D = new Rectangle2D(mSceneManager.GetRenderResourceContext(), *this, prop);
	RegisterDrawable2D(rectangle2D);
	rectangle2D->Initialize();
	return rectangle2D;
}

template <>
inline Circle2D* Scene::Spawn<Circle2D, Circle2D::Properties>(Circle2D::Properties prop)
{
	Circle2D* circle2D = new Circle2D(mSceneManager.GetRenderResourceContext(), *this, prop);
	RegisterDrawable2D(circle2D);
	circle2D->Initialize();
	return circle2D;
}

template <>
inline Quad2D* Scene::Spawn<Quad2D, std::string>(std::string materialName)
{
	Quad2D* quad2D = new Quad2D(materialName, mSceneManager.GetRenderResourceContext(), *this);
	RegisterDrawable2D(quad2D);
	quad2D->Initialize();
	return quad2D;
}

} // namespace rendering_engine