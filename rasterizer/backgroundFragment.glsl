#version 330 core

in vec2 uv;

out vec4 FragColor;

void main()
{
    /// calculate sky gradient
    float skyGradient = clamp(uv.y * 0.5f + 0.5f, 0.5f, 1.0f);
    /// set background color
    FragColor = vec4(vec3(0.18f, 0.21f, 0.3f) * skyGradient, 1.0f);
}