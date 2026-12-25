#include "gizmo.hpp"
#include "spawn_drawables.hpp"
#include "create_actor_subobject.hpp"
#include "static_mesh.hpp"
#include "text_block_billboard.hpp"

namespace rendering_engine
{

Gizmo::Gizmo(Scene& scene)
	:
	Actor(scene)
{}

void Gizmo::Initialize()
{
	Actor::Initialize();

	const float arrowScale = 0.1f;
	const float arrowLength = 15.0f;

	StaticMeshParams cubeMeshParam;
	cubeMeshParam.meshName = "Cube";
	cubeMeshParam.materials = { { 0U, "FlatColor3D" } };

	StaticMeshParams pyramidMeshParam;
	pyramidMeshParam.meshName = "Pyramid";
	pyramidMeshParam.materials = { { 0U, "FlatColor3D" } };

	const glm::vec4 red = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
	const glm::vec4 green = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
	const glm::vec4 blue = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);

	mOrigin = CreateSubobject<StaticMesh>(cubeMeshParam);
	mOrigin->GetTransform().AttachTo(&mRootComponent);
	mOrigin->SetScale(glm::vec3(arrowScale * 2.0f));

	// X Axis Arrow
	mArrowBodyX = CreateSubobject<StaticMesh>(cubeMeshParam);
	mArrowBodyX->GetTransform().AttachTo(&mRootComponent);
	mArrowBodyX->SetPosition(glm::vec3(arrowScale * arrowLength, 0.0f, 0.0f));
	mArrowBodyX->SetScale(glm::vec3(arrowScale * arrowLength, arrowScale, arrowScale));
	mArrowBodyX->SetMaterialParameter(0U, "Color", red);

	mArrowHeadX = CreateSubobject<StaticMesh>(pyramidMeshParam);
	mArrowHeadX->GetTransform().AttachTo(&mRootComponent);
	mArrowHeadX->SetPosition(glm::vec3(arrowScale * arrowLength + 1.5f, 0.0f, 0.0f));
	mArrowHeadX->SetScale(glm::vec3(arrowScale * 2.0f, arrowScale * 2.0f, arrowScale * 2.0f));
	mArrowHeadX->SetRotation(glm::vec3(270.0f, 0.0f, 0.0f));
	mArrowHeadX->SetMaterialParameter(0U, "Color", red);

	// Y Axis Arrow
	mArrowBodyY = CreateSubobject<StaticMesh>(cubeMeshParam);
	mArrowBodyY->GetTransform().AttachTo(&mRootComponent);
	mArrowBodyY->SetPosition(glm::vec3(0.0f, arrowScale * arrowLength, 0.0f));
	mArrowBodyY->SetScale(glm::vec3(arrowScale, arrowScale * arrowLength, arrowScale));
	mArrowBodyY->SetMaterialParameter(0U, "Color", green);

	mArrowHeadY = CreateSubobject<StaticMesh>(pyramidMeshParam);
	mArrowHeadY->GetTransform().AttachTo(&mRootComponent);
	mArrowHeadY->SetPosition(glm::vec3(0.0f, arrowScale * arrowLength + 1.5f, 0.0f));
	mArrowHeadY->SetScale(glm::vec3(arrowScale * 2.0f, arrowScale * 2.0f, arrowScale * 2.0f));
	mArrowHeadY->SetRotation(glm::vec3(0.0f, 0.0f, 90.0f));
	mArrowHeadY->SetMaterialParameter(0U, "Color", green);

	// Z Axis Arrow
	mArrowBodyZ = CreateSubobject<StaticMesh>(cubeMeshParam);
	mArrowBodyZ->GetTransform().AttachTo(&mRootComponent);
	mArrowBodyZ->SetPosition(glm::vec3(0.0f, 0.0f, arrowScale * arrowLength));
	mArrowBodyZ->SetScale(glm::vec3(arrowScale, arrowScale, arrowScale * arrowLength));
	mArrowBodyZ->SetMaterialParameter(0U, "Color", blue);

	mArrowHeadZ = CreateSubobject<StaticMesh>(pyramidMeshParam);
	mArrowHeadZ->GetTransform().AttachTo(&mRootComponent);
	mArrowHeadZ->SetPosition(glm::vec3(0.0f, 0.0f, arrowScale * arrowLength + 1.5f));
	mArrowHeadZ->SetScale(glm::vec3(arrowScale * 2.0f, arrowScale * 2.0f, arrowScale * 2.0f));
	mArrowHeadZ->SetRotation(glm::vec3(0.0f, 0.0f, 0.0f));
	mArrowHeadZ->SetMaterialParameter(0U, "Color", blue);

	// Labels
	const float labelScale = 0.03f;
	TextBlockBillboard::Properties tbBillboardProp;
	tbBillboardProp.fontSize = 20;

	mLabelX = CreateSubobject<TextBlockBillboard>(tbBillboardProp);
	mLabelX->GetTransform().AttachTo(&mRootComponent);
	mLabelX->SetText("X");
	mLabelX->SetTextColor(red);
	mLabelX->SetPosition(mArrowHeadX->GetPosition() + glm::vec3{0.0f, 0.0f, 0.5f});
	mLabelX->SetScale(glm::vec3(labelScale));

	mLabelY = CreateSubobject<TextBlockBillboard>(tbBillboardProp);
	mLabelY->GetTransform().AttachTo(&mRootComponent);
	mLabelY->SetText("Y");
	mLabelY->SetTextColor(green);
	mLabelY->SetPosition(mArrowHeadY->GetPosition() + glm::vec3{ 0.0f, 0.0f, 0.5f });
	mLabelY->SetScale(glm::vec3(labelScale));

	mLabelZ = CreateSubobject<TextBlockBillboard>(tbBillboardProp);
	mLabelZ->GetTransform().AttachTo(&mRootComponent);
	mLabelZ->SetText("Z");
	mLabelZ->SetTextColor(blue);
	mLabelZ->SetPosition(mArrowHeadZ->GetPosition() + glm::vec3{ 0.0f, 0.0f, 0.5f });
	mLabelZ->SetScale(glm::vec3(labelScale));
}

void Gizmo::Update(float deltaTime)
{
	Actor::Update(deltaTime);
}

} // namespace rendering_engine
