#version 330 core

/// get interpolated surface normal from vertex shader
in vec3 surfaceNormal;
/// get interpolated position from vertex shader
in vec3 worldPosition;
/// output fragment color
out vec4 FragColor;
/// color passed from main.cpp
uniform vec3 modelColor;
uniform vec3 cameraPosition;

void main()
{
    /// normalize interpolated surface normal
    vec3 normalized_surfaceNormal = normalize(surfaceNormal);
    /// define direction toward light source
    vec3 lightDirection = normalize(vec3(1.0, 1.0, 1.0));
    vec3 viewDirection = normalize(cameraPosition - worldPosition);
    /// calculate ambient lighting
    float ambientStrength = 0.4;
    vec3 ambient = ambientStrength * modelColor;
    /// calculate diffuse lighting
    float diffuseStrength = max(dot(normalized_surfaceNormal, lightDirection), 0.0);
    float diffuseIntensity = 0.6;
    vec3 diffuse = diffuseIntensity * diffuseStrength * modelColor;
    /// calculate direction of reflected light
    vec3 reflectionDirection = reflect(-lightDirection, normalized_surfaceNormal);
    /// define specular intensity and surface shininess
    float specularIntensity = 0.4;
    float shininess = 32.0;
    /// calculate specular lighting
    float specularStrength = 0.0;
    if (diffuseStrength > 0.0)
    {
        specularStrength = pow(max(dot(viewDirection, reflectionDirection), 0.0), shininess);
    }
    /// calculate specular color 
    vec3 specular = specularIntensity * specularStrength * vec3(1.0);
    /// combine ambient/diffuse/specular lighting for final fragment color
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
