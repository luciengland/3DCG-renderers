#version 330 core

/// get vertex attributes 
layout (location = 0) in vec3 position;
layout (location = 1) in vec2 uv;
layout (location = 2) in vec3 normal;

/// transformation matrices (from main.cpp)
uniform mat4 modelToWorld;
uniform mat4 worldToCamera;
uniform mat4 projection;
uniform mat4 toClippingSpace;

void main()
{
    /// transform vertex position into clipping space
    gl_Position = toClippingSpace * projection * worldToCamera * modelToWorld * vec4(position, 1.0);
}
