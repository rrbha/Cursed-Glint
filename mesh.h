#ifndef MESH_H
#define MESH_H

#include <vector>

struct Vertex {
    float px, py, pz;   // position
    float nx, ny, nz;   // normal
};

struct Mesh {
    std::vector<Vertex> verts;   // every 3 vertices = 1 triangle
};

bool loadMesh(const char* filename, Mesh& mesh);
void drawMesh(const Mesh& mesh);

#endif