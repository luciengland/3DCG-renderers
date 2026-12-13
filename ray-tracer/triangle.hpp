// compiler directive
#ifndef TRIANGLE_4620    /// ifndef: if not defined
#define TRIANGLE_4620

#include "Vector3.hpp"

/// class representing a triangle using three 3D vertices
class Triangle
{
    public:
    Vector3 vertex1, vertex2, vertex3;

    /// each triangle has own base color/reflectivity
    /// base RBG color of triangle surface
    Vector3 base_color = Vector3{255,255,255};
    /// reflectivity of triangle surface
    float reflectivity = 0.2f;
    /// intensity of specular highlights
    float specular_strength = 0.5f;
    /// size/concentration of specular highlights
    float specular_size = 32.0f;
};

#endif