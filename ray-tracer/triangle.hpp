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

    /// normal vectors at each vertex
    Vector3 normal1 = Vector3{0,0,0};
    Vector3 normal2 = Vector3{0,0,0};
    Vector3 normal3 = Vector3{0,0,0};

    /// whether triangle has vertex normals
    bool has_vertex_normals = false;

    /// store triangle edge vectors
    Vector3 edge1 = Vector3{0,0,0};
    Vector3 edge2 = Vector3{0,0,0};
    /// store surface normal, triangle area
    Vector3 surface_normal = Vector3{0,0,0};
    float total_area = 0.0f;
    /// idicate whether triangle is degenerate
    bool is_degenerate = false;
};

#endif