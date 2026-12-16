/// prevent header file from being included multiple times in same compilation unit
#pragma once

/// define vertex data for floor geometry
float floorVertices[] = 
{
    /// first triangle
    /* position */ -30.0f, -1.0f, -30.0f, /* uvs */ 0, 0, /* normals */ 0, 1, 0, // Vertex one
    /* position */ -30.0f, -1.0f, 30.0f, /* uvs */ 0, 1, /* normals */ 0, 1, 0, // Vertex two
    /* position */ 30.0f, -1.0f, 30.0f, /* uvs */ 1, 1, /* normals */ 0, 1, 0, // Vertex three
    /// second triangle
    /* position */ -30.0f, -1.0f, -30.0f, /* uvs */ 0, 0, /* normals */ 0, 1, 0, // Vertex one
    /* position */ 30.0f, -1.0f, 30.0f, /* uvs */ 1, 1, /* normals */ 0, 1, 0, // Vertex two
    /* position */ 30.0f, -1.0f, -30.0f, /* uvs */ 1, 0, /* normals */ 0, 1, 0, // Vertex three
};