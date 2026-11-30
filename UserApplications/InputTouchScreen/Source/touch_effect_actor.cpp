#include "touch_effect_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"
#include "rectangle_2d.hpp"
#include "color_space.hpp"

using namespace rendering_engine;

namespace application
{

const glm::vec3 TouchEffectActor::sColor = ColorSpace::SRGBToLinear(glm::vec3(0.851f, 0.573f, 0.0f));
const glm::vec2 TouchEffectActor::sSize  = { 150.0f, 150.0f };

TouchEffectActor::TouchEffectActor(Scene& scene)
	:
	Actor2D(scene)
{
	mLifetime = 1.0f;
}

void TouchEffectActor::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;

	Rectangle2D::Properties rectangleProp;
	rectangleProp.size = sSize;
	rectangleProp.color = { sColor, 1.0f };

	mRectangle2D = CreateSubobject<Rectangle2D>(rectangleProp);
	mRectangle2D->GetTransform().AttachTo(&mRootComponent);
}

void TouchEffectActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);

	const float alpha = 1.0f - (GetTimeElapsed() / mLifetime);
	mRectangle2D->SetColor({ sColor, alpha });
}

} // namespace application
