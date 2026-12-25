#include "text_block_billboard.hpp"
#include "camera.hpp"

#include <glm/gtc/matrix_transform.hpp>

namespace rendering_engine
{

glm::mat4 TextBlockBillboard::CalculateModelMatrix(const Camera& camera)
{
    const glm::vec3 position = mSceneComponent.GetWorldPosition();
    const glm::vec3 scale = mSceneComponent.GetWorldScale();

    const glm::mat4 cameraRotation = glm::mat4(glm::transpose(glm::mat3(camera.ViewMatrix())));
    const glm::mat4 translation = glm::translate(glm::mat4(1.0f), position);
    const glm::mat4 scaling = glm::scale(glm::mat4(1.0f), scale);
    static const glm::mat4 textOrientation = glm::scale(
            glm::mat4(1.0f),
            glm::vec3(1.0f, -1.0f, 1.0f));

    return translation * cameraRotation * scaling * textOrientation;
}

} // namespace rendering_engine
