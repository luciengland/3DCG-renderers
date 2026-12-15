#version 330 core

/// get interpolated surface normal from vertex shader
in vec3 surfaceNormal;
/// output fragment color
out vec4 FragColor;
/// color passed from main.cpp
uniform vec3 modelColor;

void main()
{
    /// normalize interpolated surface normal
    vec3 normalized_surfaceNormal = normalize(surfaceNormal);
    /// define direction toward light source
    vec3 lightDirection = normalize(vec3(1.0, 1.0, 1.0));
    /// calculate ambient lighting
    float ambientStrength = 0.4;
    vec3 ambient = ambientStrength * modelColor;
    /// calculate diffuse lighting
    float diffuseStrength = max(dot(normalized_surfaceNormal, lightDirection), 0.0);
    float diffuseIntensity = 0.6;
    vec3 diffuse = diffuseIntensity * diffuseStrength * modelColor;
    /// set fragment color to model color
    FragColor = vec4(ambient + diffuse, 1.0);
}
