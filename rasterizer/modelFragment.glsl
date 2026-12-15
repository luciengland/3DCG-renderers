#version 330 core

/// output fragment color
out vec4 FragColor;

/// color passed from main.cpp
uniform vec3 modelColor;


void main()
{
    /// set fragment color to model color
    FragColor = vec4(modelColor, 1.0);
}
