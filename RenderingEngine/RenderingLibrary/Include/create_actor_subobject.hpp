// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "actor.hpp"
#include "spawn_drawables.hpp"

#include "static_mesh.hpp"
#include "text_block_3d.hpp"
#include "text_block_billboard.hpp"

namespace rendering_engine
{

template <>
inline StaticMesh* Actor::CreateSubobject<StaticMesh>(StaticMeshParams params)
{
	auto staticMesh = mScene.Spawn<StaticMesh>(params);
	mWards.push_back(staticMesh);
	staticMesh->UpdateOnTick(bUpdateOnTick);

	return staticMesh;
}

template <>
inline TextBlock3D* Actor::CreateSubobject<TextBlock3D>(TextBlock3D::Properties prop)
{
	auto textBlock3D = mScene.Spawn<TextBlock3D>(prop);
	mWards.push_back(textBlock3D);
	textBlock3D->UpdateOnTick(bUpdateOnTick);

	return textBlock3D;
}

template <>
inline TextBlockBillboard* Actor::CreateSubobject<TextBlockBillboard>(TextBlockBillboard::Properties prop)
{
	auto textBlockBillboard = mScene.Spawn<TextBlockBillboard>(prop);
	mWards.push_back(textBlockBillboard);
	textBlockBillboard->UpdateOnTick(bUpdateOnTick);

	return textBlockBillboard;
}


} // namespace rendering_engine
