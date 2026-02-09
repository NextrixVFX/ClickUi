#version 450

layout(set = 0, binding = 0) uniform sampler2D inputTexture;

layout(location = 0) in vec2 texCoord;
layout(location = 0) out vec4 fragColor;

layout(push_constant) uniform BlurParams {
    float blurSize;
    vec2 resolution;
} params;

void main()
{
    vec4 color = vec4(0.0);
    float totalWeight = 0.0;
    
    // 9-tap blur
    for (int i = -4; i <= 4; i++)
    {
        float offset = float(i) * params.blurSize / params.resolution.x;
        float weight = 1.0 - abs(float(i)) / 5.0;
        
        color += texture(inputTexture, texCoord + vec2(offset, 0.0)) * weight;
        totalWeight += weight;
    }
    
    fragColor = color / totalWeight;
}
