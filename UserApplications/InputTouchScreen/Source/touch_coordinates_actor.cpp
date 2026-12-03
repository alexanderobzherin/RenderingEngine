#include "touch_coordinates_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"
#include "text_block_2d.hpp"
#include "color_space.hpp"
#include "touch_screen_manager.hpp"

#include <string>

using namespace rendering_engine;

namespace application
{
const glm::vec3 TouchCoordinatesActor::sTextColor = ColorSpace::SRGBToLinear(glm::vec3(0.376f, 0.827f, 1.0f));

TouchCoordinatesActor::TouchCoordinatesActor(Scene& scene)
	:
	Actor2D(scene),
	mParent(nullptr),
	mTouchPosTextLabel(nullptr)
{
	mLifetime = 1.0f;
}

void TouchCoordinatesActor::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;

	TextBlock2D::Properties tbProp;
	tbProp.fontName = "RobotoMono-Bold";
	tbProp.fontSize = 22U;
	mTouchPosTextLabel = CreateSubobject<TextBlock2D>(tbProp);
	mTouchPosTextLabel->GetTransform().AttachTo(&mRootComponent);
	mTouchPosTextLabel->SetTextColor({ sTextColor, 1.0f });

}

void TouchCoordinatesActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);
	
	const float alpha = 1.0f - (GetTimeElapsed() / mLifetime);
	mTouchPosTextLabel->SetTextColor({ sTextColor, alpha });
}

void TouchCoordinatesActor::SetCoordinateLabel(const glm::vec2& screenCoordinate)
{
	std::string label = "Input at X: " + std::to_string(static_cast<int>(screenCoordinate.x)) 
		+ " , Y: " + std::to_string(static_cast<int>(screenCoordinate.y));
	mTouchPosTextLabel->SetText(label);
}

glm::vec2 TouchCoordinatesActor::GetLabelDimensions() const
{
	return mTouchPosTextLabel->GetDimensions();
}

void TouchCoordinatesActor::SetParent(TouchScreenManager* parent)
{
	mParent = parent;
}

void TouchCoordinatesActor::OnLifetimeIsOver()
{
	if (mParent)
	{
		mParent->UnregisterTouchCoordinatesActor(this);
	}
}

} // namespace application
