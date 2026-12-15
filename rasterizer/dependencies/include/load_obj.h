#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

/// parse OBJ file and return vertex data
vector<float> load_obj(const char* path)
{
    /// open OBJ file
    ifstream file(path);

    /// check if file opened successfully
    if (!file)
    {
        cerr << "Failed to open file: " << path << endl;
        return {};
    }

    /// store vertex positions (x, y, z)
    vector<float> positions;
    /// store texture coordinates (u, v)
    vector<float> uvs;
    /// store vertex normals (nx, ny, nz)
    vector<float> normals;
    /// store final vertex data
    vector<float> vertices;

    ///  store current line from OBJ
    string line;
    /// read OBJ file line by line
    while (getline(file, line))
    {
        /// create stringstream to parse current line
        stringstream ss(line);
        /// store identifier of current line
        string type;
        ss >> type;

        /// parse vertex position
        if (type == "v")
        {
            float x, y, z;
            ss >> x >> y >> z;

            /// store vertex position
            positions.push_back(x);
            positions.push_back(y);
            positions.push_back(z);
        }
        /// parse texture coordinates
        else if (type == "vt")
        {
            float u, v;
            ss >> u >> v;

            /// store texture coordinates
            uvs.push_back(u);
            uvs.push_back(v);
        }
        /// parse vertex normal
        else if (type == "vn")
        {
            float nx, ny, nz;
            ss >> nx >> ny >> nz;

            /// store vertex normal
            normals.push_back(nx);
            normals.push_back(ny);
            normals.push_back(nz);
        }
        /// parse face indices
        else if (type == "f")
        {
            /// store current vertex face indices
            string faceVertex;
            /// read each vertex of current face
            while (ss >> faceVertex)
            {
                /// create stringstream to separate face indices
                stringstream faceStream(faceVertex);
                /// store each index as string
                string position_index;
                string uv_index;
                string normal_index;

                /// get indices separated by '/'
                getline(faceStream, position_index, '/');
                getline(faceStream, uv_index, '/');
                getline(faceStream, normal_index, '/');

                /// convert string indices to integer/0-based
                int p_index = stoi(position_index) - 1;
                int u_index = stoi(uv_index) - 1;
                int n_index = stoi(normal_index) - 1;

                /// store vertex position in final vertex
                vertices.push_back(positions[p_index * 3]);
                vertices.push_back(positions[p_index * 3 + 1]);
                vertices.push_back(positions[p_index * 3 + 2]);

                /// store texture coordinates in final vertex
                vertices.push_back(uvs[u_index * 2]);
                vertices.push_back(uvs[u_index * 2 + 1]);

                /// store vertex normal in final vertex
                vertices.push_back(normals[p_index * 3]);
                vertices.push_back(normals[p_index * 3 + 1]);
                vertices.push_back(normals[p_index * 3 + 2]);
            }
        }
    }

    /// print info about loaded OBJ
    cout << "OBJ file: " << path << endl;
    cout << "Positions: " << positions.size() / 3 << endl;
    cout << "Texture Coordinates: " << uvs.size() / 2 << endl;
    cout << "Normals: " << normals.size() / 3 << endl;
    cout << "Vertices: " << vertices.size() / 8 << endl;
    cout << "Triangles: " << vertices.size() / 24 << endl;
    
    return vertices;
}