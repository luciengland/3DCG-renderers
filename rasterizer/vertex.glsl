#version 330 core

/// get vertex position/texture/normal from vertex buffer
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;
layout (location = 2) in vec3 aNormal;

/// transformation matrices (from main.cpp)
uniform mat4 modelToWorld;
uniform mat4 worldToCamera;
uniform mat4 projection;
uniform mat4 toClippingSpace;

/// pass vertex info to fragment shader
out vec3 pos;
out vec2 uv;
out vec3 normal;

void main()
{
    /// transform vertex position from model space to clip space
    gl_Position = toClippingSpace * projection * worldToCamera * modelToWorld * vec4(aPos, 1.0);
    /// pass original vertex position/texture/normal
    pos = aPos;
    uv = aUV;
    normal = aNormal;
}




