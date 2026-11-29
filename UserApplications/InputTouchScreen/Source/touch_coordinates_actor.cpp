#include "touch_coordinates_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"
#include "text_block_2d.hpp"
#include "color_space.hpp"

using namespace rendering_engine;

namespace application
{
TouchCoordinatesActor::TouchCoordinatesActor(Scene& scene)
	:
	Actor2D(scene),
	mTouchPosTextLabel(nullptr)
{}

void TouchCoordinatesActor::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;

	TextBlock2D::Properties tbProp;
	tbProp.fontName = "RobotoMono-Bold";
	tbProp.fontSize = 22U;
	mTouchPosTextLabel = CreateSubobject<TextBlock2D>(tbProp);
	mTouchPosTextLabel->SetTextColor({ ColorSpace::SRGBToLinear(glm::vec3(0.376f, 0.827f, 1.0f)), 1.0f });
}

void TouchCoordinatesActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);
}

void TouchCoordinatesActor::OnLifetimeIsOver()
{
	// Notify touch screen actor
}

} // namespace application
