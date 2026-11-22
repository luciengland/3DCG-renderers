/// prevent header file from being included multiple times in same compilation unit
#pragma once 

/// define vertex data for 2 triangles that form a square
/// each vertex contains position (x,y,z), texture (u,v), normal (x,y,z)
float triangleVertices[] = 
{
    /* position */-.9f, -.9f, 0.0f, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */.9f,  -.9f, 0.0f, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */.9f,  .9f,  0.0f, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three

    /* position */-.9f, -.9f, 0.0f, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */-.9f,  .9f, 0.0f, /* uvs */ 0, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */.9f,  .9f,  0.0f, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three
};
