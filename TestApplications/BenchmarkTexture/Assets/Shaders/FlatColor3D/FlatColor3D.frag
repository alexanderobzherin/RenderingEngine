#version 450

layout(std140, binding = 1) uniform PackedParametersUBO
{
    vec4 color;
} packedParamsUbo;

layout(location = 0) out vec4 outColor;

void main()
{
    outColor = packedParamsUbo.color;
}