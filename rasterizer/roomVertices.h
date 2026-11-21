#pragma once

float roomVertices[] = 
{
    /// front wall
    /* position */ +1, +1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, -1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three

    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, -1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// back wall
    /* position */ +1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, +1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three

    /* position */ -1, +1, +1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// side wall 1
    /* position */ -1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three

    /* position */ -1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ -1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ -1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

    /// side wall 2
    /* position */ +1, +1, +1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex three

    /* position */ +1, +1, -1, /* uvs */ 1, 0, /* normals */ 0, 0, 1, // Vertex one
    /* position */ +1, -1, +1, /* uvs */ 1, 1, /* normals */ 0, 0, 1, // Vertex two
    /* position */ +1, -1, -1, /* uvs */ 0, 0, /* normals */ 0, 0, 1, // Vertex three

};