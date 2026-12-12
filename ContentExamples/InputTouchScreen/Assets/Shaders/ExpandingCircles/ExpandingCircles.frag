#version 450

// -------------
// Inputs from vertex shader
// -------------

layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragUV;

// -------------
// Material parameters
// -------------

layout(std140, binding = 1) uniform PackedParametersUBO
{
    vec4  Color;
    float Size;
    float GradientFade;
    float RingsThickness;
    float RingsNum;
    float SpeedAndDirection;
    float Time;
} packedParamsUbo;

// -------------
// Outputs
// -------------

layout(location = 0) out vec4 outColor;

const float PI = 3.14159265359;

// -------------
// Main
// -------------

void main()
{
    // Circular Gradient

    vec2 centeredUV = (fragUV - vec2(0.5)) * 2.0;

    float radialDistanceSquared = dot(centeredUV, centeredUV);

    float size = max(packedParamsUbo.Size, 0.0001);

    float circularGradient = clamp(
        radialDistanceSquared / size,
        0.0,
        1.0);

    circularGradient = 1.0 - pow(
        circularGradient,
        max(packedParamsUbo.GradientFade, 0.0001));

    // Rings Expanding

    float animationPhase =
        fract(packedParamsUbo.Time) *
        packedParamsUbo.SpeedAndDirection;

    // Rings

    float ringPhase =
        radialDistanceSquared *
        PI *
        packedParamsUbo.RingsThickness *
        packedParamsUbo.RingsNum;

    float rings = 1.0 - sin(2.0 * PI * (ringPhase + animationPhase));

    // Final Color and Opacity

    vec3 emissiveColor = packedParamsUbo.Color.rgb * rings;
    float opacity = circularGradient * rings * packedParamsUbo.Color.a;
    outColor = vec4(emissiveColor, clamp(opacity, 0.0, 1.0));
}