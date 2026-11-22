/// prevent header file from being included multiple times in same compilation unit
#pragma once

/// define vertex data for four walls of a room
/// each vertex contains position (x,y,z), texture (u,v), normal (x,y,z)
float roomVertices[] = 
{
    /// front wall (negative z-axis)
    /// first triangle
    /* position */ +1, +1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, -1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three
    /// second triangle
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, -1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// back wall (positive z-axis)
    /// first triangle
    /* position */ +1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, +1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three
    /// second triangle
    /* position */ -1, +1, +1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// left side wall (negative x-axis)
    /// first triangle
    /* position */ -1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three
    /// second triangle
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// right side wall (positive x-axis)
    /// first triangle
    /* position */ +1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three
    /// second triangle
    /* position */ +1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

};