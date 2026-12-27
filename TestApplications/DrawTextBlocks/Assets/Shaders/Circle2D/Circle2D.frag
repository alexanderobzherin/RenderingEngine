#version 450

layout(location = 0) in vec4 fragColor;
layout(location = 1) in vec2 fragUV;

layout(std140, binding = 1) uniform PackedParametersUBO
{
    vec4 color;
    vec4 outlineColor;
    float outlineThickness;
} packedParamsUbo;

layout(location = 0) out vec4 outColor;

void main()
{
    // Transform UV coordinates from [0, 1]
    // to the circle coordinate system [-1, 1].
    vec2 position = fragUV * 2.0 - 1.0;

    float distanceFromCenter = length(position);

    // Estimate antialiasing width in local circle coordinates.
    float aa = max(fwidth(distanceFromCenter) * 0.5, 0.00001);

    // Coverage of the complete circle.
    float outerCoverage = 1.0 - smoothstep(
        1.0 - aa,
        1.0 + aa,
        distanceFromCenter);

    float thickness = clamp(
        packedParamsUbo.outlineThickness,
        0.0,
        1.0);

    float innerRadius = 1.0 - thickness;

    // Calculate coverage of the circle body.
    float bodyCoverage = outerCoverage;

    if (thickness >= 1.0)
    {
        bodyCoverage = 0.0;
    }
    else if (thickness > 0.0)
    {
        bodyCoverage = 1.0 - smoothstep(
            innerRadius - aa,
            innerRadius + aa,
            distanceFromCenter);

        bodyCoverage = min(bodyCoverage, outerCoverage);
    }

    float outlineCoverage = outerCoverage - bodyCoverage;

    // Combine body and outline, respecting their individual
    // alpha values.
    float bodyAlpha = packedParamsUbo.color.a * bodyCoverage;
    float outlineAlpha = packedParamsUbo.outlineColor.a * outlineCoverage;
    float alpha = bodyAlpha + outlineAlpha;

    if (alpha <= 0.0)
    {
        discard;
    }

    vec3 rgb =
        (packedParamsUbo.color.rgb * bodyAlpha +
         packedParamsUbo.outlineColor.rgb * outlineAlpha)
        / alpha;

    outColor = vec4(rgb, alpha);
}