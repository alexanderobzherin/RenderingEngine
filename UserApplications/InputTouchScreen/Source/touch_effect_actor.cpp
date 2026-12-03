#include "touch_effect_actor.hpp"
#include "create_actor_2d_subobject.hpp"
#include "scene_component_2d.hpp"
#include "rectangle_2d.hpp"
#include "color_space.hpp"
#include "material_types.hpp"

using namespace rendering_engine;

namespace application
{

const glm::vec3 TouchEffectActor::sColor = ColorSpace::SRGBToLinear(glm::vec3(0.851f, 0.573f, 0.0f));
const glm::vec2 TouchEffectActor::sSize  = { 150.0f, 150.0f };

TouchEffectActor::TouchEffectActor(Scene& scene)
	:
	Actor2D(scene)
{
	mLifetime = 0.5f;
}

void TouchEffectActor::Initialize()
{
	Actor2D::Initialize();

	bUpdateOnTick = true;

	const std::string materialName{ "ExpandingCircles" };
	mExpandingCircles = CreateSubobject<Quad2D>(materialName);
	mExpandingCircles->GetTransform().AttachTo(&mRootComponent);

    mExpandingCircles->GetTransform().SetScale(sSize);

    mExpandingCircles->SetMaterialParameter("Color", glm::vec4{ sColor, 1.0f });
    mExpandingCircles->SetMaterialParameter("Size", 1.0f);
    mExpandingCircles->SetMaterialParameter("GradientFade", 0.8857f);
    mExpandingCircles->SetMaterialParameter("RingsThickness", 1.0f);
    mExpandingCircles->SetMaterialParameter("RingsNum", 1.0f);
    mExpandingCircles->SetMaterialParameter("SpeedAndDirection", -2.0f);
    mExpandingCircles->SetMaterialParameter("Time", 0.0f);
}

void TouchEffectActor::Update(float deltaTime)
{
	Actor2D::Update(deltaTime);

    const float elapsedTime = GetTimeElapsed();

    const float timeInterpolatedAlpha = glm::clamp(1.0f - elapsedTime / mLifetime, 0.0f, 1.0f);
    const float alpha = (mLifetime > 0.0f) ? timeInterpolatedAlpha : 1.0f;

    mExpandingCircles->SetMaterialParameter("Color", glm::vec4{ sColor, alpha });
    mExpandingCircles->SetMaterialParameter("Time", elapsedTime);
}

} // namespace application
