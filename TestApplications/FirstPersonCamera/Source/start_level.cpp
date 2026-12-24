#include "start_level.hpp"
#include "camera.hpp"
#include "camera_2d.hpp"
#include "scene_manager.hpp"
#include "spawn_drawables.hpp"
#include "static_mesh.hpp"
#include "quad_2d.hpp"
#include "camera_controller.hpp"
#include "input_controller.hpp"
#include "gizmo.hpp"

using namespace rendering_engine;

namespace application
{

StartLevel::StartLevel(SceneManager& sceneManager)
	:
	Scene(sceneManager)
{}

StartLevel::~StartLevel() = default;

void StartLevel::Initialize()
{
	Scene::Initialize();

	mCameraController = std::make_unique<CameraController>(*GetActiveCamera3D());

	mCameraController->SetMovementRate(5.0f);
	mCameraController->SetRotationRate(90.0f);

    mGizmo = SpawnActor<Gizmo>();

    TextBlock3D::Properties tbProp;
    tbProp.fontSize = 100;
    tbProp.outlineThicknessPx = 1.0f;

    const std::string textEng = "Text Block 3D";
    TextBlock3D* textBlock3D = Spawn<TextBlock3D>(tbProp);
    textBlock3D->SetText(textEng);
    textBlock3D->SetTextColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    textBlock3D->SetPosition(glm::vec3(-3.0f, 1.5f, 2.0f));
    textBlock3D->SetScale(glm::vec3(0.003f));
    textBlock3D->SetRotation(glm::vec3(0.0f, 90.0f, -90.0f));
}
void StartLevel::Update(float deltaTime)
{
	Scene::Update(deltaTime);

    ProcessCameraInput(deltaTime);
}
void StartLevel::ProcessCameraInput(float deltaTime)
{
    auto* input = GetInputController();

    if (!input)
    {
        return;
    }

    // Camera rotation
    const glm::dvec2 mouseDelta = input->GetMouseDragDelta(MouseButton::Left);

    mCameraController->Rotate(
        -static_cast<float>(mouseDelta.y) * mMouseSensitivity,
        -static_cast<float>(mouseDelta.x) * mMouseSensitivity);

    // Camera movement
    glm::vec3 movementAmount(0.0f);

    if (input->IsKeyDown(Key::W))
        movementAmount.x += 1.0f;

    if (input->IsKeyDown(Key::S))
        movementAmount.x -= 1.0f;

    if (input->IsKeyDown(Key::D))
        movementAmount.y -= 1.0f;

    if (input->IsKeyDown(Key::A))
        movementAmount.y += 1.0f;

    if (input->IsKeyDown(Key::E))
        movementAmount.z += 1.0f;

    if (input->IsKeyDown(Key::Q))
        movementAmount.z -= 1.0f;

    mCameraController->Move(movementAmount, deltaTime);
}
}