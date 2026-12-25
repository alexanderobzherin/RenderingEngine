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
    mGizmo->SetScale(glm::vec3(0.5f));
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